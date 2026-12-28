// batman/, file unknown: AI script Action_* and Condition_* handlers
// (0x00443ba0..0x00475e60).

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
  i16 model_id;                          // 0x0
  i16 count;                             // 0x2
} APICHARACTERMODELLIST;

extern struct apicharactermodellist_s *CurrentStoryCList;

struct UnkAIArea {
  u8 pad[0x10];
  NUVEC position;
  f32 half_width;
  f32 height;
  f32 half_depth;
  i16 rotation;
};

extern "C++" i32 Unk_0065c4c0(char *obj);
// FUNCTION: LEGOBATMAN 0x00443ba0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00443c60
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00443c80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x00443cb0
static i32 FUN_00443cb0(char *obj) {
  if (obj != NULL && *(f32 *)(obj + 0x127c) > 0.0f && Unk_0065c4c0(obj) != 0) {
    return 1;
  }
  return 0;
}

struct AiMaskEntry {
  u32 cur0;
  u32 cur1;
  u32 src0;
  u32 src1;
  char pad10[0x28 - 0x10];
};
struct AiMaskGroup {
  char pad0[0x12];
  u16 count;
  char pad14[0x80 - 0x14];
  AiMaskEntry *entries;
};
struct AiMaskList {
  u8 count;
  AiMaskGroup **groups;
};
struct AiMaskOwner {
  char pad0[0x21c];
  AiMaskList *list;
};
// GLOBAL: LEGOBATMAN 0x00ab0800
extern u32 LEGO_AIPATHCNX_BLOCKAGE;

struct AiAlertObj;

// TCS layout, from saga-pc AIPACKET
struct AiAlertPacket {
  char pad0[0xd4];
  AiAlertObj *nearest_opponent;         // 0xd4
  f32 nearest_opponent_metric;          // 0xd8
  AiAlertObj *pending_nearest_opponent; // 0xdc
  f32 pending_nearest_metric;           // 0xe0
  AiAlertObj *opponent;                 // 0xe4
  f32 opponent_metric;                  // 0xe8
  AiAlertObj *pending_opponent;         // 0xec
  f32 pending_opponent_metric;          // 0xf0
  char padf4[0x1f0 - 0xf4];
  u32 : 11;
  u32 opponent_is_a_threat : 1;         // 0x1f0 bit 11
  u32 pending_opponent_is_a_threat : 1; // 0x1f0 bit 12
  u32 : 1;
  u32 draws_attention : 1; // 0x1f0 bit 14
  u32 : 2;
  u32 needs_line_of_sight : 1; // 0x1f0 bit 17
  u32 : 14;
};

struct AiAlertObj {
  AiAlertObj *owner; // 0x0, the object itself
  AiAlertPacket *ai; // 0x4
  char pad8[0x54 - 8];
  struct {
    char pad0[4];
    u32 : 19;
    u32 untargetable : 1; // 0x4 bit 19
    u32 : 12;
    char pad8[0x24 - 8];
    struct {
      char pad0[0x13c];
      u32 flags;
    } *p;
  } *p54;
  char pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  char pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1f8 - 0x8c];
  u32 flags1f8;
  union {
    u32 flags1fc;
    struct {
      u32 : 7;
      u32 is_player : 1; // 0x1fc bit 7
      u32 : 4;
      u32 is_character : 1; // 0x1fc bit 12
      u32 : 19;
    };
  };
  char pad200[0x230 - 0x200];
  f32 view_distance;           // 0x230
  f32 hear_distance;           // 0x234
  f32 max_view_height;         // 0x238
  f32 min_view_height;         // 0x23c
  f32 ai_visibility_extension; // 0x240
  char pad244[0x259 - 0x244];
  u8 object_id; // 0x259
  char pad25a[0x270 - 0x25a];
  u64 awareness; // 0x270
  char pad278[0x9db - 0x278];
  u8 character_context; // 0x9db
  char pad9dc[0x13c8 - 0x9dc];
  u64 seen_opponents;       // 0x13c8
  u64 excluded_opponents;   // 0x13d0
  AiAlertObj *alert_target; // 0x13d8
  f32 alert_timer;          // 0x13dc
  char pad13e0[0x140c - 0x13e0];
  u32 : 15;
  u32 made_noise : 1; // 0x140c bit 15
  u32 : 12;
  u32 players_only : 1; // 0x140c bit 28
  u32 : 2;
  u32 sees_hidden : 1; // 0x140c bit 31
  u32 : 2;
  u32 prefers_players : 1; // 0x1410 bit 2
  u32 : 2;
  u32 cannot_be_seen : 1; // 0x1410 bit 5
  u32 : 26;
  char pad1414[4];
  u32 : 7;
  u32 shares_opponents : 1; // 0x1418 bit 7
  u32 : 24;
  char pad141c[0x15b0 - 0x141c];
  i16 id; // 0x15b0
  char pad15b2[0x15b6 - 0x15b2];
  i16 portal_room; // 0x15b6
  char pad15b8[0x15e8 - 0x15b8];
  AiAlertObj *forced_opponent; // 0x15e8
};
extern f32 g_alertConstA;
extern f32 g_alertConstB;
extern nuvec_s g_unk009c5fc8;
extern AiAlertObj *g_alertObjA;
extern f32 g_unk009c5ffc;
// GLOBAL: LEGOBATMAN 0x009c5fd4
extern nuvec_s g_alertPosB;
extern AiAlertObj *g_alertObjB;
extern f32 g_alertTimerB;

struct Unk443cf0Obj {
  struct Inner {
    char pad0[0x140c];
    u32 f140c;
    char pad1410[0x1464 - 0x1410];
    f32 f1464;
    char pad1468[4];
    f32 f146c;
  };
  struct Mid {
    char pad0[0x24];
    struct {
      char pad0[0x14c];
      u32 f14c;
    } *p24;
  };
  Inner *p0;
  char pad4[0x54 - 4];
  Mid *p54;
  char pad58[0x1f8 - 0x58];
  u32 f1f8;
  u32 f1fc;
  char pad200[0x234 - 0x200];
  f32 f234;
  char pad238[0x259 - 0x238];
  u8 f259;
};
struct Unk443cf0World {
  char pad0[0x29d0];
  struct {
    u32 a;
    u32 b;
    u64 mask;
  } *f29d0;
};
extern i32 party_under_cover;
extern f32 g_unk00850fb4;

// The name the helpers below are recorded with; elsewhere it is WORLD.
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

// FUNCTION: LEGOBATMAN 0x00443cf0
static i32 FUN_00443cf0(Unk443cf0Obj *a, Unk443cf0Obj *b, f32 dist, u64 mask,
                        f32 dx, f32 dz) {
  if (party_under_cover != 0 && !(a->p54->p24->f14c & 0x400) &&
      !(b->p54->p24->f14c & 0x400) && !(a->p0->f140c & 0x80000000) &&
      !(b->p0->f140c & 0x80000000) &&
      (!(a->f1f8 & 0x400) || !(b->f1f8 & 0x400))) {
    return 0;
  }
  if (((1ULL << b->f259) & mask) != 0)
    return 1;
  if ((((u64 *)((Unk443cf0World *)WORLD)->f29d0)[a->f259 + 1] &
       (1ULL << b->f259)) == 0)
    return 0;
  if (a->f1fc & 0x800)
    return 1;
  f32 dot = a->p0->f1464 * dx + a->p0->f146c * dz;
  if (dot >= 0.0f)
    return 1;
  if (dist < a->f234 && (b->p0->f140c & 0x8000))
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00443e60
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag) {
  AiAlertObj *obj = (AiAlertObj *)object;
  if (obj != 0) {
    if (!(obj->flags1fc & 1) || !(obj->flags1fc & 0x1000) ||
        (obj->p54->p->flags & 0x8000)) {
      return;
    }
    if (flag != 0) {
      g_alertObjB = obj;
      g_alertPosB = *pos;
      g_alertTimerB = g_alertConstB;
    }
    if (obj->flags1f8 & 5) {
      return;
    }
  }
  g_alertObjA = obj;
  g_unk009c5fc8 = *pos;
  g_unk009c5ffc = g_alertConstA;
}

struct AiSelectSys {
  char pad0[0x1691];
  u8 goody_idx;    // 0x1691
  i16 reset_flags; // 0x1692
};
struct AiSelectWorld {
  char pad0[0x29d0];
  struct {
    u32 f0;
    u32 f4;
    u64 line_of_sight[64]; // 0x8
  } *object_sys;           // 0x29d0
  char pad29d4[0x2ad8 - 0x29d4];
  u8 *rooms_visible_ptr; // 0x2ad8
};
#define AI_SELECT_WORLD ((AiSelectWorld *)WORLD)
extern f32 FRAMETIME;
extern GameObject_s *player;
extern GameObject_s *player2;
extern GameObject_s *Player[8];
extern i16 id_DRAGBOMBGROUND;
extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;
// GLOBAL: LEGOBATMAN 0x00936494
extern i16 id_PENG_MINES;
// GLOBAL: LEGOBATMAN 0x0093b0a4
extern f32 g_unk0093b0a4;
// GLOBAL: LEGOBATMAN 0x009c5ff0
extern i32 (*g_unk009c5ff0)(AiAlertObj *object);
extern i32 nbaddies_can_see_players;
// GLOBAL: LEGOBATMAN 0x009c5b54
extern i32 g_unk009c5b54;
// GLOBAL: LEGOBATMAN 0x009c5b4c
extern i32 g_unk009c5b4c;

// Ages who is aware of whom and picks an opponent for every creature
// (saga-pc GameCreatureOpponentSelection).
// FUNCTION: LEGOBATMAN 0x00443f20
void FUN_00443f20(AiSelectSys *system, i32 count, AiAlertObj **objects,
                  i32 goody_count, AiAlertObj **goodies, i32 baddy_count,
                  AiAlertObj **baddies, u64 awareness, f32 unused) {
  i32 i;
  i32 j;
  f32 distance;
  i32 complete;
  AiAlertObj *object;
  i32 budget;
  AiAlertObj *goody;
  f32 best_distance;
  AiAlertObj *best_baddy;
  AiAlertObj *baddy;
  i32 have_distance;
  i32 (*ignored)(AiAlertObj *object);
  AiAlertObj *baddy_object;
  AiAlertObj *other;
  f32 metric;
  u64 bit;
  u64 known;
  u64 known2;
  nuvec_s difference = {0.0f, 0.0f, 0.0f};
  distance = 0.0f;
  budget = 32;
  complete = 0;
  if (system == NULL) {
    return;
  }
  if (g_alertObjB != NULL) {
    g_alertTimerB -= FRAMETIME;
    if (g_alertTimerB <= 0.0f) {
      g_alertObjB = NULL;
    }
  }
  if (goody_count == 0) {
    return;
  }
  if (baddy_count == 0) {
    complete = 1;
  }
  if (g_alertObjA != NULL && g_alertObjA->is_character &&
      (g_alertObjA->flags1f8 & 5) == 0 &&
      (g_alertObjA->p54->p->flags & 0x8000) == 0) {
    i = 0;
    if (baddy_count > 0) {
      do {
        baddy = baddies[i];
        if ((((u64)1 << g_alertObjA->object_id) & baddy->awareness) != 0) {
          baddy->owner->alert_target = g_alertObjA;
          baddy->owner->alert_timer = 5.0f;
        } else if (AI_SELECT_WORLD
                       ->rooms_visible_ptr[baddy->owner->portal_room] != 0) {
          difference.x = g_unk009c5fc8.x - baddy->collision_position.x;
          if (difference.x < baddy->hear_distance) {
            difference.z = g_unk009c5fc8.z - baddy->collision_position.z;
            if (difference.z < baddy->hear_distance) {
              difference.y = g_unk009c5fc8.y - baddy->collision_position.y;
              if (difference.y < baddy->max_view_height &&
                  difference.y > baddy->min_view_height) {
                distance =
                    difference.x * difference.x + difference.z * difference.z;
                if (distance < baddy->hear_distance * baddy->hear_distance) {
                  baddy->owner->alert_target = g_alertObjA;
                  baddy->awareness |= (u64)1 << g_alertObjA->object_id;
                  awareness |= baddy->awareness;
                  baddy->owner->alert_timer = 5.0f;
                }
              }
            }
          }
        }
      } while (++i < baddy_count);
    }
    g_unk009c5ffc -= FRAMETIME;
    if (g_unk009c5ffc <= 0.0f) {
      g_alertObjA = NULL;
    }
  }
  if (system->goody_idx >= goody_count) {
    system->goody_idx = 0;
  }
  // Pending choices survive budget exhaustion. Publish only after a pass
  // finishes without changing the baddies' assignments.
  do {
    if (complete) {
      break;
    }
    while (system->goody_idx < goody_count && budget > 0) {
      best_distance = 1.0e9f;
      goody = goodies[system->goody_idx];
      best_baddy = NULL;
      i = 0;
      if (baddy_count > 0)
        do {
          baddy = baddies[i];
          --budget;
          have_distance = 0;
          if (baddy == goody || baddy->ai->pending_opponent == goody) {
            continue;
          }
          baddy_object = baddy->owner;
          if (baddy_object->character_context == 0x6d) {
            goody->awareness &= ~((u64)1 << baddy->object_id);
          } else if (baddy_object->cannot_be_seen) {
            goody->awareness &= ~((u64)1 << baddy->object_id);
          } else if (goody->awareness & ((u64)1 << baddy->object_id)) {
            distance =
                NuVecDist(&baddy->position, &goody->position, &difference);
            have_distance = 1;
            if (distance >=
                goody->view_distance + baddy->ai_visibility_extension) {
              goody->awareness &= ~((u64)1 << baddy->object_id);
            }
          } else if (AI_SELECT_WORLD->object_sys
                         ->line_of_sight[goody->object_id] &
                     ((u64)1 << baddy->object_id)) {
            distance =
                NuVecDist(&baddy->position, &goody->position, &difference);
            have_distance = 1;
            if (FUN_00443cf0((Unk443cf0Obj *)goody, (Unk443cf0Obj *)baddy,
                             distance, awareness, difference.x, difference.z)) {
              goody->awareness |= (u64)1 << baddy->object_id;
              awareness |= goody->awareness;
            }
          }
          ignored = g_unk009c5ff0;
          if (ignored != NULL && ignored(goody->owner) &&
              !baddy->owner->sees_hidden) {
            baddy->awareness &= ~((u64)1 << goody->object_id);
          } else if (goody->owner->character_context == 0x6d ||
                     goody->owner->cannot_be_seen) {
            baddy->awareness &= ~((u64)1 << goody->object_id);
          } else if (baddy->owner->alert_target == goody) {
            baddy->awareness |= (u64)1 << goody->object_id;
            awareness |= baddy->awareness;
          } else if (baddy->awareness & ((u64)1 << goody->object_id)) {
            if (!have_distance) {
              distance =
                  NuVecDist(&baddy->position, &goody->position, &difference);
            }
            have_distance = 1;
            if (distance >=
                goody->ai_visibility_extension + baddy->view_distance) {
              baddy->awareness &= ~((u64)1 << goody->object_id);
            }
          } else if (AI_SELECT_WORLD->object_sys
                         ->line_of_sight[baddy->object_id] &
                     ((u64)1 << goody->object_id)) {
            if (!have_distance) {
              distance =
                  NuVecDist(&baddy->position, &goody->position, &difference);
            }
            have_distance = 1;
            if (FUN_00443cf0((Unk443cf0Obj *)baddy, (Unk443cf0Obj *)goody,
                             distance, awareness, -difference.x,
                             -difference.z)) {
              baddy->awareness |= (u64)1 << goody->object_id;
              awareness |= baddy->awareness;
            }
          }
          if (!(goody->awareness & ((u64)1 << baddy->object_id)) &&
              !(baddy->awareness & ((u64)1 << goody->object_id))) {
            continue;
          }
          if (!have_distance) {
            distance =
                NuVecDist(&baddy->position, &goody->position, &difference);
          }
          baddy_object = baddy->owner;
          if (goody->p54->untargetable) {
            baddy_object->excluded_opponents |= (u64)1 << goody->object_id;
          } else if ((baddy_object->players_only &&
                      goody->owner != (AiAlertObj *)player &&
                      goody->owner != (AiAlertObj *)player2) ||
                     goody->owner->id == id_DRAGBOMBGROUND ||
                     goody->owner->id == id_DRAGBOMBAIR ||
                     goody->owner->id == id_DRAGBOMBWATER ||
                     goody->owner->id == id_DRAGBOMBBONUS ||
                     goody->owner->id == id_DRAGBOMBBONUS2) {
            baddy_object->excluded_opponents |= (u64)1 << goody->object_id;
          } else if (baddy_object->id == id_PENG_MINES) {
            goody->owner->excluded_opponents |= (u64)1 << goody->object_id;
          }
          if (!(baddy->owner->excluded_opponents &
                ((u64)1 << goody->object_id))) {
            if (baddy->ai->pending_nearest_metric > distance) {
              baddy->ai->pending_nearest_opponent = goody;
              baddy->ai->pending_nearest_metric = distance;
            }
            if (baddy->ai->opponent == goody) {
              metric = distance - g_unk0093b0a4;
            } else {
              metric = distance;
            }
            if (baddy->awareness & ((u64)1 << goody->object_id)) {
              if (baddy->ai->pending_opponent != NULL) {
                if (goody->is_player && baddy->owner->prefers_players) {
                  if (!baddy->ai->pending_opponent->is_player ||
                      metric < baddy->ai->pending_opponent_metric) {
                    best_distance = distance;
                    best_baddy = baddy;
                  }
                }
              } else if (!baddy->ai->needs_line_of_sight ||
                         (AI_SELECT_WORLD->object_sys
                              ->line_of_sight[baddy->object_id] &
                          ((u64)1 << goody->object_id)) ||
                         baddy->owner->alert_target == goody) {
                if (metric < best_distance) {
                  best_distance = distance;
                  best_baddy = baddy;
                }
              }
            }
          }
          if (baddy->p54->untargetable) {
            goody->owner->excluded_opponents |= (u64)1 << baddy->object_id;
          }
          if (!(goody->owner->excluded_opponents &
                ((u64)1 << baddy->object_id))) {
            other = NULL;
            if (Player[0] != NULL && Player[1] != NULL) {
              if (goody->owner == (AiAlertObj *)Player[0]) {
                other = (AiAlertObj *)Player[1];
              } else if (goody->owner == (AiAlertObj *)Player[1]) {
                other = (AiAlertObj *)Player[0];
              }
            }
            if (goody->ai->pending_nearest_metric > distance) {
              goody->ai->pending_nearest_opponent = baddy;
              goody->ai->pending_nearest_metric = distance;
            }
            if (goody->ai->opponent == baddy) {
              metric = distance - g_unk0093b0a4;
            } else if (goody->owner->shares_opponents &&
                       baddy->ai->opponent == other) {
              metric = 1.0e9f;
            } else {
              metric = distance;
            }
            if ((goody->awareness & ((u64)1 << baddy->object_id)) &&
                (!goody->ai->needs_line_of_sight ||
                 (AI_SELECT_WORLD->object_sys->line_of_sight[goody->object_id] &
                  ((u64)1 << baddy->object_id)))) {
              if (goody->ai->pending_opponent != NULL &&
                  goody->ai->pending_opponent->owner != NULL) {
                if (baddy->owner->character_context == 0x5a) {
                  if (goody->ai->pending_opponent->owner->character_context !=
                      0x5a) {
                    continue;
                  }
                } else if (goody->ai->pending_opponent->owner
                               ->character_context == 0x5a) {
                  goto choose;
                }
                if (!(metric < goody->ai->pending_opponent_metric)) {
                  continue;
                }
              }
            choose:
              goody->ai->pending_opponent = baddy;
              goody->ai->pending_opponent_metric = distance;
            }
          }
        } while (++i < baddy_count);
      if (best_baddy != NULL && best_baddy->ai->pending_opponent != goody) {
        best_baddy->ai->pending_opponent = goody;
        best_baddy->ai->pending_opponent_metric = best_distance;
        system->reset_flags |= 2;
        if (!(goody->owner->excluded_opponents &
              ((u64)1 << best_baddy->object_id)) &&
            (goody->awareness & ((u64)1 << best_baddy->object_id))) {
          if (!goody->ai->pending_opponent_is_a_threat ||
              goody->ai->pending_opponent_metric > best_distance) {
            goody->ai->pending_opponent = best_baddy;
            goody->ai->pending_opponent_metric = best_distance;
            goody->ai->pending_opponent_is_a_threat = 1;
          }
        }
      }
      ++system->goody_idx;
      if (system->goody_idx >= goody_count) {
        system->goody_idx = 0;
        if (system->reset_flags & 2) {
          system->reset_flags &= ~2;
          complete = 0;
        } else {
          complete = 1;
        }
      }
    }
  } while (budget > 0);
  if (!complete) {
    return;
  }
  system->goody_idx = 0;
  nbaddies_can_see_players = 0;
  g_unk009c5b54 = 0;
  g_unk009c5b4c = 0;
  // Losing LOS alone does not erase the seen history; losing awareness does.
  for (j = 0; j < goody_count; ++j) {
    goody = goodies[j];
    for (i = 0; i < baddy_count; ++i) {
      baddy = baddies[i];
      bit = (u64)1 << baddy->object_id;
      known = goody->awareness & bit;
      if (known != 0 &&
          (AI_SELECT_WORLD->object_sys->line_of_sight[goody->object_id] &
           bit) != 0) {
        goody->owner->seen_opponents |= bit;
      } else {
        other = goody->owner;
        if ((other->seen_opponents & bit) != 0 && known == 0) {
          other->seen_opponents &= ~bit;
        }
      }
      bit = (u64)1 << goody->object_id;
      known2 = baddy->awareness & bit;
      if (known2 != 0 &&
          (AI_SELECT_WORLD->object_sys->line_of_sight[baddy->object_id] &
           bit) != 0) {
        baddy->owner->seen_opponents |= bit;
      } else {
        other = baddy->owner;
        if ((other->seen_opponents & bit) != 0 && known2 == 0) {
          other->seen_opponents &= ~bit;
        }
      }
    }
  }
  for (i = 0; i < count; ++i) {
    object = objects[i];
    object->ai->opponent = object->ai->pending_opponent;
    object->ai->opponent_metric = object->ai->pending_opponent_metric;
    object->ai->opponent_is_a_threat = object->ai->pending_opponent_is_a_threat;
    object->ai->nearest_opponent = object->ai->pending_nearest_opponent;
    object->ai->nearest_opponent_metric = object->ai->pending_nearest_metric;
    object->ai->pending_nearest_opponent = NULL;
    object->ai->pending_nearest_metric = 1.0e9f;
    object->ai->pending_opponent = NULL;
    object->ai->pending_opponent_metric = 1.0e9f;
    object->ai->pending_opponent_is_a_threat = 0;
    if (awareness & ((u64)1 << object->object_id)) {
      object->ai->draws_attention = 1;
    } else {
      object->ai->draws_attention = 0;
    }
    object->owner->made_noise = 0;
    object->owner->excluded_opponents = 0;
    if (player != NULL && (object->owner->seen_opponents &
                           ((u64)1 << ((AiAlertObj *)player)->object_id))) {
      ++nbaddies_can_see_players;
      ++g_unk009c5b54;
    } else if (player2 != NULL &&
               (object->owner->seen_opponents &
                ((u64)1 << ((AiAlertObj *)player2)->object_id))) {
      ++nbaddies_can_see_players;
      ++g_unk009c5b4c;
    }
    if (object->owner->forced_opponent != NULL) {
      object->ai->opponent = object->owner->forced_opponent;
      object->ai->opponent_metric = NuVecDist(&object->ai->opponent->position,
                                              &object->position, &difference);
      if (object->ai->opponent->ai->opponent == object) {
        object->ai->opponent_is_a_threat = 1;
      } else {
        object->ai->opponent_is_a_threat = 0;
      }
    }
  }
}

struct Ai445230Data {
  u32 f0;
  u32 f4;
};
struct Ai445230Obj {
  u8 pad0[0x54];
  Ai445230Data *data; // 0x54
  u8 pad58[0x1f8 - 0x58];
  u32 flags1f8; // 0x1f8
  u32 flags1fc; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x270 - 0x25a];
  u64 awareness; // 0x270
  u8 pad278[0x364 - 0x278];
  void *opponent;              // 0x364
  f32 opponent_metric;         // 0x368
  void *nearest_opponent;      // 0x36c
  f32 nearest_opponent_metric; // 0x370
  void *pending_nearest;       // 0x374
  f32 pending_nearest_metric;  // 0x378
  void *pending_opponent;      // 0x37c
  f32 pending_opponent_metric; // 0x380
  u8 pad384[0x480 - 0x384];
  u32 ai_flags; // 0x480
  u8 pad484[0x1158 - 0x484];
  void *takeover_source; // 0x1158
  u8 pad115c[0x13c8 - 0x115c];
  u64 seen_opponents; // 0x13c8
  u8 pad13d0[0x13d8 - 0x13d0];
  void *alert_target; // 0x13d8
  u8 pad13dc[0x1410 - 0x13dc];
  u32 flags1410; // 0x1410
  u8 pad1414[0x1574 - 0x1414];
  Ai445230Data *disguise; // 0x1574
  u8 pad1578[0x1648 - 0x1578];
};
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Player[8];
extern i32 FreePlay;
extern i32 g_unk00936e34;
extern i32 party_cant_be_under_cover;

static __forceinline u32 AiBaddieFlags(Ai445230Data *data) {
  if (data != NULL) {
    return data->f4 & 0x204;
  }
  return 0;
}

static __forceinline u32 AiObjBaddieFlags(Ai445230Obj *obj) {
  if (obj != NULL) {
    return obj->data->f4 & 0x204;
  }
  return 0;
}

static __forceinline u32 AiPartyFlags(Ai445230Data *const &data) {
  if (WORLD->area != NULL && !(*(u32 *)((u8 *)WORLD->area + 0x7c) & 0x4000)) {
    return ~(data->f4 >> 2) & 1;
  }
  return data->f4 & 0x204;
}

// Makes the two sides forget each other and works out whether the party is
// under cover (saga-pc MakeBaddiesForgetAboutParty).
// FUNCTION: LEGOBATMAN 0x00445230
void FUN_00445230(i32 check_hostility) {
  i32 counts[2];
#define baddie_count counts[0]
#define player_count counts[1]
  baddie_count = 0;
  player_count = 0;
  Ai445230Obj *baddies[64];
  Ai445230Obj *party[64];
  Ai445230Obj **baddie_cursor = baddies;
  Ai445230Obj **party_cursor = party;
  Ai445230Obj *object = (Ai445230Obj *)(struct Unk449f70Obj *)Obj;
  i32 count = HIGHGAMEOBJECT;
  i32 i;
  i32 j;
  for (i = 0; i < count; ++i, ++object) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
        object->dead != 0) {
      continue;
    }
    if ((object->flags1f8 & 1) != 0) {
      ++player_count;
      *party_cursor++ = object;
    } else if ((object->flags1f8 & 4) == 0) {
      ++baddie_count;
      *baddie_cursor++ = object;
    }
  }
  if (check_hostility != 0) {
    for (i = 0; i < baddie_count; ++i) {
      for (j = 0; j < player_count; ++j) {
        if ((party[j]->awareness & ((u64)1 << baddies[i]->object_id)) != 0 &&
            (((u64 *)((Unk443cf0World *)WORLD)
                  ->f29d0)[party[j]->object_id + 1] &
             ((u64)1 << baddies[i]->object_id)) != 0) {
          return;
        }
      }
    }
  }
  for (i = 0; i < baddie_count; ++i) {
    for (j = 0; j < player_count; ++j) {
      party[j]->awareness &= ~((u64)1 << baddies[i]->object_id);
      baddies[i]->awareness &= ~((u64)1 << party[j]->object_id);
    }
  }
  object = (Ai445230Obj *)(struct Unk449f70Obj *)Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
        object->dead != 0) {
      continue;
    }
    object->pending_nearest = NULL;
    object->pending_nearest_metric = 1000000000.0f;
    object->ai_flags &= ~0x5800;
    object->opponent = NULL;
    object->opponent_metric = 1000000000.0f;
    object->nearest_opponent = NULL;
    object->nearest_opponent_metric = 1000000000.0f;
    object->pending_opponent = NULL;
    object->pending_opponent_metric = 1000000000.0f;
    object->awareness = 0;
    object->seen_opponents = 0;
    object->alert_target = NULL;
  }
  party_under_cover = 0;
  g_alertObjA = NULL;
  g_unk009c5ffc = 0.0f;
  if (party_cant_be_under_cover != 0) {
    return;
  }
  if (g_unk00936e34 != 0) {
    party_under_cover = 1;
    for (GameObject_s **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
      Ai445230Obj *player = (Ai445230Obj *)*pp;
      if (player == NULL || (player->flags1fc & 1) == 0 ||
          (player->flags1fc & 0x1000) == 0 || player->dead != 0 ||
          (player->flags1410 & 0x10000000) != 0) {
        continue;
      }
      Ai445230Data *disguise = player->disguise;
      if (disguise != NULL && AiPartyFlags(disguise) != 0) {
        continue;
      }
      if ((FreePlay != 0 ||
           (*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x1000000)) &&
          AiPartyFlags(player->data) != 0 && player->takeover_source == NULL) {
        continue;
      }
      if ((player->data->f4 & 0x80000) == 0) {
        party_under_cover = 0;
      }
    }
    return;
  }
  i32 all_under_cover = 1;
  for (GameObject_s **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
    Ai445230Obj *player = (Ai445230Obj *)*pp;
    if (player == NULL || (player->flags1fc & 1) == 0 ||
        (player->flags1fc & 0x1000) == 0 || player->dead != 0 ||
        (player->flags1410 & 0x10000000) != 0) {
      continue;
    }
    if ((player->disguise != NULL && AiBaddieFlags(player->disguise) != 0) ||
        ((FreePlay != 0 ||
          (*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x1000000)) &&
         AiObjBaddieFlags(player) != 0 && player->takeover_source == NULL)) {
      party_under_cover = 1;
    }
    if ((player->data->f4 & 0x80000) == 0) {
      all_under_cover = 0;
    }
  }
  if (all_under_cover != 0) {
    party_under_cover = 1;
  }
}

struct Ai445Entry {
  char pad0[0xe];
  u8 b0e;
};
struct Ai445Obj {
  char pad0[0x190];
  f32 x190;
  f32 y194;
  f32 z198;
  char pad19c[0x246 - 0x19c];
  u16 u246;
  char pad248[0x3a4 - 0x248];
  f32 x3a4;
  f32 y3a8;
  f32 z3ac;
  char pad3b0[0x3ec - 0x3b0];
  i32 f3ec;
  u8 f3f0;
  char pad3f1[0x15d0 - 0x3f1];
  Ai445Entry *p15d0;
};
struct Ai445World {
  char pad0[0x4784];
  void *tbl;
};
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action,
                         u8 action2, f32 parameter);
struct Unk5e2220Table;
struct Unk5e2220Entry;
struct Unk5e22c0;
extern "C++" Ai445Entry *
FUN_005e2220(Unk5e2220Table *t, Ai445Obj *p, i32 id, u8 a, u8 b,
             i32 (*cb)(Unk5e2220Entry *, Unk5e22c0 *, i32, u8, u8));
extern "C++" i32 FUN_005e22c0(Ai445Obj *p, u8 v);

// Local views of APIOBJECT and its AI packet for the 2D creature separation
// (offsets from the disassembly).
struct Ai2DPacket {
  u8 pad0[0x104];
  f32 destination_x; // 0x104
  f32 destination_y; // 0x108
  f32 destination_z; // 0x10c
  u8 pad110[4];
  f32 position_x;   // 0x114
  f32 position_y;   // 0x118
  f32 position_z;   // 0x11c
  f32 mover_height; // 0x120
  u8 pad124[0x190 - 0x124];
  f32 antinode_timer; // 0x190
  u8 pad194[0x1f0 - 0x194];
  union {
    u32 flags; // 0x1f0
    struct {
      u32 : 14;
      u32 draws_attention : 1; // bit 14
      u32 clockwise : 1;       // bit 15
    };
  };
};
struct Ai2DObj {
  u8 pad0[4];
  Ai2DPacket *ai; // 0x4
  u8 pad8[0x5c - 8];
  nuvec_s position; // 0x5c
  u8 pad68[0x17c - 0x68];
  f32 min_y; // 0x17c
  u8 pad180[0x188 - 0x180];
  f32 max_y; // 0x188
  u8 pad18c[0x1f8 - 0x18c];
  u32 motion_flags; // 0x1f8
  u32 flags_low;    // 0x1fc
  u8 pad200[0x25e - 0x200];
  u16 priority;          // 0x25e
  u16 resolved_priority; // 0x260
  u8 pad262[2];
  Ai2DObj *collision_link; // 0x264
};
i32 NuAngSub(i32 a, i32 b);
i32 NuAngAdd(i32 a, i32 b);
i32 FUN_0073c990(f32 v);
// GLOBAL: LEGOBATMAN 0x0099e294
extern f32 ai_moveradius;

// FUNCTION: LEGOBATMAN 0x00445760
void Unk_00445760(void) {}

// FUNCTION: LEGOBATMAN 0x00445770
static void CreatureInteractionOrbit(Ai2DObj *object, nuvec_s *difference,
                                     Ai2DObj *centre, f32 radius) {
  f32 fraction;
  i32 turn;
  nuvec_s *difference_local = difference;
  Ai2DObj *object_local = object;
  i32 limit;
  i32 angle;
  f32 radius_local = radius;
  f32 squared_distance;
  squared_distance = (difference_local->z * difference_local->z) +
                     (difference_local->x * difference_local->x);
  if (squared_distance < (f64)radius_local * radius_local) {
    f32 centre_x;
    difference_local->x = object_local->position.x - centre->position.x;
    difference_local->z = object_local->position.z - centre->position.z;
    angle = NuAtan2D(difference_local->x, difference_local->z);
    centre_x = centre->position.x;
    difference_local->x = object_local->ai->destination_x - centre_x;
    difference_local->z = object_local->ai->destination_z - centre->position.z;
    i32 a2 = NuAtan2D(difference_local->x, difference_local->z);
    turn = NuAngSub(a2, angle);
    fraction = ai_moveradius / radius_local;
    limit = (i32)(fraction * (f64)10430.378f);
    if (turn > limit) {
      turn = limit;
    } else if (turn < -limit) {
      turn = -limit;
    }
    angle = NuAngAdd(angle, turn);
    difference_local->x = 0.0f;
    difference_local->y = 0.0f;
    difference_local->z = radius_local;
    NuVecRotateY(difference_local, difference_local, angle);
    object_local->ai->position_x = difference_local->x + centre->position.x;
    object_local->ai->position_y = object_local->ai->destination_y;
    object_local->ai->position_z = centre->position.z + difference_local->z;
  }
}

extern f32 g_unk0099e29c; // antinode_time
void FUN_006a85a0(AISYS_s *system, i32 count, APIOBJECT_s **objects,
                  i32 *immovable);

// FUNCTION: LEGOBATMAN 0x00445900
static void GameCreatureInteraction2D(void *system, i32 object_count,
                                      Ai2DObj **objects, i32 *immovable,
                                      f32 delta_time) {
  i32 index;
  i32 first_index;
  i32 second_index;
  i32 first_fixed;
  i32 second_fixed;
  Ai2DObj *first;
  Ai2DObj *second;
  nuvec_s difference;
  f32 radius;
  f32 minimum;
  for (index = 0; index < object_count; ++index) {
    first = objects[index];
    first->ai->antinode_timer -= delta_time;
    if (first->ai->antinode_timer < 0.0f) {
      first->ai->antinode_timer = 0.0f;
    }
  }
  for (first_index = 0; first_index < object_count - 1; ++first_index) {
    first = objects[first_index];
    for (second_index = first_index + 1; second_index < object_count;
         ++second_index) {
      second = objects[second_index];
      radius = first->ai->mover_height + second->ai->mover_height;
      difference.x = first->ai->position_x - second->ai->position_x;
      if (difference.x > radius || (minimum = -radius) > difference.x) {
        continue;
      }
      difference.z = first->ai->position_z - second->ai->position_z;
      if (difference.z > radius || difference.z < minimum) {
        continue;
      }
      if (first->min_y > second->max_y || second->min_y > first->max_y) {
        continue;
      }
      if (first->collision_link == second || second->collision_link == first) {
        continue;
      }
      if (immovable != NULL) {
        first_fixed = immovable[first_index];
        second_fixed = immovable[second_index];
      } else {
        first_fixed = 0;
        second_fixed = 0;
      }
      if (first->flags_low & 0x80) {
        first_fixed = 1;
      }
      if (second->flags_low & 0x80) {
        second_fixed = 1;
      }
      if (second->priority < first->priority) {
        first_fixed = 1;
      } else if (second->priority > first->priority) {
        second_fixed = 1;
      } else {
        continue;
      }
      if (first_fixed && second_fixed) {
        continue;
      }
      if (!(NuFsqrt(difference.x * difference.x + difference.z * difference.z) <
            radius)) {
        continue;
      }
      difference.y = 0.0f;
      if (first_fixed) {
        if (first->priority > second->resolved_priority) {
          second->resolved_priority = first->priority;
          difference.x = -difference.x;
          difference.z = -difference.z;
          CreatureInteractionOrbit(second, &difference, first, radius);
        }
      } else if (second_fixed) {
        if (second->priority > first->resolved_priority) {
          first->resolved_priority = second->priority;
          CreatureInteractionOrbit(first, &difference, second, radius);
        }
      } else {
        first->resolved_priority = second->priority;
        difference.x = -difference.x;
        difference.z = -difference.z;
        CreatureInteractionOrbit(second, &difference, first, radius);
      }
      if (first->ai->antinode_timer > g_unk0099e29c &&
          second->ai->antinode_timer > g_unk0099e29c) {
        if (first->ai->antinode_timer > second->ai->antinode_timer) {
          second->ai->antinode_timer = first->ai->antinode_timer;
          second->ai->clockwise = first->ai->clockwise;
        } else {
          first->ai->antinode_timer = second->ai->antinode_timer;
          first->ai->clockwise = second->ai->clockwise;
        }
      } else if (second->ai->antinode_timer > g_unk0099e29c) {
        first->ai->antinode_timer = second->ai->antinode_timer;
        first->ai->clockwise = second->ai->clockwise;
      } else if (first->ai->antinode_timer > 0.0f) {
        second->ai->antinode_timer = first->ai->antinode_timer;
        second->ai->clockwise = first->ai->clockwise;
      }
      if ((first->motion_flags ^ second->motion_flags) & 1) {
        first->ai->draws_attention = 1;
        second->ai->draws_attention = 1;
      }
    }
  }
  FUN_006a85a0((AISYS_s *)system, object_count, (APIOBJECT_s **)objects,
               immovable);
}

static inline i32 EntryReverse(Ai445Entry *e) {
  if (e != NULL)
    return e->b0e;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00445f00
static i32 FUN_00445f00(Ai445Obj *o) {
  GameObjectSetCanUse((GameObject_s *)o, 0, 6, 0, 1.0f);
  NUVEC d;
  d.x = o->x3a4 - o->x190;
  d.y = 0.0f;
  d.z = o->z3ac - o->z198;
  f32 mag = NuVecMag(&d);
  if (o->p15d0 != 0) {
    i32 r = FUN_005e22c0(o, 2);
    if (r == 0) {
      o->p15d0 = 0;
    }
  }
  if (o->p15d0 == 0) {
    o->p15d0 = FUN_005e2220((Unk5e2220Table *)((Ai445World *)WORLD)->tbl, o,
                            o->f3ec, o->f3f0, 2, 0);
  }
  i32 c;
  if (EntryReverse(o->p15d0)) {
    c = o->f3f0;
  } else {
    c = o->f3f0 == 0;
  }
  NUVEC v;
  v.x = c ? mag : -mag;
  v.y = 0.0f;
  v.z = 0.0f;
  NuVecRotateY(&d, &v, o->u246);
  o->x3a4 = d.x + o->x190;
  o->y3a8 = o->y194;
  o->z3ac = d.z + o->z198;
  return 1;
}

struct WallShuffleConn {
  u8 pad0[0x10];
  u8 node_indices[2]; // 0x10
};
struct WallShufflePath {
  u8 pad0[0x7c];
  u8 *nodes; // 0x7c, stride 0x5c, position at +4
};
struct WallShuffleObj {
  u8 pad0[0x5c];
  nuvec_s position; // 0x5c
  u8 pad68[0x3a4 - 0x68];
  nuvec_s movement_position; // 0x3a4
  u8 pad3b0[0x3e8 - 0x3b0];
  WallShufflePath *path; // 0x3e8
  WallShuffleConn *conn; // 0x3ec
  u8 direction;          // 0x3f0
  u8 pad3f1[0x9ca - 0x3f1];
  u16 takeover_angle; // 0x9ca
  u8 pad9cc[0x9db - 0x9cc];
  u8 character_context; // 0x9db, 0x45 = wall shuffle
  u8 pad9dc[0x1414 - 0x9dc];
  u32 flags_1414; // 0x1414
};
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);
// GLOBAL: LEGOBATMAN 0x00aca1f0
extern u32 g_unk00aca1f0;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;

// FUNCTION: LEGOBATMAN 0x00446080
static i32 GameAIWallShuffle(WallShuffleObj *object) {
  nuvec_s wall_direction = {0.0f, 0.0f, 0.0f};
  nuvec_s lateral, ray, opposite, movement;
  f32 first_distance, second_distance, distance, scale;
  u16 angle;
  u8 *other_node, *node;

  object->flags_1414 |= 0x40000;
  other_node = object->path->nodes +
               object->conn->node_indices[object->direction == 0] * 0x5c;
  node = object->path->nodes +
         object->conn->node_indices[object->direction] * 0x5c;
  if (object->character_context == 0x45) {
    angle = object->takeover_angle;
    wall_direction.x = 0.0f;
    wall_direction.y = 0.0f;
    wall_direction.z = 1.0f;
    NuVecRotateY(&wall_direction, &wall_direction, angle);
  } else {
    NuVecSub(&lateral, (nuvec_s *)(other_node + 4), (nuvec_s *)(node + 4));
    lateral.y = 0.0f;
    NuVecNorm(&lateral, &lateral);
    NuVecRotateY(&lateral, &lateral, 0x4000);
    opposite.x = -lateral.x;
    opposite.y = 0.0f;
    opposite.z = -lateral.z;
    ray = lateral;
    if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f) != 0) {
      first_distance = NuVecMag(&ray);
    } else {
      first_distance = 1e9f;
    }
    ray = opposite;
    if (NewRayCastScaleYMask((nuvec_s *)(node + 4), &ray, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f) != 0) {
      second_distance = NuVecMag(&ray);
    } else {
      second_distance = 1e9f;
    }
    if (first_distance < 1e9 || second_distance < 1e9) {
      if (second_distance > first_distance) {
        wall_direction = lateral;
      } else {
        wall_direction = opposite;
      }
    }
    angle = (u16)NuAtan2D(wall_direction.x, wall_direction.z);
  }
  movement.x = object->movement_position.x - object->position.x;
  movement.y = 0.0f;
  movement.z = object->movement_position.z - object->position.z;
  distance = NuVecMag(&movement);
  if (distance > ai_moveradius) {
    scale = ai_moveradius / distance;
    scale = scale * 2.0;
    NuVecScale(&movement, &movement, scale);
  }
  NuVecRotateY(&movement, &movement, -angle);
  movement.z = 0.0f;
  NuVecRotateY(&movement, &movement, angle);
  NuVecScale(&wall_direction, &wall_direction, ai_moveradius);
  NuVecAdd(&movement, &movement, &wall_direction);
  object->movement_position.x = object->position.x + movement.x;
  object->movement_position.y = object->position.y;
  object->movement_position.z = object->position.z + movement.z;
  return 1;
}

typedef struct climb_slot_s { // size 0x20
  nuvec_s normal;             // 0x00
  f32 impact_x;               // 0x0c
  f32 impact_z;               // 0x10
  AIPATHCNX_s *connection;    // 0x14
  AIPATH_s *path;             // 0x18
  u32 flags;                  // 0x1c
} CLIMB_SLOT;
typedef struct climb_system_s { // size 0x8
  struct climb_slot_s *objects; // 0x0
  u16 count;                    // 0x4
  u16 capacity;                 // 0x6
} CLIMB_SYSTEM;
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX_s *connection);
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *a, i32 *b, f32 *c,
                 f32 *d, f32 *e);
// GLOBAL: LEGOBATMAN 0x00960494
extern i32 g_unk00960494;

struct Ai446470Node {
  char pad0[4];
  nuvec_s pos; // 0x4
  char pad10[0x5c - 0x10];
};
struct Ai446470Conn {
  char pad0[0x7c];
  Ai446470Node *nodes; // 0x7c
};
struct Ai446470Surf {
  i16 count; // 0x0
  char pad2[6];
  nuvec_s *verts; // 0x8
};
struct Ai446470Obj {
  char pad0[0x60];
  f32 f60; // 0x60
  char pad64[0x80 - 0x64];
  nuvec_s pos; // 0x80
  char pad8c[0x394 - 0x8c];
  f32 f394, f398, f39c, f3a0;
  nuvec_s pos3a4; // 0x3a4
  char pad3b0[0x3e8 - 0x3b0];
  Ai446470Conn *conn; // 0x3e8
  AIPATHCNX_s *f3ec;
  u8 f3f0;
  char pad3f1[0x958 - 0x3f1];
  nuvec_s pos958; // 0x958
  char pad964[0x9db - 0x964];
  i8 b9db;
  char pad9dc[0x1578 - 0x9dc];
  Ai446470Surf **surf; // 0x1578
  char pad157c[0x15f8 - 0x157c];
  CLIMB_SLOT *climb; // 0x15f8
};
struct Ai446470World {
  char pad0[0x478c];
  CLIMB_SYSTEM *climb; // 0x478c
};

// Object arrives in esi (register convention). Steers a climber along the
// surface: refreshes the cached climb slot, else sets the movement position
// (+0x3a4) to the neighbouring vertex in the direction of the connection.
// FUNCTION: LEGOBATMAN 0x00446470
static void FUN_00446470(Ai446470Obj *o) {
  nuvec_s *from;
  i32 near_a, near_b, near_from;
  nuvec_s *a, *p;
  if (o->climb == NULL || o->climb->connection != o->f3ec) {
    o->climb = FindClimbObject(((Ai446470World *)WORLD)->climb, o->f3ec);
    return;
  }
  if (g_unk00960494 != -1 && o->b9db == g_unk00960494) {
    from = &o->pos958;
    GameObjectSetCanUse((GameObject_s *)o, NULL, 0xb, 0, 5.0f);
  } else {
    from = &o->pos;
  }
  if (o->surf != NULL) {
    u8 *an = (u8 *)o->conn->nodes +
             ((WallShuffleConn *)o->f3ec)->node_indices[o->f3f0 == 0] * 0x5c;
    u8 *bn = (u8 *)o->conn->nodes +
             ((WallShuffleConn *)o->f3ec)->node_indices[o->f3f0] * 0x5c;
    a = (nuvec_s *)(an + 4);
    FUN_0065f200(*o->surf, (nuvec_s *)(an + 4), NULL, &near_a, NULL, NULL, NULL,
                 NULL);
    FUN_0065f200(*o->surf, (nuvec_s *)(bn + 4), NULL, &near_b, NULL, NULL, NULL,
                 NULL);
    FUN_0065f200(*o->surf, from, NULL, &near_from, NULL, NULL, NULL, NULL);
    p = NULL;
    if (near_a > near_b) {
      if (near_from < (*o->surf)->count - 1)
        p = &(*o->surf)->verts[near_from + 1];
    } else if (near_a < near_b) {
      if (near_from > 0)
        p = &(*o->surf)->verts[near_from - 1];
    }
    if (p != NULL) {
      nuvec_s *d = &o->pos3a4;
      d->x = p->x;
      d->y = p->y;
      d->z = p->z;
      o->f3a0 = 0.0f;
    } else {
      nuvec_s *d = &o->pos3a4;
      *d = *a;
      o->f3a0 = 0.0f;
    }
  } else {
    nuvec_s *d = (nuvec_s *)&o->f394;
    d->x = o->climb->impact_x + o->climb->normal.x;
    d->y = o->f60;
    d->z = o->climb->impact_z + o->climb->normal.z;
    o->f3a0 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x00446710
static void AiApplyMask(AISYS_s *sys) {
  AiMaskOwner *owner = (AiMaskOwner *)sys;
  AiMaskList *list = owner->list;
  if (list == 0) {
    return;
  }
  for (i32 i = 0; i < list->count; i++) {
    AiMaskGroup *g = list->groups[i];
    for (i32 j = 0; j < g->count; j++) {
      AiMaskEntry *e = &g->entries[j];
      e->cur0 = e->src0;
      if (LEGO_AIPATHCNX_BLOCKAGE != 0) {
        e->cur0 = ~LEGO_AIPATHCNX_BLOCKAGE & e->src0;
      }
      u32 v = e->src1;
      e->cur1 = v;
      if (LEGO_AIPATHCNX_BLOCKAGE != 0) {
        e->cur1 = ~LEGO_AIPATHCNX_BLOCKAGE & v;
      }
    }
    list = owner->list;
  }
}

struct Unk4467c0Obj {
  char pad0[0x5c];
  NUVEC pos;
  char pad68[0x1f8 - 0x68];
  u32 f1f8;
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x278 - 0x258];
  u64 mask;
  char pad280[0x1544 - 0x280];
  f32 f1544;
  char pad1548[0x1648 - 0x1548];
};
struct Unk4467c0Area {
  char pad0[0x10];
  NUVEC pos;
  f32 w;
  f32 h;
  f32 d;
  i16 rot;
  u8 flags;
  char pad2b[0x40 - 0x2b];
};
struct Unk4467c0Sub {
  char pad0[0x244];
  Unk4467c0Area *areas;
};
struct Unk4467c0World {
  char pad0[0x2bf8];
  Unk4467c0Sub *sub;
};
struct Unk449f70Obj;

struct WORLDINFO_s;

// FUNCTION: LEGOBATMAN 0x004467c0
static void GameAIUpdateArea(Unk4467c0Area *area) {
  i32 idx = area - ((Unk4467c0World *)WORLD)->sub->areas;
  area->flags &= 0xf8;
  Unk4467c0Obj *o = (Unk4467c0Obj *)(struct Unk449f70Obj *)Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->f1fc & 1) && (o->f1fc & 0x1000)) {
      if (o->b257 != 0 && !(o->f1544 > 0.0f) && !(o->f1fc & 0x80)) {
        continue;
      }
      NUVEC d;
      NuVecSub(&d, &o->pos, &area->pos);
      NuVecRotateY(&d, &d, -area->rot);
      if (d.x >= -area->w && (f64)d.y >= (f64)-0.1f && d.z >= -area->d &&
          d.x <= area->w && d.y <= area->h && d.z <= area->d) {
        o->mask |= (u64)1 << idx;
        if (o->f1fc & 0x80) {
          area->flags |= 1;
        }
        if (o->f1f8 & 1) {
          area->flags |= 4;
        } else if (!(o->f1f8 & 4)) {
          area->flags |= 2;
        }
      } else {
        o->mask &= ~((u64)1 << idx);
      }
    }
  }
}

struct Ai446990Path {
  u8 pad0[0x12];
  u16 connection_count; // 0x12
  u8 pad14[0x18 - 0x14];
  u32 updated_node_bits[8];    // 0x18
  u32 previous_inside_bits[8]; // 0x38
  u32 inside_bits[8];          // 0x58
  u8 pad78[0x7c - 0x78];
  u8 *nodes;       // 0x7c, stride 0x5c
  u8 *connections; // 0x80, stride 0x28, node indices at +0x10/+0x11
};
struct Ai446990PathSys {
  u8 count;
  u8 pad1[3];
  Ai446990Path **paths; // 0x4
};
struct Ai446990Sys {
  u8 pad0[0x21c];
  Ai446990PathSys *path_sys; // 0x21c
  u8 pad220[0x240 - 0x220];
  i32 area_count;       // 0x240
  Unk4467c0Area *areas; // 0x244
  u8 pad248[0x1690 - 0x248];
  u8 next_area_check; // 0x1690
};
void AIPathNodeUpdatePos(AISYS_s *system, AIPATH_s *path, AIPATHNODE_s *node);
void AIScriptProcess(AISYS_s *system_, GameObject_s *object,
                     AIPACKET_s *packet_, AISCRIPTPROCESS_s *processor,
                     f32 elapsed);
// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00446990
void GameAISysStartFrame(Ai446990Sys *system) {
  i32 path_index;
  i32 connection_index;
  i32 script_index;
  Ai446990Path *path;
  u8 *connection;
  u8 *node;

  if (system == NULL || netclient != 0) {
    return;
  }
  if (system->path_sys != NULL) {
    for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
      memset(system->path_sys->paths[path_index]->updated_node_bits, 0, 0x20);
      NuMemCpy(system->path_sys->paths[path_index]->previous_inside_bits,
               system->path_sys->paths[path_index]->inside_bits, 0x20);
      memset(system->path_sys->paths[path_index]->inside_bits, 0, 0x20);
    }
    for (path_index = 0; path_index < system->path_sys->count; ++path_index) {
      for (connection_index = 0;
           connection_index <
           system->path_sys->paths[path_index]->connection_count;
           ++connection_index) {
        path = system->path_sys->paths[path_index];
        connection = path->connections + connection_index * 0x28;
        node = system->path_sys->paths[path_index]->nodes +
               connection[0x10] * 0x5c;
        if (node[0x2a] != 0) {
          AIPathNodeUpdatePos((AISYS_s *)system,
                              (AIPATH_s *)system->path_sys->paths[path_index],
                              (AIPATHNODE_s *)node);
        }
        path = system->path_sys->paths[path_index];
        node = path->nodes + connection[0x11] * 0x5c;
        if (node[0x2a] != 0) {
          AIPathNodeUpdatePos((AISYS_s *)system, (AIPATH_s *)path,
                              (AIPATHNODE_s *)node);
        }
      }
    }
  }
  if (system->next_area_check < system->area_count) {
    GameAIUpdateArea(&system->areas[system->next_area_check]);
    ++system->next_area_check;
    if (system->next_area_check >= system->area_count) {
      system->next_area_check = 0;
    }
  }
  for (script_index = 0; script_index < WORLD->processor_count;
       ++script_index) {
    u8 *processor = WORLD->processors + script_index * 0xdc;
    if ((processor[0x60] & 2) == 0) {
      AIScriptProcess((AISYS_s *)system, NULL, NULL,
                      (AISCRIPTPROCESS_s *)(processor + 0x10), FRAMETIME);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00446c30
i32 CheckPosAIArea(UnkAIArea *area, NUVEC *position, float tolerance) {
  NUVEC local_position;
  if (area == NULL || position == NULL) {
    return 0;
  }

  NuVecSub(&local_position, position, &area->position);
  NuVecRotateY(&local_position, &local_position, -area->rotation);

  return local_position.x + tolerance >= -area->half_width &&
         local_position.y + tolerance >= -0.1f &&
         local_position.z + tolerance >= -area->half_depth &&
         local_position.x - tolerance <= area->half_width &&
         local_position.y - tolerance <= area->height &&
         local_position.z - tolerance <= area->half_depth;
}

struct CharRangeView {
  char pad0[0xf8];
  f32 view_range;      // 0xf8
  f32 hear_distance;   // 0xfc
  f32 max_view_height; // 0x100
  f32 min_view_height; // 0x104
};
struct CharNameView {
  char pad0[0xc];
  char *name;
  char pad10[0x24 - 0x10];
  CharRangeView *range; // 0x24
  char pad28[0x48 - 0x28];
};
struct CharModelView {
  char pad0[4];
  void *hierarchy;
  char pad8[0x6c - 8];
};
struct CharSysNameView {
  i32 count;
  char pad4[0x18 - 4];
  CharModelView *models; // 0x18
  i16 *model_index;      // 0x1c
  CharNameView *chars;   // 0x20
};
struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;

// GLOBAL: LEGOBATMAN 0x0093afb8
extern char *g_unk0093afb8[];

// FUNCTION: LEGOBATMAN 0x00446d50
static char FindStoryCharByName(char *name) {
  if (NuStrICmp(name, "Everyone") == 0) {
    return 0x40;
  }
  if (CurrentStoryCList != NULL) {
    i32 i = 0;
    while (CurrentStoryCList[i].model_id != -1 && i < 0x40) {
      if (NuStrICmp(name, ((CharSysNameView *)apicharsys)
                              ->chars[CurrentStoryCList[i].model_id]
                              .name) == 0) {
        return (char)i;
      }
      i++;
    }
  }
  return -1;
}
// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00446de0
static i32 IsSpecialRouteCharacterSkipped(char *name) {
  for (i32 i = 0; g_unk0093afb8[i] != NULL; ++i) {
    if (NuStrICmp(name, g_unk0093afb8[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

struct SuitRouteRecord {
  u8 pad0[8];
  char *name; // 0x8
  u8 padc[0x50 - 0xc];
};
struct SuitRouteList {
  SuitRouteRecord *items;
  i32 count;
};
struct SuitRouteItemData {
  char *names[3];
  i32 pad0c[3];
  char icon[0x30];
  i32 id;
  i32 pad4c;
};
// GLOBAL: LEGOBATMAN 0x00965a18
SuitRouteItemData g_unk00965a18[1] = {{{"?", "?", "?"}, {0}, "??", -1}};
// GLOBAL: LEGOBATMAN 0x00965a68
SuitRouteList g_unk00965a68 = {(SuitRouteRecord *)g_unk00965a18, 1};
// GLOBAL: LEGOBATMAN 0x00965a14
extern SuitRouteList *g_itemTable;

// FUNCTION: LEGOBATMAN 0x00446e30
static char SpecialRouteCharacterTypeID(char *name) {
  i32 skipped = 0;
  if (NuStrICmp(name, "Everyone") == 0) {
    return 0x40;
  }
  if (g_itemTable->items != NULL) {
    for (i32 suit = 0; suit < g_itemTable->count; ++suit) {
      if (NuStrICmp(name, g_itemTable->items[suit].name) == 0) {
        return (char)suit;
      }
    }
  }
  if (CurrentStoryCList != NULL) {
    i32 route = 0;
    while (CurrentStoryCList[route + skipped].model_id != -1 &&
           route + skipped < 0x40) {
      if (IsSpecialRouteCharacterSkipped(
              ((CharSysNameView *)apicharsys)
                  ->chars[CurrentStoryCList[route + skipped].model_id]
                  .name)) {
        ++skipped;
      } else {
        if (NuStrICmp(name,
                      ((CharSysNameView *)apicharsys)
                          ->chars[CurrentStoryCList[route + skipped].model_id]
                          .name) == 0) {
          return (char)(g_itemTable->count + route);
        }
        ++route;
      }
    }
  }
  return -1;
}

// from saga-pc legogame/gameai.cpp (LevelCharacterName)
// FUNCTION: LEGOBATMAN 0x00446fd0
static char *FUN_00446fd0(u8 index) {
  if (index != 0xff && CurrentStoryCList != NULL &&
      CurrentStoryCList[index].model_id != -1) {
    return ((CharSysNameView *)apicharsys)
        ->chars[CurrentStoryCList[index].model_id]
        .name;
  }
  return NULL;
}

// from saga-pc legogame/gameai.cpp (SpecialRouteCharacterName)
// FUNCTION: LEGOBATMAN 0x00447020
static char *FUN_00447020(u8 id) {
  i32 skipped = 0;
  if (id != 0xff) {
    if (g_itemTable->items != NULL && id < g_itemTable->count) {
      return g_itemTable->items[id].name;
    }
    i32 route = 0;
    while (CurrentStoryCList[route + skipped].model_id != -1 &&
           route + skipped < 0x40) {
      if (IsSpecialRouteCharacterSkipped(
              ((CharSysNameView *)apicharsys)
                  ->chars[CurrentStoryCList[route + skipped].model_id]
                  .name)) {
        ++skipped;
      } else {
        if (g_itemTable->count + route == id) {
          return ((CharSysNameView *)apicharsys)
              ->chars[CurrentStoryCList[route + skipped].model_id]
              .name;
        }
        ++route;
      }
    }
  }
  return NULL;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00447150
extern "C" i32 LevelCharacterGlobalID(u8 index) {
  if (index != 0xff && CurrentStoryCList != NULL) {
    return CurrentStoryCList[index].model_id;
  }
  return -1;
}

struct GameObject_s;
extern GameObject_s *Player[8];

// GLOBAL: LEGOBATMAN 0x00ac74ec
extern i32 g_unkac74ec;
void Batman_GameAISysInit(void);

struct CharItemsView {
  char pad0[0x1cc];
  i16 items[5];
};
struct CharItemsEntry {
  char pad0[0x24];
  CharItemsView *data;
  char pad28[0x48 - 0x28];
};
struct CharItemsSys {
  char pad0[0x20];
  CharItemsEntry *chars;
};
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

// Name of one of a character's items (the item type starts with its name).
// FUNCTION: LEGOBATMAN 0x00447180
static const char *FUN_00447180(i32 charidx, i16 item) {
  if (item == -1) {
    return "NONE";
  }
  if (charidx < CHARCOUNT && item < 5) {
    const char *name = (const char *)PlayerItemType_FindFromIx(
        ((CharItemsSys *)(CharSysNameView *)apicharsys)
            ->chars[charidx]
            .data->items[item]);
    if (name != NULL) {
      return name;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x004471f0
static i16 FindCharItemByName(i32 charidx, const char *name) {
  if (NuStrICmp("NONE", name) == 0) {
    return -1;
  }
  if (charidx < CHARCOUNT && name != NULL) {
    i16 i = 0;
    do {
      const char *temp4 = (const char *)PlayerItemType_FindFromIx(
          ((CharItemsSys *)(CharSysNameView *)apicharsys)
              ->chars[charidx]
              .data->items[i]);
      if (NuStrICmp(name, temp4) == 0) {
        return i;
      }
      i++;
    } while (i < 5);
  }
  return 0;
}

// from saga-pc legogame/gameai.cpp (GlobalCharacterTypeID)
// FUNCTION: LEGOBATMAN 0x004472a0
static i32 FUN_004472a0(char *name) {
  for (i32 i = 0; i < ((CharSysNameView *)apicharsys)->count; ++i) {
    if (NuStrICmp(name, ((CharSysNameView *)apicharsys)->chars[i].name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00447300
static char *FUN_00447300(i32 id) {
  if (id != -1 && id < ((CharSysNameView *)apicharsys)->count) {
    return ((CharSysNameView *)apicharsys)->chars[id].name;
  }
  return NULL;
}

// from saga-pc legogame/gameai.cpp (GlobalCharacterHGobj)
// FUNCTION: LEGOBATMAN 0x00447330
static void *FUN_00447330(i32 id) {
  if (id != -1) {
    i16 model = ((CharSysNameView *)apicharsys)->model_index[id];
    if (model != -1) {
      return ((CharSysNameView *)apicharsys)->models[model].hierarchy;
    }
  }
  return NULL;
}

i32 NuAngSub(i32 a, i32 b);

// 0x44-byte AI locators (AISYS_s +0x234).
struct AILocator44_s {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x44 - 0x1c];
};

// FUNCTION: LEGOBATMAN 0x00447370
static i32 GameAIActionParseSpeed(char *str, u8 *out) {
  if (!NuStrICmp(str, "RUN")) {
    *out = 0;
    return 1;
  }
  if (!NuStrICmp(str, "WALK")) {
    *out = 1;
    return 1;
  }
  if (!NuStrICmp(str, "TIPTOE")) {
    *out = 2;
    return 1;
  }
  return 0;
}

struct GoalSpeedGameChar {
  u8 pad0[0xa8];
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  f32 run_speed;    // 0xb0
};
struct GoalSpeedCharData {
  u8 pad0[0x24];
  GoalSpeedGameChar *game_character; // 0x24
};
struct GoalSpeedAI {
  u8 pad0[0x13f];
  u8 goal_speed_mode; // 0x13f
};
struct GoalSpeedObj {
  u8 pad0[4];
  GoalSpeedAI *ai; // 0x4
  u8 pad8[0x54 - 8];
  GoalSpeedCharData *character_data; // 0x54
};

// FUNCTION: LEGOBATMAN 0x00447400
static f32 GetCharacterGoalSpeed(GoalSpeedObj *object) {
  if (object == NULL || object->ai == NULL) {
    return 0.0f;
  }
  switch (object->ai->goal_speed_mode) {
  case 0:
    return object->character_data->game_character->run_speed * FRAMETIME;
  case 1:
    return object->character_data->game_character->walk_speed * FRAMETIME;
  case 2:
    return object->character_data->game_character->tiptoe_speed * FRAMETIME;
  default:
    return 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x004474a0
static f32 FUN_004474a0(i32 id) {
  if (id == -1) {
    return 0.0f;
  }
  return ((CharSysNameView *)apicharsys)->chars[id].range->view_range;
}

// FUNCTION: LEGOBATMAN 0x004474d0
static f32 FUN_004474d0(i32 id) {
  if (id == -1) {
    return 0.0f;
  }
  return ((CharSysNameView *)apicharsys)->chars[id].range->hear_distance;
}

// FUNCTION: LEGOBATMAN 0x00447500
static f32 FUN_00447500(i32 id) {
  if (id == -1) {
    return 0.0f;
  }
  return ((CharSysNameView *)apicharsys)->chars[id].range->max_view_height;
}

// FUNCTION: LEGOBATMAN 0x00447530
static f32 FUN_00447530(i32 id) {
  if (id == -1) {
    return 0.0f;
  }
  return ((CharSysNameView *)apicharsys)->chars[id].range->min_view_height;
}

// FUNCTION: LEGOBATMAN 0x00447740
NUVEC *FUN_00447740(char *ctx, char *obj) {
  if (ctx == NULL || obj == NULL)
    return NULL;
  u8 idx = *(u8 *)(obj + 0x138);
  if (idx == 0xff)
    return NULL;
  if ((*(u32 *)(obj + 0x1f4) & 8) == 0) {
    char *e = *(char **)(ctx + 0x224) + idx * 0xa8;
    u8 b = *(u8 *)(obj + 0x149);
    NUVEC v;
    v.x = (f32)((b + 1) / 2) * *(f32 *)(e + 0x5c);
    if (b & 1)
      v.x = -v.x;
    v.y = 0.0f;
    v.z = (f32) * (u8 *)(obj + 0x14a) * -*(f32 *)(e + 0x60);
    NuVecRotateY(&v, &v, *(i32 *)(e + 0x2c));
    NuVecAdd((NUVEC *)(obj + 0xf8), &v, (NUVEC *)(e + 0x20));
    *(u32 *)(obj + 0x1f4) |= 8;
  }
  return (NUVEC *)(obj + 0xf8);
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);

// FUNCTION: LEGOBATMAN 0x00447850
static void FUN_00447850(char *obj, i32 version) {
  char tag[8];
  VARIPTR cursor;
  i32 i, j, k;
  if (version <= 11 && *(u8 **)(obj + 0x21c) != NULL) {
    for (i = 0; i < **(u8 **)(obj + 0x21c); i++) {
      char *ent = (*(char ***)(*(char **)(obj + 0x21c) + 4))[i];
      for (j = 0; j < *(u16 *)(ent + 0x12); j++) {
        i32 *slot = (i32 *)(*(char **)(ent + 0x80) + j * 0x28);
        for (k = 0; k < 2; k++) {
          slot[k] = 0;
          slot[k + 2] = 0;
        }
      }
    }
  }
  i32 len = EdFileReadChar();
  if (len != 0 && len <= 8) {
    EdFileRead(tag, len);
    if (NuStrICmp(tag, "LEGO") == 0) {
      EdFileReadInt();
      *(void **)(obj + 0x1694) =
          AISysBufferAlloc(&cursor, (VARIPTR *)(obj + 4), 4);
    }
  }
}

struct GameObject_s;
struct nuvec_s;
extern "C++" i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32,
                              i32);
u32 Techno_GetFlag25(struct TechnoFlagView *t);
void ResetPlayerMoves(GameObject_s *object_);
// GLOBAL: LEGOBATMAN 0x00851120
extern const f32 g_unk00851120 = 2.0f;
// GLOBAL: LEGOBATMAN 0x008510d4
extern const f32 g_unk008510d4 = 0.25f;
// GLOBAL: LEGOBATMAN 0x00851130
extern const f64 g_unk00851130 = 0.0;
// GLOBAL: LEGOBATMAN 0x00851460
extern const f64 g_unk00851460 = 0.3f;
// GLOBAL: LEGOBATMAN 0x00851bb8
extern const f64 g_unk00851bb8 = 1.5;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
extern u32 g_ab0570;
extern u32 g_ab0574;

// FUNCTION: LEGOBATMAN 0x00447990
static i32 FUN_00447990(char *ai) {
  if (*(u8 *)(ai + 0x257) == 0 && !(*(u8 *)(*(char **)(ai + 4) + 0x166) & 1) &&
      (*(u32 *)(ai + 0x1fc) & 0x2000) &&
      !(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x400000) &&
      !Techno_GetFlag25((struct TechnoFlagView *)(*(void **)ai))) {
    if (*(u8 *)(*(char **)ai + 0x9db) != 0x2b &&
        *(u32 *)(*(char **)ai + 0x1158) == 0 &&
        *(f32 *)(ai + 0x1d8) > g_unk00851120 &&
        (*(u32 *)(ai + 0x1fc) & 0x2000)) {
      if (!(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x200000)) {
        StartBigJump(*(GameObject_s **)ai, (nuvec_s *)(ai + 0x1cc), 0, 0.5f,
                     1.0f, 0, 0);
        return 0;
      }
      *(nuvec_s *)(ai + 0x8c) = *(nuvec_s *)(ai + 0x1cc);
      *(nuvec_s *)(ai + 0x5c) = *(nuvec_s *)(ai + 0x1cc);
      *(nuvec_s *)(ai + 0x68) = *(nuvec_s *)&v000;
      ResetPlayerMoves((GameObject_s *)(*(void **)ai));
      *(f32 *)(ai + 0x1d8) = 0.0f;
    }
  }
  return 0;
}

extern "C++" void SnapCreaturePos(GameObject_s *object, nuvec_s *position,
                                  i32 angle, AIPATHINFO *path_info,
                                  i32 set_on_surface);

// FUNCTION: LEGOBATMAN 0x00447b20
static i32 AIBigJumpToDestination(char *ai, nuvec_s *destination) {
  if (destination != NULL && ai != NULL && *(char **)ai != NULL &&
      *(u8 *)(ai + 0x257) == 0 && *(u8 *)(*(char **)ai + 0x9db) != 0x2b) {
    if (*(u32 *)(*(char **)ai + 0x1158) != 0) {
      SnapCreaturePos(*(GameObject_s **)ai, destination, 0, NULL, 0);
    } else if (!(*(u32 *)(*(char **)(ai + 0x54) + 4) & 0x200000)) {
      StartBigJump(*(GameObject_s **)ai, destination, 0, 0.5f, 1.0f, 0, 0);
    } else {
      *(nuvec_s *)(ai + 0x8c) = *destination;
      *(nuvec_s *)(ai + 0x5c) = *destination;
      *(nuvec_s *)(ai + 0x68) = v000;
      ResetPlayerMoves((GameObject_s *)(*(void **)ai));
      *(f32 *)(ai + 0x1d8) = 0.0f;
    }
  }
  return 1;
}

struct AISYS_s;
i32 EquivalentObject_Find(WORLDINFO_s *world, nuhspecial_s *special);

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00447c50
static i32 GameFindAlternativeSpecialObject(AISYS_s *system,
                                            nuhspecial_s *special) {
  return EquivalentObject_Find(WorldInfo_CurrentlyActive(), special);
}

struct Unk447c70Obj {
  char pad0[0x1fc];
  u32 flags; // 0x1fc
  char pad200[0x257 - 0x200];
  u8 dead; // 0x257
  char pad258[0x3ce - 0x258];
  u8 reset_mode; // 0x3ce
  char pad3cf[0x1544 - 0x3cf];
  f32 invulnerable_timer; // 0x1544
  char pad1548[0x1648 - 0x1548];
};

// from saga-pc legogame/gameai.cpp (GameAPIOBJECTFromObjID)
// FUNCTION: LEGOBATMAN 0x00447c70
void *FUN_00447c70(u8 id) {
  if (id < HIGHGAMEOBJECT) {
    Unk447c70Obj *object = &((Unk447c70Obj *)(struct Unk449f70Obj *)Obj)[id];
    u32 flags = object->flags;
    if ((flags & 1) == 0) {
      return NULL;
    }
    if ((flags & 0x1000) == 0 && object->reset_mode != 3) {
      return NULL;
    }
    if (object->dead != 0 && !(object->invulnerable_timer > 0.0f)) {
      return NULL;
    }
    return object;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00447ce0
void ResetAndInitGameAISys(void) {
  g_unkac74ec = 0;
  Batman_GameAISysInit();
}

struct UnkAIResetView {
  char pad0[0x418];
  u32 f418;
  char pad41c[0x15ca - 0x41c];
  u8 b15ca;
  u8 b15cb;
  char pad15cc[8];
  f32 f15d4;
  u32 f15d8;
};

struct GoalSpeedObj;
static f32 GetCharacterGoalSpeed(GoalSpeedObj *object);
static f32 FUN_004474a0(i32 id);
static f32 FUN_004474d0(i32 id);
static f32 FUN_00447500(i32 id);
static f32 FUN_00447530(i32 id);
static i32 GameFindAlternativeSpecialObject(AISYS_s *system,
                                            nuhspecial_s *special);
void Batman_GameAISysInit();
void FUN_0041e3e0();
void *FUN_00447c70(u8 id);
NUVEC *FUN_00447740(char *ctx, char *obj);
struct GameObject_s;
struct AISYS_s;
static GameObject_s *GetNamedAPIObject(AISYS_s *, char *);
static i32 GameAIActionParseSpeed(char *, u8 *);
typedef struct AIACTIONENTRY_s {
  char *name;    // 0x0
  void *eval_fn; // 0x4
  u8 pad8;       // 0x8
  u8 registered; // 0x9
  u16 id;        // 0xa
} AIACTIONENTRY;
typedef struct AICONDITIONENTRY_s {
  char *name;    // 0x0
  void *eval_fn; // 0x4
  void *init_fn; // 0x8
} AICONDITIONENTRY;
struct AIPACKET_s;
struct AISCRIPTPROCESS_s;
struct AISCRIPT_s;
struct Unk00501c60Obj;
struct Unk00501c60State;
static i32 Action_Activate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time);
static i32 Action_DeActivate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time);
static i32 Action_GoToLevelPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_SetPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_GoToOriginalPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_SnapToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 dt);
static i32 Batman_Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **params,
                                    i32 param_count, i32 first_time, f32 dt);
static i32 Action_SetLocatorSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_SnapToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_BigJumpToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **params,
                                   i32 param_count, i32 first_time, f32 dt);
static i32 Action_BigJump(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_SetDoomedEscapeLocator(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_SnapToPosition(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SnapToSockPosition(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **params,
                                     i32 count, i32 first_time, f32 elapsed);
static i32 Action_ContextSetAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_AnimTimeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_CanOpenDoors(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_CanShootOffScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_OnlyActiveWhenTakenOver(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char **args,
                                          int argc, int flags, f32 time);
static i32 Action_KeepWeaponOut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_SnapWeaponOut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_ResetContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_PrefersPlayers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetBoltsDontGetDeflectedBack(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char **args,
                                               int argc, int flags, f32 time);
static i32 Action_CanShootObstructions(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time);
static i32 Action_UseBigJumpToJump(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_SetTaggable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_CatchUpForbidden(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_CannotDropIn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_CanAttack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_NotWithParty(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_TakeDamage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 dt);
static i32 Action_TagCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_CanHitForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_AlwaysBackFlip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_PlayerSpeederHack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_SetAnimSpeedMul(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **params, i32 count,
                                  i32 first, f32 dt);
static i32 Action_SetSide(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_4,
                          i32 param_5, f32 param_6);
static i32 Action_SetStateArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 dt);
static i32 Action_SetOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_AttackOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_EngageOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                 AIPACKET_s *packet, char **params, i32 param_4,
                                 i32 param_5, f32 param_6);
static i32 Action_ShootAtOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_4, i32 param_5, f32 param_6);
static i32 Action_EngageObject(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                               AIPACKET_s *packet, char **params, i32 param_4,
                               i32 param_5, f32 param_6);
static i32 Action_GrabVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time);
static i32 Action_EatVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_ReleaseVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_CanDefend(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_DontAimAt(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_CanUseWeapon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_SetBoss(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_UpdateSockPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_UseForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **params, i32 count,
                           i32 first, f32 dt);
static i32 Action_TriggerBlowUp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_ForcePush(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_ZapOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_DeflectPlayersPart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_Kill(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time);
static i32 Action_Explode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_SetScriptState(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetAIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time);
static i32 Action_SetLastSafePathPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_SetDontMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_DontSetStoppedFlag(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_PressSpecialButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_PressTagButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_PressActionButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_UseWeapon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_SetIgnorePlayerItemsTargetting(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet,
                                                 char **args, int argc,
                                                 int flags, f32 time);
static i32 Action_SetInvulnerable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Batman_Action_DontPush(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_DontAvoidCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_PressJumpButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_AddToSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time);
static i32 Action_SetSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_SetControlSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_SetZeroAcceleration(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_FollowDirection(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_count, i32 first_time, f32 dt);
static i32 Action_BreakFormation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_FormationMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_CreateCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_count, i32 first_time, f32 elapsed);
static i32 Action_SelectRandomSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_CreateSplineCreatures(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time);
static i32 Action_Launch(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time);
static i32 Action_SetCurrentSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_SetRunSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_SetWalkSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_SetMaxYRotSeek(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 dt);
static i32 Action_SetShieldHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_SetMessage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 dt);
static i32 Action_CopyMessage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_SetScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_AddPart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_AddPartDebris(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 dt);
static i32 Action_AddExplosion(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_LaunchGuidedMissile(AISYS_s *sys,
                                      AISCRIPTPROCESS_s *processor,
                                      AIPACKET_s *packet, char **params,
                                      int count, int first_time, f32 elapsed);
static i32 Action_SetHoverPhase(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_UseCurrentSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_SetMaxMovementRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_SetDefaultMovementRange(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char **args,
                                          int argc, int flags, f32 time);
static i32 Action_SetGravityHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_ApplyGravity(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_ConveyorOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_IgnoreShoveSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_CannotBeSeen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_CannotBeForcedBack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_CanTurn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_NoIdleSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
i32 Action_SetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time);
i32 Action_SpecialObjSetPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_EnableSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time);
static i32 Action_AddDebris(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_JudderGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_CameraShake(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_ResetGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
i32 Action_PlayCutScene(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time);
static i32 Action_SetLevelPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_ImmuneToKillTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_ImmuneToBolts(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_Respawnable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_SetPathCnxFlag(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetHint(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_SetHintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_CancelHint(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time);
static i32 Action_CycleCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_CnxController(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 dt);
static i32 Action_CnxHelper(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 dt);
static i32 Action_SetLoopingSfx(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
i32 Action_CameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **params, i32 param_count,
                     i32 first_time, f32 elapsed);
i32 Action_DynamicCameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 elapsed);
static i32 Action_DynamicCameraCut_AddSubtitle(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char **args,
                                               int argc, int flags, f32 time);
i32 Action_EndCameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time);
static i32 Action_DontRaycastLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetForceBack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_FaceCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time);
static i32 Action_FaceCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_SpinOnSpot(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time);
static i32 Batman_Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_FollowCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
i32 Action_GameFollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor_,
                            AIPACKET_s *packet_, char **params, i32 count,
                            i32 first_time, f32 elapsed);
i32 Action_MoveForward(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                       AIPACKET_s *packet, char **params, i32 count,
                       i32 first_time, f32 elapsed);
static i32 Action_SetFormationCommander(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time);
static i32 Action_RemoveThrownForceObjects(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time);
static i32 Action_AlwaysTriggerObstacle(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time);
static i32 Action_CanTriggerObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_StopObstacleLooping(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_PlayGizObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_PlayGizSpecial(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetObstacleToEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
i32 Action_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
i32 FUN_00469d80(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet);
i32 Action_UseTriggerSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time);
i32 Action_PullLever(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time);
i32 Action_UsePanel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time);
i32 Action_UseTechno(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time);
i32 Action_UseGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time);
i32 Action_UseLedge(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time);
i32 Action_PickUpItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time);
i32 Action_ReleaseLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
i32 Action_AssignLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
i32 Action_GetLocatorFromSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 unused6);
static i32 Action_MoveAwayFromLastAttacker(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time);
static i32 Action_ProbeDroid(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 delta);
static i32 Action_AlertCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetLastAttacker(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_LinkTurretToController(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_TakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time);
static i32 Action_ReleaseTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_RegisterTakeOverObject(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_SetTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **params,
                                    i32 param_count, i32 first_time, f32 dt);
static i32 Action_ClearTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_AddGameMsgCount(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_AddMiscPickups(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_CanBeCarried(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_CanBeTargettedByCable(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time);
static i32 Action_IgnoreLastSafePathPos(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time);
static i32 Action_AwkwardShapeOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time);
static i32 Action_IgnoreSlideTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_SplineFollowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_SetLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time);
static i32 Action_CreateRider(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **params,
                              i32 param_count, i32 first_time, f32 dt);
static i32 Action_CreateCoupled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_AddTorpedoPacket(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_RestockTorpedos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_ThrowDetonator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **params,
                                 i32 param_count, i32 first_time, f32 dt);
static i32 Action_SetScaleOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **params,
                                   i32 num_params, i32 first_time, f32 elapsed);
static i32 Action_DisableNarrowSocks(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_UseTimeBasedUpdate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_ForceLightning(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **params,
                                 i32 param_count, i32 first_time, f32 dt);
static i32 Action_WalkBackwards(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_AddScriptProcessor(AISYS_s *system,
                                     AISCRIPTPROCESS_s *processor,
                                     AIPACKET_s *packet, char **params,
                                     i32 count, i32 first_time, f32 elapsed);
static i32 Action_SetUseOneAtOnce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_SetAO_MaxAttackers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_SetAO_AttackersPerRow(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time);
static i32 Action_SetAO_RowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_SetAO_InitRowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_SetTechnoComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_LetGoOfBalloon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_DrawBossHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_CompleteLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_GoToNewLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_CircleLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_GizmoActivate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_GizmoSetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_TurnOnPickup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_CanHelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_IgnoreTriggerSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_CanCollideWithObjects(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time);
static i32 Action_SetShootOpponents(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_PartyCanBeUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time);
static i32 Action_IgnoreTurnAroundSpline(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_CanMoveWhenDeactivated(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_ProcessScriptWhenDeactivated(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char **args,
                                               int argc, int flags, f32 time);
static i32 Action_DontAttack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time);
static i32 Action_CanPullLevers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_DontTargetOthersOpponent(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time);
i32 Action_AttachToDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
i32 Action_SetDeflectBolts(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time);
static i32 Action_AddItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_TagHint(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc,
                          int first_time, f32 time);
i32 Action_StunOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time);
static i32 Action_MoveNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time);
static i32 Action_SetCanBeMindControlled(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_ThrowItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 dt);
i32 Action_SetGenericGoon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_DropCurrentItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
i32 Action_SetWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time);
i32 Action_ForceDropSuperCarryItems(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time);
static i32 Action_AIScriptAnimContextReset(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time);
static i32 Action_CreateRailCreature(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
i32 Action_ResetContextAIAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
i32 Action_BlowupSuperCarryItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
i32 Action_SetCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time);
i32 Action_CanUseSupercarry(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time);
static i32 Action_IgnorePhobia(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_SetFlockAntinodeActive(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_AttachNodeToPlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time);
static i32 Action_PlayerItemIgnoreLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time);
static i32 Action_NoFightingZone(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_SetHeadlights(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_AllowFightingInMiniCut(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time);
static i32 Action_SetDontDrawNumFrames(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time);
static i32 Action_DisableWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_TurnToFaceOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_PlayOverlay(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time);
static i32 Action_GetOutRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
static i32 Action_GetInRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_CoupleVehicles(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Action_UncoupleVehicles(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
i32 Action_JokerCopter_CathC(void *sys, Unk00501c60State *s,
                             Unk00501c60Obj *obj, char **params, i32 count,
                             i32 init);
static i32 Action_SetBallooning(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 GizAction_ChangeTechnoTgt(void *unused0, void *unused1,
                                     void *unused2, char **params, i32 count);
static i32 Action_SetFlickerTime(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static i32 Batman_Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **params,
                                     i32 param_count, i32 first_time,
                                     f32 elapsed);
static i32 Action_ChangeSpecialRoute(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time);
static i32 Action_SetSuperCounter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time);
static i32 Action_ZipDown(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);
static i32 Action_EngageBlowup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time);
static i32 Action_EngageLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_FireSeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time);
static i32 Action_StartSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time);
i32 Unk00475500(i32 a, i32 b, AIPACKET_s *packet);
static i32 Action_AlwaysDrawBossHitPoints(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char **args,
                                          int argc, int flags, f32 time);
i32 Action_MakeTargetableByTorps(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
i32 Unk00471d90(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time);
i32 Action_ActivateDoor(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time);
i32 FUN_004758e0(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time);
static i32 Action_GoThroughDoor(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time);
static i32 Action_UpdatePathInfo(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time);
static f32 Condition_GlynTest(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data);
static f32 Condition_Debug(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data);
static f32 Condition_Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data);
static f32 Condition_GotGun(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data);
static f32 Condition_PrefersBrawling(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str, void *data);
static f32 Condition_LocatorExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data);
static f32 Condition_LocatorSetExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str, void *data);
static f32 Condition_IsAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument);
static void *Condition_IsAliveInit(AISYS_s *sys, char *arg, AISCRIPT_s *script);
static f32 Condition_IsOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static void *Condition_IsOnScreenInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script);
static f32 Condition_OffScreenTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static void *Condition_OffScreenTimerInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script);
static f32 Condition_OnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument);
static void *Condition_OnObjectInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script);
static f32 Condition_OnSameObjectAsPlayer(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *argument);
static f32 Condition_PlayerOnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static f32 Condition_EitherPlayerOnObject(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *argument);
static f32 Condition_EitherPlayerLocatorRangeXZ(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *data);
static void *Batman_Condition_LocatorRangeInit(AISYS_s *sys, char *arg,
                                               AISCRIPT_s *script);
static f32 Condition_OnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_InMud(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_PlayerOnElephantInWater(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *argument);
static void *Condition_RidingElephantInWaterInit(AISYS_s *sys, char *name,
                                                 AISCRIPT_s *script);
static f32 Condition_BeenAlerted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_PlayerOnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static f32 Condition_SpawnCount(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_BehindCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data);
static f32 Condition_LocatorOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_LocatorOnScreenInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_Blocking(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_BeenHit(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument);
static void *Condition_BeenHitInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script);
static f32 Condition_BeenHitByBatarang(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument);
static void *Condition_BeenHitByBatarangInit(AISYS_s *sys, char *name,
                                             AISCRIPT_s *script);
static f32 Condition_BeenHitByWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static void *Condition_BeenHitByWhipInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script);
static f32 Condition_HoverPhase(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_HitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static void *Condition_HitPointsInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script);
static f32 Condition_OnDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument);
static void *Condition_OnDynamicGrappleInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script);
static f32 Condition_OnGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static void *Condition_OnGrappleInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script);
static f32 Condition_EitherPlayerOnLedge(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument);
static void *Condition_EitherPlayerOnLedgeInit(AISYS_s *sys, char *name,
                                               AISCRIPT_s *script);
static f32 Condition_XPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument);
static void *Condition_XYZPosInit(AISYS_s *sys, char *name, AISCRIPT_s *script);
static f32 Condition_YPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_ZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_PlayerXPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_PlayerYPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_PlayerZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_CollidingWithOpponent(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument);
static f32 Condition_CollidingWithObject(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data);
static f32 Condition_Colliding(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data);
static f32 Condition_ObstacleAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_ObstacleInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script);
static f32 Condition_ObstacleAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static f32 Condition_ObstaclePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_ObstaclePlayingInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static void *Condition_GizSpecialInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script);
static f32 Condition_ObstacleLockedOpen(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument);
static void *Condition_ObstacleOpenedByPlayerInit(AISYS_s *sys, char *name,
                                                  AISCRIPT_s *script);
static f32 Condition_ObstacleLockedShut(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument);
static f32 Condition_ForceAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static void *Condition_ForceInit(AISYS_s *sys, char *name, AISCRIPT_s *script);
static f32 Condition_ForceAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_ObstacleOpenedByPlayer(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *argument);
static f32 Condition_ObstacleOpenedByEitherPlayer(AISYS_s *sys,
                                                  AISCRIPTPROCESS_s *process,
                                                  AIPACKET_s *packet, char *str,
                                                  void *argument);
static f32 Condition_NearestPartyRangeToOrigin(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data);
static f32 Condition_AnimationFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument);
static void *Condition_AnimationFinishedInit(AISYS_s *sys, char *name,
                                             AISCRIPT_s *script);
static f32 Condition_LeverActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *argument);
static void *Condition_LeverActiveInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script);
static f32 Condition_EitherPlayerPullingLever(AISYS_s *sys,
                                              AISCRIPTPROCESS_s *process,
                                              AIPACKET_s *packet, char *str,
                                              void *argument);
static f32 Condition_EitherPlayerUsingPanel(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *argument);
static f32 Condition_EitherPlayerUsingTechno(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *argument);
static f32 Condition_EitherPlayerWearingHelmet(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *argument);
static f32 Condition_PartyUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str, void *data);
static f32 Condition_NumBaddiesThatCanSeePlayers(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data);
static f32 Condition_PlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument);
static void *Condition_UsingForceInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script);
static f32 Condition_EitherPlayerUsingForce(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *argument);
static f32 Condition_UsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_OnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_OnForcePlatformInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_PlayerOnForcePlatform(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument);
static f32 Condition_EitherPlayerOnForcePlatform(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *argument);
static f32 Condition_ForceBeingUsed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static f32 Condition_ForcePushing(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static void *Condition_ForcePushingInit(AISYS_s *system, char *name,
                                        AISCRIPT_s *script);
static f32 Condition_TurretAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *argument);
static void *Condition_TurretAliveInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script);
static f32 Condition_PlayerDeflectingPart(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static f32 Condition_ForceComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static void *Condition_ForceCompleteInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script);
static f32 Condition_ForceFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static f32 Condition_BuildItComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_BuildItCompleteInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_DigComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *argument);
static void *Condition_DigCompleteInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script);
static f32 Condition_BlowupBlownup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static void *Condition_BlowupInit(AISYS_s *sys, char *name, AISCRIPT_s *script);
static f32 Condition_BlowupBeenPickedUp(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument);
static void *Condition_BlowupBeenPickedUpInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script);
static f32 Condition_IAmA(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument);
static void *Condition_IAmAInit(AISYS_s *system, char *name,
                                AISCRIPT_s *script);
static f32 Condition_OpponentIsA(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *argument);
static void *Condition_OpponentIsAInit(AISYS_s *system, char *name,
                                       AISCRIPT_s *script);
static f32 Condition_OpponentIsAThreat(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument);
static f32 Condition_OpponentJustPickedUpWeapon(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *argument);
static f32 Condition_BeenHitBy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data);
static i32 Condition_BeenHitByInit(AISYS_s *sys, char *str, AISCRIPT_s *script);
static f32 Condition_BeenHitByNamedObj(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data);
static void *Condition_BeenHitByNamedObjInit(AISYS_s *sys, char *name,
                                             AISCRIPT_s *script);
static f32 Condition_IAmAGoody(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data);
static f32 Condition_IAmABaddy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data);
static f32 Condition_IAmANeutral(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data);
static f32 Condition_IAmAGoodieBaddie(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data);
static f32 Condition_IAmAPartyCharacter(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data);
static f32 Condition_EitherPlayerIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static void *Condition_EitherPlayerIsInit(AISYS_s *sys, char *arg,
                                          AISCRIPT_s *script);
static f32 Condition_Player1Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_Player2Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_IsSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static void *Condition_IsSetAliveInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script);
static f32 Condition_NumInSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static f32 Condition_Context(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data);
static f32 Condition_InContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static i32 Condition_InContextInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script);
static f32 Condition_EitherPlayerInContext(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument);
static f32 Condition_OpponentContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static f32 Condition_InLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument);
static i32 Condition_InLayerInit(AISYS_s *sys, char *str, AISCRIPT_s *script);
static f32 Condition_OpponentInLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static f32 Condition_Player2Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data);
static f32 Condition_NumBaddies(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static void *Condition_NumBaddiesInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script);
static f32 Condition_NumForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str, void *data);
static void *Condition_NumForceObjectsInit(AISYS_s *system, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_BeenToLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *void_arg);
static void *Condition_BeenToLevelInit(AISYS_s *system, char *arg,
                                       AISCRIPT_s *script);
static f32 Condition_LastLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static void *Condition_LastLevelInit(AISYS_s *system, char *name,
                                     AISCRIPT_s *script);
static f32 Condition_Message(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument);
static void *Condition_MessageInit(AISYS_s *system, char *name,
                                   AISCRIPT_s *script);
static f32 Condition_ScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *argument);
static void *Condition_ScriptParamInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script);
static f32 Condition_CutSceneStarted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_CutSceneStartedInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_CutSceneFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument);
static void *Condition_CutSceneFinishedInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script);
static f32 Condition_CutSceneExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static void *Condition_CutSceneExistsInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script);
static f32 Condition_PlayerInSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static void *Condition_PlayerInSockInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script);
static f32 Condition_CutScenePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_CutScenePlayingInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_RigidAnimFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static void *Condition_RigidAnimFrameInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script);
static f32 Condition_SockDistanceToPlayer(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static f32 Condition_SockDistanceToOpponent(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *data);
static f32 Condition_SockXDistanceToPlayer(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data);
static f32 Condition_PlayerDistanceAlongSock(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *data);
static f32 Condition_FurthestPlayerDistanceAlongSock(AISYS_s *sys,
                                                     AISCRIPTPROCESS_s *process,
                                                     AIPACKET_s *packet,
                                                     char *str, void *data);
static f32 Condition_FinishedSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data);
static f32 Condition_CurrentHintId(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data);
static f32 Condition_HintAvailable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static void *Condition_HintAvailableInit(AISYS_s *sys, char *argument,
                                         AISCRIPT_s *script);
static f32 Condition_HintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static f32 Condition_Freeplay(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data);
static f32 Condition_MissionMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data);
static f32 Condition_MissionWon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_ChallengeMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data);
static f32 Condition_PSP(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data);
static f32 Condition_PS2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data);
static f32 Condition_AIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument);
static void *Condition_AIOverrideControlInit(AISYS_s *sys, char *arg,
                                             AISCRIPT_s *script);
static f32 Condition_BoltsDontGetDeflectedBack(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data);
static f32 Condition_CheatProgress(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data);
static f32 Condition_BigJumpComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str, void *data);
static f32 Condition_RespawnLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument);
static void *Condition_RespawnLocatorIsInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script);
static f32 Condition_InMiniCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *arg, void *data);
static f32 Condition_MaulShouldRunAway(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data);
static f32 Condition_DropBackInTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str, void *data);
static f32 Condition_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data);
static f32 Condition_HelpWithCarry(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data);
static f32 Condition_EitherPlayerPushingSpinner(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *argument);
static void *Condition_EitherPlayerPushingSpinnerInit(AISYS_s *sys, char *name,
                                                      AISCRIPT_s *script);
static f32 Condition_CharacterRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static void *Condition_CharacterRangeInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script);
static f32 Condition_BeenSpawned(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data);
static f32 Condition_LastAttackerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data);
static f32 Condition_LastAttackerIsActivePlayer(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *argument);
static f32 Condition_PartyContainsDroids(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data);
static f32 Condition_CannotReachDestination(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *data);
static f32 Condition_TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data);
static void *Condition_TakenOverInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script);
static f32 Condition_PlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static f32 Condition_HelpWithCoupledTakeOver(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *data);
static f32 Condition_Player2TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument);
static f32 Condition_EitherPlayerTakenOver(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data);
static f32 Condition_BeenTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static void *Condition_BeenTakenOverInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script);
static f32 Condition_OnSpeederBike(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data);
static void *Condition_OnSpeederBikeInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script);
static f32 Condition_UnderPlayerControl(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument);
static void *Condition_UnderPlayerControlInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script);
static f32 Condition_CharacterExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_CharacterExistsInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_CharacterTypeExists(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data);
static void *Condition_CharacterTypeExistsInit(AISYS_s *system, char *name,
                                               AISCRIPT_s *script);
static f32 Condition_GotLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_GotLocatorInSetInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_LocatorIsFirstInSet(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument);
static f32 Condition_GotOpponentLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data);
static f32 Condition_EmptyTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *name, void *data);
static f32 Condition_HasTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data);
static f32 Condition_TakeOverRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument);
static f32 Condition_TakeOverTargetInTriggerArea(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data);
static void *Condition_TakeOverTargetInTriggerAreaInit(AISYS_s *sys, char *name,
                                                       AISCRIPT_s *script);
static f32 Condition_EitherPlayerInMyTriggerArea(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data);
static f32 Condition_GotVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_IsVisible(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument);
static void *Condition_IsVisibleInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script);
static f32 Condition_MySet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data);
static f32 Condition_ScreenWipe(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_IAmPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_HeadTurnRestricted(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument);
static f32 Condition_ShopActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_Side(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data);
static i32 Condition_SideInit(AISYS_s *sys, char *str, AISCRIPT_s *script);
static f32 Condition_NearestPartyRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data);
static f32 Condition_NearestPartyXZRange(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data);
static f32 Condition_OpponentToPlayerRange(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data);
static f32 Condition_OpponentPathPosRange(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static f32 Condition_OpponentRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data);
static f32 Condition_GizmoOutput0(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static void *Condition_GizmoOutputInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script);
static f32 Condition_GizmoOutput1(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static f32 Condition_GizmoOutput2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static f32 Condition_GizmoOutput3(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static f32 Condition_GizmoVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_GizmoVisibilityInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_AngleAboutMyLocatorToPlayer(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data);
static i32 Condition_AngleAboutMyLocatorToPlayerInit(AISYS_s *sys, char *str,
                                                     AISCRIPT_s *script);
static f32 Condition_AnimSpeedMul(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data);
static f32 Condition_PickupBeenTurnedOn(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument);
static void *Condition_PickupBeenTurnedOnInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script);
static f32 Condition_FlowBoxComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_FlowBoxCompleteInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script);
static f32 Condition_CanHearRadio(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data);
static f32 Condition_BeingTowed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_MusicOn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data);
static f32 Condition_CharacterLoaded(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument);
static void *Condition_CharacterLoadedInit(AISYS_s *sys, char *argument,
                                           AISCRIPT_s *script);
static f32 Condition_AreaComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static void *Condition_AreaCompleteInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script);
static f32 Condition_ShouldAttackOpponent(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static f32 Condition_InSwamp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data);
static f32 Condition_InSameTriggerAreaAsNearestPlayer(
    AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str,
    void *data);
static f32 Condition_NetworkGameOnGoing(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data);
static f32 Condition_EitherPlayerSuperCarrying(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data);
static void *Condition_EitherPlayerSuperCarryingInit(AISYS_s *sys, char *name,
                                                     AISCRIPT_s *script);
static f32 Condition_IsContextAnimationFinished(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *data);
static f32 Condition_ContextAnimationFrame(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data);
static f32 Condition_OnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data);
static f32 Condition_AnyPartyOnRideObject(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static f32 Condition_NumberOfActiveSwords(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static f32 Condition_IsCarryingPlayerItem(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static void *Condition_IsCarryingPlayerItemInit(AISYS_s *sys, char *name,
                                                AISCRIPT_s *script);
static f32 Condition_AnyPartyInTriggerArea(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data);
static void *Condition_AnyPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                                 AISCRIPT_s *script);
static f32 Condition_AllPartyInTriggerArea(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data);
static void *Condition_AllPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                                 AISCRIPT_s *script);
static f32 Condition_IAmWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data);
static f32 Condition_ImAGirl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data);
static f32 Condition_CanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data);
static void *Condition_CanGetToNodeInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script);
static f32 Condition_PlayerCanGetToNode(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data);
static f32 Condition_GotCnxCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data);
static void *Condition_GotCnxCapabilityInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script);
static f32 Condition_CheckCoupled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument);
static f32 Condition_HasAbility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_AlertRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data);
static f32 Condition_LocatorSetIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data);
static void *Condition_LocatorSetIsInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script);
static f32 Condition_MindControlled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static f32 Condition_GoopVehicle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *argument);
static f32 Condition_NotTaggableSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument);
static void *Condition_NotTaggableSetInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script);
static f32 Condition_OpponentInSpecialMove(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data);
static f32 Condition_IAmInSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data);
static f32 Condition_OpponentAngle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data);
static f32 Condition_OpponentIsAVehicle(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data);
static f32 Condition_NeutralInTriggerArea(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data);
static void *Condition_NeutralInTriggerAreaInit(AISYS_s *sys, char *name,
                                                AISCRIPT_s *script);
// GLOBAL: LEGOBATMAN 0x0093bb98
extern AIACTIONENTRY_s g_unk0093bb98[273];
// GLOBAL: LEGOBATMAN 0x0093b148
extern AICONDITIONENTRY_s g_unk0093b148[220];
struct SECURITYDOORTYPE_s {
  char *name; // 0x00
  u16 unk04;
  i16 anim0; // 0x06
  u16 unk08;
  i16 anim1;
  u16 unk0c;
  i16 anim2;
  u16 unk10;
  i16 anim3;
  u16 unk14;
  i16 anim4; // 0x16
  u16 unk18;
  u16 unk1a;
  f32 unk1c[3];
  f32 unk28[3];
  f32 hold[3]; // 0x34
  i32 unk40;
  u32 type_flags;    // 0x44
  char *sfx_name[2]; // 0x48
  u16 unk50;
  i16 anim5;     // 0x52
  f32 offset[3]; // 0x54
  u16 unk60;
  u16 unk62;
  void *callback;  // 0x64
  void *callback2; // 0x68
  i32 unk6c;
  f32 unk70[4];
  u16 sfx[2]; // 0x80
  f32 unk84;
  f32 unk88;
};
struct Unk433910Obj;
struct Unk433b50Obj;
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags);
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position);
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position);
// The last entry ends the table.
// GLOBAL: LEGOBATMAN 0x00937be0
SECURITYDOORTYPE_s g_unk00937be0[3] = {
    {"NoDoor",
     1,
     56,
     65535,
     58,
     65535,
     57,
     65535,
     -1,
     65535,
     -1,
     65535,
     0,
     {0.15f, 0.0f, 0.05f},
     {0.0f, 0.0f, 0.0f},
     {0.0f, -0.2f, 0.1f},
     0,
     0,
     {"Umbrella_Open", "Umbrella_Close"},
     65535,
     -1,
     {0.0f, 0.0f, 0.0f},
     65535,
     0,
     Unk_00433910,
     FUN_00433970,
     0,
     {0.0f, 0.0f, 0.0f, 0.0f},
     0,
     0,
     0.0f,
     0.0f},
    {"LoveHearts",
     1,
     56,
     65535,
     59,
     65535,
     60,
     65535,
     -1,
     65535,
     -1,
     65535,
     0,
     {0.15f, 0.0f, 0.05f},
     {0.0f, 0.0f, 0.0f},
     {0.0f, -0.2f, 0.1f},
     0,
     0,
     {"Umbrella_Open", "Umbrella_Close"},
     65535,
     -1,
     {0.0f, 0.0f, 0.0f},
     65535,
     0,
     0,
     FUN_00433b50,
     0,
     {0.0f, 0.0f, 0.0f, 0.0f},
     0,
     0,
     0.0f,
     0.0f},
    {0},
};
// GLOBAL: LEGOBATMAN 0x00ad6948
extern void *g_unk00ad6948;
// GLOBAL: LEGOBATMAN 0x00ad694c
extern i32 (*g_unk00ad694c)(i32 type, char *name);
extern f32 default_path_heighttol;
extern u8 AiLoadActivationDifficulty;
// GLOBAL: LEGOBATMAN 0x00ad52cc
extern u8 AiLoadMinimumRespawnCount;
// GLOBAL: LEGOBATMAN 0x00ad52cd
extern u8 AiLoadMaximumRespawnCount;
extern f32 AiLoadMinimumRespawnTime;
extern f32 AiLoadMaximumRespawnTime;
extern i32 g_unkac74ec;
void RegisterAIScriptActions(AIACTIONENTRY_s *);
void FUN_006a1940(AICONDITIONENTRY_s *);
void FUN_006a6130(u8 (*v)(char *name));
void FUN_006a6140(void *);
void FUN_006a6150(void *);
void FUN_006a6160(void *);
void FUN_006a6170(void *);
void FUN_006a6180(void *);
void FUN_006a6190(void *);
void FUN_006a61b0(void *);
void FUN_006a61c0(void *);
void FUN_006a61d0(void *);
void FUN_006a61e0(void *);
void FUN_006a61f0(void *);
void FUN_006a6200(void *);
void FUN_006a6230(void *);
void FUN_006a6240(void *);
void FUN_006a6250(void *);
void FUN_006a6260(void *);
void FUN_006a6270(void *);
void FUN_006a6280(void *);
void FUN_006a6290(void *);
void SetUnk00ad695c(i32);
void SetUnk00ad6960(i32);
extern "C" void SetScriptErrorLevel(u32);
void SecurityDoorType_SetTable(SECURITYDOORTYPE_s *);

// FUNCTION: LEGOBATMAN 0x00447d00
void FUN_00447d00() {
  RegisterAIScriptActions(g_unk0093bb98);
  FUN_006a1940(g_unk0093b148);
  FUN_006a6130((u8 (*)(char *))FindStoryCharByName);
  FUN_006a6140((void *)SpecialRouteCharacterTypeID);
  FUN_006a6150((void *)FUN_00446fd0);
  FUN_006a6160((void *)FUN_00447020);
  FUN_006a6170((void *)LevelCharacterGlobalID);
  FUN_006a6180((void *)FUN_004472a0);
  FUN_006a6190((void *)FUN_00447300);
  FUN_006a61b0((void *)FUN_00447330);
  FUN_006a61c0((void *)FUN_0041e3e0);
  FUN_006a61d0((void *)GetCharacterGoalSpeed);
  FUN_006a6260((void *)FUN_004474a0);
  FUN_006a6270((void *)FUN_004474d0);
  FUN_006a6280((void *)FUN_00447500);
  FUN_006a6290((void *)FUN_00447530);
  FUN_006a6200((void *)FUN_00447850);
  FUN_006a6230((void *)GameAIActionParseSpeed);
  FUN_006a6240((void *)FUN_00447990);
  FUN_006a6250((void *)AIBigJumpToDestination);
  FUN_006a61e0((void *)GameFindAlternativeSpecialObject);
  FUN_006a61f0((void *)FUN_00447c70);
  SetUnk00ad695c((i32)GetNamedAPIObject);
  SetUnk00ad6960((i32)FUN_00447740);
  if (g_unk00962144 != 0) {
    g_unk00ad6948 = (void *)FUN_00447180;
    (*(void **)&g_unk00ad694c) = (void *)FindCharItemByName;
  }
  default_path_heighttol = 0.2f;
  AiLoadActivationDifficulty = 1;
  AiLoadMinimumRespawnCount = 0;
  AiLoadMinimumRespawnTime = 0.0f;
  AiLoadMaximumRespawnCount = 0;
  AiLoadMaximumRespawnTime = 0.0f;
  SetScriptErrorLevel(1);
  g_unkac74ec = 0;
  Batman_GameAISysInit();
  SecurityDoorType_SetTable(g_unk00937be0);
}

// FUNCTION: LEGOBATMAN 0x00447ec0
void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c) {
  o->f15d4 = 0.0f;
  o->f418 = a;
  o->b15ca = c;
  o->b15cb = 0;
  o->f15d8 = b;
}

// FUNCTION: LEGOBATMAN 0x00447f00
void UnkAIReset(UnkAIResetView *o) {
  o->f15d4 = 1.0f;
  o->f418 = 0;
  o->b15ca = 0;
  o->b15cb = 0;
  o->f15d8 = 0;
}

struct NuListHdrView;
struct NuListLnkView;
extern "C" void NuListAppend(NuListHdrView *list, NuListLnkView *node);
extern "C" void NuListRemove(NuListHdrView *list, NuListLnkView *node);

struct Unk447f30Slot {
  NULISTLNK links; // 0x0
  u8 pad8[0xa8 - 0x8];
};
struct Unk447f30View {
  i32 capacity;               // 0x0
  Unk447f30Slot *controllers; // 0x4
  NULISTHDR available;        // 0x8
  NULISTHDR active;           // 0x10
};

// FUNCTION: LEGOBATMAN 0x00447f30
void AIPathCnxControlSysReset(struct ai_control_system_s *sys) {
  Unk447f30View *system = (Unk447f30View *)sys;
  i32 index;
  if (system == NULL) {
    return;
  }
  memset(&system->available, 0, sizeof(system->available));
  memset(&system->active, 0, sizeof(system->active));
  memset(system->controllers, 0, (u32)system->capacity * sizeof(Unk447f30Slot));
  for (index = 0; index < system->capacity; ++index) {
    NuListAppend((NuListHdrView *)&system->available,
                 (NuListLnkView *)&system->controllers[index].links);
  }
}

struct Ai447fb0PathSys {
  u8 count;
  u8 pad1[3];
  void **paths; // 0x4
};
struct Ai447fb0Ai {
  u8 pad0[0x21c];
  Ai447fb0PathSys *path_sys; // 0x21c
  u8 pad220[0x16a0 - 0x220];
  nugscn_s *scene; // 0x16a0 (only read through the 0x16a0 offset)
};
struct Ai447fb0System {
  u8 pad0[8];
  NULISTHDR available; // 0x8
  NULISTHDR active;    // 0x10
};
struct Ai447fb0Controller {
  NULISTLNK links;  // 0x0
  void *connection; // 0x8
  union {
    void *target; // 0xc
    f32 xz_range;
    nuhspecial_s special;
    i32 fake_animation_id;
  };
  i32 gizmo_output; // 0x18
  u32 on_flags;     // 0x1c
  u32 off_flags;    // 0x20
  u8 pad24[0xa4 - 0x24];
  u8 target_type; // 0xa4
  u8 path_index;  // 0xa5
  union {
    struct {
      u16 direction : 1; // 0xa6
      u16 flags_rest : 15;
    };
    u16 flags_word; // 0xa6
  };
};
struct cutsys_s;
struct Unk005cab70Obj;
struct GIZDIG_s;
struct AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path,
                                         char *from_name, char *to_name,
                                         i32 *direction);
void *CutScene_FindInst(cutsys_s *system, char *name);
char *FUN_005cab70(Unk005cab70Obj *obj, const char *name);
GIZDIG_s *GizDigs_FindDig(WORLDINFO_s *world, char *name);
struct FLOWBOX *FlowBoxFindByName(struct GIZFLOW *system, char *name);
int NuSpecialExistsFn(nuhspecial_s *sp);
// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00962ab0
extern i32 zipup_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x0095fc30
extern i32 grapple_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x00447fb0
Ai447fb0Controller *FUN_00447fb0(Ai447fb0System *system, Ai447fb0Ai *ai,
                                 void *path, char *from, char *to,
                                 i32 target_type, char *target_name,
                                 i32 fake_animation_id, i32 gizmo_output) {
  nuhspecial_s special;
  Ai447fb0Controller *controller = NULL;
  void *target = NULL;
  void *connection;
  void *gizmo;
  i32 direction;
  u8 index;

  memset(&special, 0, sizeof(special));
  if (system != NULL && from != NULL && to != NULL) {
    connection = AIPAthFindPathCnx((AISYS_s *)ai, (struct AIPATH_s *)path, from,
                                   to, &direction);
    if (connection != NULL) {
      switch (target_type) {
      case 0:
        if (target_name != NULL) {
          NuSpecialFind(*(nugscn_s **)((char *)ai + 0x16a0), &special,
                        target_name, 1);
        }
        break;
      case 1:
        target =
            CutScene_FindInst((cutsys_s *)WORLD->cutscene_sys, target_name);
        break;
      case 2:
        target = FUN_005cab70((Unk005cab70Obj *)WORLD, target_name);
        break;
      case 11:
        target = GizDigs_FindDig(WORLD, target_name);
        break;
      case 3:
        target = GizmoFindByName(WORLD->gizmoSys2b0c, -1, target_name);
        break;
      case 4:
        gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 5:
        if (fake_animation_id < 0 || fake_animation_id >= 1) {
          return NULL;
        }
        break;
      case 6:
        target = (void *)FlowBoxFindByName((struct GIZFLOW *)WORLD->p2b10,
                                           target_name);
        break;
      case 7:
        gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, force_gizmotype_id,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 8:
        gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, obstacle_gizmotype_id,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 9:
        gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, zipup_gizmotype_id,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      case 10:
        gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, grapple_gizmotype_id,
                                target_name);
        if (gizmo != NULL) {
          target = *(void **)gizmo;
        }
        break;
      }
    }
    if (target != NULL || NuSpecialExistsFn(&special) != 0 ||
        target_type == 5 || target_type == 12) {
      controller = (Ai447fb0Controller *)NuListGetHead(&system->available);
      if (controller != NULL) {
        NuListRemove((NuListHdrView *)&system->available,
                     (NuListLnkView *)controller);
        NuListAppend((NuListHdrView *)&system->active,
                     (NuListLnkView *)controller);
        for (index = 0; index < ai->path_sys->count; ++index) {
          if (ai->path_sys->paths[index] == path) {
            controller->path_index = index;
            break;
          }
        }
        controller->connection = connection;
        controller->direction = direction;
        controller->gizmo_output = gizmo_output;
        if (target != NULL) {
          controller->target = target;
        } else if (NuSpecialExistsFn(&special) != 0) {
          controller->special = special;
        } else {
          controller->fake_animation_id = fake_animation_id;
        }
        controller->target_type = (u8)target_type;
      }
    }
  }
  return controller;
}

// FUNCTION: LEGOBATMAN 0x00448390
void FUN_00448390(char *owner, char *node) {
  if (owner != NULL && node != NULL) {
    NuListRemove((NuListHdrView *)(owner + 0x10), (NuListLnkView *)node);
    memset(node, 0, 0xa8);
    NuListAppend((NuListHdrView *)(owner + 8), (NuListLnkView *)node);
  }
}

struct Unk4483e0Special {
  u8 pad0[0x54];
  void **anims;
  void *p58;
};
struct Unk4483e0Anim {
  u8 pad0[0x5c];
  u16 index;
};
struct nuhspecial_s;
struct nuinstanim_s;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
extern "C" float NuAnimEndFrameOld(void *animation_data);
extern float g_unk009c5b50[1];

// FUNCTION: LEGOBATMAN 0x004483e0
void FUN_004483e0(char *o, i32 first, i32 last) {
  if (o == NULL) {
    return;
  }
  i32 n = 1;
  switch (*(u8 *)(o + 0xa4)) {
  case 2:
  case 3:
  case 4:
  case 6:
  case 11:
    return;
  case 7:
  case 8:
  case 9:
  case 10:
    break;
  case 0: {
    Unk4483e0Special **sp = (Unk4483e0Special **)(o + 0xc);
    Unk4483e0Anim *anim =
        (Unk4483e0Anim *)NuSpecialGetInstAnim((nuhspecial_s *)sp);
    if (anim != NULL) {
      void *data = (*sp)->anims[anim->index];
      if (data != NULL) {
        n = (i32)NuAnimEndFrameOld(data);
        if (n > 0x400) {
          n = 0x400;
        }
      }
    }
    break;
  }
  case 1:
    n = (i32) * (float *)((char *)(*(Unk4483e0Special **)(o + 0xc))->p58 + 8);
    if (n > 0x400) {
      n = 0x400;
    }
    break;
  case 5:
    n = (i32)g_unk009c5b50[*(i32 *)(o + 0xc)];
    if (n > 0x400) {
      n = 0x400;
    }
    break;
  }
  if (first == -1) {
    first = n;
  } else if (first == -2) {
    first = n - 1;
  }
  if (last == -1) {
    last = n;
  } else if (last == -2) {
    last = n - 1;
  }
  if (first < 1) {
    first = 1;
  }
  if (last > n) {
    last = n;
  }
  last--;
  for (i32 i = first - 1; i <= last; i++) {
    ((u32 *)(o + 0x24))[i / 32] |= 1 << (i % 32);
  }
}

struct Ai448540Connection {
  u32 traversal_flags[2]; // 0x0
  u8 pad8[0x16 - 8];
  u8 open; // 0x16
  u8 pad17[0x1c - 0x17];
  f32 level; // 0x1c
};
struct Ai448540Controller {
  NULISTLNK links;                // 0x0
  Ai448540Connection *connection; // 0x8
  union {
    void *target; // 0xc
    u8 *target_bytes;
    Unk4483e0Special *special;
    i32 fake_animation_id;
    f32 level;
  };
  u8 pad10[0x18 - 0x10];
  i32 gizmo_output;  // 0x18
  u32 on_flags;      // 0x1c
  u32 off_flags;     // 0x20
  i32 on_frames[32]; // 0x24
  u8 target_type;    // 0xa4
  u8 path_index;     // 0xa5
  u16 flags_word;    // 0xa6
};
struct Ai448540Scene {
  u8 pad0[8];
  f32 duration; // 0x8
};
struct Ai448540Cutscene {
  u8 pad0[0x58];
  Ai448540Scene *scene; // 0x58
  u8 pad5c[0x90 - 0x5c];
  f32 current_frame; // 0x90
};
struct Ai448540Instance {
  u8 pad0[0x4c];
  f32 ltime; // 0x4c
  u8 pad50[0x5c - 0x50];
  u16 index; // 0x5c
};
struct Ai448540Obstacle {
  u8 pad0[0x34];
  i32 *anim_set; // 0x34, state at 0x18
};
struct GIZMOSYS_s;
struct GIZMO_s;
struct Giz004875b0;
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
i32 GizForce_Complete(GIZFORCE_s *force);
extern "C++" i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
extern float g_unk009c5fe0[1];

// Updates which path connections the controllers have opened (saga-pc
// AIPathCnxControlSysUpdate).
// FUNCTION: LEGOBATMAN 0x00448540
void FUN_00448540(Ai447fb0System *system) {
  Ai448540Controller *controller;
  i32 end;
  i32 frame;
  Ai448540Instance *animation;
  Ai448540Cutscene *cut;
  i32 active;
  u16 flags;
  if (system == NULL) {
    return;
  }
  controller = (Ai448540Controller *)NuListGetHead(&system->active);
  while (controller != NULL) {
    controller->flags_word &= (u16)~0x20u;
    active = 1;
    switch (controller->target_type) {
    case 0: {
      if ((controller->flags_word & 4) != 0 &&
          NuSpecialGetVisibilityFn((nuhspecial_s *)&controller->target) == 0) {
        active = 0;
        break;
      }
      Unk4483e0Special **sp = &controller->special;
      animation = (Ai448540Instance *)NuSpecialGetInstAnim((nuhspecial_s *)sp);
      if (animation != NULL && (*sp)->anims[animation->index] != NULL) {
        void *data = (*sp)->anims[animation->index];
        end = (i32)NuAnimEndFrameOld(data);
        if (end > 1024) {
          end = 1024;
        }
        frame = (i32)animation->ltime;
        if (frame < 1) {
          frame = 1;
        } else if (frame > end) {
          frame = end;
        }
      } else {
        frame = 1;
      }
      --frame;
      active = controller->on_frames[frame / 32] & (1 << (frame % 32));
      break;
    }
    case 1:
      cut = (Ai448540Cutscene *)controller->target;
      end = (i32)cut->scene->duration;
      if (end > 1024) {
        end = 1024;
      }
      frame = (i32)cut->current_frame;
      if (frame < 1) {
        frame = 1;
      } else if (frame > end) {
        frame = end;
      }
      --frame;
      active = controller->on_frames[frame / 32] & (1 << (frame % 32));
      break;
    case 2:
      if (controller->target_bytes[0x71] != 2) {
        active = 0;
      }
      break;
    case 11:
      if (*(u16 *)(controller->target_bytes + 0x70) != 1) {
        active = 0;
      }
      break;
    case 3:
      if (GizmoGetOutput((GIZMOSYS_s *)WORLD->gizmoSys2b0c,
                         (GIZMO_s *)controller->target,
                         controller->gizmo_output, 1) == 0) {
        active = 0;
      }
      break;
    case 4:
      if ((controller->target_bytes[0xa8] & 8) != 0) {
        if ((*(u32 *)(controller->target_bytes + 0xa0) & 0x20000000) != 0) {
          active = 0;
        } else {
          active = 1;
        }
      } else if ((controller->target_bytes[0xa0] & 1) != 0) {
        active = 0;
      } else {
        active = 1;
      }
      break;
    case 6:
      if ((controller->target_bytes[0xa] & 2) == 0) {
        active = 0;
      }
      break;
    case 5:
      end = (i32)g_unk009c5b50[controller->fake_animation_id];
      if (end > 1024) {
        end = 1024;
      }
      frame = (i32)g_unk009c5fe0[controller->fake_animation_id];
      if (frame < 1) {
        frame = 1;
      } else if (frame > end) {
        frame = end;
      }
      --frame;
      active = controller->on_frames[frame / 32] & (1 << (frame % 32));
      break;
    case 7:
      if (GizForce_Complete((GIZFORCE_s *)controller->target) == 0) {
        active = 0;
      }
      break;
    case 8:
      if (((Ai448540Obstacle *)controller->target)->anim_set[6] != 2) {
        active = 0;
      }
      break;
    case 9: {
      u16 zipup_flags = *(u16 *)(controller->target_bytes + 0xe8);
      if ((zipup_flags & 0x40) == 0 || (zipup_flags & 0x80) == 0) {
        active = 0;
      }
      break;
    }
    case 10: {
      u16 state = *(u16 *)(controller->target_bytes + 0x1e);
      if ((state & 1) == 0 || (state & 2) == 0) {
        active = 0;
      }
      break;
    }
    case 12:
      if (!(controller->connection->level < controller->level)) {
        active = 0;
      }
      break;
    }
    if (active != 0) {
      controller->flags_word |= 0x20;
      controller->connection->open = (u8)((controller->flags_word >> 3) & 1);
      controller->connection->traversal_flags[controller->flags_word & 1] &=
          ~controller->off_flags;
      controller->connection->traversal_flags[controller->flags_word & 1] |=
          controller->on_flags;
      flags = controller->flags_word;
      if ((flags & 2) != 0) {
        controller->connection->traversal_flags[(u8)~flags & 1] &=
            ~controller->off_flags;
        controller->connection
            ->traversal_flags[(u8)~controller->flags_word & 1] |=
            controller->on_flags;
      }
    } else {
      controller->connection->open = (u8)((controller->flags_word >> 4) & 1);
      controller->connection->traversal_flags[controller->flags_word & 1] &=
          ~controller->on_flags;
      controller->connection->traversal_flags[controller->flags_word & 1] |=
          controller->off_flags;
      flags = controller->flags_word;
      if ((flags & 2) != 0) {
        controller->connection->traversal_flags[(u8)~flags & 1] &=
            ~controller->on_flags;
        controller->connection
            ->traversal_flags[(u8)~controller->flags_word & 1] |=
            controller->off_flags;
      }
    }
    controller = (Ai448540Controller *)NuListGetNext(&system->active,
                                                     &controller->links);
  }
}

// TCS layout, from saga-pc nu2api/nucore/nulist.h
typedef struct ai_control_slot_s { // size 0xa8
  NULISTLNK links;                 // 0x00
  u8 unknown_08[0xa0];             // 0x08
} AI_CONTROL_SLOT;

// TCS layout, from saga-pc legoapi/ai/core/gameai.h
typedef struct ai_control_system_s { // size 0x18
  i32 capacity;                      // 0x00
  AI_CONTROL_SLOT *controllers;      // 0x04
  NULISTHDR available;               // 0x08
  NULISTHDR active;                  // 0x10
} AI_CONTROL_SYSTEM;

void AIPathCnxControlSysReset(struct ai_control_system_s *sys);

struct Unk449f70Inner {
  char pad0[0x13c];
  u8 f13c;
  char pad13d[0x1d8 - 0x13d];
  u16 f1d8;
};

struct Unk449f70Mid {
  char pad0[0x24];
  Unk449f70Inner *inner;
};

struct Unk449f70Obj {
  char pad0[0x54];
  Unk449f70Mid *mid;
  char pad58[0x1f8 - 0x58];
  u32 f1f8;
  u8 f1fc;
  char pad1fd[0x3c8 - 0x1fd];
  u8 f3c8;
  char pad3c9[0x1648 - 0x3c9];
};

// GLOBAL: LEGOBATMAN 0x009364a4
extern i16 id_DRAGBOMBGROUND;
// GLOBAL: LEGOBATMAN 0x009364a8
extern i16 id_DRAGBOMBAIR;
// GLOBAL: LEGOBATMAN 0x009364ac
extern i16 id_DRAGBOMBWATER;
// GLOBAL: LEGOBATMAN 0x00ab3790
extern nuvec_s plr_lastpos;

// GLOBAL: LEGOBATMAN 0x00963654
extern i32 Door_NextSock;
extern "C++" i32 Arcade_GetMode(u32 *flags);
// GLOBAL: LEGOBATMAN 0x009cac1c
extern i32 g_unk009cac1c;
// GLOBAL: LEGOBATMAN 0x009364b0
extern i16 id_DRAGBOMBBONUS;
// GLOBAL: LEGOBATMAN 0x009364b4
extern i16 id_DRAGBOMBBONUS2;
// GLOBAL: LEGOBATMAN 0x009693f0
extern i32 complexsockposition_forcesock;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;

extern "C++" GameObject_s *FUN_0042d1c0(u32 idx, void *arg);
void InitPlayerAI(GameObject_s *object_);
extern "C++" void FUN_005f52c0(GameObject_s *obj, i32 current);
extern "C++" void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
extern "C++" void FUN_004b8eb0(GameObject_s *obj);
void FUN_004d9290(GameObject_s *o_);
extern "C++" int rtlDynamicAlloc(void);
extern "C++" i32 rtlDynamicSetType(i32 id, i32 type);
extern "C++" i32 rtlDynamicEnable(i32 id, i32 enabled);
extern "C++" void AISysCharacterSetPath(AIPACKET_s *packet, AIPATH_s *path);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              AIPACKET_s *packet, i32 checks, i32 ground);
extern "C++" void FUN_0063e260(void *c, void *b, void *a);
extern "C++" void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
extern "C++" void ResetRumble(struct RUMBLE_PACKET_RESOURCE *packet);
extern "C++" void AISysCharacterSetPathCnx(AIPACKET_s *packet, NUVEC *position,
                                           AIPATHCNX_s *connection,
                                           i32 direction);
extern "C++" void InitSplinePosition(struct SPLINEPOS_s *position,
                                     struct nugspline_s *spline, f32 distance,
                                     i32 looping);
extern "C++" void PointAlongSpline(struct nugspline_s *spline, f32 along,
                                   NUVEC *position, u16 *angle, u16 *pitch,
                                   i32 looping);
void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                           AISCRIPTPROCESS_s *processor, AICREATURE_s *creature,
                           char *script_name, char *start_state_name,
                           i32 can_use_default, AISCRIPT *script,
                           AISTATE *start_state);
extern "C++" void GetTopBot(GameObject_s *object);
extern "C++" void GameObjectDimensions(GameObject_s *object);
extern "C++" void GameObjectOrigin(GameObject_s *object);
extern "C++" void PortalGameObject(GameObject_s *object, i32 enabled,
                                   i32 update_room, i16 room,
                                   struct nugscn_s *scene);
extern "C++" void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);
extern "C++" struct PLAYERITEM_s *
PlayerItems_AddItem(GameObject_s *obj, struct PLAYERITEMTYPE_s *type,
                    struct GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                    i32 def, f32 f);

struct GetNamedAICreature_s {
  char name[0xa8];
};

struct GetNamedAISys_s {
  u8 pad0[0x224];
  GetNamedAICreature_s *creatures; // 0x224
};

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

extern "C" int sprintf(char *buf, const char *fmt, ...);

static __forceinline GameObject_s *
FindNamedCreatureObject(GetNamedAISys_s *system, char *name) {
  if (system != NULL) {
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index) {
      if ((Obj[index].flags1fc & 1) == 0)
        continue;

      if ((Obj[index].flags1f8 & 0x400) != 0 && Obj[index].b3c8 != 0xff) {
        GetNamedAICreature_s *creature = &system->creatures[Obj[index].b3c8];
        if (creature != NULL && NuStrICmp(creature->name, name) == 0)
          return &Obj[index];
      }
      if (NuStrICmp(Obj[index].p54->file, name) == 0)
        return &Obj[index];
    }
  }
  return NULL;
}

static __forceinline GameObject_s *FindNamedPlayerObject(char *name) {
  if (NuStrICmp(name, "player") == 0)
    return player;
  if (NuStrICmp(name, "player_2") == 0)
    return player == Player[0] ? Player[1] : Player[0];
  for (i32 index = 0; index < 8; ++index) {
    if (Player[index] == NULL)
      continue;
    char player_name[64];
    sprintf(player_name, "Player%d", index);
    if (NuStrICmp(player_name, name) == 0)
      return Player[index];
  }
  return NULL;
}

// from saga gameapi/ai/aisys/aisys.cpp
// FUNCTION: LEGOBATMAN 0x00447560
static GameObject_s *GetNamedAPIObject(AISYS_s *sys, char *name) {
  GameObject_s *obj = FindNamedCreatureObject((GetNamedAISys_s *)sys, name);
  if (obj != NULL)
    return obj;
  obj = FindNamedPlayerObject(name);
  if (obj != NULL)
    return obj;
  return NULL;
}

struct LevelScriptView {
  u8 pad0[8];
  char *name; // 0x8
};
struct LevelScriptProcessView_s {
  char name[0x10];         // 0x00
  u8 processor[4];         // 0x10, AISCRIPTPROCESS
  LevelScriptView *script; // 0x14
  u8 pad18[0xb4 - 0x18];
  char *trigger_area; // 0xb4
  char *locator;      // 0xb8
  char *locator_set;  // 0xbc
  u8 padc0[0xdc - 0xc0];
};

// WORLDINFO_s+0x2c00 entry.
struct LEVELSCRIPTPROCESS_s {
  char name[0x10]; // 0x00
  union {
    AISCRIPTPROCESS_s processor; // 0x10
    u8 pad10[0xcc];
  };
};

i32 AISysSetLevelPath(AISYS_s *sys, const char *name);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a,
                       i32 b);
void AIScriptProcessorInit(AISYS_s *sys, AIPACKET_s *ai,
                           AISCRIPTPROCESS_s *process, AICREATURE_s *a,
                           char *name, char *c, i32 d, AISCRIPT_s *script,
                           AISTATE_s *state);
void LevelScriptReStoreProgress(WORLDINFO_s *world,
                                LEVELSCRIPTPROCESS_s *process);
static void AiApplyMask(AISYS_s *sys);
void AIPathCnxControlSysReset(struct ai_control_system_s *sys);
void AIPathCnxHelperSysReset(WORLDINFO_s *ctx, struct Unk5e2130Buf *b);
void InitAICreatures(AISYS_s *sys);
void ResetAICreatures(AISYS_s *sys);
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, struct GIZFLOW_s *giz_flow,
                       WORLDINFO_s *world);

// GLOBAL: LEGOBATMAN 0x0093b104
extern i32 g_unk0093b104;
// GLOBAL: LEGOBATMAN 0x0093b108
extern i32 g_unk0093b108;

// AIProcessor gizmo callbacks (RegisterGizmo 0x449e50, prefix "ai_"): one
// gizmo per level script processor.

typedef struct AIPROCESSORGIZMO_s {
  u8 pad0[0x60];
  u32 b0 : 1;
  u32 disabled : 1; // 0x60 bit 1
} AIPROCESSORGIZMO;

// GLOBAL: LEGOBATMAN 0x0093b0a8
extern char AIProcessor_OutputName[84];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

struct PathPosBlk4 {
  u32 a;
};
struct PathPosBlk8 {
  PathPosBlk4 a, b;
};
struct PathPosBlk16 {
  PathPosBlk8 a, b;
};
struct PathPosBlk32 {
  PathPosBlk16 a, b;
};
struct PathPosBlk64 {
  PathPosBlk32 a, b;
};
struct PathPosBlk128 {
  PathPosBlk64 a, b;
};
struct PathPosBlk256 {
  PathPosBlk128 a, b;
};
struct PathPosObject {
  u32 pad0;
  void *ai; // 0x04
  PathPosBlk64 pad8;
  PathPosBlk16 pad48;
  PathPosBlk4 pad58;
  nuvec_s position; // 0x5c
  PathPosBlk256 pad68;
  PathPosBlk256 pad168;
  PathPosBlk16 pad268;
  PathPosBlk8 pad278;
};

struct PathPosPacket {
  u8 pad0[0x14c];
  nuvec_s terrain_origin;     // 0x14c
  u8 path_info[0x1c];         // 0x158
  nuvec_s last_path_position; // 0x174
  u8 pad180[0x2a0 - 0x180];
};

// FUNCTION: LEGOBATMAN 0x00449a10
void AISysGetPathPos2(AISYS_s *system, nuvec_s *position, AIPATHINFO_s *info,
                      nuvec_s *path_position, AIPATH_s *path, i32 a) {
  void *path_info = (void *)info;
  if (system != NULL && position != NULL && path_info != NULL) {
    PathPosPacket packet;
    PathPosObject object;
    memset(&object, 0, sizeof(object));
    memset(&packet, 0, sizeof(packet));
    object.ai = &packet;
    object.position = *position;
    packet.terrain_origin = *position;
    if (path != NULL) {
      AISysCharacterSetPath((AIPACKET_s *)&packet, path);
    }
    AISysGetCharacterPathPos(system, (GameObject_s *)&object,
                             (AIPACKET_s *)&packet, 0xff, 1);
    memcpy(path_info, packet.path_info, 0x1c);
    if (path_position != NULL) {
      *path_position = packet.last_path_position;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00449ba0
static i32 AIProcessor_GetMaxGizmos(void *world) { return 0x20; }

// FUNCTION: LEGOBATMAN 0x00449bb0
static void AIProcessor_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id,
                                  void *world_ptr, void *unused) {
  i32 i;
  LevelScriptProcessView_s *item =
      (LevelScriptProcessView_s *)((WORLDINFO_s *)world_ptr)->processors;
  if (item == NULL) {
    return;
  }
  for (i = 0; i < ((WORLDINFO_s *)world_ptr)->processor_count; ++i) {
    AddGizmo(gizmo_sys, type_id, NULL, &item[i]);
  }
}

// GLOBAL: LEGOBATMAN 0x009c6118
static char g_unk009c6118[0x10];

// FUNCTION: LEGOBATMAN 0x00449c10
static char *AIProcessor_GetGizmoName(GIZMO_s *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL) {
    return NULL;
  }
  LevelScriptProcessView_s *process = (LevelScriptProcessView_s *)gizmo->object;
  if (NuStrLen(process->name) != 0) {
    return process->name;
  }
  if (process->script != NULL && process->script->name != NULL) {
    NuStrNCpy(g_unk009c6118, process->script->name, sizeof(g_unk009c6118));
  } else {
    NuStrCpy(g_unk009c6118, "");
  }
  i8 length = (i8)NuStrLen(g_unk009c6118);
  if (process->locator_set != NULL) {
    length += (i8)NuStrLen("()");
    length += (i8)NuStrLen(process->locator_set);
    if (length < 16) {
      NuStrCat(g_unk009c6118, "(");
      NuStrCat(g_unk009c6118, process->locator_set);
      NuStrCat(g_unk009c6118, ")");
    }
  } else if (process->locator != NULL) {
    length += (i8)NuStrLen("()");
    length += (i8)NuStrLen(process->locator);
    if (length < 16) {
      NuStrCat(g_unk009c6118, "(");
      NuStrCat(g_unk009c6118, process->locator);
      NuStrCat(g_unk009c6118, ")");
    }
  } else if (process->trigger_area != NULL) {
    length += (i8)NuStrLen("()");
    length += (i8)NuStrLen(process->trigger_area);
    if (length < 16) {
      NuStrCat(g_unk009c6118, "(");
      NuStrCat(g_unk009c6118, process->trigger_area);
      NuStrCat(g_unk009c6118, ")");
    }
  }
  return g_unk009c6118;
}

// FUNCTION: LEGOBATMAN 0x00449dd0
static i32 AIProcessor_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL)
    return !((AIPROCESSORGIZMO *)gizmo->object)->disabled;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00449e00
static i32 AIProcessor_GetNumOutputs(GIZMO_s *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00449e10
char *AIProcessor_GetOutputName(GIZMO_s *gizmo, i32 output) {
  return AIProcessor_OutputName;
}

// FUNCTION: LEGOBATMAN 0x00449e20
void AIProcessor_Activate(GIZMO_s *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL)
    ((AIPROCESSORGIZMO *)gizmo->object)->disabled = active == 0;
}

// FUNCTION: LEGOBATMAN 0x00449e50
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009c6130
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.progress_size = 0;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = NULL;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  addtype.name = "AIProcessor";
  addtype.prefix = "ai_";
  addtype.fns.get_max_gizmos_fn = AIProcessor_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = AIProcessor_AddGizmos;
  addtype.fns.get_gizmo_name_fn = AIProcessor_GetGizmoName;
  addtype.fns.get_output_fn = AIProcessor_GetOutput;
  addtype.fns.get_output_name_fn = AIProcessor_GetOutputName;
  addtype.fns.get_num_outputs_fn = AIProcessor_GetNumOutputs;
  addtype.fns.activate_fn = AIProcessor_Activate;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x00449f70
i32 FUN_00449f70() {
  i32 sum = 0;
  Unk449f70Obj *o = (Unk449f70Obj *)Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->f1fc & 1) && (o->f1f8 & 0x400) && o->f3c8 != 0xff &&
        (o->mid->inner->f13c & 0x40) == 0) {
      sum += o->mid->inner->f1d8;
    }
  }
  return sum;
}

// Local views for GameAIProcess (offsets from the disassembly).
struct GameAIPad {
  void *bound_pad;     // 0x0
  u32 buttons_held;    // 0x4
  u32 buttons_pressed; // 0x8
  i32 left_held;       // 0xc
  i32 left_pressed;    // 0x10
  i32 left_previous;   // 0x14
  i32 right_held;      // 0x18
  i32 right_pressed;   // 0x1c
  i32 right_previous;  // 0x20
  u8 pad24[4];
  f32 input_magnitude; // 0x28
  u8 pad2c[0x5a - 0x2c];
  u8 runtime_flags; // 0x5a
};
struct GameAICharacter {
  u8 pad0[0xa8];
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  u8 padb0[0x13c - 0xb0];
  u32 flags_13c; // 0x13c
  u8 pad140[0x148 - 0x140];
  u32 flags_148; // 0x148
  u32 flags_14c; // 0x14c
};
struct GameAICharacterData {
  u8 pad0[4];
  u32 model_flags; // 0x4
  u8 pad8[0x24 - 8];
  GameAICharacter *game_character; // 0x24
};
struct GameAIConnection {
  u32 traversal_flags[2];          // 0x0, per direction
  u32 original_traversal_flags[2]; // 0x8
  u8 pad10[4];
  u16 route_mask; // 0x14
};
struct GameAIObj;
struct GameAIPacket {
  u8 pad0[0xd4];
  GameAIObj *nearest_opponent;         // 0xd4
  f32 nearest_opponent_metric;         // 0xd8
  GameAIObj *pending_nearest_opponent; // 0xdc
  f32 pending_nearest_metric;          // 0xe0
  GameAIObj *opponent;                 // 0xe4
  f32 opponent_metric;                 // 0xe8
  GameAIObj *pending_opponent;         // 0xec
  f32 pending_opponent_metric;         // 0xf0
  u8 padf4[0x108 - 0xf4];
  f32 movement_destination_y; // 0x108
  u8 pad10c[0x120 - 0x10c];
  f32 mover_height; // 0x120
  u8 pad124[0x139 - 0x124];
  u8 path_update_flag; // 0x139
  u8 pad13a[0x13c - 0x13a];
  u8 current_route; // 0x13c
  u8 next_route;    // 0x13d
  u8 pad13e[0x15c - 0x13e];
  GameAIConnection *connection; // 0x15c
  u8 direction;                 // 0x160
  u8 pad161[0x166 - 0x161];
  u8 path_flags; // 0x166
  u8 pad167[0x1b8 - 0x167];
  nuvec_s fallback_destination; // 0x1b8
  u8 pad1c4[0x1c8 - 0x1c4];
  f32 movement_parameter; // 0x1c8
  u8 pad1cc[0x1f0 - 0x1cc];
  u32 flags;            // 0x1f0
  u32 navigation_flags; // 0x1f4
  u8 pad1f8[0x1fc - 0x1f8];
  u32 capabilities; // 0x1fc
  u32 frame_state;  // 0x200
};
struct GameAIObj {
  GameAIObj *owner; // 0x0, the object itself
  GameAIPacket *ai; // 0x4
  u8 pad8[0x54 - 8];
  GameAICharacterData *character_data; // 0x54
  u8 pad58[2];
  u16 movement_facing_angle; // 0x5a
  nuvec_s position;          // 0x5c
  nuvec_s velocity;          // 0x68
  u8 pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  u8 pad98[0x1b4 - 0x98];
  nuvec_s last_safe_position; // 0x1b4
  u8 pad1c0[0x1d8 - 0x1c0];
  f32 respawn_timer; // 0x1d8
  u8 pad1dc[0x1f8 - 0x1dc];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x240 - 0x200];
  f32 ai_visibility_extension; // 0x240
  u8 pad244[0x246 - 0x244];
  u16 movement_angle; // 0x246
  u8 pad248[0x24a - 0x248];
  i16 supporting_platform_id; // 0x24a
  i8 player_index;            // 0x24c
  u8 ground_flags;            // 0x24d
  u8 pad24e[0x254 - 0x24e];
  u8 model_draw_result; // 0x254
  u8 pad255[2];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x25e - 0x25a];
  u16 collision_priority;          // 0x25e
  u16 resolved_collision_priority; // 0x260
  u8 pad262[0x270 - 0x262];
  u64 awareness; // 0x270
  u8 pad278[0x290 - 0x278];
  GameAIPacket ai_packet; // 0x290
  u8 pad494[0x9db - 0x494];
  i8 character_context; // 0x9db
  u8 pad9dc;
  i8 context_variant; // 0x9dd
  u8 pad9de[0x9ed - 0x9de];
  u8 tag_flags; // 0x9ed
  u8 pad9ee[0x10f0 - 0x9ee];
  nuvec_s camera_screen_position; // 0x10f0
  u8 pad10fc[0x112c - 0x10fc];
  GameAIPad *pad; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  char *item; // 0x1144
  u8 pad1148[0x1158 - 0x1148];
  void *takeover_source; // 0x1158
  u8 pad115c[0x1234 - 0x115c];
  f32 input_toggle_hold_time; // 0x1234
  u8 pad1238[0x1274 - 0x1238];
  f32 ai_hop_timer; // 0x1274
  u8 pad1278[0x127c - 0x1278];
  f32 timer_127c; // 0x127c
  u8 pad1280[0x130c - 0x1280];
  u32 flags_130c; // 0x130c
  u8 pad1310[0x131c - 0x1310];
  u8 jump_variant_state; // 0x131c
  u8 weapon_draw_state;  // 0x131d
  u8 pad131e[0x1364 - 0x131e];
  nuvec_s script_target_position;          // 0x1364
  nuvec_s previous_script_target_position; // 0x1370
  u8 pad137c[0x13b8 - 0x137c];
  GameAIObj *script_fire_target; // 0x13b8
  u8 pad13bc[0x13c4 - 0x13bc];
  void *context_target_position; // 0x13c4
  u8 pad13c8[0x13d0 - 0x13c8];
  u64 excluded_opponents; // 0x13d0
  void *alert_target;     // 0x13d8
  f32 alert_timer;        // 0x13dc
  u8 pad13e0[0x140c - 0x13e0];
  u32 flags_140c;       // 0x140c
  u32 flags_1410;       // 0x1410
  u32 flags_1414;       // 0x1414
  u32 flags_1418;       // 0x1418
  void *can_use_object; // 0x141c
  u8 use_action;        // 0x1420
  u8 use_action_frames; // 0x1421
  u8 pad1422[2];
  f32 use_action_parameter; // 0x1424
  u32 route_frame_state;    // 0x1428
  u8 pad142c[0x1544 - 0x142c];
  f32 invulnerable_timer; // 0x1544
  u8 pad1548[0x1574 - 0x1548];
  Ai445230Data *disguise; // 0x1574
  u8 pad1578[0x1592 - 0x1578];
  u8 route_start_index; // 0x1592
  u8 pad1593[0x15b0 - 0x1593];
  i16 id;                 // 0x15b0
  i16 route_character_id; // 0x15b2
  i16 route_item_index;   // 0x15b4
  u8 pad15b6[0x15be - 0x15b6];
  u8 ai_frame_event; // 0x15be
  u8 pad15bf[0x15cc - 0x15bf];
  u8 helper_retry_delay; // 0x15cc
  u8 route_search_index; // 0x15cd
  u8 pad15ce[0x15e8 - 0x15ce];
  GameAIObj *opponent; // 0x15e8
  u8 pad15ec[0x1604 - 0x15ec];
  f32 ai_elapsed_time; // 0x1604
  u8 pad1608[0x1628 - 0x1608];
  void *active_trigger_set; // 0x1628
  u8 pad162c[0x1648 - 0x162c];
};
struct GameAILevel {
  u8 pad0[0x64];
  u32 flags_64; // 0x64
  u8 pad68[0xde - 0x68];
  u8 raycast_step; // 0xde
};
struct GameAIWorld {
  u8 pad0[0x12c];
  GameAILevel *current_level; // 0x12c
  u8 pad130[0x138 - 0x130];
  struct APIDEBRISSYS_s *game_debris_sys; // 0x138
  u8 pad13c[0x29d0 - 0x13c];
  struct APIOBJECTSYS_s *object_sys; // 0x29d0
  u8 pad29d4[0x2bf8 - 0x29d4];
  AISYS_s *ai_sys; // 0x2bf8
  u8 pad2bfc[0x4788 - 0x2bfc];
  char *ai_trigger_set; // 0x4788
  u8 pad478c[0x47cc - 0x478c];
  struct GIZTURRETSYS_s *giz_turret_sys; // 0x47cc
};
#define GAME_AI_WORLD ((GameAIWorld *)WORLD)
#define GAME_AI_PLAYER(index) ((GameAIObj *)Player[index])
struct BoltTypeKw_s {
  u8 pad0[0x10];
  f32 speed;    // 0x10
  f32 lifetime; // 0x14
};
BoltTypeKw_s *BoltType_FindByID(i32 id, struct BTWorld_s *world);
i32 PlayerItems_GetSlotValue(GameObject_s *obj, i32 fallback);
i32 Unk_FindItemIndex(char *item);

i32 Unk_00499190();
void SetBallooningHeight(GameObject_s *p, f32 v);
void APIObjectLOSChecks(struct APIOBJECTSYS_s *system, i32 checks,
                        i32 source_count, APIOBJECT_s **sources,
                        i32 target_count, APIOBJECT_s **targets, f32 ray_step);
i32 AddGameDebris(struct APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target,
                        i32 priority, f32 weight, f32 a, f32 b);
void Player_ToggleCharacter(GameObject_s *object, i32 direction, i32 sound);
void GizTurrets_OpponentSelection(struct GIZTURRETSYS_s *system,
                                  i32 goody_count,
                                  struct TurretApiObject **goodies,
                                  i32 baddy_count,
                                  struct TurretApiObject **baddies);
void FUN_00409a20(char *sys);
void FUN_006a7440(AISYS_s *system, APIOBJECT_s *player_1,
                  APIOBJECT_s *player_2);
void FUN_006a8cb0(AISYS_s *system, i32 object_count, APIOBJECT_s **objects,
                  i32 *immovable, f32 delta_time);
void AISysFindRoute(struct AIRoutePacketView *packet);
void FUN_006bc240(AISYS_s *system, APIOBJECT_s *object, AIPACKET_s *packet,
                  i32 ground, f32 elapsed);
void AISysProcessCharacter(AISYS_s *system, APIOBJECT_s *object,
                           AIPACKET_s *packet, i32 ground, f32 elapsed,
                           i32 use_three_dimensions, i32 process_ai);
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x0093afa4
extern f32 draw_attention_distance;
// GLOBAL: LEGOBATMAN 0x0093afa8
static f32 GameAiPartyFollowSpacing = 0.2f;
// GLOBAL: LEGOBATMAN 0x0093afa0
extern f32 jump_stuck_time;
// GLOBAL: LEGOBATMAN 0x0093af90
extern i32 GameAiLosDivisor;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x0095f724
extern u32 g_unk0095f724; // start button
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728; // jump button
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c; // action button
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730; // special button
// GLOBAL: LEGOBATMAN 0x0095f73c
extern u32 g_unk0095f73c; // toggle-right pad bit
// GLOBAL: LEGOBATMAN 0x009c5fa8
extern f32 party_follow_offsets[8];
// GLOBAL: LEGOBATMAN 0x009c5fec
extern i32 ai_fighting;
// GLOBAL: LEGOBATMAN 0x009c5ff4
extern i32 WALKSTEALTH;
// GLOBAL: LEGOBATMAN 0x009c6008
extern f32 timetogetlos;
// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOBATMAN 0x009c6010
extern i32 active_neutral_count;
// GLOBAL: LEGOBATMAN 0x009c6014
extern i32 test_new_interaction;
// GLOBAL: LEGOBATMAN 0x009c6018
extern i32 debug_ignore_players;
// GLOBAL: LEGOBATMAN 0x00ad68e4
extern i32 active_goody_count;
// GLOBAL: LEGOBATMAN 0x00ad68e8
extern i32 active_baddy_count;
// GLOBAL: LEGOBATMAN 0x00ab080c
extern u32 LEGO_AIPATHCNX_WALLSHUFFLE; // wall shuffle
// GLOBAL: LEGOBATMAN 0x00ab0804
extern u32 LEGO_AIPATHCNX_UNK1000000;
// GLOBAL: LEGOBATMAN 0x00ab07fc
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1; // climb
// GLOBAL: LEGOBATMAN 0x00ab0808
extern u32 g_unk00ab0808;
// GLOBAL: LEGOBATMAN 0x00ab0810
extern u32 LEGO_AIPATHCNX_JUMP; // jump
// GLOBAL: LEGOBATMAN 0x00ab0814
extern u32 g_unk00ab0814; // glide
// GLOBAL: LEGOBATMAN 0x00ab0834
extern u32 LEGO_AIPATHCNX_UNK2000000; // don't toggle
// GLOBAL: LEGOBATMAN 0x00ab083c
extern u32 LEGO_AIPATHCNX_UNK8;
// GLOBAL: LEGOBATMAN 0x00936b74
extern i32 g_unk00936b74; // drop in teleport
// GLOBAL: LEGOBATMAN 0x00936b78
extern i32 g_unk00936b78; // teleport in all free play modes
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x00966620
extern i32 g_unk00966620;
extern i32 g_unk0096048c;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604e8
extern i32 g_unk009604e8;
// GLOBAL: LEGOBATMAN 0x00960578
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;
// GLOBAL: LEGOBATMAN 0x00961c18
extern i32 FireBoltCreatureMinikit;
// GLOBAL: LEGOBATMAN 0x00961c20
extern i32 FireBoltCreatureDefault;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00936454
extern i16 id_MRFREEZE;
// GLOBAL: LEGOBATMAN 0x00936440
extern u16 id_POISONIVY;

// AiPartyFlags with the test for the disguise area in front.
static __forceinline u32 GameAIBaddieFlags(Ai445230Data *const &data) {
  if (g_unk00936e34 != 0 && WORLD->area != NULL &&
      !(*(u32 *)((u8 *)WORLD->area + 0x7c) & 0x4000)) {
    return ~(data->f4 >> 2) & 1;
  }
  return data->f4 & 0x204;
}

void oneAtOnce_MaintainArray(void);

// Per frame AI update: works out whether the party is under cover, sorts every
// character into goodies, baddies and neutrals, runs their AI, and turns the
// result into pad input (saga-pc GameAIProcess).
// FUNCTION: LEGOBATMAN 0x00449ff0
void FUN_00449ff0(void) {
  i32 index;
  u16 angle;
  GameAIObj *object;
  f32 frame_time;
  f32 follow_offset;
  i32 all_under_cover;
  GameAIObj *neutral_objects[64];
  GameAIObj *interactive_objects[64];
  GameAIObj *goodies[64];
  GameAIObj *baddies[64];
  i32 neutral_count;
  i32 interactive_count;
  i32 goody_count;
  i32 baddy_count;
  GameAIObj **neutral_cursor;
  GameAIObj **goody_cursor;
  u64 awareness;
  nuvec_s direction;
  nuvec_s forward;
  u32 combat_flags;
  u32 saved_ai_flags;
  GameAIObj **interactive_cursor;
  GameAIObj **baddy_cursor;
  i32 ground_checks;
  u32 update_now;
  i32 defend;
  BoltTypeKw_s *bolt;
  f32 scale;
  f32 dot;
  f32 threshold;
  GameAIConnection *connection;
  nuvec_s position;
  i32 los_count;
  GameObject_s *first_player;
  GameObject_s *second_player;
  f32 hold_time;
  u32 traversal;
  i32 disguised;

  interactive_count = 0;
  goody_count = 0;
  baddy_count = 0;
  neutral_count = 0;
  awareness = 0;
  ai_fighting = 0;
  first_player = NULL;
  second_player = NULL;
  if (player != NULL) {
    first_player = player;
  }
  if (player2 != NULL) {
    second_player = player2;
  }
  FUN_006a7440((AISYS_s *)GAME_AI_WORLD->ai_sys, (APIOBJECT_s *)first_player,
               (APIOBJECT_s *)second_player);

  object = (GameAIObj *)(Unk449f70Obj *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; ++object, ++index) {
    if (!((object->flags_1fc & 0x1000) != 0 && object->dead == 0)) {
      continue;
    }
    object->flags_1410 &= ~0x80000;
    object->flags_1414 &= 0xfff1ffff;
    object->flags_130c &= ~0x1000;
    object->ai_frame_event = 0;
    if (object->use_action_frames != 0) {
      --object->use_action_frames;
    } else if (object->use_action_parameter > 0.0f) {
      if (object->use_action_parameter != 1.0e9f) {
        object->use_action_parameter -= FRAMETIME;
      }
    } else {
      object->can_use_object = NULL;
      object->use_action = 0;
    }
    if (object->helper_retry_delay != 0) {
      --object->helper_retry_delay;
    }
    if ((object->ai_packet.flags & 0x4000) != 0) {
      object->ai_visibility_extension = draw_attention_distance;
    } else {
      object->ai_visibility_extension = 0.0f;
    }
    if (MiniCutCam != 0 && (object->flags_1fc & 0x100) != 0) {
      object->pad->buttons_held &= g_unk0095f724;
      object->pad->buttons_pressed &= g_unk0095f724;
    }
    if (object->alert_target != NULL) {
      frame_time = object->alert_timer - FRAMETIME;
      object->alert_timer = frame_time;
      if (frame_time <= 0.0f) {
        object->alert_timer = 0.0f;
        object->alert_target = NULL;
      }
    }
  }
  interactive_cursor = interactive_objects;
  active_neutral_count = 0;
  goody_cursor = goodies;
  baddy_cursor = baddies;
  neutral_cursor = neutral_objects;
  party_under_cover = 0;
  if (g_unk00936e34 != 0 && party_cant_be_under_cover == 0) {
    party_under_cover = 1;
  }
  all_under_cover = 1;
  for (index = 0; index < 8; ++index) {
    object = GAME_AI_PLAYER(index);
    if (object != NULL && (object->flags_1fc & 1) != 0 &&
        (object->flags_1fc & 0x1000) != 0 &&
        (object->dead == 0 || object->invulnerable_timer > 0.0f) &&
        (object->flags_1410 & 0x10000000) == 0 &&
        party_cant_be_under_cover == 0) {
      disguised = 0;
      Ai445230Data *disguise = object->disguise;
      if ((disguise != NULL && GameAIBaddieFlags(disguise) != 0) ||
          ((FreePlay != 0 ||
            (GAME_AI_WORLD->current_level->flags_64 & 0x1000000) != 0) &&
           GameAIBaddieFlags(*(Ai445230Data **)&object->character_data) != 0 &&
           object->takeover_source == NULL)) {
        if (g_alertObjA == NULL ||
            ((GameAIObj *)g_alertObjA)->player_index == -1 ||
            (((GameAIObj *)g_alertObjA)->flags_1410 & 0x10000000) != 0) {
          if (g_unk00936e34 != 0) {
            disguised = 1;
          } else {
            party_under_cover = 1;
          }
        }
      }
      if ((object->character_data->model_flags & 0x80000) == 0) {
        all_under_cover = 0;
      }
      if (g_unk00936e34 != 0 && disguised == 0) {
        party_under_cover = 0;
      }
    }
    party_follow_offsets[index] = 0.5f;
  }
  if (all_under_cover != 0 && party_cant_be_under_cover == 0) {
    party_under_cover = 1;
  }
  FUN_00409a20(GAME_AI_WORLD->ai_trigger_set);

  follow_offset = 0.0f * GameAiPartyFollowSpacing + 0.0f;
  for (index = 0; index < 8; ++index) {
    if (index < 2 && player == Player[1]) {
      if (index != 0) {
        object = GAME_AI_PLAYER(0);
      } else {
        object = GAME_AI_PLAYER(1);
      }
    } else {
      object = GAME_AI_PLAYER(index);
    }
    if (object != NULL && (object->flags_1fc & 1) != 0 &&
        (object->flags_1fc & 0x1000) != 0 &&
        (object->dead == 0 || object->invulnerable_timer > 0.0f) &&
        object->character_context != 0x17 &&
        object->character_context != 0x5a) {
      if (party_under_cover != 0 && (object->ai_packet.flags & 0x4000) != 0) {
        party_under_cover = 0;
      }
      if (!(object->camera_screen_position.x > (f64)-0.85f &&
            object->camera_screen_position.x < (f64)0.85f &&
            object->camera_screen_position.y > (f64)-0.85f &&
            object->camera_screen_position.y < (f64)0.85f) &&
          (object->tag_flags & 2) == 0 && drop_back_in_timer > 0.0f) {
        object->ai_packet.flags &= ~0x1000;
        object->ai_packet.pending_nearest_metric = 1.0e9f;
        object->ai_packet.pending_opponent_metric = 1.0e9f;
        object->ai_packet.nearest_opponent = NULL;
        object->ai_packet.pending_nearest_opponent = NULL;
        object->ai_packet.opponent = NULL;
        object->ai_packet.pending_opponent = NULL;
      } else if ((object->flags_1f8 & 1) != 0) {
        ++baddy_count;
        *baddy_cursor++ = object;
      } else if ((object->flags_1f8 & 4) != 0) {
        ++neutral_count;
        *neutral_cursor++ = object;
      } else {
        ++goody_count;
        *goody_cursor++ = object;
      }
    }
    object = GAME_AI_PLAYER(index);
    if (object != NULL && (object->flags_1fc & 1) != 0 &&
        (object->flags_1fc & 0x1000) != 0 &&
        (object->dead == 0 || object->invulnerable_timer > 0.0f) &&
        (object->flags_1410 & 0x10000000) == 0 &&
        (object->flags_1fc & 0x80) == 0) {
      party_follow_offsets[object->player_index] = follow_offset;
      follow_offset += GameAiPartyFollowSpacing;
    }
  }
  object = (GameAIObj *)(Unk449f70Obj *)Obj;
  for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
    object->active_trigger_set = NULL;
    if ((object->flags_1fc & 1) == 0 || (object->flags_1fc & 0x1000) == 0 ||
        object->dead != 0 || object->character_context == 0x3b ||
        object->character_context == 0x6a) {
      goto interaction;
    }

    ground_checks =
        object->ground_flags != 0 ||
        (object->character_data->model_flags & 0x2000) != 0 ||
        (CInfo[object->character_context].flags & 0x4000000000) != 0 ||
        (g_unk00960494 != -1 && object->character_context == g_unk00960494 &&
         object->context_variant == 5);
    if ((g_unk00936e34 != 0 || g_unk009c5a00 != 0) &&
        ((object->character_context == 0x17 && (object->flags_1418 & 8) == 0) ||
         (g_unk00960578 != -1 && (object->character_context == g_unk00960578 ||
                                  (object->flags_1418 & 0x4000) != 0)))) {
      if ((object->flags_1414 & 0x40) != 0) {
        FUN_006bc240(GAME_AI_WORLD->ai_sys, (APIOBJECT_s *)object,
                     (AIPACKET_s *)&object->ai_packet, ground_checks,
                     object->ai_elapsed_time);
      }
      continue;
    }

    if ((object->flags_1f8 & 0x400) != 0) {
      if ((object->flags_1f8 & 0x10000) != 0) {
        ++baddy_count;
        *baddy_cursor++ = object;
        ++goody_count;
        *goody_cursor++ = object;
      } else if ((object->flags_1f8 & 1) != 0) {
        ++baddy_count;
        *baddy_cursor++ = object;
      } else if ((object->flags_1f8 & 4) != 0) {
        ++neutral_count;
        *neutral_cursor++ = object;
      } else {
        ++goody_count;
        *goody_cursor++ = object;
      }
    }
    if ((object->flags_1f8 & 0x40000) != 0) {
      if ((object->flags_1fc & 0x1000) != 0 && object->dead == 0 &&
          object->context_target_position == NULL &&
          (object->character_data->game_character->flags_13c & 0x8000) == 0) {
        ++interactive_count;
        *interactive_cursor++ = object;
        object->collision_priority = HIGHGAMEOBJECT - object->object_id;
        object->resolved_collision_priority = 0;
        object->ai_packet.flags |= 0x2000;
      } else if (object->invulnerable_timer > 0.0f) {
        object->ai_packet.flags |= 0x2000;
      } else {
        object->ai_packet.flags &= ~0x2000;
        object->ai_packet.nearest_opponent = NULL;
        object->ai_packet.opponent = NULL;
      }
      if (object->opponent != NULL && (object->opponent->flags_1fc & 1) == 0) {
        object->opponent = NULL;
      }
      if (object->ai_packet.opponent != NULL &&
          ((object->ai_packet.opponent->flags_1fc & 1) == 0 ||
           (object->ai_packet.opponent->ai->flags & 0x2000) == 0)) {
        object->ai_packet.opponent_metric = 1.0e9f;
        object->ai_packet.opponent = NULL;
      }
      if ((object->flags_1414 & 0x40) != 0) {
        FUN_006bc240(GAME_AI_WORLD->ai_sys, (APIOBJECT_s *)object,
                     (AIPACKET_s *)&object->ai_packet, ground_checks,
                     object->ai_elapsed_time);
      }
      continue;
    }
    if (object->pad->bound_pad == NULL) {
      object->pad->left_held = 0;
      object->pad->left_pressed = 0;
      object->pad->left_previous = 0;
      object->pad->right_held = 0;
      object->pad->right_pressed = 0;
      object->pad->right_previous = 0;
      object->pad->buttons_held = 0;
      object->pad->buttons_pressed = 0;
    }
    awareness |= object->awareness;
    update_now = (object->flags_1414 >> 6) & 1;
    if (update_now != 0) {
      combat_flags = object->flags_140c;
      combat_flags =
          (combat_flags & ~0x4200u) | ((combat_flags & 0x2000u) << 1);
      object->flags_140c = combat_flags;
      object->script_fire_target = NULL;
      if ((combat_flags & 0x80000u) != 0) {
        object->flags_140c = combat_flags & ~0x80000u;
        object->previous_script_target_position =
            object->script_target_position;
      }
      object->flags_140c &= ~0x300000u;
    }
    if (LEGO_AIPATHCNX_UNK8 != 0 && (object->flags_1fc & 0x80) != 0 &&
        object->character_context != g_unk009604e0 &&
        object->character_context != g_unk009604e4 &&
        object->character_context != g_unk009604e8) {
      saved_ai_flags = object->ai_packet.capabilities;
      object->ai_packet.capabilities = saved_ai_flags & ~LEGO_AIPATHCNX_UNK8;
      AISysProcessCharacter(GAME_AI_WORLD->ai_sys, (APIOBJECT_s *)object,
                            (AIPACKET_s *)&object->ai_packet, ground_checks,
                            object->ai_elapsed_time, 0, update_now);
      object->ai_packet.capabilities = saved_ai_flags;
    } else {
      AISysProcessCharacter(GAME_AI_WORLD->ai_sys, (APIOBJECT_s *)object,
                            (AIPACKET_s *)&object->ai_packet, ground_checks,
                            object->ai_elapsed_time, 0, update_now);
    }
    if ((object->flags_1fc & 0x80) != 0) {
      if ((object->flags_1418 & 0x8000) != 0) {
        AIScriptProcess((AISYS_s *)GAME_AI_WORLD->ai_sys,
                        (GameObject_s *)object,
                        (AIPACKET_s *)&object->ai_packet,
                        (AISCRIPTPROCESS_s *)&object->ai_packet, FRAMETIME);
      }
    } else {
      if (object->character_context == 0x5d) {
        SetBallooningHeight((GameObject_s *)((struct Unk4c0dc0View *)object),
                            object->ai_packet.movement_destination_y);
      }
      if (object->player_index != -1 && object->jump_variant_state != 0 &&
          (object->ai_packet.capabilities & g_unk00ab0814) == 0) {
        object->jump_variant_state = 0;
      }
      if (object->character_context == 0x4b &&
          Unk_0065c4c0((char *)object) != 0) {
        object->pad->buttons_held |= g_unk0095f730;
      }
      connection = object->ai_packet.connection;
      traversal =
          connection != NULL
              ? connection->traversal_flags[object->ai_packet.direction] &
                    object->ai_packet.capabilities
              : 0;
      if ((traversal & LEGO_AIPATHCNX_WALLSHUFFLE) != 0) {
        GameAIWallShuffle((WallShuffleObj *)object);
      } else if ((traversal & LEGO_AIPATHCNX_UNK1000000) != 0 &&
                 object->character_context == g_unk0096048c) {
        FUN_00445f00((Ai445Obj *)object);
      } else if ((traversal & LEGO_AIPATHCNX_VARIANT_FLAG1) != 0 &&
                 object->character_context == g_unk00960494 &&
                 object->context_variant == 5) {
        FUN_00446470((Ai446470Obj *)object);
      } else if ((traversal & g_unk00ab0808) == 0 &&
                 object->ai_packet.path_update_flag == 0 &&
                 (object->ai_packet.path_flags & 1) != 0 &&
                 object->respawn_timer > jump_stuck_time) {
        if (object->supporting_platform_id != -1 && connection != NULL &&
            (connection->original_traversal_flags[0] &
             LEGO_AIPATHCNX_BLOCKAGE) != 0) {
          if ((object->character_data->model_flags & 0x88) != 0) {
            object->pad->buttons_pressed |= g_unk0095f72c;
            object->respawn_timer = 0.0f;
            GameObjectSetCanUse((GameObject_s *)object, NULL, 5, 0, 1.0f);
          } else if (FreePlay != 0) {
            hold_time = object->input_toggle_hold_time - FRAMETIME;
            object->input_toggle_hold_time = hold_time;
            if (hold_time <= 0.0f) {
              Player_ToggleCharacter((GameObject_s *)object, 1, 0);
              if (FUN_00443cb0((char *)object) != 0) {
                Player_ToggleCharacter((GameObject_s *)object, 1, 0);
              }
              if (object->model_draw_result != 0) {
                object->input_toggle_hold_time = 0.25f;
              } else {
                object->input_toggle_hold_time = 0.0f;
              }
            }
          }
        } else if ((object->ai_packet.capabilities &
                    (LEGO_AIPATHCNX_JUMP | g_unk00ab0814)) != 0 &&
                   object->jump_variant_state == 0) {
          object->pad->buttons_pressed |= g_unk0095f728;
          object->respawn_timer = 0.0f;
        } else {
          object->ai_packet.flags |= 0x400000;
        }
      }
    }
    if (FreePlay != 0 && (object->flags_1f8 & 0x400) == 0) {
      if ((object->flags_1fc & 0x80) == 0 && object->character_context != 0xb) {
        if (g_unk00936b74 == 1 && VehicleArea == 0 &&
            (Arcade != 0 || g_unk00936b78 != 0) &&
            object->model_draw_result == 0 && (object->tag_flags & 2) == 0 &&
            drop_back_in_timer > 0.0f) {
          position = ((GameAIObj *)player)->last_safe_position;
          if (position.x == ((GameAIObj *)player)->position.x &&
              position.y == ((GameAIObj *)player)->position.y &&
              position.z == ((GameAIObj *)player)->position.z) {
            position.z += 0.01f;
          }
          object->start_position = position;
          object->position = object->start_position;
          object->velocity = v000;
          object->movement_angle = ((GameAIObj *)player)->movement_angle;
          ResetPlayerMoves((GameObject_s *)object);
          object->respawn_timer = 0.0f;
          InitSurfaceInfo((GameObject_s *)object);
          SetObjOnSurface((GameObject_s *)object, 1);
          GameObjectOrigin((GameObject_s *)object);
          AddGameDebris(GAME_AI_WORLD->game_debris_sys, g_unk00966620,
                        &object->collision_position);
        } else if ((object->ai_packet.flags & 0x100000) != 0) {
          object->ai_packet.current_route = 0xff;
          object->route_character_id = -1;
          object->route_frame_state = 0;
        } else if ((object->ai_packet.flags & 0x400000) != 0 &&
                   ((object->ai_packet.flags & 0x200000) != 0 ||
                    (object->ai_packet.connection != NULL &&
                     object->ai_packet.connection->route_mask != 0))) {
          if ((object->flags_1410 & 0x400) != 0) {
            if (object->route_frame_state != object->ai_packet.frame_state) {
              object->route_character_id = -1;
              object->route_item_index = -1;
              object->flags_1410 &= ~0x400;
              object->route_frame_state = 0;
            }
          } else if ((object->ai_packet.frame_state &
                      LEGO_AIPATHCNX_UNK2000000) == 0) {
            if (object->route_character_id == -1 ||
                object->route_frame_state != object->ai_packet.frame_state) {
              object->route_character_id = object->id;
              if (object->item != NULL) {
                object->route_item_index = Unk_FindItemIndex(object->item);
              } else {
                object->route_item_index = -1;
              }
              object->route_start_index = object->ai_packet.next_route;
              object->input_toggle_hold_time = 0.0f;
              object->route_frame_state = object->ai_packet.frame_state;
              object->route_search_index = object->ai_packet.next_route;
            }
            hold_time = object->input_toggle_hold_time - FRAMETIME;
            object->input_toggle_hold_time = hold_time;
            if (hold_time <= 0.0f) {
              Player_ToggleCharacter((GameObject_s *)object, 1, 0);
              if (FUN_00443cb0((char *)object) != 0) {
                Player_ToggleCharacter((GameObject_s *)object, 1, 0);
              }
              if (object->model_draw_result != 0) {
                object->input_toggle_hold_time = 0.25f;
              } else {
                object->input_toggle_hold_time = 0.0f;
              }
              if (object->route_character_id == object->id &&
                  object->route_item_index == Unk_FindItemIndex(object->item)) {
                Player_ToggleCharacter((GameObject_s *)object, -1, 0);
                if (FUN_00443cb0((char *)object) != 0) {
                  Player_ToggleCharacter((GameObject_s *)object, -1, 0);
                }
                object->route_character_id = object->id;
                object->route_item_index = Unk_FindItemIndex(object->item);
                object->ai_packet.next_route = object->route_search_index;
                AISysFindRoute((struct AIRoutePacketView *)&object->ai_packet);
                object->route_search_index = object->ai_packet.next_route;
                if (object->route_start_index == object->route_search_index) {
                  object->flags_1410 |= 0x400;
                }
              }
            }
          }
        } else {
          object->route_character_id = -1;
          object->route_item_index = -1;
          object->flags_1410 &= ~0x400;
          object->route_frame_state = 0;
          object->route_search_index = 0;
        }
      }
    } else if ((object->ai_packet.flags & 0x400000) != 0) {
      AISysFindRoute((struct AIRoutePacketView *)&object->ai_packet);
    }
    if ((object->flags_1fc & 0x80) != 0 && (object->flags_1fc & 0x100) == 0) {
      if ((object->character_data->model_flags & 0x10000000) != 0) {
        object->flags_1fc |= 0x200;
      } else {
        object->flags_1fc &= ~0x200;
      }
      object->flags_1410 &= ~0x40;
    } else {
      defend = 0;
      if (FreePlay != 0 && (object->flags_1f8 & 0x400) == 0 &&
          object->timer_127c > 0.0f && Unk_0065c4c0((char *)object) != 0) {
        object->pad->buttons_pressed |= g_unk0095f73c;
      }
      object->flags_1fc &= ~0x200;
      if (g_unk00962144 == 0) {
        if ((object->flags_140c & 0x800) != 0 &&
            object->ai_packet.opponent != NULL &&
            (object->character_data->game_character->flags_14c & 0x10000000) ==
                0) {
          i32 bolt_id;
          if ((object->character_data->model_flags & 0x4000000) != 0) {
            bolt_id = PlayerItems_GetSlotValue(
                (GameObject_s *)((struct Unk415bc0Obj *)object),
                FireBoltCreatureMinikit);
          } else {
            bolt_id = PlayerItems_GetSlotValue(
                (GameObject_s *)((struct Unk415bc0Obj *)object),
                FireBoltCreatureDefault);
          }
          bolt = BoltType_FindByID(bolt_id, (struct BTWorld_s *)WORLD);
          defend = 1;
          if (object->ai_packet.opponent_metric <
              bolt->speed * bolt->lifetime) {
            NuVecSub(&direction,
                     &object->ai_packet.opponent->collision_position,
                     &object->collision_position);
            scale = object->ai_packet.opponent_metric != 0.0f
                        ? 1.0f / object->ai_packet.opponent_metric
                        : 0.0f;
            NuVecScale(&direction, &direction, scale);
            if ((object->character_data->game_character->flags_148 &
                 0x400000) != 0) {
              NuVecRotateY(&forward, &v001,
                           object->movement_facing_angle + 0x8000);
            } else {
              NuVecRotateY(&forward, &v001, object->movement_facing_angle);
            }
            dot = NuVecDot(&direction, &forward);
            angle = object->ai_packet.opponent_metric < 0.5f   ? 0x3555
                    : object->ai_packet.opponent_metric < 1.0f ? 0x2000
                                                               : 0xaaa;
            if (dot > NuCosApprox(angle)) {
              object->pad->buttons_pressed |= g_unk0095f72c;
              object->script_fire_target = object->ai_packet.opponent->owner;
            }
          }
        }
        if ((object->flags_1410 & 2) != 0 &&
            (object->character_data->game_character->flags_14c & 0x10000000) ==
                0) {
          defend = 1;
          if ((object->flags_130c & 0x80000) != 0) {
            object->pad->buttons_pressed |= g_unk0095f72c;
            object->flags_1410 &= ~2;
          }
        }
        if ((object->flags_140c & 0x80) != 0 &&
            (defend || (object->flags_140c & 0x300) != 0)) {
          if ((object->flags_130c & 0x80000) == 0 &&
              object->character_context != 7 &&
              object->weapon_draw_state == 0) {
            object->pad->buttons_pressed |= g_unk0095f72c;
          }
        } else if ((object->pad->buttons_pressed & g_unk0095f72c) == 0 &&
                   object->id != id_MRFREEZE &&
                   object->id != (i16)id_POISONIVY &&
                   (object->flags_130c & 0x80000) != 0 &&
                   object->character_context != 6 &&
                   object->weapon_draw_state == 0) {
          object->pad->buttons_pressed |= g_unk0095f730;
        }
      }
    }
    if ((object->character_data->game_character->flags_148 & 0x100) != 0 &&
        (object->flags_1fc & 0x80) == 0) {
      threshold = object->character_data->game_character->walk_speed - 0.01f;
      if (object->jump_variant_state == 1) {
        if (object->pad->input_magnitude <= threshold) {
          object->ai_hop_timer += FRAMETIME;
          if (object->ai_hop_timer > 0.1f) {
            object->pad->buttons_pressed |= g_unk0095f728;
            object->ai_hop_timer = 0.0f;
          }
        } else {
          object->ai_hop_timer = 0.0f;
        }
      } else if (object->pad->input_magnitude > threshold) {
        object->ai_hop_timer += FRAMETIME;
        if (object->ai_hop_timer > 1.0f) {
          object->pad->buttons_pressed |= g_unk0095f728;
          object->ai_hop_timer = 0.0f;
        }
      } else {
        object->ai_hop_timer = 0.0f;
      }
    }
    if (object->ai_packet.opponent != NULL) {
      SetObjAsHeadTarget((GameObject_s *)object,
                         (GameObject_s *)object->ai_packet.opponent->owner, 3,
                         1.0f, 0.0f, 0.0f);
    }
  interaction:
    if ((object->flags_1fc & 0x1000) != 0 && object->dead == 0 &&
        object->context_target_position == NULL &&
        (object->character_data->game_character->flags_13c & 0x8000) == 0) {
      ++interactive_count;
      *interactive_cursor++ = object;
      object->collision_priority = HIGHGAMEOBJECT - object->object_id;
      object->resolved_collision_priority = 0;
      if ((object->flags_1fc & 2) != 0 || (object->flags_1414 & 4) != 0 ||
          (CInfo[object->character_context].flags & 0x10000000000) != 0) {
        object->collision_priority = 0x8000;
      } else if ((object->flags_1fc & 0x80) == 0) {
        if ((object->ai_packet.flags & 0x80000000) != 0) {
          object->collision_priority |= 0x4000;
        }
        if ((object->ai_packet.flags & 0x40000000) != 0) {
          object->collision_priority |= 0x2000;
        }
        if ((object->ai_packet.navigation_flags & 1) != 0) {
          object->collision_priority |= 0x1000;
        }
        if ((object->pad->runtime_flags & 2) != 0) {
          object->collision_priority |= 0x800;
        }
        if ((object->ai_packet.path_flags & 1) == 0 ||
            object->ai_packet.connection == NULL) {
          object->collision_priority |= 0x400;
        }
        if (object->ai_packet.movement_parameter == 0.0f) {
          direction.x =
              object->ai_packet.fallback_destination.x - object->position.x;
          direction.z =
              object->ai_packet.fallback_destination.z - object->position.z;
          if (direction.x * direction.x + direction.z * direction.z <
              (object->ai_packet.mover_height + 1.0) *
                  (object->ai_packet.mover_height + 1.0)) {
            object->collision_priority |= 0x200;
          }
        }
      }
      object->ai_packet.flags |= 0x2000;
      if (object->opponent != NULL && (object->opponent->flags_1fc & 1) == 0) {
        object->opponent = NULL;
      }
      if (object->ai_packet.opponent != NULL &&
          ((object->ai_packet.opponent->flags_1fc & 1) == 0 ||
           (object->ai_packet.opponent->ai->flags & 0x2000) == 0)) {
        object->ai_packet.opponent = NULL;
        object->ai_packet.opponent_metric = 1.0e9f;
      }
      if ((object->flags_1410 & 0x80000000) != 0 || debug_ignore_players != 0 ||
          Unk_00499190() != 0) {
        object->excluded_opponents |= (u64)1
                                      << ((GameAIObj *)player)->object_id;
        if (player2 != NULL) {
          object->excluded_opponents |= (u64)1
                                        << ((GameAIObj *)player2)->object_id;
        }
      }
      if ((object->flags_1fc & 0x80) != 0) {
        if (WALKSTEALTH != 0) {
          if (object->ground_flags != 0 &&
              object->pad->input_magnitude >
                  object->character_data->game_character->walk_speed) {
            object->flags_140c |= 0x8000;
          }
        } else if (object->ground_flags != 0 &&
                   object->pad->input_magnitude >
                       object->character_data->game_character->tiptoe_speed) {
          object->flags_140c |= 0x8000;
        }
      }
    } else if (object->invulnerable_timer > 0.0f) {
      object->ai_packet.flags |= 0x2000;
    } else {
      object->ai_packet.flags &= ~0x2000;
      object->ai_packet.nearest_opponent = NULL;
      object->ai_packet.opponent = NULL;
    }
  }
  active_goody_count = goody_count;
  active_baddy_count = baddy_count;
  active_neutral_count = neutral_count;
  los_count = baddy_count;
  for (index = 0; index < neutral_count; ++index) {
    baddies[los_count++] = neutral_objects[index];
  }
  if (GameAiLosDivisor != 0) {
    timetogetlos = (f32)(los_count * los_count) * FRAMETIME / GameAiLosDivisor;
  } else {
    timetogetlos = 1.0e9f;
  }
  APIObjectLOSChecks(GAME_AI_WORLD->object_sys, GameAiLosDivisor, goody_count,
                     (APIOBJECT_s **)goodies, los_count,
                     (APIOBJECT_s **)baddies,
                     (f32)GAME_AI_WORLD->current_level->raycast_step);
  if (test_new_interaction != 0) {
    GameCreatureInteraction2D(GAME_AI_WORLD->ai_sys, interactive_count,
                              (Ai2DObj **)interactive_objects, NULL, FRAMETIME);
  } else {
    FUN_006a8cb0((AISYS_s *)GAME_AI_WORLD->ai_sys, interactive_count,
                 (APIOBJECT_s **)interactive_objects, NULL, FRAMETIME);
  }
  if (party_under_cover != 0) {
    for (index = 0; index < 8; ++index) {
      if (GAME_AI_PLAYER(index) != NULL) {
        GAME_AI_PLAYER(index)->ai_packet.flags &= ~0x4000u;
      }
    }
  }
  FUN_00443f20((AiSelectSys *)GAME_AI_WORLD->ai_sys, interactive_count,
               (AiAlertObj **)interactive_objects, goody_count,
               (AiAlertObj **)goodies, baddy_count, (AiAlertObj **)baddies,
               awareness, FRAMETIME);
  GizTurrets_OpponentSelection(GAME_AI_WORLD->giz_turret_sys, goody_count,
                               (struct TurretApiObject **)goodies, baddy_count,
                               (struct TurretApiObject **)baddies);
  oneAtOnce_MaintainArray();
}

// from saga legoapi/items/objects/gameobjects.cpp
// FUNCTION: LEGOBATMAN 0x0044bf50
void GameAISysReset(AISYS_s *system) {
  if (system == NULL)
    return;

  AISysSetLevelPath(system, NULL);

  WORLD->processor_count = 0;
  for (i32 script_index = 0; script_index < 32; ++script_index) {
    char script_name[32];
    if (script_index != 0)
      sprintf(script_name, "Level%d", script_index);
    else
      sprintf(script_name, "Level");

    if (AIScriptFind(WORLD->aiSys2bf8, script_name, 0, 1, 0) == NULL)
      continue;

    AIScriptProcessorInit(
        system, NULL,
        &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]
             .processor,
        NULL, script_name, NULL, 0, NULL, NULL);
    NuStrCpy(((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]
                 .name,
             script_name);
    LevelScriptReStoreProgress(
        WORLD,
        &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]);
    ++WORLD->processor_count;
  }

  AiApplyMask(system);
  AIPathCnxControlSysReset(
      (ai_control_system_s *)WORLD->ai_path_cnx_control_sys);
  AIPathCnxHelperSysReset(WORLD,
                          (struct Unk5e2130Buf *)WORLD->ai_path_cnx_helper_sys);
  InitAICreatures(system);
  ResetAICreatures(system);
  if (WORLD->processor_count != 0)
    GizmoSysAddGizmos(WORLD->gizmoSys2b0c, (struct GIZFLOW_s *)WORLD->p2b10,
                      WORLD);
  g_unk0093b108 = g_unk0093b104 = -1;
}

i32 LineIntersectSphere(nuvec_s *origin, nuvec_s *direction, nuvec_s *center,
                        f32 radius_squared, f32 *distance_squared);

struct TeleportNodeView {
  u8 pad0[4];
  nuvec_s position; // 0x04
  u8 pad10[0x28 - 0x10];
  u8 count28; // 0x28
  u8 pad29[0x34 - 0x29];
  u32 **flags_list; // 0x34, entries whose words 0 and 1 may carry bit 0x4000
};

#define TELEPORT_AT(type, base, off) (*(type *)((char *)(base) + (off)))

// GLOBAL: LEGOBATMAN 0x009ca7dc
extern i32 g_unk009ca7dc;
// GLOBAL: LEGOBATMAN 0x0093af9c
extern f32 g_unk0093af9c;
// GLOBAL: LEGOBATMAN 0x00936550
extern i16 id_DUMMYCHAR;
// GLOBAL: LEGOBATMAN 0x00936554
extern i16 id_DUMMYCHARB;
// GLOBAL: LEGOBATMAN 0x00936558
extern i16 id_DUMMYCHARC;
extern f32 drop_back_in_timer;
i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);
extern "C++" i32 FUN_0064b500(GameObject_s *obj, nuvec_s *pos);
void Player_ClearContext(GameObject_s *object, i32 mode);
void Player_ResetContexts(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044c150
i32 FUN_0044c150(GameObject_s *object, TeleportNodeView *node, i32 tightrope,
                 i32 (*callback)(GameObject_s *)) {
  i32 i;
  if (TELEPORT_AT(char, object, 0x9db) == 0x58) {
    return 0;
  }
  if (*(i32 *)((char *)WorldInfo_CurrentlyActive() + 0x12c) == g_unk009ca7dc &&
      TELEPORT_AT(char, object, 0x9db) == 0x46) {
    return 0;
  }
  i = 0;
  if (i < node->count28) {
    do {
      u32 *value4;
      value4 = node->flags_list[i];
      if ((*value4 & 0x4000) != 0 || (value4[1] & 0x4000) != 0) {
        return 0;
      }
      ++i;
    } while (i < node->count28);
  }
  if ((object->flags1f8 & 0x400) != 0) {
    return 0;
  }
  if ((TELEPORT_AT(u8, object, 0x3f6) & 1) == 0) {
    return 0;
  }
  if (!(TELEPORT_AT(f32, object, 0x1438) >= g_unk0093af9c)) {
    if (object->b254 != 0 || (TELEPORT_AT(u8, object, 0x9ed) & 2) != 0 ||
        !(drop_back_in_timer > 0.0f)) {
      return 0;
    }
  }
  nuvec_s position = node->position;
  position.y = TELEPORT_AT(f32, object, 0x1e0) + position.y;
  if (NuCameraClipTestSphere(&position, TELEPORT_AT(f32, object, 0x1e0),
                             &numtx_identity) == 0) {
    return 0;
  }
  if (callback != NULL && callback(object) != 0) {
    UnkAIReset((UnkAIResetView *)object);
    return 1;
  }
  if (TELEPORT_AT(i16, object, 0x15b0) == id_DUMMYCHAR ||
      TELEPORT_AT(i16, object, 0x15b0) == id_DUMMYCHARB ||
      TELEPORT_AT(i16, object, 0x15b0) == id_DUMMYCHARC) {
    return 0;
  }
  if (tightrope != 0) {
    if (FUN_0064b500(object, &node->position) == 0) {
      return 0;
    }
    object->f15d4 = 0.0f;
    object->b15ca = 0;
    object->b15cb = 0;
    TELEPORT_AT(u8, object, 0x3c9) = 0;
    return 1;
  }
  object->ai_owner->position = node->position;
  object->v98 = object->ai_owner->position;
  object->v80 = object->ai_owner->position;
  plr_lastpos = object->v80;
  object->v8c = object->v80;
  object->velocity = v000;
  InitSurfaceInfo(object);
  SetObjOnSurface((GameObject_s *)object, 0);
  object->f15d4 = 0.0f;
  object->b15ca = 0;
  object->b15cb = 0;
  TELEPORT_AT(u8, object, 0x3c9) = 0;
  if (object->p1158 == NULL) {
    Player_ClearContext(object, 0);
    Player_ResetContexts(object);
  }
  return 1;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x0044c4d0
void *AIPathCnxControlSysCreate(VARIPTR *buffer, VARIPTR *end, i32 count) {
  AI_CONTROL_SYSTEM *system =
      (AI_CONTROL_SYSTEM *)AISysBufferAlloc(buffer, end, sizeof(*system));
  if (system != NULL) {
    memset(system, 0, sizeof(*system));
    system->controllers = (AI_CONTROL_SLOT *)AISysBufferAlloc(
        buffer, end, (u32)count * sizeof(AI_CONTROL_SLOT));
    if (system->controllers != NULL) {
      system->capacity = count;
      AIPathCnxControlSysReset((ai_control_system_s *)system);
    }
  }
  return system;
}

// FUNCTION: LEGOBATMAN 0x0044c550
void Unk_0044c550(void) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0044c560
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0044c580
static f32 NuFdiv(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x0044c930
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name) {
  APIOBJECT_s *api;
  if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name)))
    return api->obj;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0044c960
static i32 PartyMemberInWay(GameObject_s *object, GameObject_s *opponent) {
  nuvec_s difference;
  nuvec_s direction;
  f32 target_distance;
  f32 length;
  f32 inverse;
  f32 radius;
  f32 radius_squared;
  i32 index;
  GameObject_s *member;
  if ((object->flags1f8 & 5) != 0) {
    return 0;
  }
  target_distance = NuVecDistSqr(&opponent->v80, &object->v80, &difference);
  length = NuFsqrt(target_distance);
  inverse = NuFdiv(1.0f, length);
  NuVecScale(&direction, &difference, inverse);
  for (index = 0; index < 8; index++) {
    member = Player[index];
    if (member == NULL || (member->flags1fc & 1) == 0 ||
        (member->flags1fc & 0x1000) == 0 || member == object ||
        member == opponent) {
      continue;
    }
    if (NuVecDistSqr(&object->v80, &member->v80, &difference) <
        target_distance) {
      member = Player[index];
      radius = (f32)(member->radius + 0.125);
      radius_squared = radius * radius;
      if (LineIntersectSphere(&object->v80, &direction, &member->v80,
                              radius_squared, NULL) != 0) {
        return 1;
      }
    }
  }
  return 0;
}
struct Unk44cf80A {
  char pad0[0x10];
  char f10;
  char pad11[3];
  u8 *f14;
};
struct Unk44cf80B {
  char pad0[0x234];
  char *f234;
};

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

struct AILOCATOR {
  char pad0[0x10];
  nuvec_s position;
};

struct NUGSCN_s;
i16 NuPortalWhichRoom(NUGSCN_s *, nuvec_s *);
i32 qrand(void);

// FUNCTION: LEGOBATMAN 0x0044caf0
AILOCATOR_s *LocalGetRandomLocator(AILOCATOR_s **locators_, i32 count,
                                   f32 clip_radius, NUVEC *position,
                                   f32 max_distance, i32 outside_camera,
                                   f32 max_delta_y, f32 min_delta_y) {
  AILOCATOR **locators = (AILOCATOR **)locators_;
  i32 candidate_count;
  i32 i;
  i32 selected;
  struct AILOCATOR *result;
  i32 candidates[64];
  candidate_count = 0;
  result = NULL;
  if (count > 64) {
    count = 64;
  }
  for (i = 0; i < count; ++i) {
    u8 valid;
    if (locators[i] == NULL) {
      continue;
    }
    valid = 0;
    if (outside_camera != 0) {
      if (NuCameraClipTestSphere(&locators[i]->position, 0.0f,
                                 &numtx_identity) == 0) {
        valid = 1;
      }
    } else {
      valid = 1;
      if (clip_radius > 0.0f) {
        if (NuCameraClipTestSphere(&locators[i]->position, clip_radius,
                                   &numtx_identity) == 0) {
          const i16 room = NuPortalWhichRoom((NUGSCN_s *)WORLD->scn140,
                                             &locators[i]->position);
          valid = 0;
          if (room >= 0 && WORLD->p2ad8[room] == 0) {
            valid = 1;
          }
        }
      }
    }
    if (valid != 0) {
      if (max_distance == 1000000000.0f) {
        candidates[candidate_count++] = i;
      } else {
        NUVEC delta;
        f32 distance = NuVecDistSqr(position, &locators[i]->position, &delta);
        if (min_delta_y != 1000000000.0f && delta.y < min_delta_y) {
          continue;
        }
        if (max_delta_y != 1000000000.0f && max_delta_y < delta.y) {
          continue;
        }
        if (distance < max_distance * max_distance) {
          candidates[candidate_count++] = i;
        }
      }
    }
  }
  if (candidate_count != 0) {
    selected = candidates[qrand() / (65535 / candidate_count + 1)];
    result = locators[selected];
    locators[selected] = NULL;
  }
  return (AILOCATOR_s *)result;
}

// FUNCTION: LEGOBATMAN 0x0044cd40
static AILOCATOR *LocalGetNearestLocator(AILOCATOR **locators, i32 count,
                                         f32 clip_radius, nuvec_s *position,
                                         f32 max_distance, i32 outside_camera,
                                         f32 max_delta_y, f32 min_delta_y) {
  f32 nearest_distance;
  i32 candidates[64];
  i32 candidate_count;
  i32 i;
  i32 nearest;
  AILOCATOR *result;
  nuvec_s delta;
  f32 distance;
  nearest = -1;
  candidate_count = 0;
  result = NULL;
  if (max_distance == 1000000000.0f) {
    nearest_distance = 1000000000.0f;
  } else {
    nearest_distance = max_distance * max_distance;
  }
  if (count > 64) {
    count = 64;
  }
  for (i = 0; i < count; ++i) {
    if (locators[i] != NULL) {
      if (outside_camera != 0) {
        if (NuCameraClipTestSphere(&locators[i]->position, 0.0f,
                                   &numtx_identity) == 0) {
          candidates[candidate_count++] = i;
        }
      } else if (clip_radius > 0.0f) {
        if (NuCameraClipTestSphere(&locators[i]->position, clip_radius,
                                   &numtx_identity) != 0) {
          candidates[candidate_count++] = i;
        }
      } else {
        candidates[candidate_count++] = i;
      }
    }
  }
  if (candidate_count != 0) {
    for (i = 0; i < candidate_count; ++i) {
      distance =
          NuVecDistSqr(position, &locators[candidates[i]]->position, &delta);
      if ((min_delta_y == 1000000000.0f || !(delta.y < min_delta_y)) &&
          (max_delta_y == 1000000000.0f || !(delta.y > max_delta_y)) &&
          distance < nearest_distance) {
        nearest_distance = distance;
        nearest = i;
      }
    }
    if (nearest != -1) {
      result = locators[candidates[nearest]];
      locators[candidates[nearest]] = NULL;
    }
  }
  return result;
}
// FUNCTION: LEGOBATMAN 0x0044cf80
static __declspec(noinline) char *__fastcall Unk44cf80(Unk44cf80A *a,
                                                       Unk44cf80B *b) {
  char *result = 0;
  if (a && a->f10) {
    u32 i = *a->f14;
    result = b->f234 + i * 0x44;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0044d1d0
static f32 Condition_GlynTest(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d1e0
static f32 Condition_Debug(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d1f0
static f32 Condition_Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  // 0x13e: the packet's reset mode.
  if (packet != NULL && ((u8 *)packet)[0x13e] == 2)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00962144
extern i32 g_unk00962144;

unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x0044d210
// second PlayerItems_GetAllCarriedItemFlags argument goes through ecx/edx in
// the original, eax/ecx here (2 tries)
static f32 Condition_GotGun(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (g_unk00962144 != 0) {
      if ((PlayerItems_GetAllCarriedItemFlags(packet->owner->obj) & 1) != 0 ||
          ((PlayerItems_GetAllCarriedItemFlags(packet->owner->obj) &
            0x10000000) != 0 &&
           packet->owner->obj->ub48 == 0))
        return 1.0f;
    } else if ((packet->owner->obj->flags140c & 0x40) != 0 &&
               (packet->owner->obj->p54->p24->flags14c & 0x10000000) == 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d300
static f32 Condition_LocatorExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  if (WORLD->aiSys2bf8 != NULL && str != NULL &&
      AIPathFindLocator(WORLD->aiSys2bf8, str) != NULL)
    return 1.0f;
  return 0.0f;
}
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);

AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x0044d340
static f32 Condition_LocatorSetExist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  if (WORLD->aiSys2bf8 != NULL && str != NULL &&
      AIPathFindLocatorSet(WORLD->aiSys2bf8, str) != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d380
static void *Condition_ObstacleInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  return GizmoFindByName(WORLD->gizmoSys2b0c, obstacle_gizmotype_id, name);
}
// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);

// FUNCTION: LEGOBATMAN 0x0044d3b0
static void *Condition_GizSpecialInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  return GizmoFindByName(WORLD->gizmoSys2b0c, gizspecial_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x0044d3e0
static f32 Condition_ObstacleAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (argument != NULL &&
      GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 1, 1) == 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d420
static f32 Condition_ObstacleAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (argument != NULL &&
      GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d460
static void *Condition_ObstaclePlayingInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(WORLD->gizmoSys2b0c, obstacle_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044d4a0
static f32 Condition_ObstaclePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL && (obstacle->flags & 1) && (obstacle->flags & 2) &&
      (obstacle->parts->flags_low & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d4d0
static f32 Condition_ObstacleLockedShut(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  if ((((GIZOBSTACLE_s *)argument)->flags & 0x4000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d4f0
static f32 Condition_ObstacleLockedOpen(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  if ((((GIZOBSTACLE_s *)argument)->flags & 0x2000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d510
static void *Condition_ObstacleOpenedByPlayerInit(AISYS_s *sys, char *name,
                                                  AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(WORLD->gizmoSys2b0c, obstacle_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044d550
static f32 Condition_ObstacleOpenedByPlayer(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL && player != NULL && obstacle->pusher == player)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d580
static f32 Condition_ObstacleOpenedByEitherPlayer(AISYS_s *sys,
                                                  AISCRIPTPROCESS_s *process,
                                                  AIPACKET_s *packet, char *str,
                                                  void *argument) {
  GIZOBSTACLE_s *obstacle = (GIZOBSTACLE_s *)argument;
  if (obstacle != NULL) {
    if (player != NULL && obstacle->pusher == player)
      return 1.0f;
    if (player2 != NULL && obstacle->pusher == player2)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d5c0
static void *Condition_ForceInit(AISYS_s *sys, char *name, AISCRIPT_s *script) {
  return GizmoFindByName(WORLD->gizmoSys2b0c, force_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x0044d5f0
static f32 Condition_ForceAtStart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (argument != NULL &&
      GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 1, 1) == 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d630
static f32 Condition_ForceAtEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL &&
      GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d670
static void *Condition_IsVisibleInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  return name;
}

// FUNCTION: LEGOBATMAN 0x0044d680
static f32 Condition_IsVisible(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  nuhspecial_s special = {0};
  NuSpecialFind(WORLD->scn140, &special, (char *)argument, 1);
  if (NuSpecialExistsFn(&special) != 0)
    return (f32)NuSpecialGetVisibilityFn(&special);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d700
static f32 Condition_MySet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *data) {
  return (f32)((u8 *)process)[0xb4];
}

// FUNCTION: LEGOBATMAN 0x0044d720
static void *Condition_ForcePushingInit(AISYS_s *system, char *name,
                                        AISCRIPT_s *script) {
  return name != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(system, name)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044d750
static f32 Condition_ForcePushing(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL ||
        (object = packet->owner->obj) == NULL)
      return 0.0f;
  }
  if (object->b9db == 0x1b)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x0044d7a0
static void *Condition_TurretAliveInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(WORLD->gizmoSys2b0c, turret_gizmotype_id, name);
  if (gizmo != NULL) {
    void *turret = *(void **)gizmo;
    if (turret != NULL)
      return turret;
  }
  return NULL;
}

struct GIZTURRET_s {
  u8 pad0[0xe8];
  GameObject_s *controller; // 0xe8
  u8 padec[0x13a - 0xec];
  u16 flags; // 0x13a, bits 4-5: dead
};

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x0044d7e0
static f32 Condition_TurretAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  GIZTURRET_s *turret = (GIZTURRET_s *)argument;
  u16 flags;
  if (turret != NULL) {
    memcpy(&flags, &turret->flags, sizeof(flags));
    if ((flags & 0x30) == 0) {
      return 1.0f;
    }
  }
  return 0.0f;
}

struct CDATA48_s {
  u8 pad0[0xc];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;

// FUNCTION: LEGOBATMAN 0x0044d830
static void *Condition_IAmAInit(AISYS_s *system, char *name,
                                AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(((CDATA48_s *)CDataList)[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044d8a0
static f32 Condition_IAmA(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  // 0x15b0: character type.
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL &&
      *(i16 *)((u8 *)packet->owner->obj + 0x15b0) == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d8e0
static void *Condition_OpponentIsAInit(AISYS_s *system, char *name,
                                       AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(((CDATA48_s *)CDataList)[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044d950
static f32 Condition_OpponentIsA(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (packet != NULL && packet->opponent != NULL &&
      packet->opponent->obj != NULL &&
      *(i16 *)((u8 *)packet->opponent->obj + 0x15b0) == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d990
static f32 Condition_OpponentIsAThreat(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument) {
  if (packet != NULL) {
    if (packet->owner != NULL && packet->owner->obj != NULL &&
        *(f32 *)((u8 *)packet->owner->obj + 0x135c) > 0.0f)
      return 1.0f;
    // 0x1f0 bit 11: opponent is a threat.
    return (f32)((*(u32 *)((u8 *)packet + 0x1f0) >> 11) & 1);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044d9f0
static f32 Condition_OpponentJustPickedUpWeapon(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *argument) {
  if (packet != NULL && packet->opponent != NULL &&
      packet->opponent->obj != NULL &&
      *(f32 *)((u8 *)packet->opponent->obj + 0xb84) > 0.0f)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044da30
static i32 Condition_BeenHitByInit(AISYS_s *sys, char *str,
                                   AISCRIPT_s *script) {
  if (!str || !sys)
    return 0;
  i32 result = 0;
  if (!NuStrICmp(str, "PLAYER"))
    result = 4;
  else if (!NuStrICmp(str, "AI"))
    result = 2;
  else if (!NuStrICmp(str, "BADDY"))
    result = 0x10;
  else if (!NuStrICmp(str, "GOODY"))
    result = 8;
  else if (!NuStrICmp(str, "NEUTRAL"))
    result = 0x20;
  return result;
}

// AISYS_s is opaque here; only player_1 is evidenced.
struct AISysPlayer1_s {
  u8 pad0[0x1698];
  GameObject_s *player_1; // 0x1698
  GameObject_s *player_2; // 0x169c
};

i32 ObjHitObj_Flags(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044db10
static f32 Condition_BeenHitBy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = packet->owner->obj;
  if (obj != NULL && (obj->flags140c & 1) && obj->last_attacker != NULL &&
      ((i32)data & ObjHitObj_Flags(obj->last_attacker)) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044db60
static void *Condition_BeenHitByNamedObjInit(AISYS_s *sys, char *name,
                                             AISCRIPT_s *script) {
  return name != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, name)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044db90
static f32 Condition_BeenHitByNamedObj(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data) {
  GameObject_s *obj = packet->owner->obj;
  if (obj != NULL && data != NULL && (obj->flags140c & 1) &&
      obj->last_attacker != NULL && obj->last_attacker == data)
    return 1.0f;
  return 0.0f;
}

// The packet's owner is the object itself (GameObject_s view of pd0).
#define OWNER(packet) ((GameObject_s *)(packet)->owner)

// FUNCTION: LEGOBATMAN 0x0044dbe0
static f32 Condition_IAmAGoody(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet == NULL || packet->owner == NULL)
    return 0.0f;
  if (OWNER(packet)->flags1f8 & 5)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc10
static f32 Condition_IAmABaddy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL &&
      (OWNER(packet)->flags1f8 & 0x10001) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc40
static f32 Condition_IAmANeutral(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL &&
      (OWNER(packet)->flags1f8 & 4) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dc70
static f32 Condition_IAmAGoodieBaddie(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  if (packet != NULL && packet->owner != NULL &&
      (OWNER(packet)->flags1f8 & 0x10000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dca0
static void *Condition_EitherPlayerIsInit(AISYS_s *sys, char *arg,
                                          AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044dcd0
static f32 Condition_EitherPlayerIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (sys != NULL && argument != NULL &&
      (((AISysPlayer1_s *)sys)->player_1 == argument ||
       ((AISysPlayer1_s *)sys)->player_2 == argument))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd00
static f32 Condition_Player1Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      ((AISysPlayer1_s *)sys)->player_1 == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd30
static f32 Condition_Player2Is(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (sys != NULL && argument != NULL &&
      ((AISysPlayer1_s *)sys)->player_2 == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dd60
static f32 Condition_IAmPlayer2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL) {
    if (player == Player[0]) {
      if (packet->owner->obj == Player[1])
        return 1.0f;
    } else if (player == Player[1]) {
      if (packet->owner->obj == Player[0])
        return 1.0f;
    }
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0093e144
extern i32 force_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

struct GIZFORCE_s {
  u8 pad0[0x1c];
  nuvec_s position; // 0x1c
  u8 pad28[0xa0 - 0x28];
  // bit 0 = enabled, bit 1 = visible, bit 15 = pending
  union {
    u32 runtime_flags; // 0xa0
    u32 flags;
  };
};

i32 GizForce_GameObjUsingForce(GameObject_s *object, GIZFORCE_s *force);

// FUNCTION: LEGOBATMAN 0x0044ddc0
static void *Condition_UsingForceInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(WORLD->gizmoSys2b0c, force_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044de00
static f32 Condition_UsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (GizForce_GameObjUsingForce(packet->owner->obj, (GIZFORCE_s *)argument) !=
      0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044de30
static f32 Condition_PlayerUsingForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  if (GizForce_GameObjUsingForce(player, (GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044de60
static f32 Condition_EitherPlayerUsingForce(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *argument) {
  GIZFORCE_s *force = (GIZFORCE_s *)argument;
  if (GizForce_GameObjUsingForce(player, force) != 0)
    return 1.0f;
  if (GizForce_GameObjUsingForce(player2, force) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044deb0
static void *Condition_OnForcePlatformInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(WORLD->gizmoSys2b0c, force_gizmotype_id, name);
  if (gizmo != NULL) {
    GIZFORCE_s *force = *(GIZFORCE_s **)gizmo;
    if (force != NULL && (force->runtime_flags & 0x100) != 0)
      return force;
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009f78f4
extern "C" struct TERRAIN_SET *CurTerr;

struct ForcePlatAnimData_s {
  u8 pad0[2];
  i16 platform_id; // 0x02
};

struct ForcePlatAnimObj_s {
  ForcePlatAnimObj_s *next; // 0x00
  u8 pad4[0x24 - 4];
  ForcePlatAnimData_s *data; // 0x24
};

struct ForcePlatAnimSet_s {
  u8 pad0[0x24];
  ForcePlatAnimObj_s *objects; // 0x24
};

struct ForcePlatGizmo_s {
  u8 pad0[0x28];
  ForcePlatAnimSet_s *anim_set; // 0x28
};

struct TerrPlatform_s {
  u8 pad0[0x40];
  numtx_s *mtx; // 0x40
  u8 pad44[0x6c - 0x44];
};

struct TerrPlatforms_s {
  u8 pad0[0x68];
  TerrPlatform_s *platforms; // 0x68
};

// FUNCTION: LEGOBATMAN 0x0044df00
static f32 Condition_OnForcePlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && packet != NULL && packet->owner != NULL) {
    GameObject_s *object = packet->owner->obj;
    if (object != NULL &&
        (((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
      i16 platform = *(i16 *)((u8 *)object + 0x24a);
      if (platform == -1)
        return 0.0f;
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
      if (object->position.y >= mtx->m31) {
        for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
             anim = anim->next) {
          if (platform == anim->data->platform_id)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044dfb0
static f32 Condition_PlayerOnForcePlatform(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && player != NULL) {
    GameObject_s *object = player;
    if ((((u8 *)object)[0x24d] != 0 || ((u8 *)object)[0x24e] != 0)) {
      i16 platform = *(i16 *)((u8 *)object + 0x24a);
      if (platform == -1)
        return 0.0f;
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)->platforms[platform].mtx;
      if (object->position.y >= mtx->m31) {
        for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
             anim = anim->next) {
          if (platform == anim->data->platform_id)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e050
static f32 Condition_EitherPlayerOnForcePlatform(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *argument) {
  ForcePlatGizmo_s *force = (ForcePlatGizmo_s *)argument;
  if (force != NULL && player != NULL) {
    i32 players = 0;
    if ((((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
        *(i16 *)((u8 *)player + 0x24a) != -1) {
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)
                         ->platforms[*(i16 *)((u8 *)player + 0x24a)]
                         .mtx;
      if (player->position.y >= mtx->m31)
        players |= 1;
    }
    if (player2 != NULL &&
        (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) &&
        *(i16 *)((u8 *)player2 + 0x24a) != -1) {
      numtx_s *mtx = ((TerrPlatforms_s *)CurTerr)
                         ->platforms[*(i16 *)((u8 *)player2 + 0x24a)]
                         .mtx;
      if (player2->position.y >= mtx->m31)
        players |= 2;
    }
    if (players != 0) {
      for (ForcePlatAnimObj_s *anim = force->anim_set->objects; anim != NULL;
           anim = anim->next) {
        if ((players & 1) &&
            *(i16 *)((u8 *)player + 0x24a) == anim->data->platform_id)
          return 1.0f;
        if ((players & 2) &&
            *(i16 *)((u8 *)player2 + 0x24a) == anim->data->platform_id)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e190
static f32 Condition_ForceBeingUsed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  GIZFORCE_s *force = (GIZFORCE_s *)argument;
  // 0x3c: current user.
  if (force != NULL && ((force->runtime_flags & 0x200000) != 0 ||
                        ((void **)force)[0x3c / 4] != 0))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e1c0
static f32 Condition_PlayerDeflectingPart(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  // 0x1140: the part being deflected.
  if (player != NULL && ((void **)player)[0x1140 / 4] != NULL)
    return 1.0f;
  return 0.0f;
}

struct UnkInterfaceTarget4a {
  char pad0[0x58];
  char name[1];
};
struct UnkInterfaceTarget {
  char pad0[0x40];
  char name[1];
};
struct UnkInterfaceUser {
  char pad0[0x9bc];
  void *target; // 0x9bc
  char pad9c0[0x9db - 0x9c0];
  u8 context; // 0x9db
};

// from saga-pc legogame/gameaiscript.cpp (PlayerUsingPanel)
// FUNCTION: LEGOBATMAN 0x0044e1e0
static i32 FUN_0044e1e0(UnkInterfaceUser *object, char *name) {
  UnkInterfaceTarget4a *target;
  if (object != NULL && object->context == 0x4a &&
      (target = (UnkInterfaceTarget4a *)object->target) != NULL &&
      (name == NULL || NuStrICmp(target->name, name) == 0)) {
    return 1;
  }
  return 0;
}

// Keeps FUN_0044e1e0 alive and static until its callers are in this file.
i32 Unk_InlineUser_0044e1e0(UnkInterfaceUser **o, char **n) {
  return FUN_0044e1e0(o[0], n[0]) + FUN_0044e1e0(o[1], n[1]) +
         FUN_0044e1e0(o[2], n[2]);
}

// from saga-pc legogame/gameaiscript.cpp (PlayerUsingPanel)
// FUNCTION: LEGOBATMAN 0x0044e230
static i32 FUN_0044e230(UnkInterfaceUser *object, char *name) {
  UnkInterfaceTarget *target;
  if (object != NULL && object->context == 0xb &&
      (target = (UnkInterfaceTarget *)object->target) != NULL &&
      (name == NULL || NuStrICmp(target->name, name) == 0)) {
    return 1;
  }
  return 0;
}

// Keeps FUN_0044e230 alive and static until its callers are in this file.
i32 Unk_InlineUser_0044e230(UnkInterfaceUser **o, char **n) {
  return FUN_0044e230(o[0], n[0]) + FUN_0044e230(o[1], n[1]) +
         FUN_0044e230(o[2], n[2]);
}

// from saga-pc legogame/gameaiscript.cpp (PlayerUsingPanel)
// FUNCTION: LEGOBATMAN 0x0044e280
static i32 FUN_0044e280(UnkInterfaceUser *object, char *name) {
  UnkInterfaceTarget *target;
  if (object != NULL && object->context == 0x51 &&
      (target = (UnkInterfaceTarget *)object->target) != NULL &&
      (name == NULL || NuStrICmp(target->name, name) == 0)) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0044e2d0
static f32 Condition_EitherPlayerPullingLever(AISYS_s *sys,
                                              AISCRIPTPROCESS_s *process,
                                              AIPACKET_s *packet, char *str,
                                              void *argument) {
  if (player != NULL && player->b9db == 0x4a) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x58, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0x4a) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x58, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e360
static f32 Condition_EitherPlayerUsingPanel(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *argument) {
  if (player != NULL && player->b9db == 0xb) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0xb) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e3f0
static f32 Condition_EitherPlayerUsingTechno(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *argument) {
  if (player != NULL && player->b9db == 0x51) {
    char *techno = (char *)player->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  if (player2 != NULL && player2->b9db == 0x51) {
    char *techno = (char *)player2->techno;
    if (techno != NULL && (str == NULL || NuStrICmp(techno + 0x40, str) == 0))
      return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00960048
extern i32 lever_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00960a3c
extern i32 buildit_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x009656d8
extern i32 dig_gizmotype_id;
extern i32 blowup_gizmotype_id;

i32 GizForce_AnimComplete(GIZFORCE_s *force);

// FUNCTION: LEGOBATMAN 0x0044e480
static void *Condition_LeverActiveInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  void *lever = NULL;
  if (name != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(WORLD->gizmoSys2b0c, lever_gizmotype_id, name);
    if (gizmo != NULL && *(void **)gizmo != NULL)
      lever = *(void **)gizmo;
  }
  return lever;
}

// FUNCTION: LEGOBATMAN 0x0044e4d0
static f32 Condition_LeverActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x94] & 0x80))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e4f0
static f32 Condition_EitherPlayerWearingHelmet(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *argument) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e500
static void *Condition_ForceCompleteInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(WORLD->gizmoSys2b0c, force_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e540
static f32 Condition_ForceComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (argument != NULL && GizForce_Complete((GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e570
static f32 Condition_ForceFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (argument != NULL && GizForce_AnimComplete((GIZFORCE_s *)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e5a0
static void *Condition_BuildItCompleteInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  return GizmoFindByName(WORLD->gizmoSys2b0c, buildit_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x0044e5d0
static f32 Condition_BuildItComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (argument != NULL) {
    u8 *build = *(u8 **)argument;
    if (build != NULL && build[0x71] == 2)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e5f0
static void *Condition_DigCompleteInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  return GizmoFindByName(WORLD->gizmoSys2b0c, dig_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x0044e620
static f32 Condition_DigComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (argument != NULL) {
    u8 *dig = *(u8 **)argument;
    if (dig != NULL && *(i16 *)(dig + 0x70) == 1)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e650
static void *Condition_BlowupInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  return GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x0044e680
static f32 Condition_BlowupBlownup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (argument != NULL &&
      GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 0, 1) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e6c0
static void *Condition_BlowupBeenPickedUpInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script) {
  GIZMO_s *gizmo =
      GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, name);
  return gizmo != NULL ? *(void **)gizmo : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e700
static f32 Condition_BlowupBeenPickedUp(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x122] & 1))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e720
static void *Condition_IsAliveInit(AISYS_s *sys, char *arg,
                                   AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

struct AIGroupUnk_s {
  u8 pad0[7];
  u8 count; // 0x07
  u8 pad8[0xc - 8];
  GameObject_s *members[1]; // 0x0c
};

struct IsAliveAIUnk_s {
  u8 pad0[0x144];
  AIGroupUnk_s *group; // 0x144
};

struct IsAliveObjUnk_s {
  u8 pad0[4];
  IsAliveAIUnk_s *ai; // 0x04
};

// FUNCTION: LEGOBATMAN 0x0044e750
static f32 Condition_IsAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  IsAliveObjUnk_s *object = (IsAliveObjUnk_s *)argument;
  GameObject_s *member;
  i32 index;
  i32 count;
  if (object != NULL) {
    if (object->ai->group != NULL) {
      count = object->ai->group->count;
      for (index = 0; index < count; ++index) {
        if (object->ai->group->members[index] != NULL &&
            (object->ai->group->members[index]->flags1fc & 1) != 0 &&
            (object->ai->group->members[index]->flags1fc & 0x1000) != 0 &&
            object->ai->group->members[index]->b257 == 0) {
          return 1.0f;
        }
      }
    } else {
      member = (GameObject_s *)object;
      if ((member->flags1fc & 0x1000) != 0 && member->b257 == 0) {
        return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e7e0
static void *Condition_AIOverrideControlInit(AISYS_s *sys, char *arg,
                                             AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e810
static f32 Condition_AIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || (object = (GameObject_s *)packet->owner) == NULL)
      return 0.0f;
  }
  if (object->flags1fc & 0x100)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e850
static void *Condition_IsOnScreenInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  return arg != NULL && GetNamedAPIObjectFn != NULL
             ? GetNamedAPIObjectFn(sys, arg)
             : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e880
static f32 Condition_IsOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  u8 *object = (u8 *)argument;
  if (object == NULL) {
    if (packet == NULL || (object = (u8 *)packet->owner) == NULL)
      return 0.0f;
  }
  // 0x254: the model's draw result.
  if (object[0x254] != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e8c0
static void *Condition_OffScreenTimerInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044e8f0
static f32 Condition_OffScreenTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    object =
        packet != NULL && packet->owner != NULL ? packet->owner->obj : NULL;
  }
  if (object != NULL)
    return *(f32 *)((u8 *)object + 0x1438);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e930
static f32 Condition_PlayerOnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (player != NULL &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e960
static f32 Condition_OnGround(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    u8 *object = (u8 *)packet->owner->obj;
    if (object != NULL && (object[0x24d] != 0 || object[0x24e] != 0))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e9a0
static f32 Condition_InMud(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    GameObject_s *object = packet->owner->obj;
    if (object != NULL && object->b24f == 6)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044e9d0
static void *Condition_RidingElephantInWaterInit(AISYS_s *sys, char *name,
                                                 AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044ea10
static f32 Condition_PlayerOnElephantInWater(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet->owner == NULL || (object = packet->owner->obj) == NULL)
      return 0.0f;
  }
  GameObject_s *rider = object->p1158;
  if (rider != NULL && object->b9db == 0x3b &&
      *(i16 *)((u8 *)rider + 0x15b0) == 0x2c && rider->b24f == 1)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ea70
static f32 Condition_BeenAlerted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    GameObject_s *object = packet->owner->obj;
    // 0x13d8: alert target.
    if (object != NULL && *(void **)((u8 *)object + 0x13d8) != NULL)
      return 1.0f;
  }
  return 0.0f;
}

i32 NuSpecialGetInstanceix(nuhspecial_s *special);
extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOBATMAN 0x0044eaa0
static void *Condition_OnObjectInit(AISYS_s *sys, char *name,
                                    AISCRIPT_s *script) {
  nuhspecial_s special;
  if (CurTerr != NULL && NuSpecialFind(WORLD->scn140, &special, name, 1) != 0)
    return (void *)FindPlatInst(NuSpecialGetInstanceix(&special));
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044eb10
static f32 Condition_PlayerOnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  i32 platform = (i32)argument;
  if (player != NULL && platform != -1 &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
      *(i16 *)((u8 *)player + 0x24a) == platform &&
      *(i16 *)((u8 *)player + 0x15b8) == platform)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044eb60
static f32 Condition_EitherPlayerOnObject(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *argument) {
  i32 platform = (i32)argument;
  if (player != NULL && platform != -1 &&
      (((u8 *)player)[0x24d] != 0 || ((u8 *)player)[0x24e] != 0) &&
      *(i16 *)((u8 *)player + 0x24a) == platform &&
      *(i16 *)((u8 *)player + 0x15b8) == platform)
    return 1.0f;
  if (player2 != NULL && platform != -1 &&
      (((u8 *)player2)[0x24d] != 0 || ((u8 *)player2)[0x24e] != 0) &&
      *(i16 *)((u8 *)player2 + 0x24a) == platform &&
      *(i16 *)((u8 *)player2 + 0x15b8) == platform)
    return 1.0f;
  return 0.0f;
}

// The game's own copy; the AI library's is in gameapi/ai/aisys/AIBugPit.cpp.
// FUNCTION: LEGOBATMAN 0x0044ec00
static void *Batman_Condition_LocatorRangeInit(AISYS_s *sys, char *arg,
                                               AISCRIPT_s *script) {
  return arg != NULL ? AIPathFindLocator(sys, arg) : NULL;
}
static inline f32 NuFmin(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x0044ec20
static f32 Condition_EitherPlayerLocatorRangeXZ(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *data) {
  nuvec_s difference;
  AILocator44_s *locator = (AILocator44_s *)data;
  if (locator == NULL && process != NULL)
    locator = (AILocator44_s *)process->locator;
  if (locator != NULL) {
    f32 first = 1.0e9f;
    f32 second = 1.0e9f;
    if (player != NULL)
      first = NuVecXZDist(&player->position, &locator->pos, &difference);
    if (player2 != NULL)
      second = NuVecXZDist(&player2->position, &locator->pos, &difference);
    return NuFmin(first, second);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x0044ed00
static f32 Condition_OnObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    u8 *object = (u8 *)packet->owner->obj;
    i32 platform = (i32)argument;
    if (object != NULL && platform != -1 &&
        (object[0x24d] != 0 || object[0x24e] != 0) &&
        *(i16 *)(object + 0x24a) == platform &&
        *(i16 *)(object + 0x15b8) == platform)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ed70
static f32 Condition_OnSameObjectAsPlayer(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *argument) {
  if (packet != NULL && packet->owner != NULL && player != NULL) {
    u8 *object = (u8 *)packet->owner->obj;
    u8 *other = (u8 *)player;
    if ((object[0x24d] != 0 || object[0x24e] != 0) &&
        (other[0x24d] != 0 || other[0x24e] != 0) &&
        *(i16 *)(object + 0x24a) != -1 &&
        *(i16 *)(object + 0x24a) == *(i16 *)(other + 0x24a) &&
        *(i16 *)(object + 0x15b8) == *(i16 *)(other + 0x15b8))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ee00
static f32 Condition_SpawnCount(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  // 0x204: respawn count.
  if (packet != NULL)
    return (f32) * (u32 *)((u8 *)packet + 0x204);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ee30
static f32 Condition_BehindCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (obj != NULL) {
      nuvec_s delta;
      NuVecSub(&delta, &obj->v80, &GameCam->position);
      if (delta.x * GameCam->dir.x + delta.y * GameCam->dir.y +
              delta.z * GameCam->dir.z <
          0.0f)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044eed0
static void *Condition_LocatorOnScreenInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  return AIPathFindLocator(sys, name);
}

i32 NuCameraClipTestSphere(nuvec_s *pos, f32 radius, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x0044eef0
static f32 Condition_LocatorOnScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  u8 *locator = (u8 *)argument;
  if (locator == NULL)
    locator = (u8 *)process->locator;
  if (locator != NULL && NuCameraClipTestSphere((nuvec_s *)(locator + 0x10),
                                                0.0f, &numtx_identity) == 0)
    return 1.0f;
  return 0.0f;
}

u32 ObjBlocking(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0044ef40
static f32 Condition_Blocking(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    GameObject_s *object = packet->owner->obj;
    if (object != NULL && ObjBlocking(object) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ef80
static void *Condition_BeenHitInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044efb0
static f32 Condition_BeenHit(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object =
        packet != NULL && packet->owner != NULL ? packet->owner->obj : NULL;
  if (object != NULL &&
      (object->flicker_time > 0.0f || (object->flags140c & 1)))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f000
static void *Condition_BeenHitByBatarangInit(AISYS_s *sys, char *name,
                                             AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044f030
static f32 Condition_BeenHitByBatarang(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->owner == NULL ||
        (object = packet->owner->obj) == NULL)
      return 0.0f;
  }
  if (object->flags140c & 2)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f070
static void *Condition_BeenHitByWhipInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  return name != NULL ? GetNamedGameObject(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x0044f0a0
static f32 Condition_BeenHitByWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->owner == NULL ||
        (object = packet->owner->obj) == NULL)
      return 0.0f;
  }
  if (object->flags140c & 4)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f0e0
static f32 Condition_HoverPhase(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL)
    return (f32)((u8 *)packet->owner->obj)[0x131c];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f110
static void *Condition_HitPointsInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044f150
static f32 Condition_HitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    object =
        packet != NULL && packet->owner != NULL ? packet->owner->obj : NULL;
  }
  if (object != NULL)
    return (f32)((i8 *)object)[0x15c7];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f190
static f32 Condition_CollidingWithOpponent(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument) {
  // 0x1f0: colliding-objects mask; 0x1e8: collision identity mask.
  if (packet != NULL && packet->opponent != NULL && packet->owner != NULL &&
      (*(unsigned __int64 *)((u8 *)packet->owner + 0x1f0) &
       *(unsigned __int64 *)((u8 *)packet->opponent + 0x1e8)) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f1e0
static f32 Condition_CollidingWithObject(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  char *name;
  if (NuStrICmp(str, "Player") == 0) {
    if (((AISysPlayer1_s *)sys)->player_1 != NULL &&
        (OWNER(packet)->collide_with & player->collide_mask) != 0)
      return 1.0f;
    if (((AISysPlayer1_s *)sys)->player_2 != NULL &&
        (OWNER(packet)->collide_with & player2->collide_mask) != 0)
      return 1.0f;
  } else if ((name = NuStrIStr(str, "PlayerTakenOver=")) != NULL) {
    name += 16;
    for (i32 i = 0; i < 8; i++) {
      if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) &&
          NuStrICmp(Player[i]->p54->file, name) == 0 &&
          (OWNER(packet)->collide_with & Player[i]->collide_mask) != 0)
        return 1.0f;
    }
  } else {
    GameObject_s *obj = GetNamedGameObject(sys, str);
    if (obj != NULL && (OWNER(packet)->collide_with & obj->collide_mask) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// Keeps FUN_0044e280 alive and static until its callers are in this file.
i32 Unk_InlineUser_0044e280(UnkInterfaceUser **o, char **n) {
  return FUN_0044e280(o[0], n[0]) + FUN_0044e280(o[1], n[1]) +
         FUN_0044e280(o[2], n[2]);
}

// FUNCTION: LEGOBATMAN 0x0044f390
static f32 Condition_Colliding(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  // 0x1f0: 64-bit mask of objects being collided with.
  if (packet != NULL && packet->owner != NULL &&
      *(unsigned __int64 *)((char *)packet->owner + 0x1f0) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f3c0
static void *Condition_XYZPosInit(AISYS_s *sys, char *name,
                                  AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044f400
static f32 Condition_XPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object =
        packet != NULL && packet->owner != NULL ? packet->owner->obj : NULL;
  if (object != NULL)
    return object->v80.x;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f440
static f32 Condition_YPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object =
        packet != NULL && packet->owner != NULL ? packet->owner->obj : NULL;
  if (object != NULL)
    return object->v80.y;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f480
static f32 Condition_ZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL)
    object =
        packet != NULL && packet->owner != NULL ? packet->owner->obj : NULL;
  if (object != NULL)
    return object->v80.z;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f4c0
static f32 Condition_PlayerXPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.x;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f4e0
static f32 Condition_PlayerYPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.y;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f500
static f32 Condition_PlayerZPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (player != NULL)
    return player->v80.z;
  return 0.0f;
}

int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x0044f520
static void *Condition_IsSetAliveInit(AISYS_s *sys, char *arg,
                                      AISCRIPT_s *script) {
  if (arg != NULL) {
    if (NuStrICmp(arg, "myset") == 0)
      return (void *)-1;
    i32 set = NuAToI(arg);
    if (set >= 1 && set <= 16)
      return (void *)set;
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009c5b58
extern u8 aicreature_sets_alive[16];

// FUNCTION: LEGOBATMAN 0x0044f570
static f32 Condition_IsSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  i32 set = (i32)argument;
  if (set == -1)
    set = ((u8 *)process)[0xb4];
  if (set != 0 && aicreature_sets_alive[set - 1] != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f5a0
static f32 Condition_NumInSetAlive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  i32 set = (i32)argument;
  if (set == -1)
    set = ((u8 *)process)[0xb4];
  if (set != 0)
    return aicreature_sets_alive[set - 1];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f5e0
static f32 Condition_Context(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    return packet->owner->obj->b9db;
  return -1.0f;
}

// GLOBAL: LEGOBATMAN 0x0096052c
extern i32 g_unk0096052c;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;

// FUNCTION: LEGOBATMAN 0x0044f620
static i32 Condition_InContextInit(AISYS_s *sys, char *name,
                                   AISCRIPT_s *script) {
  if (NuStrICmp(name, "DEACTIVATED") == 0)
    return 0x17;
  if (NuStrICmp(name, "FORCEDBACK") == 0)
    return 0x22;
  if (NuStrICmp(name, "GRAB") == 0)
    return 0x38;
  if (NuStrICmp(name, "EAT") == 0)
    return 0x3f;
  if (NuStrICmp(name, "FORCEPUSHED") == 0)
    return 0x1c;
  if (NuStrICmp(name, "FORCEPUSH") == 0)
    return 0x1b;
  if (NuStrICmp(name, "GETIN") == 0)
    return 0x3c;
  if (NuStrICmp(name, "BALLOONING") == 0)
    return 0x5d;
  if (NuStrICmp(name, "STUNNED") == 0)
    return 0x5a;
  if (NuStrICmp(name, "FLOAT") == 0)
    return 0x4b;
  if (NuStrICmp(name, "GRAPPLE") == 0)
    return 0x46;
  if (NuStrICmp(name, "GRAPPLEBATARANG") == 0)
    return 0x6b;
  if (NuStrICmp(name, "GRAPPLECATCH") == 0)
    return 0x6c;
  if (NuStrICmp(name, "BIGJUMP") == 0)
    return 0x1f;
  if (NuStrICmp(name, "FLOAT") == 0)
    return 0x4b;
  if (NuStrICmp(name, "SHOOT") == 0)
    return 0xa;
  if (NuStrICmp(name, "LEDGE") == 0)
    return 0x5b;
  if (NuStrICmp(name, "ZAP") == 0)
    return 0x16;
  if (NuStrICmp(name, "ElectricZap") == 0)
    return 0x7b;
  if (NuStrICmp(name, "SpecialMove_Victim") == 0)
    return g_unk0096052c;
  if (NuStrICmp(name, "SpecialMove_Attacker") == 0)
    return LEGOCONTEXT_SPECIALMOVE;
  return 0x7c;
}

// FUNCTION: LEGOBATMAN 0x0044f8c0
static f32 Condition_InContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL &&
      packet->owner->obj->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f900
static f32 Condition_OpponentContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (packet != NULL && packet->opponent != NULL &&
      packet->opponent->obj != NULL &&
      packet->opponent->obj->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044f940
static f32 Condition_EitherPlayerInContext(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *argument) {
  if (player != NULL && player->b9db == (i32)argument)
    return 1.0f;
  if (player2 != NULL && player2->b9db == (i32)argument)
    return 1.0f;
  return 0.0f;
}
// FUNCTION: LEGOBATMAN 0x0044f980
static i32 Condition_InLayerInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (!NuStrICmp(str, "WATER"))
    return 1;
  if (!NuStrICmp(str, "MUDKILL") || !NuStrICmp(str, "HAZARD"))
    return 6;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0044f9e0
static f32 Condition_InLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL &&
      (i8)OWNER(packet)->b24f == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fa10
static f32 Condition_OpponentInLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (packet != NULL && packet->opponent != NULL &&
      (i8)((GameObject_s *)packet->opponent)->b24f == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fa40
static void *Condition_OnDynamicGrappleInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x0044fa80
static f32 Condition_OnDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL) {
    if (packet == NULL || packet->owner == NULL ||
        (object = packet->owner->obj) == NULL)
      return 0.0f;
  }
  if (object->b9db == 0x46 || object->b9db == 0x6b || object->b9db == 0x6c) {
    u8 *grapple = (u8 *)object->techno;
    if (grapple != NULL && grapple[0x1c] != 0)
      return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095fc30
extern i32 grapple_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00961394
extern i32 ledge_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x0096048c
extern i32 g_unk0096048c;

// FUNCTION: LEGOBATMAN 0x0044fae0
static void *Condition_OnGrappleInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  if (name != NULL && sys != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(WORLD->gizmoSys2b0c, grapple_gizmotype_id, name);
    if (gizmo != NULL)
      return *(void **)gizmo;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fb30
static f32 Condition_OnGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    GameObject_s *object = packet->owner->obj;
    if (object->b9db == 0x46 || object->b9db == 0x6b || object->b9db == 0x6c) {
      void *grapple = object->techno;
      if (grapple != NULL && (argument == NULL || argument == grapple))
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fb90
static void *Condition_EitherPlayerOnLedgeInit(AISYS_s *sys, char *name,
                                               AISCRIPT_s *script) {
  if (name != NULL && sys != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, name);
    if (gizmo != NULL)
      return *(void **)gizmo;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fbe0
static f32 Condition_EitherPlayerOnLedge(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *object = Player[i];
      if (object != NULL && (object->flags1fc & 0x1000) && object->b257 == 0 &&
          object->b9db == g_unk0096048c) {
        void *ledge = object->techno;
        if (ledge != NULL && (argument == NULL || argument == ledge))
          return 1.0f;
      }
    }
  }
  return 0.0f;
}
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);

// parked (no annotation, does not compile): LEGOBATMAN 0x0044cfb0
// does not compile yet: C2143: syntax error : missing ';' before '*'
#if 0
struct AISYS {              // size 0x1398
    void *storage;          // 0x0000
    VARIPTR storage_end;    // 0x0004
    VARIPTR storage_cursor; // 0x0008
    i32 storage_size;       // 0x000c
    AIPATHSYS *path_sys;    // 0x0010

    i32 creature_count; // 0x0014

    AICREATURE *creatures;      // 0x0018
    NULISTHDR scripts;          // 0x001c
    i32 locator_count;          // 0x0024
    AILOCATOR *locators;        // 0x0028
    i32 locator_set_count;      // 0x002c
    AILOCATORSET *locator_sets; // 0x0030
    i32 area_count;             // 0x0034
    AIAREA *areas;              // 0x0038
    AIGROUP groups[16];         // 0x003c
    i32 antinode_count;         // 0x137c
    AIANTINODE *antinodes;      // 0x1380
    u8 next_area_check;         // 0x1384
    u8 goody_idx;               // 0x1385

    i16 reset_flags; // 0x1386

    void *game_sys;             // 0x1388
    struct APIOBJECT *player_1; // 0x138c
    struct APIOBJECT *player_2; // 0x1390
    struct NUGSCN_s *scene;     // 0x1394
};

typedef struct AILOCATORSET { // size 0x1c
    char name[0x10];          // 0x00
    i8 locator_count;         // 0x10
    u8 unknown_11[3];         // 0x11
    u8 *locator_entries;      // 0x14
    u8 *assigned;             // 0x18
} AILOCATORSET;

typedef struct AIGROUP {           // size 0x134
    struct APIOBJECT *leader;      // 0x000
    i16 rotation_speed;            // 0x004
    u8 row_count;                  // 0x006
    u8 member_count;               // 0x007
    u8 count_across;               // 0x008
    u8 unknown_09[3];              // 0x009
    struct APIOBJECT *members[16]; // 0x00c
    i32 member_is_alive;           // 0x04c

    union { // size 0x4
        u32 flags;

        struct {                      // size 0x4
            u32 flags_bits_0_1 : 2;   // 0x050:0
            u32 is_reversed : 1;      // 0x050:2
            u32 flags_bit_3 : 1;      // 0x050:3
            u32 is_row_turning : 1;   // 0x050:4
            u32 flags_bits_5_31 : 27; // 0x050:5
        };
    }; // 0x050

    AIROW rows[4]; // 0x054
    f32 radius;    // 0x124
    f32 x_spacing; // 0x128
    f32 z_spacing; // 0x12c
    f32 max_speed; // 0x130
} AIGROUP;

typedef struct APIOBJECT {                          // size 0x2b8
    struct gameobject_s *owner;                     // 0x000
    AIPACKET *ai;                                   // 0x004
    u8 unknown_008[0x48];                           // 0x008
    struct CHARACTER_MODEL_LAYERS *character_model; // 0x050
    struct characterdata_s *character_data;         // 0x054
    u16 facing_angle;                               // 0x058
    u16 movement_facing_angle;                      // 0x05a
    NUVEC position;                                 // 0x05c
    NUVEC velocity;                                 // 0x068
    NUVEC previous_velocity;                        // 0x074
    NUVEC collision_position;                       // 0x080
    NUVEC start_position;                           // 0x08c
    NUVEC initial_position;                         // 0x098
    f32 scaled_radius;                              // 0x0a4
    u8 unknown_a8[0x4];                             // 0x0a8
    f32 collision_radius;                           // 0x0ac

    u8 unknown_0b0[0xc8];           // 0x0b0
    NUVEC collision_min;            // 0x178
    NUVEC collision_max;            // 0x184
    u8 unknown_190[0x24];           // 0x190
    NUVEC last_safe_position;       // 0x1b4
    NUVEC previous_position;        // 0x1c0
    NUVEC respawn_position;         // 0x1cc
    f32 respawn_timer;              // 0x1d8
    f32 bounds_radius;              // 0x1dc
    f32 bounds_half_height;         // 0x1e0
    u8 unknown_1e4[0x4];            // 0x1e4
    u32 collision_identity_mask[2]; // 0x1e8
    u32 collision_contact_mask[2];  // 0x1f0

    u32 motion_flags; // 0x1f8

    union { // size 0x4
        u32 flags_low;

        struct {                      // size 0x4
            u32 : 17;                 // 0x1fc:0
            u32 ignore_antinodes : 1; // 0x1fc:17
            u32 : 14;                 // 0x1fc:18
        };
    }; // 0x1fc

    u8 unknown_200[0xc];                                          // 0x200
    nuhspecial_s collision_special;                               // 0x20c
    u8 unknown_218_b[0x8];                                        // 0x218
    f32 water_height;                                             // 0x220
    u8 unknown_224[0x4];                                          // 0x224
    f32 velocity_magnitude;                                       // 0x228
    f32 horizontal_velocity_magnitude;                            // 0x22c
    f32 view_distance;                                            // 0x230
    f32 hear_distance;                                            // 0x234
    f32 max_view_height;                                          // 0x238
    f32 min_view_height;                                          // 0x23c
    f32 ai_visibility_extension;                                  // 0x240
    u8 unknown_244[0x18];                                         // 0x244
    f32 previous_animation_root_time;                             // 0x25c
    f32 previous_blend_target_root_time;                          // 0x260
    struct CHARACTERANIM_CONFIG *previous_animation_root_info;    // 0x264
    struct CHARACTERANIM_CONFIG *previous_blend_target_root_info; // 0x268
    u8 unknown_26c[0xc];                                          // 0x26c
    u16 pitch_angle;                                              // 0x278
    u8 unknown_27a[0x2];                                          // 0x27a
    u16 roll_angle;                                               // 0x27c
    i16 supporting_platform_id;                                   // 0x27e
    i8 locator_name_index;                                        // 0x280
    u8 grounded;                                                  // 0x281
    u8 unknown_282[9];                                            // 0x282
    u8 dead;                                                      // 0x28b
    u8 unknown_28c;                                               // 0x28c
    u8 object_id;                                                 // 0x28d
    u8 unknown_28e[0x4];                                          // 0x28e
    u16 ai_collision_priority;                                    // 0x292
    u16 ai_resolved_collision_priority;                           // 0x294
    u8 unknown_296[0x2];                                          // 0x296
    struct APIOBJECT *collision_link;                             // 0x298
    u8 unknown_29c[0x4];                                          // 0x29c
    u32 collision_exclusion_mask[2];                              // 0x2a0
    u64 awareness;                                                // 0x2a8
    u32 ai_area_mask[2];                                          // 0x2b0
} APIOBJECT;

typedef struct AIROW {          // size 0x34
    AIPATHINFO path_info;       // 0x00
    NUVEC position;             // 0x18
    i32 rotation;               // 0x24
    AIPATHCNX *next_connection; // 0x28
    u8 next_direction;          // 0x2c
    u8 is_alive;                // 0x2d
    u8 unknown_2e[2];           // 0x2e

    union { // size 0x4
        u32 flags;

        struct {                      // size 0x4
            u32 is_clockwise : 1;     // 0x30:0
            u32 is_turning : 1;       // 0x30:1
            u32 flags_bits_2_31 : 30; // 0x30:2
        };
    }; // 0x30
} AIROW;

void AILocatorSet_CheckLocatorsStillAssigned(AISYS *, AILOCATORSET *);

#endif

// FUNCTION: LEGOBATMAN 0x0044d2d0
static f32 Condition_PrefersBrawling(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  if (packet != NULL && packet->owner != NULL) {
    u32 flags = OWNER(packet)->p54->model_flags;
    if (flags & 0x80000000)
      return 1.0f;
    if (!(flags & 0x80))
      return 1.0f;
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;

i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
i32 NuSpecialExistsFn(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x0044d800
static f32 Condition_IAmAPartyCharacter(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  if (packet != NULL && packet->owner != NULL && OWNER(packet)->b24c != -1)
    return 1.0f;
  return 0.0f;
}

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
i32 GizmoGetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo);

struct FLOWBOX_s {
  u8 pad0[0xa];
  u8 state_flags_low; // 0x0a
};

Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);
i32 GizmoPickup_BeenTurnedOn(Unk_WorldInfo5220Entry *pickup);

// GLOBAL: LEGOBATMAN 0x009ccb00
extern i32 radios_playing;

// Only the fields the conditions read are evidenced.
struct GAMESAVE_s {
  u8 pad0[0xb];
  u8 music_enabled; // 0x0b
  u8 pad0c[0x77d0 - 0xc];
  struct {
    u8 pad0[0xb];
    u8 area_complete; // 0x0b
  } area_save[1];     // 0x77d0, 12 bytes each
};

// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;

i32 CharIDFromName(char *name);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

AREADATA *Area_FindByName(char *name, i32 *indexDest);

// Fields of the AI process embedded at GameObject_s 0x290 (+0xe4 opponent,
// +0xe8 opponent metric) and the 0x480 flag word.
struct GameObjectAIView_s {
  u8 pad0[0x374];
  APIOBJECT_s *opponent; // 0x374
  f32 opponent_metric;   // 0x378
  u8 pad37c[0x480 - 0x37c];
  u32 flags480; // 0x480
};

// GLOBAL: LEGOBATMAN 0x00936468
extern i16 id_BAT;

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
GIZMOBLOWUPTYPE_s *GizmoBlowup_FindType(char *name, WORLDINFO_s *world);

GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object,
                                       GIZMOBLOWUPTYPE_s *type);
i32 SuperCarry_Carrying(GameObject_s *object);

// GLOBAL: LEGOBATMAN 0x00960500
extern i32 g_unk00960500;

struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *anim, i32 context, i32 a, i32 b);

struct Unk663db0Entry *RideObject_FindByObj(GameObject_s *key);

// GLOBAL: LEGOBATMAN 0x009ccafc
extern char g_Unk_009ccafc_bytes[2];

i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);

static inline GameObject_s *ApiObj(APIOBJECT_s *api) {
  if (api != NULL)
    return api->obj;
  return NULL;
}

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATH_s *set, char *name);

// GLOBAL: LEGOBATMAN 0x009c5fc8
extern nuvec_s g_unk009c5fc8; // alert position
// GLOBAL: LEGOBATMAN 0x009c5ffc
extern f32 g_unk009c5ffc; // alert timer

extern nuvec_s v001;

AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x0044fc70
static f32 Condition_Player2Active(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (player2 != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fc90
static void *Condition_NumBaddiesInit(AISYS_s *sys, char *name,
                                      AISCRIPT_s *script) {
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0044fca0
static f32 Condition_NumBaddies(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  i32 count = 0;
  GameObject_s *object = Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
        (object->flags1f8 & 1))
      ++count;
  }
  return (f32)count;
}

// FUNCTION: LEGOBATMAN 0x0044fd00
static void *Condition_NumForceObjectsInit(AISYS_s *system, char *name,
                                           AISCRIPT_s *script) {
  i32 flags = 0;
  if (name != NULL && system != NULL) {
    if (NuStrIStr(name, "throwable") != NULL)
      flags = 1;
    if (NuStrIStr(name, "inrange") != NULL)
      flags |= 2;
  }
  return (void *)flags;
}

// Counts nothing, as saga-pc's: both arms return 0.
// FUNCTION: LEGOBATMAN 0x0044fd60
static f32 Condition_NumForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  if (OWNER(packet) == NULL)
    return 0.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA_s *LDataList;
// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca898
extern LEVELDATA_s *LastLData;

// FUNCTION: LEGOBATMAN 0x0044fd70
static void *Condition_BeenToLevelInit(AISYS_s *system, char *arg,
                                       AISCRIPT_s *script) {
  if (arg != NULL && system != NULL && WORLD->area != NULL) {
    for (i32 area_level = 0; area_level < WORLD->area->level_count;
         ++area_level) {
      if (NuStrICmp(arg, LDataList[WORLD->area->levels[area_level]].name) == 0)
        return (void *)area_level;
    }
  }
  return (void *)-1;
}

struct GRVLevelEnt;
// GLOBAL: LEGOBATMAN 0x009ca958
extern GRVLevelEnt *LevelProgressData;

// FUNCTION: LEGOBATMAN 0x0044fe20
static f32 Condition_BeenToLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *void_arg) {
  i32 area_level = (i32)void_arg;
  if (area_level != -1)
    return (
        f32)(*(u32 *)((u8 *)LevelProgressData + area_level * 0x2e90 + 0x2800) &
             1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044fe70
static void *Condition_LastLevelInit(AISYS_s *system, char *name,
                                     AISCRIPT_s *script) {
  if (name != NULL && system != NULL && WORLD->area != NULL) {
    for (i32 index = 0; index < LEVELCOUNT; ++index) {
      if (NuStrICmp(name, LDataList[index].name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044fef0
static f32 Condition_LastLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (LastLData != NULL && LastLData->index == (i32)argument)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x0044ff10
static void *Condition_MessageInit(AISYS_s *system, char *name,
                                   AISCRIPT_s *script) {
  void *message = NULL;
  if (name != NULL && system != NULL && gizaimessagesys != NULL) {
    message = CheckGizAIMessage(gizaimessagesys, name, NULL);
  }
  return message;
}

// FUNCTION: LEGOBATMAN 0x0044ff50
static f32 Condition_Message(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *argument) {
  if (argument != NULL)
    return ((f32 *)argument)[0x28 / 4];
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0044ff70
static void *Condition_ScriptParamInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  if (name != NULL) {
    for (i32 index = 0; index < 4; ++index) {
      if (script->params[index].name != NULL &&
          NuStrICmp(script->params[index].name, name) == 0)
        return (void *)index;
    }
    return (void *)NuAToI(name);
  }
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x0044ffd0
static f32 Condition_ScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  i32 index = (i32)argument;
  if (index >= 0)
    return process->params[index];
  return 0.0f;
}

i32 NuSpecialExistsFn(nuhspecial_s *special);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x0044fff0
static void *Condition_AnimationFinishedInit(AISYS_s *sys, char *name,
                                             AISCRIPT_s *script) {
  nuhspecial_s special;
  NuSpecialFind(WORLD->scn140, &special, name, 1);
  return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special)
                                          : NULL;
}

float NuAnimEndFrameOld(void *data);

// FUNCTION: LEGOBATMAN 0x00450050
static f32 Condition_AnimationFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *argument) {
  nuinstanim_s *animation = (nuinstanim_s *)argument;
  if (animation != NULL && !(animation->flags50 & 1)) {
    void *data = WORLD->scn140->instance_animation_data[animation->anim_ix];
    if (data != NULL && animation->ltime >= NuAnimEndFrameOld(data))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004500c0
static void *Condition_RigidAnimFrameInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  nuhspecial_s special;
  NuSpecialFind(WORLD->scn140, &special, name, 1);
  return NuSpecialExistsFn(&special) != 0 ? NuSpecialGetInstAnim(&special)
                                          : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450120
static f32 Condition_RigidAnimFrame(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  nuinstanim_s *animation = (nuinstanim_s *)argument;
  if (animation != NULL)
    return animation->ltime;
  return 1.0f;
}

struct CUTINFO_s *CutScene_Find(cutsys_s *system, char *name);
i32 instNuGCutSceneIsFinished(void *instance);

struct CUTINFO_s {
  u8 pad0[4];
  u8 *instance; // 0x04, byte 0x88 bit 1: started
};

// FUNCTION: LEGOBATMAN 0x00450140
static void *Condition_CutSceneStartedInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450170
static f32 Condition_CutSceneStarted(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  CUTINFO_s *cut = (CUTINFO_s *)argument;
  if (cut != NULL && cut->instance != NULL && (cut->instance[0x88] & 2) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004501a0
static void *Condition_CutSceneFinishedInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script) {
  return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x004501d0
static f32 Condition_CutSceneFinished(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  CUTINFO_s *cut = (CUTINFO_s *)argument;
  if (cut != NULL && cut->instance != NULL &&
      instNuGCutSceneIsFinished(cut->instance) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450200
static void *Condition_CutSceneExistsInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450230
static f32 Condition_CutSceneExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (argument != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450240
static void *Condition_CutScenePlayingInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  return (void *)CutScene_Find((cutsys_s *)WORLD->cutscene_sys, name);
}

// FUNCTION: LEGOBATMAN 0x00450270
static f32 Condition_CutScenePlaying(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  return 0.0f;
}

struct SOCK_s;
SOCK_s *FindSock(SOCKSYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00450280
static void *Condition_PlayerInSockInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script) {
  return FindSock(WORLD->sock_sys, name);
}

// FUNCTION: LEGOBATMAN 0x004502b0
static f32 Condition_PlayerInSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (argument != NULL && WORLD->sock_sys != NULL &&
      &WORLD->sock_sys->socks[player->sock_position.sock_index] == argument)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450300
static f32 Condition_SockDistanceToPlayer(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  if (packet != NULL && packet->owner != NULL && player != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (player->sock_position.sock_index != -1 &&
        player->sock_position.sock_index == obj->sock_position.sock_index)
      return MidDistanceFromSockStart(WORLD->sock_sys, &player->sock_position) -
             MidDistanceFromSockStart(WORLD->sock_sys, &obj->sock_position);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004503b0
static f32 Condition_SockDistanceToOpponent(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *data) {
  if (packet != NULL && packet->owner != NULL && packet->opponent != NULL) {
    GameObject_s *obj = packet->owner->obj;
    GameObject_s *opponent = packet->opponent->obj;
    if (obj != NULL && opponent != NULL &&
        opponent->sock_position.sock_index != -1 &&
        opponent->sock_position.sock_index == obj->sock_position.sock_index)
      return MidDistanceFromSockStart(WORLD->sock_sys,
                                      &opponent->sock_position) -
             MidDistanceFromSockStart(WORLD->sock_sys, &obj->sock_position);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450470
static f32 Condition_SockXDistanceToPlayer(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data) {
  nuvec_s player_offset;
  nuvec_s object_offset;
  if (packet != NULL && packet->owner != NULL && player != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (player->sock_position.sock_index != -1 &&
        player->sock_position.sock_index == obj->sock_position.sock_index) {
      NuVecSub(&player_offset, &player->position,
               &player->sock_position.midpoint);
      NuVecRotateY(&player_offset, &player_offset,
                   -player->sock_position.midpoint_rotation.y);
      NuVecSub(&object_offset, &obj->position, &obj->sock_position.midpoint);
      NuVecRotateY(&object_offset, &object_offset,
                   -obj->sock_position.midpoint_rotation.y);
      return player_offset.x - object_offset.x;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450560
static f32 Condition_PlayerDistanceAlongSock(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *data) {
  if (player != NULL)
    return player->sock_position.distance;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450580
static f32 Condition_FurthestPlayerDistanceAlongSock(AISYS_s *sys,
                                                     AISCRIPTPROCESS_s *process,
                                                     AIPACKET_s *packet,
                                                     char *str, void *data) {
  if (player != NULL) {
    if (player2 != NULL &&
        player2->sock_position.distance > player->sock_position.distance)
      return player2->sock_position.distance;
    return player->sock_position.distance;
  }
  return 0.0f;
}

static inline i32 MovementSplineDone(GameObject_s *object) {
  if (object->movement_spline == NULL)
    return 1;
  if (object->movement_spline_finished == 0)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004505d0
static f32 Condition_FinishedSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    if (MovementSplineDone(packet->owner->obj))
      return 1.0f;
    return 0.0f;
  }
  return -1.0f;
}

i32 Hint_CurrentId(void);
i32 Hint_isAvailable(i32 id);
u32 Hint_isComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x00450620
static f32 Condition_CurrentHintId(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  return Hint_CurrentId();
}

// FUNCTION: LEGOBATMAN 0x00450640
static void *Condition_HintAvailableInit(AISYS_s *sys, char *argument,
                                         AISCRIPT_s *script) {
  return argument != NULL ? (void *)NuAToI(argument) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450660
static f32 Condition_HintAvailable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (argument != NULL && Hint_isAvailable((i32)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450690
static f32 Condition_HintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (argument != NULL && Hint_isComplete((i32)argument) != 0)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x004506c0
static f32 Condition_Freeplay(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  return (f32)FreePlay;
}

struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);

// FUNCTION: LEGOBATMAN 0x004506d0
static f32 Condition_MissionMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  if (Mission_Active(NULL) != NULL)
    return 1.0f;
  return 0.0f;
}

typedef struct MISSIONSYS_s MISSIONSYS;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *MissionSys;

// FUNCTION: LEGOBATMAN 0x004506f0
static f32 Condition_MissionWon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if ((u8 *)MissionSys != NULL && ((u8 *)MissionSys)[0x1d] == 2)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;

// FUNCTION: LEGOBATMAN 0x00450710
static f32 Condition_ChallengeMode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (ChallengeMode != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450730
static f32 Condition_PSP(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450740
static f32 Condition_PS2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450750
static f32 Condition_BoltsDontGetDeflectedBack(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data) {
  if (packet != NULL && packet->owner != NULL &&
      (((u8 *)packet->owner->obj)[0x1410] & 0x80) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450780
static f32 Condition_CheatProgress(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450790
static f32 Condition_BigJumpComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  if (packet != NULL && packet->owner != NULL &&
      packet->owner->obj->b9db == 0x1f)
    return 0.0f;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x004507c0
static void *Condition_RespawnLocatorIsInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script) {
  return name != NULL ? AIPathFindLocator(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004507e0
static f32 Condition_RespawnLocatorIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  // 0x1b4: the packet's respawn locator.
  if (argument != NULL && packet != NULL &&
      ((void **)packet)[0x1b4 / 4] == argument)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
struct Unk41a080Spline;
// GLOBAL: LEGOBATMAN 0x00acb114
extern Unk41a080Spline *ObstacleCamSpl;

// FUNCTION: LEGOBATMAN 0x00450810
static f32 Condition_InMiniCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *arg, void *data) {
  if (data != NULL) {
    if (((u8 *)data)[0x18] >= 3)
      return 1.0f;
  } else if (MiniCutCam != 0 || (arg != NULL && ObstacleCamSpl != NULL)) {
    return 1.0f;
  }
  return 0.0f;
}

struct AITRIGGERTARGET_s {
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  u8 pad1c[4];
  AIPATHINFO path; // 0x20
  u8 padpath[0x44 - 0x20 - sizeof(AIPATHINFO)];
};

// 0x254-byte trigger sets at WORLDINFO_s::ai_trigger_set_sys.
struct AITRIGGERSET_s {
  u8 pad0[4];
  GIZMO_s *triggers[8];         // 0x04
  AITRIGGERTARGET_s targets[8]; // 0x24
  u8 pad244[0x24c - 0x244];
  u8 trigger_count; // 0x24c
  u8 pad24d[0x24e - 0x24d];
  i16 active; // 0x24e
  u16 flags;  // 0x250
  u8 pad252[0x254 - 0x252];
};

struct AITRIGGERSETSYS_s {
  AITRIGGERSET_s sets[32];
  i8 assigned_set[64];     // 0x4a80, by object index
  i8 assigned_trigger[64]; // 0x4ac0
};

// FUNCTION: LEGOBATMAN 0x00450850
static f32 Condition_MaulShouldRunAway(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data) {
  nuvec_s d;
  if (packet->owner != NULL) {
    i32 angle;
    d.x = OWNER(packet)->v80.x - 5.5f;
    d.z = OWNER(packet)->v80.z - 3.65f;
    angle = NuAtan2D(d.x, d.z);
    for (i32 i = 0; i < 2; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        d.x = obj->v80.x - 5.5f;
        d.z = obj->v80.z - 3.65f;
        if (d.x * d.x + d.z * d.z < 25.0f) {
          i32 a = NuAtan2D(d.x, d.z);
          if (NuAngSub(a, angle) < 0xe38)
            return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOBATMAN 0x009c5fe4
extern i32 party_under_cover;
// GLOBAL: LEGOBATMAN 0x009c5b48
extern i32 nbaddies_can_see_players;

// FUNCTION: LEGOBATMAN 0x004509a0
static f32 Condition_DropBackInTimer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  return drop_back_in_timer;
}

// FUNCTION: LEGOBATMAN 0x004509b0
static f32 Condition_PartyUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *data) {
  if (party_under_cover != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004509d0
static f32 Condition_NumBaddiesThatCanSeePlayers(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data) {
  return (f32)nbaddies_can_see_players;
}

// FUNCTION: LEGOBATMAN 0x004509e0
static f32 Condition_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  if (WORLD->ai_trigger_set_sys == NULL)
    return 0.0f;
  if (packet != NULL && packet->owner != NULL) {
    u8 index = OWNER(packet)->b259;
    if (WORLD->ai_trigger_set_sys->assigned_trigger[index] != -1 &&
        WORLD->ai_trigger_set_sys
                ->sets[WORLD->ai_trigger_set_sys->assigned_set[index]]
                .active != 0)
      return 1.0f;
  }
  return 0.0f;
}

extern GameObject_s *Player[8];
struct Unk00ad1080 *SuperCarry_FindCoopCarryByObj(struct GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00450a50
static f32 Condition_HelpWithCarry(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj;
  if (packet != NULL && packet->owner != NULL &&
      ((obj = packet->owner->obj) == Player[0] || obj == Player[1])) {
    GameObject_s *other = Obj;
    if (packet->owner->obj == other)
      other++;
    if (SuperCarry_FindCoopCarryByObj(other) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450ab0
static f32 Condition_PartyContainsDroids(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  for (i32 index = 0; index < 8; ++index) {
    GameObject_s *object = Player[index];
    if (object != NULL && (object->flags1fc & 1) &&
        (object->flags1fc & 0x1000) &&
        (*(u32 *)((u8 *)object + 0x1410) & 0x10000000) == 0 &&
        (object->p54->model_flags & 0x10) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450b10
static f32 Condition_CannotReachDestination(AISYS_s *sys,
                                            AISCRIPTPROCESS_s *process,
                                            AIPACKET_s *packet, char *str,
                                            void *data) {
  // 0x1f0: packet runtime flags.
  if (packet != NULL && (((u32 *)packet)[0x1f0 / 4] & 0x400000) != 0)
    return 1.0f;
  return 0.0f;
}

// GLOBAL: LEGOBATMAN 0x0095fe74
extern i32 spinner_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x00450b30
static void *Condition_EitherPlayerPushingSpinnerInit(AISYS_s *sys, char *name,
                                                      AISCRIPT_s *script) {
  return GizmoFindByName(WORLD->gizmoSys2b0c, spinner_gizmotype_id, name);
}

// FUNCTION: LEGOBATMAN 0x00450b60
static f32 Condition_EitherPlayerPushingSpinner(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *argument) {
  void *spinner = *(void **)argument;
  if (spinner != NULL) {
    if (player != NULL && player->b9db == 0x28 &&
        (void *)player->techno == spinner)
      return 1.0f;
    if (player2 != NULL && player2->b9db == 0x28 &&
        (void *)player2->techno == spinner)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450bc0
static void *Condition_CharacterRangeInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00450c00
static f32 Condition_CharacterRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (packet != NULL && packet->owner != NULL && object != NULL) {
    nuvec_s difference;
    return NuVecDist(&object->position, &packet->owner->position, &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00450c50
static f32 Condition_BeenSpawned(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str, void *data) {
  // 0x138: the packet's spawn slot, -1 when not spawned.
  if (packet != NULL && packet->owner != NULL && OWNER(packet)->b24c == -1 &&
      ((u8 *)packet)[0x138] == 0xff)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450c90
static void *Condition_TakeOverTargetInTriggerAreaInit(AISYS_s *sys, char *name,
                                                       AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450cb0
static f32 Condition_TakeOverTargetInTriggerArea(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data) {
  if (packet != NULL && packet->owner != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    GameObject_s *target = NULL;
    i32 index;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    index = area - ((AIAreaOwner_s *)WORLD->aiSys2bf8)->areas;
    if (packet->owner->obj != NULL)
      target = packet->owner->obj->takeover_target;
    if (((AISysPlayer1_s *)sys)->player_1 != NULL && target != NULL &&
        (target->area_mask & ((unsigned __int64)1 << index)) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450d50
static f32 Condition_EitherPlayerInMyTriggerArea(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data) {
#define AREA (((AIAREA_s **)process)[0xa4 / 4])
  AISysPlayer1_s *system = (AISysPlayer1_s *)sys;
  if (system != NULL && AREA != NULL) {
    if (system->player_1 != NULL && AREA->system != NULL &&
        (system->player_1->area_mask &
         ((unsigned __int64)1 << (AREA - AREA->system->areas))) != 0)
      return 1.0f;
    if (system->player_2 != NULL && AREA->system != NULL &&
        (system->player_2->area_mask &
         ((unsigned __int64)1 << (AREA - AREA->system->areas))) != 0)
      return 1.0f;
  }
  return 0.0f;
#undef AREA
}

// FUNCTION: LEGOBATMAN 0x00450e20
static void *Condition_AnyPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                                 AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450e40
static f32 Condition_AnyPartyInTriggerArea(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data) {
  if (sys != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    if (area != NULL) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != NULL && area->system != NULL &&
            (obj->area_mask &
             ((unsigned __int64)1 << (area - area->system->areas))) != 0)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450ed0
static void *Condition_AllPartyInTriggerAreaInit(AISYS_s *sys, char *name,
                                                 AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00450ef0
static f32 Condition_AllPartyInTriggerArea(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data) {
  if (sys != NULL) {
    AIAREA_s *area = (AIAREA_s *)data;
    if (area == NULL)
      area = ((AIAREA_s **)process)[0xa4 / 4];
    if (area != NULL && area->system != NULL) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != NULL &&
            (obj->area_mask &
             ((unsigned __int64)1 << (area - area->system->areas))) == 0)
          return 0.0f;
      }
      return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00450f90
static void *Condition_TakenOverInit(AISYS_s *sys, char *name,
                                     AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00450fd0
static f32 Condition_TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *obj = (GameObject_s *)data;
  if (obj == NULL) {
    if (str != NULL) {
      if (NuStrICmp(str, "Opponent") == 0) {
        obj = packet->owner->obj;
        if (((AIPACKET_s *)obj->process290)->opponent == NULL) {
          return 0.0f;
        }
        obj = ((AIPACKET_s *)obj->process290)->opponent->obj;
      } else if (NuStrICmp(str, "TakeoverTarget") == 0) {
        obj = packet->owner->obj;
        if (obj != NULL && obj->takeover_target != NULL) {
          obj = obj->takeover_target;
        } else {
          obj = NULL;
        }
      }
    } else if (packet != NULL && packet->owner != NULL &&
               packet->owner->obj != NULL) {
      obj = packet->owner->obj;
    }
  }
  if (obj != NULL && obj->p1158 != NULL && obj->b9db != 0x3b) {
    return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004510a0
static f32 Condition_PlayerTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (player != NULL && player->p1158 != NULL && player->b9db != 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004510d0
static f32 Condition_HelpWithCoupledTakeOver(AISYS_s *sys,
                                             AISCRIPTPROCESS_s *process,
                                             AIPACKET_s *packet, char *str,
                                             void *data) {
  if (player->coupled_trailer != NULL &&
      (player->coupled_trailer->p1158 == NULL ||
       (packet != NULL && packet->owner != NULL &&
        player->coupled_trailer == packet->owner->obj))) {
    return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451120
static f32 Condition_Player2TakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *argument) {
  if (player2 != NULL && player2->p1158 != NULL && player2->b9db != 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451150
static f32 Condition_EitherPlayerTakenOver(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data) {
  GameObject_s *obj = NULL;
  if (str != NULL)
    obj = GetNamedGameObject(sys, str);
  if (str == NULL) {
    if ((player != NULL && player->p1158 != NULL && player->b9db != 0x3b) ||
        (player2 != NULL && player2->p1158 != NULL && player2->b9db != 0x3b))
      return 1.0f;
  } else if (obj != NULL) {
    if (player != NULL && player->p1158 != NULL &&
        NuStrICmp(player->p54->file, str) == 0 && player->b9db != 0x3b)
      return 1.0f;
    if (player2 != NULL && player2->p1158 != NULL &&
        NuStrICmp(player2->p54->file, str) == 0 && player2->b9db != 0x3b)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451270
static void *Condition_BeenTakenOverInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x004512b0
static f32 Condition_BeenTakenOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object == NULL && packet->owner != NULL)
    object = packet->owner->obj;
  if (object != NULL && object->p1158 != NULL && object->b9db == 0x3b)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451300
static void *Condition_OnSpeederBikeInit(AISYS_s *sys, char *name,
                                         AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451340
static f32 Condition_OnSpeederBike(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451350
static void *Condition_UnderPlayerControlInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x00451390
static f32 Condition_UnderPlayerControl(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  GameObject_s *object = (GameObject_s *)argument;
  if (object != NULL && (object->flags1fc & 0x80) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004513b0
static void *Condition_CharacterExistsInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  GameObject_s *obj = NULL;
  if (name != NULL && sys != NULL)
    obj = GetNamedGameObject(sys, name);
  return obj;
}

// FUNCTION: LEGOBATMAN 0x004513f0
static f32 Condition_CharacterExists(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (argument != NULL)
    return 1.0f;
  return 0.0f;
}
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;

// FUNCTION: LEGOBATMAN 0x00451400
static void *Condition_CharacterTypeExistsInit(AISYS_s *system, char *name,
                                               AISCRIPT_s *script) {
  if (name != NULL && system != NULL) {
    for (i32 index = 0; index < CHARCOUNT; ++index) {
      if (NuStrICmp(((CDATA48_s *)CDataList)[index].file, name) == 0)
        return (void *)index;
    }
  }
  return (void *)-1;
}

i32 Hub_GetRandomCharType(void);

// FUNCTION: LEGOBATMAN 0x00451470
static f32 Condition_CharacterTypeExists(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  i32 i;
  if (!NuStrICmp(str, "RandomMap"))
    return Hub_GetRandomCharType() > -1 ? 0.0f : 1.0f;
  if ((i32)data < 0)
    return 0.0f;
  for (i = 0; i < HIGHGAMEOBJECT; i++)
    if (Obj[i].character_id == (i32)data)
      return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451510
static f32 Condition_LastAttackerRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data) {
  if (packet != NULL && packet->owner != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (obj->last_attacker != NULL) {
      nuvec_s d;
      return NuVecDist(&obj->position, &obj->last_attacker->position, &d);
    }
  }
  return 1000000000.0f;
}

static inline f32 NuFmin(f32 a, f32 b) { return a < b ? a : b; }

i32 GetMenuID();

// FUNCTION: LEGOBATMAN 0x00451570
static f32 Condition_LastAttackerIsActivePlayer(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *argument) {
  if (packet != NULL && packet->owner != NULL) {
    // 0x15ec: last attacker.
    u8 *attacker = *(u8 **)((u8 *)packet->owner->obj + 0x15ec);
    if (attacker != NULL && (attacker[0x1fc] & 0x80))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004515b0
static void *Condition_GotLocatorInSetInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  return AIPathFindLocatorSet(sys, name);
}

struct AILocatorSetIds_s {
  u8 pad0[0x10];
  i8 count; // 0x10
  u8 pad11[0x14 - 0x11];
  u8 *ids; // 0x14
};

// FUNCTION: LEGOBATMAN 0x004515d0
static f32 Condition_GotLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  AILocatorSetIds_s *set = (AILocatorSetIds_s *)argument;
  if (set != NULL) {
    AILocator44_s *locator = (AILocator44_s *)process->locator;
    if (locator != NULL) {
      u8 index = locator - *(AILocator44_s **)((u8 *)sys + 0x234);
      for (i32 i = 0; i < set->count; i++) {
        if (index == set->ids[i])
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451640
static f32 Condition_LocatorIsFirstInSet(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *argument) {
  // process +0xa8/+0xac: current locator and set; sys +0x234: locators.
#define PROC_LOCATOR(p) (*(AILocator44_s **)((u8 *)(p) + 0xa8))
#define PROC_SET(p) (*(AILocatorSetIds_s **)((u8 *)(p) + 0xac))
  if (PROC_LOCATOR(process) != NULL && PROC_SET(process) != NULL &&
      PROC_LOCATOR(process) ==
          &(*(AILocator44_s **)((u8 *)sys + 0x234))[PROC_SET(process)->ids[0]])
    return 1.0f;
  return 0.0f;
}

struct Unk_WorldApiObjSys {
  u8 pad0[8];
  unsigned __int64 line_of_sight[64]; // 0x8, bit per object index
  u8 pad208[0x210 - 0x208];
  u32 flags210; // 0x210
};

// FUNCTION: LEGOBATMAN 0x00451690
static f32 Condition_GotOpponentLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  GameObject_s *object;
  GameObject_s *opponent;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    object = packet->owner->obj;
    if (object->b9db == 0x1b) {
      opponent = object->force_target;
      if (opponent != NULL &&
          (WORLD->api_object_sys->line_of_sight[OWNER(packet)->b259] &
           ((unsigned __int64)1 << opponent->b259)) != 0) {
        return 1.0f;
      }
    } else {
      opponent = (GameObject_s *)packet->opponent;
      if (opponent != NULL &&
          (WORLD->api_object_sys->line_of_sight[OWNER(packet)->b259] &
           ((unsigned __int64)1 << opponent->b259)) != 0) {
        return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451720
static f32 Condition_EmptyTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *name, void *data) {
  i32 character = -1;
  if (name != NULL && sys != NULL) {
    for (i32 index = 0; index < CHARCOUNT && character == -1; ++index) {
      if (NuStrICmp(((CDATA48_s *)CDataList)[index].file, name) == 0)
        character = index;
    }
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i) {
      GameObject_s *object = &Obj[i];
      if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
          (object->flags1f8 & 0x400) && object->character_id == character) {
        if (object->takeover_target == NULL || object->p1158 == NULL ||
            object->p1158->b9db != 0x3b)
          return 1.0f;
      }
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451830
static f32 Condition_HasTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL &&
      packet->owner->obj->takeover_target != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451870
static f32 Condition_TakeOverRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str,
                                   void *argument) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    // 0x13bc: the take-over target.
    GameObject_s *target =
        *(GameObject_s **)((u8 *)packet->owner->obj + 0x13bc);
    if (target != NULL)
      return NuVecDist(&target->position, &packet->owner->position, NULL);
  }
  return 1e9f;
}

// FUNCTION: LEGOBATMAN 0x004518c0
static f32 Condition_GotVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char *str, void *argument) {
  if (packet != NULL && packet->owner != NULL &&
      (((u8 *)packet->owner)[0x1310] & 4))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004518f0
static f32 Condition_ScreenWipe(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (FadeSys.fade > 0.0f)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451910
static f32 Condition_HeadTurnRestricted(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    return (f32)((*(u32 *)((u8 *)packet->owner->obj + 0x1410) >> 20) & 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451960
static f32 Condition_ShopActive(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *argument) {
  if (GetMenuID() == 0xd)
    return 1.0f;
  return 0.0f;
}

// from saga-pc legogame/gameaiscript.cpp
// FUNCTION: LEGOBATMAN 0x00451980
static i32 Condition_SideInit(AISYS_s *sys, char *str, AISCRIPT_s *script) {
  if (str != NULL) {
    if (NuStrICmp(str, "baddy") == 0 || NuStrICmp(str, "baddie") == 0)
      return -1;
    if (NuStrICmp(str, "goody") == 0 || NuStrICmp(str, "goodie") == 0)
      return 1;
    if (NuStrICmp(str, "goodybaddy") == 0 ||
        NuStrICmp(str, "goodiebaddie") == 0)
      return 2;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00451a30
static f32 Condition_Side(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL) {
    i32 side = (i32)data;
    if (side == 2) {
      if (packet->owner->motion_flags & 0x10000)
        return 1.0f;
    } else if (side == 1) {
      if ((packet->owner->motion_flags & 5) == 0)
        return 1.0f;
    } else if (side == -1) {
      if (packet->owner->motion_flags & 1)
        return 1.0f;
    } else if (side == 0) {
      if (packet->owner->motion_flags & 4)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451ab0
static f32 Condition_NearestPartyRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char *str,
                                       void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->owner != NULL && sys != NULL) {
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance =
            NuVecDistSqr(&obj->position, &OWNER(packet)->position, &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// 0xa8-byte entries at AISYS_s +0x224, picked by AIPACKET_s::origin_index.
struct AIORIGIN_s {
  u8 pad0[0x20];
  nuvec_s pos; // 0x20
  u8 pad2c[0xa8 - 0x2c];
};

// FUNCTION: LEGOBATMAN 0x00451ba0
static f32 Condition_NearestPartyRangeToOrigin(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->owner != NULL && sys != NULL) {
    AIORIGIN_s *origin =
        &(*(AIORIGIN_s **)((u8 *)sys + 0x224))[packet->creature_index];
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance = NuVecDistSqr(&obj->position, &origin->pos, &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x00451cb0
static f32 Condition_NearestPartyXZRange(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char *str,
                                         void *data) {
  f32 nearest = 1.0e9f;
  if (packet != NULL && packet->owner != NULL && sys != NULL) {
    nuvec_s difference;
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != NULL && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000)) {
        f32 distance = NuVecXZDistSqr(&obj->position, &OWNER(packet)->position,
                                      &difference);
        if (distance < nearest)
          nearest = distance;
      }
    }
    if (nearest != 1.0e9f)
      nearest = NuFsqrt(nearest);
  }
  return nearest;
}

// FUNCTION: LEGOBATMAN 0x00451da0
static f32 Condition_OpponentToPlayerRange(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data) {
  if (packet != NULL && packet->owner != NULL && packet->opponent != NULL &&
      sys != NULL && ((AISysPlayer1_s *)sys)->player_1 != NULL) {
    nuvec_s difference;
    return NuVecDist(&((AISysPlayer1_s *)sys)->player_1->position,
                     &packet->opponent->position, &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00451e10
static f32 Condition_OpponentPathPosRange(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  AIPACKET_s *ai;
  if (packet != NULL && packet->owner != NULL && packet->opponent != NULL &&
      (ai = packet->opponent->ai) != NULL) {
    nuvec_s difference;
    return NuVecDist(&packet->owner->position, &ai->last_path_position,
                     &difference);
  }
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00451e70
static f32 Condition_OpponentRangeY(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->opponent != NULL)
    return NuFabs(packet->opponent->position.y - packet->owner->position.y);
  return 1.0e9f;
}

// FUNCTION: LEGOBATMAN 0x00451ec0
static void *Condition_GizmoOutputInit(AISYS_s *sys, char *name,
                                       AISCRIPT_s *script) {
  return name != NULL ? GizmoFindByName(WORLD->gizmoSys2b0c, -1, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00451f00
static f32 Condition_GizmoOutput0(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 0,
                                    1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451f50
static f32 Condition_GizmoOutput1(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 1,
                                    1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451fa0
static f32 Condition_GizmoOutput2(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 2,
                                    1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00451ff0
static f32 Condition_GizmoOutput3(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  if (argument != NULL)
    return (f32)(u32)GizmoGetOutput(WORLD->gizmoSys2b0c, (GIZMO_s *)argument, 3,
                                    1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452040
static void *Condition_GizmoVisibilityInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  return name != NULL ? GizmoFindByName(WORLD->gizmoSys2b0c, -1, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452080
static f32 Condition_GizmoVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if (argument != NULL)
    return (f32)GizmoGetVisibility(WORLD->gizmoSys2b0c, (GIZMO_s *)argument);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004520c0
static void *Condition_FlowBoxCompleteInit(AISYS_s *sys, char *name,
                                           AISCRIPT_s *script) {
  return name != NULL ? (void *)FlowBoxFindByName((GIZFLOW *)WORLD->p2b10, name)
                      : NULL;
}

// FUNCTION: LEGOBATMAN 0x004520f0
static f32 Condition_FlowBoxComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  FLOWBOX_s *box = (FLOWBOX_s *)argument;
  if (box != NULL)
    return (box->state_flags_low & 2) != 0 ? 1.0 : 0.0;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452120
static i32 Condition_AngleAboutMyLocatorToPlayerInit(AISYS_s *sys, char *str,
                                                     AISCRIPT_s *script) {
  if (str) {
    if (!NuStrICmp(str, "player1"))
      return 0;
    if (!NuStrICmp(str, "player2"))
      return 1;
    if (!NuStrICmp(str, "nearest"))
      return 2;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00452190
static f32 Condition_AngleAboutMyLocatorToPlayer(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet, char *str,
                                                 void *data) {
#define MY_LOCATOR ((AILocator44_s *)process->locator)
  if (MY_LOCATOR != NULL && packet != NULL && packet->owner != NULL) {
    GameObject_s *target;
    if ((i32)data == -1)
      target = player;
    else if ((i32)data == 0)
      target = Player[0];
    else if ((i32)data == 1)
      target = Player[1];
    else if ((i32)data == 2) {
      target = player;
      if (player2 != NULL &&
          NuVecDistSqr(&player2->position, &OWNER(packet)->position, NULL) <
              NuVecDistSqr(&player->position, &OWNER(packet)->position, NULL))
        target = player2;
    } else
      return 0.0f;
    if (target != NULL) {
      i32 object_angle =
          NuAtan2D(OWNER(packet)->position.x - MY_LOCATOR->pos.x,
                   OWNER(packet)->position.z - MY_LOCATOR->pos.z);
      i32 player_angle = NuAtan2D(target->position.x - MY_LOCATOR->pos.x,
                                  target->position.z - MY_LOCATOR->pos.z);
      return NuAngSub(player_angle, object_angle) * 0.005493164f;
    }
  }
  return 0.0f;
#undef MY_LOCATOR
}

// FUNCTION: LEGOBATMAN 0x00452340
static f32 Condition_AnimSpeedMul(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    return packet->owner->obj->anim_speed_mul;
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00452370
static void *Condition_PickupBeenTurnedOnInit(AISYS_s *sys, char *name,
                                              AISCRIPT_s *script) {
  return name != NULL ? GizmoPickup_FindByName(WORLD, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x004523a0
static f32 Condition_PickupBeenTurnedOn(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *argument) {
  if (argument != NULL)
    return (f32)GizmoPickup_BeenTurnedOn((Unk_WorldInfo5220Entry *)argument);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004523d0
static f32 Condition_CanHearRadio(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  if (radios_playing != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004523f0
static f32 Condition_BeingTowed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && (packet->owner->obj->flags1414 & 0x1000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452420
static f32 Condition_MusicOn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (Game_->music_enabled != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452440
static void *Condition_CharacterLoadedInit(AISYS_s *sys, char *argument,
                                           AISCRIPT_s *script) {
  return argument != NULL ? (void *)CharIDFromName(argument) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452460
static f32 Condition_CharacterLoaded(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char *str,
                                     void *argument) {
  if ((i32)argument > -1 && APICharacterLoaded((i32)argument) != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452490
static f32 Condition_GoopVehicle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char *str,
                                 void *argument) {
  if (player != NULL && (player->p54->p24->flags13c & 0x4000000))
    return 1.0f;
  if (player2 != NULL && (player2->p54->p24->flags13c & 0x4000000))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004524e0
static void *Condition_NotTaggableSetInit(AISYS_s *sys, char *name,
                                          AISCRIPT_s *script) {
  return GetNamedGameObject(sys, name);
}

// FUNCTION: LEGOBATMAN 0x00452510
static f32 Condition_NotTaggableSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (argument != NULL && (((u8 *)argument)[0x9ed] & 2))
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452530
static void *Condition_AreaCompleteInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script) {
  return name != NULL ? Area_FindByName(name, NULL) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452550
static f32 Condition_AreaComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  AREADATA_s *area = (AREADATA_s *)argument;
  if (area != NULL && Game_->area_save[area->index].area_complete == 1)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452590
static f32 Condition_ShouldAttackOpponent(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    GameObjectAIView_s *object = (GameObjectAIView_s *)packet->owner->obj;
    if (object->opponent != NULL && object->opponent->obj != NULL &&
        (object->flags480 & 0x800) != 0 && object->opponent_metric < 1.0f &&
        object->opponent->obj->character_id == id_BAT)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452600
static f32 Condition_InSwamp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL &&
      packet->owner->obj->b24f == 9)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452640
static f32 Condition_InSameTriggerAreaAsNearestPlayer(
    AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet, char *str,
    void *data) {
  f32 distance = 1.0e9f;
  GameObject_s *nearest = NULL;
  if (packet != NULL && packet->owner != NULL) {
    if (player != NULL) {
      distance =
          NuVecXZDistSqr(&player->position, &OWNER(packet)->position, NULL);
      nearest = player;
    }
    if (player2 != NULL &&
        NuVecXZDistSqr(&player2->position, &OWNER(packet)->position, NULL) <
            distance)
      nearest = player2;
    if (nearest != NULL && (OWNER(packet)->area_mask & nearest->area_mask) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452730
static f32 Condition_NetworkGameOnGoing(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00452740
static void *Condition_EitherPlayerSuperCarryingInit(AISYS_s *sys, char *name,
                                                     AISCRIPT_s *script) {
  char *type;
  if (name != NULL && (type = NuStrIStr(name, "type=")) != NULL)
    return GizmoBlowup_FindType(type + 5, WorldInfo_CurrentlyActive());
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00452790
static f32 Condition_EitherPlayerSuperCarrying(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char *str,
                                               void *data) {
  for (i32 i = 0; i < 2; i++) {
    if (Player[i] != NULL && (Player[i]->flags1fc & 0x80) &&
        (data != NULL ? (i32)(void *)SuperCarry_CarryingType(
                            Player[i], (GIZMOBLOWUPTYPE_s *)data)
                      : SuperCarry_Carrying(Player[i])) != 0 &&
        g_unk00960500 != -1 && Player[i]->b9d9 != g_unk00960500)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452820
static f32 Condition_IsContextAnimationFinished(AISYS_s *sys,
                                                AISCRIPTPROCESS_s *process,
                                                AIPACKET_s *packet, char *str,
                                                void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL &&
      packet->owner->obj->f98c <= 0.0f) {
    return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452860
static f32 Condition_ContextAnimationFrame(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    GameObject_s *object = packet->owner->obj;
    f32 *frame =
        AnimPlaying((ANIMPACKET_s *)((char *)object + 8), object->s9d0, 1, 0);
    if (frame != NULL)
      return *frame;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004528b0
static f32 Condition_OnRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL &&
      RideObject_FindByObj(packet->owner->obj) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004528f0
static f32 Condition_AnyPartyOnRideObject(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  for (i32 i = 0; i < 8; i++) {
    if (Player[i] != NULL && RideObject_FindByObj(Player[i]) != 0)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452930
static f32 Condition_NumberOfActiveSwords(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  return (u8)g_Unk_009ccafc_bytes[1];
}

// FUNCTION: LEGOBATMAN 0x00452950
static void *Condition_IsCarryingPlayerItemInit(AISYS_s *sys, char *name,
                                                AISCRIPT_s *script) {
  if (name != NULL) {
    i32 index = PlayerItemType_FindIXFromName(name);
    if (index != -1)
      return (void *)PlayerItemType_FindFromIx(index);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00452980
static f32 Condition_IsCarryingPlayerItem(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  if (packet != NULL && packet->owner != NULL &&
      ApiObj(packet->owner) != NULL) {
    // 0xb18: list of carried player items, item type at node + 8.
    NULISTHDR *items = (NULISTHDR *)((char *)ApiObj(packet->owner) + 0xb18);
    NULISTLNK *node = NuListGetHead(items);
    while (node != NULL) {
      if (data == NULL || data == ((void **)node)[2])
        return 1.0f;
      node = NuListGetNext(items, node);
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x004529f0
static f32 Condition_IAmWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL &&
      (packet->owner->obj->flags1418 & 0x20000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452a30
static f32 Condition_ImAGirl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    return (f32)((packet->owner->obj->flags1414 >> 14) & 1);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452a80
static void *Condition_CanGetToNodeInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script) {
  AIPATHNODE_s *node;
  if (sys != NULL && sys->path_sys != NULL &&
      sys->path_sys->active_path != NULL &&
      (node = AIPathFindNode(sys, sys->path_sys->active_path, name)) != NULL)
    return (void *)(node - sys->path_sys->active_path->nodes);
  return (void *)-1;
}

// FUNCTION: LEGOBATMAN 0x00452af0
static f32 Condition_CanGetToNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  i32 target = (i32)data;
  if (target >= 0 && packet != NULL && packet->path_info.connection != NULL &&
      packet->path_info.path == sys->path_sys->active_path) {
    i32 from = packet->path_info.connection->node_indices[0];
    if (target == from)
      return 1.0f;
    if (packet->path_info.path->route_matrix[from][target] != 0xff)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452b60
static f32 Condition_PlayerCanGetToNode(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  // The object's AI packet sits at 0x290.
#define PLAYER_PACKET ((AIPACKET_s *)((char *)player + 0x290))
  i32 target = (i32)data;
  if (target >= 0 && player != NULL &&
      PLAYER_PACKET->path_info.connection != NULL &&
      PLAYER_PACKET->path_info.path == sys->path_sys->active_path) {
    if (target == PLAYER_PACKET->path_info.connection->node_indices[0])
      return 1.0f;
    if (PLAYER_PACKET->path_info.path
            ->route_matrix[PLAYER_PACKET->path_info.connection->node_indices[0]]
                          [target] != 0xff)
      return 1.0f;
  }
  return 0.0f;
#undef PLAYER_PACKET
}

// FUNCTION: LEGOBATMAN 0x00452bd0
static f32 Condition_GotCnxCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  if (packet != NULL && data != NULL && (packet->capabilities & (u32)data) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452c00
static f32 Condition_CheckCoupled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str,
                                  void *argument) {
  GameObject_s *object = NULL;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    object = packet->owner->obj;
  if (str != NULL) {
    APIOBJECT_s *api;
    if (GetNamedAPIObjectFn == NULL ||
        (api = GetNamedAPIObjectFn(sys, str)) == NULL)
      return 0.0f;
    object = api->obj;
  }
  // 0x1160: coupled partner.
  if (object != NULL && *(void **)((u8 *)object + 0x1160) != NULL)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452c70
static f32 Condition_HasAbility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (obj != NULL) {
      if (!NuStrICmp(str, "Hazard") &&
          (obj->p54->p24->flags13c & 0x4000000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "Security") &&
          (obj->p54->p24->flags13c & 0x2000000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "HighJump") &&
          (obj->p54->p24->flags13c & 0x400000) != 0)
        return 1.0f;
      if (!NuStrICmp(str, "Glide") && (obj->p54->p24->flags144 & 0x40000) != 0)
        return 1.0f;
    }
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452d70
static f32 Condition_AlertRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char *str, void *data) {
  f32 range = 1.0e9f;
  if (packet != NULL && packet->owner != NULL && sys != NULL &&
      g_unk009c5ffc > 0.0f)
    range = NuVecDist(&g_unk009c5fc8, &packet->owner->position, NULL);
  return range;
}

// FUNCTION: LEGOBATMAN 0x00452de0
static void *Condition_LocatorSetIsInit(AISYS_s *sys, char *name,
                                        AISCRIPT_s *script) {
  return name != NULL ? AIPathFindLocatorSet(WORLD->aiSys2bf8, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452e10
static f32 Condition_LocatorSetIs(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char *str, void *data) {
  // 0xac: the process's current locator set.
  if (data != NULL && ((void **)process)[0xac / 4] == data)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452e30
static f32 Condition_MindControlled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char *str,
                                    void *argument) {
  if (str != NULL && GetNamedAPIObjectFn != NULL) {
    APIOBJECT_s *api = GetNamedAPIObjectFn(sys, str);
    if (api != NULL && api->obj != NULL &&
        (*(u32 *)((u8 *)api->obj + 0x1418) & 0x800))
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452e80
static f32 Condition_OpponentInSpecialMove(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char *str,
                                           void *data) {
  if (packet != NULL && packet->opponent != NULL &&
      packet->opponent->obj->b9db == 0x30)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452eb0
static f32 Condition_IAmInSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char *str,
                                      void *data) {
  if (packet != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (obj->b9db == 0x30 || obj->b9db == 0x74)
      return 1.0f;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452ee0
static f32 Condition_OpponentAngle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char *str, void *data) {
  if (packet != NULL && packet->opponent != NULL) {
    GameObject_s *obj = packet->owner->obj;
    GameObject_s *opponent = packet->opponent->obj;
    nuvec_s v[2]; // facing, to opponent: two named locals swap frame slots
    NuVecRotateY(&v[0], &v001, obj->u246);
    NuVecSub(&v[1], &opponent->v80, &obj->v80);
    v[1].y = 0.0f;
    NuVecNorm(&v[1], &v[1]);
    return NuVecDot(&v[0], &v[1]);
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452f90
static f32 Condition_OpponentIsAVehicle(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char *str,
                                        void *data) {
  if (packet != NULL && packet->opponent != NULL &&
      packet->opponent->obj != NULL &&
      (packet->opponent->character->model_flags & 0x2000) != 0)
    return 1.0f;
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00452fd0
static void *Condition_NeutralInTriggerAreaInit(AISYS_s *sys, char *name,
                                                AISCRIPT_s *script) {
  return name != NULL ? AISysFindArea(sys, name) : NULL;
}

// FUNCTION: LEGOBATMAN 0x00452ff0
static f32 Condition_NeutralInTriggerArea(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char *str,
                                          void *data) {
  // 0xa4: the process's current trigger area.
  AIAREA_s *area =
      data != NULL ? (AIAREA_s *)data : ((AIAREA_s **)process)[0xa4 / 4];
  if (area != NULL) {
    GameObject_s *obj = Obj;
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++, obj++) {
      if ((obj->flags1fc & 1) && (obj->flags1fc & 0x1000) && obj->b257 == 0 &&
          !(obj->flags1fc & 0x80) && (obj->flags1f8 & 4) &&
          (obj->area_mask & (1 << (area - area->system->areas))) != 0)
        return 1.0f;
    }
  }
  return 0.0f;
}

static i32 AIPathCnxTypeFromName(char *name);

// FUNCTION: LEGOBATMAN 0x004530b0
static i32 Action_SetTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **params,
                                    i32 param_count, i32 first_time, f32 dt) {
  f32 nearest = 1000000000.0f;
  GameObject_s *target = NULL;
  GameObject_s *object = NULL;
  i32 type = -1;
  i32 check_takeover = 0;
  char *type_name = NULL;
  if (first_time) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      object = packet->owner->obj;
    for (i32 index = 0; index < param_count; index++) {
      char *value = NuStrIStr(params[index], "type=");
      if (value != NULL)
        type_name = value + 5;
      else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
        APIOBJECT_s *api;
        if (GetNamedAPIObjectFn != NULL &&
            (api = GetNamedAPIObjectFn(sys, value + 9)) != NULL)
          target = api->obj;
        else
          target = NULL;
      } else if ((value = NuStrIStr(params[index], "maxrange=")) != NULL) {
        f32 range = AIParamToFloat(process, value + 9);
        nearest = range * range;
      } else if (NuStrICmp(params[index], "ifCanTakeover") == 0)
        check_takeover = 1;
    }
    if (type_name == NULL && target == NULL)
      return 1;
    for (i32 index = 0; index < CHARCOUNT && type == -1; index++) {
      if (NuStrICmp(((CDATA48_s *)CDataList)[index].file, type_name) == 0)
        type = index;
    }
    for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
      GameObject_s *candidate = &Obj[index];
      if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) ||
          candidate->character_id != type)
        continue;
      if (candidate->takeover_target != NULL &&
          candidate->takeover_target != object)
        continue;
      if (candidate->p1158 != NULL &&
          (candidate->p1158->b9db == 0x3b || candidate->b9db != 0x3b))
        continue;
      nuvec_s difference;
      NuVecSub(&difference, &candidate->v80,
               &((GameObject_s *)packet->owner)->v80);
      f32 distance = NuVecMagSqr(&difference);
      if (distance < nearest) {
        nearest = distance;
        target = candidate;
      }
    }
    if (target == NULL) {
      if (object != NULL)
        object->takeover_target = NULL;
      return 1;
    }
    if (object == NULL)
      return 1;
    if (check_takeover &&
        (target->p1158 != NULL || !(target->p54->p24->flags13c & 0x40) ||
         (object->p54->model_flags & 0x10)))
      return 1;
    GameObject_s *previous = object->takeover_target;
    if (previous != NULL && previous->takeover_target != NULL &&
        previous->takeover_target == object)
      previous->takeover_target = NULL;
    object->takeover_target = target;
    target->takeover_target = object;
  }
  return 1;
}

// What Action_ThrowItem reads of a carried item: the list node at
// GameObject_s +0xb18 (also the current item) and its type record.
struct ThrowItemType {
  u8 pad0[0xca];
  i16 animation; // 0xca
};
struct ThrowItemNode {
  NULISTLNK links;
  ThrowItemType *type; // 0x8
};
struct Unk5f1330Obj;
struct Unk5f1330Mid;
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p);
i16 PlayerItemType_FindIXFromName(char *name);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
// GLOBAL: LEGOBATMAN 0x00960550
extern i32 g_unk00960550;

// FUNCTION: LEGOBATMAN 0x00453440
static i32 Action_ThrowItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 dt) {
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  f32 nearest = 1000000000.0f;
  GameObject_s *target = NULL;
  ThrowItemNode *item = NULL;
  i32 type = -1;
  char *type_name = NULL;
  i32 missing = 0;
  i32 no_target = 0;
  if (first_time) {
    GameObject_s *object = packet->owner->obj;
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "chartype=");
      if (value != NULL) {
        type_name = value + 9;
      } else if ((value = NuStrIStr(params[i], "opponent=")) != NULL) {
        target = GetNamedGameObject(sys, value + 9);
      } else if (NuStrIStr(params[i], "no_target") != NULL) {
        no_target = 1;
      } else if ((value = NuStrIStr(params[i], "maxrange=")) != NULL) {
        f32 range = AIParamToFloat(process, value + 9);
        nearest = range * range;
      } else if ((value = NuStrIStr(params[i], "item=")) != NULL) {
        ThrowItemType *item_type = (ThrowItemType *)PlayerItemType_FindFromIx(
            PlayerItemType_FindIXFromName(value + 5));
        if (item_type != NULL) {
          NULISTHDR *list = (NULISTHDR *)((u8 *)object + 0xb18);
          for (NULISTLNK *node = NuListGetHead(list); node != NULL;
               node = NuListGetNext(list, node)) {
            if (((ThrowItemNode *)node)->type == item_type) {
              item = (ThrowItemNode *)node;
              break;
            }
          }
        }
        if (item == NULL)
          missing = 1;
      }
    }
    if (type_name != NULL || target != NULL || no_target) {
      if (item == NULL && !missing)
        item = (ThrowItemNode *)PlayerItems_CurrentItem((Unk5f1330Obj *)object);
      if (target == NULL && !no_target) {
        for (i32 i = 0; i < CHARCOUNT; i++) {
          if (NuStrICmp(((CDATA48_s *)CDataList)[i].file, type_name) == 0) {
            type = i;
            break;
          }
        }
        for (i32 index = 0; index < HIGHGAMEOBJECT; index++) {
          GameObject_s *candidate = &Obj[index];
          if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000) ||
              candidate->character_id != type)
            continue;
          nuvec_s difference;
          NuVecSub(&difference, &candidate->v80,
                   &((GameObject_s *)packet->owner)->v80);
          f32 distance = NuVecMagSqr(&difference);
          if (distance < nearest) {
            nearest = distance;
            target = candidate;
          }
        }
        if (target == NULL)
          return 1;
      }
      if (item != NULL) {
        object->b9db = (char)g_unk00960550;
        object->flags9e4 &= ~0x20000;
        object->techno = (TECHNO_s *)item;
        object->b9d9 = 2;
        memset(&object->force_target, 0, 0x10);
        object->force_target = target;
        ThrowItemType *item_type = ((ThrowItemNode *)object->techno)->type;
        if (item_type != NULL && item_type->animation != -1 &&
            ((void **)object->p50->p0c)[item_type->animation] != NULL)
          object->s9d0 = item_type->animation;
        else
          object->s9d0 = 0x10d;
        object->f98c =
            AnimDuration(object->character_id, object->s9d0, 0.0f, 0.0f, 1);
        if (object->f98c <= 0.0f)
          object->f98c = 0.5f;
      }
    }
  }
  return 1;
}

i32 PlayerItems_DropCurrentItem(GameObject_s *obj, i32 can_pickup_again,
                                nuvec_s *vel);

// FUNCTION: LEGOBATMAN 0x00453900
static i32 Action_DropCurrentItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  nuvec_s vel;
  vel.x = vel.y = vel.z = 0.0f;
  i32 can_pickup_again = 0;
  if (flags != 0) {
    GameObject_s *obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "can_pickup_again") == 0)
        can_pickup_again = 1;
    }
    PlayerItems_DropCurrentItem(obj, can_pickup_again, &vel);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004539c0
static i32 Action_ClearTakeOverTarget(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  // 0x13bc: take-over target, linked both ways.
  if (flags != 0) {
    GameObject_s *object = packet->owner->obj;
    if (object != 0) {
      GameObject_s *target = *(GameObject_s **)((u8 *)object + 0x13bc);
      if (target != 0) {
        *(GameObject_s **)((u8 *)object + 0x13bc) = 0;
        *(GameObject_s **)((u8 *)target + 0x13bc) = 0;
      }
    }
  }
  return 1;
}
static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name);

extern void (*SetPlayerControlFn)(GameObject_s *object);
void ResetAICreature(GameObject_s *obj, AISYS_s *sys);

// FUNCTION: LEGOBATMAN 0x00453a10
static i32 Action_Activate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  i32 set = 0;
  GameObject_s *obj = NULL;
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character=");
    if (value != NULL) {
      obj = GetNamedGameObjectInl(sys, value + 10);
    } else if ((value = NuStrIStr(args[i], "set=")) != NULL) {
      set = (i32)AIParamToFloat(process, value + 4);
      if (set < 0 || set > 16)
        set = 0;
    }
  }
  if (set != 0) {
    GameObject_s *o = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags1fc & 1) && o->process290[0xb4] == set) {
        if (o->b3c8 == 0xff) {
          o->flags1fc |= 0x1000;
          if (SetPlayerControlFn != NULL)
            SetPlayerControlFn(o);
          else
            AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)o->process290,
                                             "Base");
        } else {
          ResetAICreature(o, sys);
        }
        aicreature_sets_alive[set - 1]++;
      }
    }
    return 1;
  }
  if (obj != NULL) {
    if (obj->b3c8 == 0xff) {
      obj->flags1fc |= 0x1000;
      if (SetPlayerControlFn != NULL)
        SetPlayerControlFn(obj);
      else
        AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)obj->process290,
                                         "Base");
    } else {
      ResetAICreature(obj, sys);
    }
    if (obj->process290[0xb4] != 0 && obj->process290[0xb4] <= 16)
      aicreature_sets_alive[obj->process290[0xb4] - 1]++;
  }
  return 1;
}

void DeactivateGameObject(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00453c50
static i32 Action_DeActivate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 set = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0) {
      obj = GetNamedGameObjectInl(sys, s + 10);
    } else if ((s = NuStrIStr(args[i], "set=")) != 0) {
      set = (i32)AIParamToFloat(process, s + 4);
      if (set < 0 || set > 16)
        set = 0;
    }
  }
  if (set != 0) {
    GameObject_s *o = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
          o->process290[0x344 - 0x290] == set)
        DeactivateGameObject(o);
    }
  } else if (obj != 0) {
    DeactivateGameObject(obj);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453dc0
static i32 Action_CanDefend(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x20;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x20;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453e50
static i32 Action_DontAimAt(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x8;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x8;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453ee0
static i32 Action_ImmuneToKillTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x400000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x400000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00453f70
static i32 Action_ImmuneToBolts(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x800000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x800000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454000
static i32 Action_Respawnable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    obj->respawnable = 1;
    obj->respawn_at_origin = 0;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "origin") == 0)
        obj->respawn_at_origin = 1;
      else if (NuStrICmp(args[i], "false") == 0)
        obj->respawnable = 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004540d0
static i32 Action_CanUseWeapon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x80;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x80;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454160
static i32 Action_SetBoss(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x80000000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x80000000;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0093afb8
extern char *g_unk0093afb8[4];

struct AIPATHCNXOBS_s;

// GLOBAL: LEGOBATMAN 0x00ad6918
extern i32 (*AIActionParseSpeedFn)(char *str, u8 *out);

extern "C" void AIMoveInstruction(AIPACKET_s *packet, nuvec_s *destination,
                                  f32 stopping_distance, AIPATHINFO *path_info,
                                  i32 mode, f32 movement_parameter);
void Player_ClearContext(GameObject_s *obj, i32 mode);
extern u8 aicreature_sets_alive[16];

struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void AddMiscPickups(nuvec_s *pos, i32 player_id, i32 coins, i32 torpedoes,
                    i32 a);
i32 StunGameObject(GameObject_s *target, GameObject_s *by, f32 time, i32 flags);

// Most actions inline this; some (Action_AddPartDebris) call the out-of-line
// GetNamedGameObject at 0x44c930 instead.
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
static inline GameObject_s *GetNamedGameObjectInl(AISYS_s *sys, char *name) {
  APIOBJECT_s *api;
  if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, name)))
    return api->obj;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ad68ec
extern u8 (*g_unk00ad68ec)(char *name);
// GLOBAL: LEGOBATMAN 0x00ad68fc
extern i32 (*g_unk00ad68fc)(i32 id);
AISTATE *AIStateFind(char *name, AISCRIPT *script);

// 0xa8-byte creature origins at AISYS_s +0x224 (GameObject_s::b3c8 indexes).

struct Unk_GameObject4 {
  u8 pad0[0x120];
  f32 radius; // 0x120, Action_BigJump jump_near_player
  u8 pad124[0x13a - 0x124];
  u16 route_mask; // 0x13a, bit per special route index
  u8 route;       // 0x13c, 0xff = none
};

struct APICHARDATA_s {
  u8 pad0[4];
  u32 model_flags; // 0x04, 0x200 = goody, 4 = baddy
  u8 pad8[0x24 - 8];
  Unk_GameObject54_24 *character; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 collision_radius; // 0x30
  u8 pad34[0x48 - 0x34];
};

struct APICHARSYS_s {
  u8 pad0[0x1c];
  i16 *playermodelids;      // 0x1c
  APICHARDATA_s *char_data; // 0x20
};
// GLOBAL: LEGOBATMAN 0x00ab0818
extern u32 LEGO_AIPATHCNX_FORGOODIES;
// GLOBAL: LEGOBATMAN 0x00ab081c
extern u32 LEGO_AIPATHCNX_FORBADDIES;

// FUNCTION: LEGOBATMAN 0x004541f0
static i32 Action_SetSide(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                          AIPACKET_s *packet, char **params, i32 param_4,
                          i32 param_5, f32 param_6) {
  char *value;
  GameObject_s *object;
  i32 side;
  f32 range_squared;
  i32 type_ids[10];
  i32 type_count;
  i32 local_type;
  i32 global_type;
  u32 old_side;
  AICREATURE_s *creature;
  f32 distance_squared;
  GameObject_s *candidate;
  i32 type_matches;
  nuvec_s offset;
  i32 index;
  i32 type_index;

  range_squared = 0.0f;
  distance_squared = 0.0f;
  side = 0;
  type_count = 0;
  object = NULL;
  if (param_5 != 0) {
    if (packet != NULL && packet->owner != NULL &&
        (packet->owner->flags & 1) != 0 && packet->owner->obj != NULL) {
      object = packet->owner->obj;
    }

    for (index = 0; index < param_4; ++index) {
      if (NuStrICmp(params[index], "neutral") == 0) {
        side = 0;
      } else if (NuStrICmp(params[index], "goodie") == 0 ||
                 NuStrICmp(params[index], "goody") == 0) {
        side = -1;
      } else if (NuStrICmp(params[index], "baddie") == 0 ||
                 NuStrICmp(params[index], "baddy") == 0) {
        side = 1;
      } else if (NuStrICmp(params[index], "goodiebaddie") == 0 ||
                 NuStrICmp(params[index], "goodybaddy") == 0) {
        side = 2;
      } else if (NuStrICmp(params[index], "default") == 0) {
        side = 3;
      } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          local_type = g_unk00ad68ec(value + 5);
          if (local_type != 0xff) {
            global_type = g_unk00ad68fc(local_type);
            if (global_type != -1 && type_count < 10) {
              type_ids[type_count++] = global_type;
            }
          }
        }
      } else if ((value = NuStrIStr(params[index], "character=")) != NULL) {
        object = GetNamedGameObject(sys, value + 10);
      } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
        range_squared = AIParamToFloat(processor, value + 6);
        range_squared *= range_squared;
      }
    }

    if (type_count <= 0 && !(range_squared > 0.0f)) {
      if (object != NULL) {
        old_side = object->flags1f8 & 0x10005;
        object->flags1f8 &= 0xfffefffa;
        switch (side) {
        case 0:
          object->flags1f8 |= 4;
          break;
        case 1:
          object->flags1f8 |= 1;
          break;
        case 2:
          object->flags1f8 |= 0x10000;
          break;
        case 3:
          if ((object->flags1f8 & 0x400) && object->b3c8 != 0xff) {
            creature = sys->creatures + object->b3c8;
            if ((apicharsys->char_data[creature->type].model_flags & 0x200) !=
                0) {
              object->flags1f8 |= 4;
            } else if ((apicharsys->char_data[creature->type].model_flags &
                        4) != 0) {
              object->flags1f8 |= 1;
            }
          }
          break;
        }

        object->capabilities &=
            ~(LEGO_AIPATHCNX_FORBADDIES | LEGO_AIPATHCNX_FORGOODIES);
        if ((object->flags1f8 & 1) != 0) {
          object->capabilities |= LEGO_AIPATHCNX_FORBADDIES;
        } else if ((object->flags1f8 & 4) == 0) {
          object->capabilities |= LEGO_AIPATHCNX_FORGOODIES;
        }

        if ((old_side & object->flags1f8) == 0) {
          ((AIPACKET_s *)object->process290)->opponent = NULL;
          object->flags480 &= ~0x800;
          object->alert_target = NULL;
          object->alert_target_timer = 0.0f;
        }
      }
    } else {
      for (index = 0; index < HIGHGAMEOBJECT; ++index) {
        candidate = &Obj[index];
        type_matches = 0;
        if ((candidate->flags1fc & 1) == 0 ||
            (candidate->flags1fc & 0x1000) == 0 ||
            !(candidate->flags1f8 & 0x400)) {
          continue;
        }

        for (type_index = 0; type_index < type_count; ++type_index) {
          if (candidate->character_id == type_ids[type_index]) {
            type_matches = 1;
          }
        }
        if (range_squared > 0.0f && object != NULL) {
          NuVecSub(&offset, &object->position, &candidate->position);
          distance_squared =
              offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
        }
        if ((type_matches == 1 &&
             (distance_squared < range_squared || range_squared == 0.0f)) ||
            (type_count == 0 && distance_squared < range_squared)) {
          old_side = candidate->flags1f8 & 0x10005;
          candidate->flags1f8 &= 0xfffefffa;
          switch (side) {
          case 0:
            candidate->flags1f8 |= 4;
            break;
          case 1:
            candidate->flags1f8 |= 1;
            break;
          case 2:
            candidate->flags1f8 |= 0x10000;
            break;
          case 3:
            if ((candidate->flags1f8 & 0x400) && candidate->b3c8 != 0xff) {
              creature = sys->creatures + candidate->b3c8;
              if ((apicharsys->char_data[creature->type].model_flags & 0x200) !=
                  0) {
                candidate->flags1f8 |= 4;
              } else if ((apicharsys->char_data[creature->type].model_flags &
                          4) != 0) {
                candidate->flags1f8 |= 1;
              }
            }
            break;
          }

          candidate->capabilities &=
              ~(LEGO_AIPATHCNX_FORBADDIES | LEGO_AIPATHCNX_FORGOODIES);
          if ((candidate->flags1f8 & 1) != 0) {
            candidate->capabilities |= LEGO_AIPATHCNX_FORBADDIES;
          } else if ((candidate->flags1f8 & 4) == 0) {
            candidate->capabilities |= LEGO_AIPATHCNX_FORGOODIES;
          }

          if ((old_side & candidate->flags1f8) == 0) {
            ((AIPACKET_s *)candidate->process290)->opponent = NULL;
            candidate->flags480 &= ~0x800;
            candidate->alert_target = NULL;
            candidate->alert_target_timer = 0.0f;
          }
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454950
static i32 Action_SetStateArea(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 dt) {
  f32 range_sq = 0.0f;
  char *state_name = NULL;
  i32 types[10];
  i32 type_count = 0;
  nuvec_s origin;
  GameObject_s *src;
  if (!first_time)
    return 1;
  {
    for (i32 index = 0; index < param_count; index++) {
      char *value = NuStrIStr(params[index], "range=");
      if (value != NULL) {
        range_sq = AIParamToFloat(process, value + 6);
        range_sq *= range_sq;
      } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          i32 local_type = g_unk00ad68ec(value + 5);
          if (local_type != 0xff) {
            i32 global_type = g_unk00ad68fc(local_type);
            if (global_type != -1 && type_count < 10)
              types[type_count++] = global_type;
          }
        }
      } else if ((value = NuStrIStr(params[index], "State=")) != NULL) {
        state_name = value + 6;
      }
    }
    if (state_name == NULL || (type_count <= 0 && !(range_sq > 0.0f))) {
      process->next_state = AIStateFind(state_name, process->script);
      return 1;
    }
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
      src = packet->owner->obj;
      origin = src->v80;
    }
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
      GameObject_s *obj = &Obj[i];
      if (!(obj->flags1fc & 1) || !(obj->flags1fc & 0x1000) ||
          !(obj->flags1f8 & 0x400))
        continue;
      nuvec_s diff;
      NuVecSub(&diff, &origin, &obj->position);
      f32 dist = NuVecMagSqr(&diff);
      if (type_count != 0) {
        i32 match = 0;
        for (i32 j = 0; j < type_count; j++) {
          if (obj->character_id == types[j])
            match = 1;
        }
        if (match && (range_sq == 0.0f || dist < range_sq)) {
          ((AISCRIPTPROCESS_s *)obj->p4)->next_state =
              AIStateFind(state_name, ((AISCRIPTPROCESS_s *)obj->p4)->script);
        }
      } else if (range_sq > dist) {
        ((AISCRIPTPROCESS_s *)obj->p4)->next_state =
            AIStateFind(state_name, ((AISCRIPTPROCESS_s *)obj->p4)->script);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00454c80
static i32 Action_UpdateSockPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x40000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x40000;
    }
  }
  return 1;
}

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 context);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);

// 0x40-byte trigger areas; the owner (AISYS_s) holds the array at +0x244.
struct AIAreaOwner_s;

i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void KillParts(GameObject_s *obj, i32 a, i32 b, i32 terrain, f32 c, i32 d,
               u16 *e, f32 f);
void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 GizmoBlowupTypeGetIndexFromName(WORLDINFO_s *world, char *name);
void GizmoBlowUpTypeBlowUp(WORLDINFO_s *world, i32 type, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x00454d10
static i32 Action_Kill(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                       AIPACKET_s *packet, char **args, int argc, int flags,
                       f32 time) {
  GameObject_s *obj = NULL;
  GameObject_s *excluded = NULL;
  GameObject_s *takeover = NULL;
  i32 respawn = 0;
  i32 respawn_at_origin = 0;
  i32 all_ai = 0;
  i32 explosion = 0;
  i32 debris = 0;
  i32 parts_on = 0;
  i32 creature_set = 0;
  i32 check_if_dead = 0;
  i32 terrain_parts = 1;
  AIAREA_s *area = NULL;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character");
      if (value != NULL) {
        obj = GetNamedGameObjectInl(sys, value + 10);
      } else if (NuStrIStr(args[i], "opponent") != NULL) {
        if (packet->opponent != NULL)
          obj = packet->opponent->obj;
      } else if (NuStrIStr(args[i], "player1") != NULL ||
                 NuStrIStr(args[i], "player") != NULL) {
        if (sys != NULL) {
          APIOBJECT_s *p = *(APIOBJECT_s **)((u8 *)sys + 0x1698);
          if (p != NULL)
            obj = p->obj;
        }
      } else if (NuStrIStr(args[i], "player2") != NULL) {
        if (sys != NULL) {
          APIOBJECT_s *p = *(APIOBJECT_s **)((u8 *)sys + 0x169c);
          if (p != NULL)
            obj = p->obj;
        }
      } else if (NuStrIStr(args[i], "lastTakeOverObject") != NULL) {
        if (obj != NULL)
          takeover = obj->last_takeover;
      } else if (NuStrICmp(args[i], "respawn") == 0) {
        respawn = 1;
      } else if (NuStrICmp(args[i], "respawn_at_origin") == 0) {
        respawn = 1;
        respawn_at_origin = 1;
      } else if ((value = NuStrIStr(args[i], "all_ai_except")) != NULL) {
        excluded = GetNamedGameObject(sys, value + 14);
        all_ai = 1;
      } else if (NuStrICmp(args[i], "all_ai") == 0) {
        all_ai = 1;
      } else if (NuStrICmp(args[i], "check_if_dead") == 0) {
        check_if_dead = 1;
      } else if (NuStrICmp(args[i], "debris") == 0) {
        debris = 1;
      } else if (NuStrICmp(args[i], "parts_on") == 0) {
        parts_on = 1;
      } else if (NuStrICmp(args[i], "dont_terrain_parts") == 0) {
        terrain_parts = 0;
      } else if ((value = NuStrIStr(args[i], "explosion")) != NULL) {
        explosion = GizmoBlowupTypeGetIndexFromName(WORLD, value + 10);
      } else if ((value = NuStrIStr(args[i], "set=")) != NULL) {
        creature_set = (i32)AIParamToFloat(process, value + 4);
        if (creature_set < 0 || creature_set > 16)
          creature_set = 0;
      } else if ((value = NuStrIStr(args[i], "area=")) != NULL) {
        area = AISysFindArea(WORLD->aiSys2bf8, value + 5);
      }
    }
    if (all_ai) {
      GameObject_s *candidate = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if ((candidate->flags1fc & 1) && (candidate->flags1fc & 0x1000) &&
            (candidate->flags1f8 & 0x400) && candidate != excluded &&
            (!check_if_dead ||
             (candidate->b257 == 0 && candidate->f1544 <= 0.0f))) {
          candidate->respawnable = respawn;
          candidate->respawn_at_origin = respawn_at_origin;
          if (parts_on)
            KillParts(candidate, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
          if (debris)
            KillGameObject(candidate, 2, 0);
          else
            KillGameObject(candidate, 4, 0);
        }
      }
    } else if (takeover != NULL) {
      if (takeover->p1158 != NULL) {
        takeover->p1158->last_takeover = NULL;
        ReleaseTakeOver(takeover, 0);
      }
      if (parts_on)
        KillParts(takeover, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
      if (explosion)
        GizmoBlowUpTypeBlowUp(WORLD, explosion, &takeover->v80);
      KillGameObject(takeover, 5, 0);
    } else if (creature_set != 0) {
      GameObject_s *candidate = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if ((candidate->flags1fc & 1) && (candidate->flags1fc & 0x1000) &&
            ((AISCRIPTPROCESS_s *)candidate->process290)->creature_set ==
                creature_set &&
            (!check_if_dead ||
             (candidate->b257 == 0 && candidate->f1544 <= 0.0f))) {
          candidate->respawnable = respawn;
          candidate->respawn_at_origin = respawn_at_origin;
          if (parts_on)
            KillParts(candidate, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
          if (debris)
            KillGameObject(candidate, 2, 0);
          else
            KillGameObject(candidate, 4, 0);
        }
      }
    } else if (area != NULL) {
      GameObject_s *candidate = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
        if (candidate != NULL && (candidate->flags1fc & 1) &&
            (candidate->flags1fc & 0x1000) && area->system == NULL &&
            (candidate->area_mask & (1 << (area - area->system->areas))) &&
            (!check_if_dead ||
             (candidate->b257 == 0 && candidate->f1544 <= 0.0f))) {
          candidate->respawnable = respawn;
          candidate->respawn_at_origin = respawn_at_origin;
          if (parts_on)
            KillParts(candidate, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
          if (!debris)
            KillGameObject(candidate, 4, 0);
          else
            KillGameObject(candidate, 2, 0);
        }
      }
    } else if (obj != NULL &&
               (!check_if_dead || (obj->b257 == 0 && obj->f1544 <= 0.0f))) {
      obj->respawnable = respawn;
      obj->respawn_at_origin = respawn_at_origin;
      if (parts_on)
        KillParts(obj, -1, -1, terrain_parts, 0.0f, 0, NULL, 0.0f);
      if (!debris)
        KillGameObject(obj, 4, 0);
      else
        KillGameObject(obj, 2, 0);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004556b0
static i32 Action_Explode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 nonlethal = 0;
  i32 type;
  i32 i;
  if (argc) {
    for (i = 0; i < argc; i++)
      if (!NuStrICmp(args[i], "nonlethal"))
        nonlethal = 1;
    if (nonlethal)
      type = 7;
    else
      type = 0x27;
  } else {
    type = 0x27;
  }
  if (packet && packet->owner)
    Detonate(&packet->owner->position, type, 1.0f);
  return 1;
}

AISTATE *AIStateFind(char *name, AISCRIPT *script);
void AIScriptProcessorInit(AISYS_s *sys, AIPACKET_s *ai,
                           AISCRIPTPROCESS_s *process, AICREATURE_s *a, char *b,
                           char *c, i32 d, AISCRIPT_s *script,
                           AISTATE_s *state);

// FUNCTION: LEGOBATMAN 0x00455750
static i32 Action_SetScriptState(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  i32 set = 0;
  char *state_name = 0;
  APIOBJECT_s *target = 0;
  AISTATE *state;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->owner)
      target = packet->owner;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        if (GetNamedAPIObjectFn)
          target = GetNamedAPIObjectFn(sys, s + 10);
      } else if ((s = NuStrIStr(args[i], "set="))) {
        set = (i32)AIParamToFloat(process, s + 4);
        if (set < 0 || set > 16)
          set = 0;
      } else if ((s = NuStrIStr(args[i], "state="))) {
        state_name = s + 6;
      }
    }
    if (state_name != 0) {
      if (set != 0) {
        GameObject_s *object = Obj;
        for (i = 0; i < HIGHGAMEOBJECT; i++, object++) {
          APIOBJECT_s *obj = (APIOBJECT_s *)object;
          if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
              object->process290[0x344 - 0x290] == set) {
            state = AIStateFind(state_name, obj->ai->process.base_script);
            if (state != 0) {
              obj->ai->process.active_ref_count = 0;
              AIScriptProcessorInit(sys, obj->ai, &obj->ai->process, 0, 0, 0, 0,
                                    obj->ai->process.base_script, state);
            }
          }
        }
      } else if (target && target->ai && target->ai->process.base_script) {
        state = AIStateFind(state_name, target->ai->process.base_script);
        if (state != 0) {
          target->ai->process.active_ref_count = 0;
          AIScriptProcessorInit(sys, target->ai, &target->ai->process, 0, 0, 0,
                                0, target->ai->process.base_script, state);
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455990
static i32 Action_SetAIOverrideControl(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time) {
  APIOBJECT_s *object = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL)
      object = packet->owner;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character");
      if (value != NULL) {
        if (GetNamedAPIObjectFn != NULL)
          object = GetNamedAPIObjectFn(sys, value + 10);
      } else if (NuStrICmp("FALSE", args[i]) == 0) {
        enabled = 0;
      }
    }
    process->action_data_3 = object;
  }
  object = (APIOBJECT_s *)process->action_data_3;
  if (object != NULL) {
    if (enabled) {
      GameObject_s *obj = object->obj;
      if (obj != NULL) {
        obj->f1544 = 0.0f;
        obj->f153c = 0.0f;
        if (obj->b257) {
          obj->b257 = 0;
          obj->current_hp = obj->hitpoints;
          obj->shield_hitpoints = obj->p54->p24->shield_hitpoints;
          obj->shield_state = 4;
        }
        if (obj->p1158 != NULL) {
          obj->p1158->f1544 = 0.0f;
          obj->p1158->f153c = 0.0f;
          if (obj->p1158->b257) {
            obj->p1158->b257 = 0;
            obj->p1158->current_hp = obj->p1158->hitpoints;
            obj->p1158->shield_hitpoints =
                obj->p1158->p54->p24->shield_hitpoints;
            obj->p1158->shield_state = 4;
          }
        }
      }
    }
    ((GameObject_s *)object)->ai_override_control = enabled;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455b90
static i32 Action_SetLastSafePathPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  u8 *locator = NULL;
  APIOBJECT_s *object = NULL;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL)
      object = packet->owner;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character");
      if (value != NULL) {
        if (GetNamedAPIObjectFn != NULL)
          object = GetNamedAPIObjectFn(sys, value + 10);
      } else if (NuStrICmp("FALSE", args[i]) != 0) {
        if ((value = NuStrIStr(args[i], "locator=")) != NULL) {
          locator = (u8 *)AIPathFindLocator(sys, value + 8);
          if (locator == NULL)
            return 0;
        } else if ((value = NuStrIStr(args[i], "player=")) != NULL) {
          i32 n = (i32)AIParamToFloat(process, value + 7) - 1;
          if ((u32)n > 1 || Player[n] == NULL)
            return 0;
          object = (APIOBJECT_s *)Player[n];
        }
      }
    }
    if (locator != NULL) {
      object->respawn_position = *(nuvec_s *)(locator + 0x10);
      object->last_safe_position = *(nuvec_s *)(locator + 0x10);
    } else if (object != NULL) {
      object->respawn_position = object->position;
      object->last_safe_position = object->position;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455d70
static i32 Action_SetDontMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[i]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->dont_move = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455e60
static i32 Action_DontTargetOthersOpponent(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time) {
  i32 on = 1;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[i]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->dont_target_others_opponent = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00455f70
static i32 Action_DontSetStoppedFlag(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[0]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->dont_set_stopped = on;
  }
  return 1;
}
int NuRand(struct NURAND *rand);
struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

// The game's own copy; the AI library's is in gameapi/ai/aisys/AIBugPit.cpp.
// FUNCTION: LEGOBATMAN 0x00456060
static i32 Batman_Action_SetLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **params,
                                    i32 param_count, i32 first_time, f32 dt) {
  f32 best_dist = 1000000000.0f;
  char *name = NULL;
  i32 personal = 0;
  i32 indexed = 0;
  i32 nearest = 0;
  i32 random_count = 0;
  APIOBJECT_s *target = NULL;
  AILOCATOR_s *locator = NULL;
  AILOCATOR_s *best = NULL;
  char buf[64];
  nuvec_s d;
  if (!first_time)
    return 1;
  if (packet != NULL && packet->owner != NULL)
    target = packet->owner;
  if (param_count == 0)
    return 1;
  for (i32 index = 0; index < param_count; index++) {
    char *value = NuStrIStr(params[index], "name=");
    if (value != NULL)
      name = value + 5;
    else if (NuStrICmp(params[index], "personal") == 0)
      personal = 1;
    else if (NuStrICmp(params[index], "indexed") == 0)
      indexed = 1;
    else if (NuStrICmp(params[index], "nearest") == 0)
      nearest = 1;
    else if ((value = NuStrIStr(params[index], "random=")) != NULL)
      random_count = (i32)AIParamToFloat(process, value + 7);
    else if ((value = NuStrIStr(params[index], "character=")) != NULL &&
             GetNamedAPIObjectFn != NULL)
      target = GetNamedAPIObjectFn(sys, value + 10);
  }
  if (name != NULL) {
    if (nearest) {
      AILOCATOR_s *loc;
      i32 i = 0;
      do {
        sprintf(buf, "%s_%d", name, i++);
        loc = AIPathFindLocator(sys, buf);
        if (loc != NULL) {
          f32 dist = NuVecDistSqr(&packet->terrain_origin,
                                  (nuvec_s *)((u8 *)loc + 0x10), &d);
          if (dist < best_dist) {
            best_dist = dist;
            best = loc;
          }
        }
      } while (loc != NULL);
      locator = best;
    } else if (packet != NULL) {
      if (indexed && packet->owner->locator_name_index != -1)
        sprintf(buf, "%s_%d", name, (i8)packet->owner->locator_name_index);
      else if (personal && packet->owner->character != NULL)
        sprintf(buf, "%s_%s", name, packet->owner->character->file);
      else if (random_count != 0)
        sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
      else
        sprintf(buf, name);
      locator = AIPathFindLocator(sys, buf);
    }
  }
  if (target != NULL)
    ((AIPACKET_s *)target->ai)->process.locator = locator;
  return 1;
}

struct AISysPathSys_s {
  u8 pad0[8];
  AIPATH_s *active_path; // 0x08
};

struct AssignLocatorAISys_s {
  u8 pad0[0x21c];
  AISysPathSys_s *path_sys; // 0x21c
  u8 pad220[0x234 - 0x220];
  AILOCATOR_s *locators;        // 0x234
  i32 locator_set_count;        // 0x238
  AILOCATORSET_s *locator_sets; // 0x23c
};

// FUNCTION: LEGOBATMAN 0x00456410
static i32 Action_SetLocatorSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        process->locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, s + 5);
      } else if (NuStrICmp(args[i], "from_current_loc") == 0) {
        AILOCATOR_s *locator = process->locator;
        if (locator != 0) {
          AssignLocatorAISys_s *ai = (AssignLocatorAISys_s *)sys;
          i32 index = locator - ai->locators;
          for (i32 j = 0; j < ai->locator_set_count; j++) {
            AILOCATORSET_s *set = &ai->locator_sets[j];
            for (i32 k = 0; k < set->locator_count; k++) {
              if (index == set->locator_entries[k])
                process->locator_set = set;
            }
          }
        }
      }
    }
  }
  return 1;
}

i32 StartBigJump(GameObject_s *obj, nuvec_s *dest, i32 mode, f32 height_scale,
                 f32 speed_scale, i32 anim, i32 flags);

void InitSurfaceInfo(GameObject_s *obj);
i32 SetObjOnSurface(GameObject_s *obj, i32 a);

// FUNCTION: LEGOBATMAN 0x00456570
static i32 Action_SnapToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 dt) {
  GameObject_s *obj = NULL;
  i32 personal = 0;
  i32 indexed = 0;
  i32 random_count = 0;
  i32 check_terrain = 1;
  i32 height_only = 0;
  char *name = NULL;
  char buf[64];
  if (first_time) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      obj = packet->owner->obj;
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "name")) != NULL) {
        name = value + 5;
      } else if (NuStrIStr(params[i], "personal") != NULL) {
        personal = 1;
      } else if (NuStrIStr(params[i], "indexed") != NULL) {
        indexed = 1;
      } else if ((value = NuStrIStr(params[i], "random")) != NULL) {
        random_count = (i32)AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[i], "character")) != NULL) {
        obj = GetNamedGameObject(sys, value + 10);
      } else if ((value = NuStrIStr(params[i], "player=")) != NULL) {
        i32 player = (i32)AIParamToFloat(process, value + 7) - 1;
        if ((u32)player <= 1)
          obj = Player[player];
      } else if (NuStrIStr(params[i], "dont_check_terrain") != NULL) {
        check_terrain = 0;
      } else if (NuStrIStr(params[i], "height_only") != NULL) {
        height_only = 1;
        check_terrain = 0;
      }
    }
    if (obj == NULL) {
      if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
        return 1;
      obj = packet->owner->obj;
    }
    if (obj != NULL) {
      AILOCATOR_s *loc = ((AIPACKET_s *)obj->process290)->process.locator;
      if (name != NULL) {
        if (indexed && obj->b24c != -1)
          sprintf(buf, "%s_%d", name, obj->b24c);
        else if (personal && obj->p54 != NULL)
          sprintf(buf, "%s_%s", name, obj->p54->file);
        else if (random_count != 0)
          sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
        else
          sprintf(buf, name);
        loc = AIPathFindLocator(sys, buf);
      }
      if (loc != NULL) {
        if (height_only)
          obj->position.y = ((nuvec_s *)((u8 *)loc + 0x10))->y;
        else
          obj->position = *(nuvec_s *)((u8 *)loc + 0x10);
        ((AIPACKET_s *)obj->process290)->terrain_origin = obj->position;
        obj->u246 = *(u16 *)((u8 *)loc + 0x1c);
        obj->yaw58 = *(u16 *)((u8 *)loc + 0x1c);
        obj->facing_angle = *(u16 *)((u8 *)loc + 0x1c);
        *(AIPATHINFO *)((u8 *)obj + 0x3e8) = *(AIPATHINFO *)((u8 *)loc + 0x20);
        obj->v80 = obj->position;
        obj->v98 = obj->position;
        plr_lastpos = obj->v80;
        obj->v8c = obj->v80;
        ((APIOBJECT_s *)obj)->respawn_position = obj->position;
        ((APIOBJECT_s *)obj)->last_safe_position = obj->position;
        obj->saved_position = obj->position;
        obj->velocity = v000;
        InitSurfaceInfo(obj);
        if (check_terrain)
          SetObjOnSurface(obj, 0);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00456a90
static i32 Action_BigJumpToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **params,
                                   i32 param_count, i32 first_time, f32 dt) {
  f32 jump_factor = 1.0f;
  i32 personal = 0;
  i32 indexed = 0;
  i32 random_count = 0;
  i32 slam = 0;
  char *name = NULL;
  char buf[64];
  GameObject_s *obj;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (first_time) {
    process->action_data_3 = process->locator;
    for (i32 index = 0; index < param_count; index++) {
      char *value = NuStrIStr(params[index], "name");
      if (value != NULL)
        name = value + 5;
      else if (NuStrICmp(params[index], "personal") == 0)
        personal = 1;
      else if (NuStrICmp(params[index], "indexed") == 0)
        indexed = 1;
      else if (NuStrICmp(params[index], "slam") == 0)
        slam = 1;
      else if ((value = NuStrIStr(params[index], "random")) != NULL)
        random_count = (i32)AIParamToFloat(process, value + 7);
      else if ((value = NuStrIStr(params[index], "jump_factor=")) != NULL) {
        jump_factor = AIParamToFloat(process, value + 12);
        if (jump_factor < 0.0f)
          jump_factor = 0.0f;
      }
    }
    if (name != NULL) {
      if (indexed && obj != NULL && obj->b24c != -1)
        sprintf(buf, "%s_%d", name, (i8)obj->b24c);
      else if (personal && obj != NULL && obj->p54 != NULL)
        sprintf(buf, "%s_%s", name, obj->p54->file);
      else if (random_count != 0)
        sprintf(buf, "%s_%d", name, NuRand(0) % random_count);
      else
        sprintf(buf, name);
      process->action_data_3 = AIPathFindLocator(sys, buf);
    }
    AILOCATOR_s *loc = (AILOCATOR_s *)process->action_data_3;
    if (loc != NULL) {
      nuvec_s *pos = (nuvec_s *)((u8 *)loc + 0x10);
      StartBigJump(obj, pos, slam, jump_factor, 1.0f, 0, 1);
      *(AIPATHINFO *)((u8 *)obj + 0x3e8) = *(AIPATHINFO *)((u8 *)loc + 0x20);
      *(nuvec_s *)((u8 *)obj + 0x404) = *pos;
    }
  }
  return obj->b9db != 0x1f;
}
// GLOBAL: LEGOBATMAN 0x0093b11c
extern f32 direction_scale;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x00456e00
static i32 Action_BigJump(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  f32 jump_factor = 1.0f;
  i32 slam = 0;
  i32 check_terrain = 0;
  i32 to_origin = 0;
  GameObject_s *obj = NULL;
  GameObject_s *target = NULL;
  i32 near_player = 0;
  nuvec_s dest = {1000000000.0f, 1000000000.0f, 1000000000.0f};
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value;
      if (NuStrIStr(args[i], "jump_near_player") != NULL) {
        near_player = 1;
      } else if ((value = NuStrIStr(args[i], "tgt_character=")) != NULL) {
        target = GetNamedGameObject(sys, value + 14);
      } else if (NuStrICmp(args[i], "slam") == 0) {
        slam = 1;
      } else if (NuStrICmp(args[i], "to_origin") == 0) {
        to_origin = 1;
      } else if ((value = NuStrIStr(args[i], "jump_factor=")) != NULL) {
        jump_factor = AIParamToFloat(process, value + 12);
        if (jump_factor < 0.0f)
          jump_factor = 0.0f;
      } else if ((value = NuStrIStr(args[i], "x=")) != NULL) {
        dest.x = AIParamToFloat(process, value + 2);
      } else if ((value = NuStrIStr(args[i], "y=")) != NULL) {
        dest.y = AIParamToFloat(process, value + 2);
      } else if ((value = NuStrIStr(args[i], "z=")) != NULL) {
        dest.z = AIParamToFloat(process, value + 2);
      } else if (NuStrIStr(args[i], "to_camera") != NULL) {
        nuvec_s offset;
        dest = *&GameCam->position;
        offset = v001;
        NuVecRotateY(&offset, &offset,
                     *(i32 *)((u8 *)GameCam + 0x1fc) + 0x8000);
        NuVecScale(&offset, &offset, 5.0f);
        NuVecAdd(&dest, &offset, &dest);
      } else if (NuStrICmp(args[i], "check_terrain") == 0) {
        check_terrain = 1;
      }
    }
    if (to_origin && (obj->flags1f8 & 0x400) && obj->b3c8 != 0xff) {
      AICREATURE_s *creature =
          &(*(AICREATURE_s **)((u8 *)sys + 0x224))[obj->b3c8];
      StartBigJump(obj, &creature->position, slam, jump_factor, 1.0f, 0, 0);
      *(AIPATHINFO *)((u8 *)obj + 0x3e8) = creature->path_info;
      *(nuvec_s *)((u8 *)obj + 0x404) = creature->position;
    } else if (target != NULL) {
      nuvec_s *safe = &((APIOBJECT_s *)target)->last_safe_position;
      dest = *safe;
      if (near_player) {
        f32 radius = obj->p4->radius + target->p4->radius;
        NuVecSub(&dest, &dest, &obj->v80);
        NuVecNorm(&dest, &dest);
        NuVecScale(&dest, &dest, radius);
        dest.y = 0.0f;
        NuVecSub(&dest, safe, &dest);
      }
      StartBigJump(obj, &dest, slam, jump_factor, 1.0f, 0, 0);
      *(AIPATHINFO *)((u8 *)obj + 0x3e8) =
          *(AIPATHINFO *)((u8 *)target + 0x3e8);
      *(nuvec_s *)((u8 *)obj + 0x404) = *(nuvec_s *)((u8 *)target + 0x404);
    } else if (dest.x != 1000000000.0 && dest.y != 1000000000.0 &&
               dest.z != 1000000000.0) {
      StartBigJump(obj, &dest, slam, jump_factor, 1.0f, check_terrain, 0);
    } else {
      StartBigJump(obj, &obj->v80, slam, jump_factor, 1.0f, check_terrain, 0);
    }
  }
  return obj->b9db != 0x1f;
}

// FUNCTION: LEGOBATMAN 0x00457460
static i32 Action_SetDoomedEscapeLocator(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  char *name = 0;
  GameObject_s *obj = 0;
  i32 personal = 0;
  i32 indexed = 0;
  i32 random_count = 0;
  i32 take_damage = 0;
  char *s;
  if (flags) {
    if (packet && packet->owner && packet->owner->obj)
      obj = packet->owner->obj;
    if (argc > 0) {
      for (i32 i = 0; i < argc; i++) {
        if ((s = NuStrIStr(args[i], "character=")))
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if ((s = NuStrIStr(args[i], "name")))
          name = s + 5;
        else if (NuStrIStr(args[i], "personal"))
          personal = 1;
        else if (NuStrIStr(args[i], "indexed"))
          indexed = 1;
        else if (NuStrIStr(args[i], "take_damage"))
          take_damage = 1;
        else if ((s = NuStrIStr(args[i], "random")))
          random_count = (i32)AIParamToFloat(process, s + 9);
      }
    }
    if (!obj)
      return 1;
    obj->doomed_take_damage = 0;
    obj->doomed_escape_locator = 0;
    if (name) {
      char locator_name[64];
      if (indexed && obj->b24c != -1)
        sprintf(locator_name, "%s_%d", name, obj->b24c);
      else if (personal && obj->p54 != 0)
        sprintf(locator_name, "%s_%s", name, obj->p54->file);
      else if (random_count != 0)
        sprintf(locator_name, "%s_%d", name, NuRand(0) % random_count);
      else
        sprintf(locator_name, name);
      obj->doomed_escape_locator = AIPathFindLocator(sys, locator_name);
      if (obj->doomed_escape_locator)
        obj->doomed_take_damage = take_damage;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00457750
static i32 Action_SnapToPosition(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  nuvec_s pos = {0.0f, 0.0f, 0.0f};
  i32 check_terrain = 1;
  i32 rotation = 0;
  GameObject_s *obj = NULL;
  nuhspecial_s special = {0};
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value;
    if (NuStrIStr(args[i], "player1") != NULL ||
        NuStrIStr(args[i], "player") != NULL) {
      obj = player;
    } else if (NuStrIStr(args[i], "player2") != NULL) {
      obj = player2;
    } else if ((value = NuStrIStr(args[i], "roty")) != NULL) {
      value += NuStrLen("roty") + 1;
      rotation =
          (i32)((i32)AIParamToFloat(process, value) * (f64)(65536.0f / 360.0f));

    } else if (NuStrICmp(args[i], "UseCurrentPos") == 0) {
      if (obj != NULL)
        pos = obj->position;
    } else if (NuStrICmp(args[i], "BehindCamera") == 0) {
      if (obj != NULL) {
        nuvec_s offset = v001;
        pos = *&GameCam->position;
        NuVecRotateY(&offset, &offset,
                     *(i32 *)((u8 *)GameCam + 0x1fc) + 0x8000);
        NuVecScale(&offset, &offset, 2.0f);
        NuVecAdd(&pos, &offset, &pos);
      }
    } else if ((value = NuStrIStr(args[i], "special_xz")) != NULL) {
      char *name = value + NuStrLen("special_xz") + 1;
      NuSpecialFind(world->scn140, &special, name, 0);
      if (NuSpecialExistsFn(&special)) {
        nuvec_s *p = NuSpecialGetDrawPos(&special);
        pos.x = p->x;
        pos.z = p->z;
      }
    } else if ((value = NuStrIStr(args[i], "special")) != NULL) {
      char *name = value + NuStrLen("special") + 1;
      NuSpecialFind(world->scn140, &special, name, 0);
      if (NuSpecialExistsFn(&special)) {
        nuvec_s *p = NuSpecialGetDrawPos(&special);
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
      }
    } else if ((value = NuStrIStr(args[i], "x")) != NULL) {
      value += NuStrLen("x") + 1;
      pos.x = AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(args[i], "y")) != NULL) {
      value += NuStrLen("y") + 1;
      pos.y = AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(args[i], "z")) != NULL) {
      value += NuStrLen("z") + 1;
      pos.z = AIParamToFloat(process, value);
    } else if (NuStrIStr(args[i], "dont_check_terrain") != NULL) {
      check_terrain = 0;
    }
  }
  if (obj == NULL)
    return 1;
  obj->position = pos;
  obj->u246 = rotation;
  obj->v80 = obj->position;
  obj->v98 = obj->position;
  obj->u246 = rotation;
  obj->yaw58 = rotation;
  obj->facing_angle = rotation;
  plr_lastpos = obj->v80;
  obj->v8c = obj->v80;
  ((APIOBJECT_s *)obj)->respawn_position = obj->position;
  ((APIOBJECT_s *)obj)->last_safe_position = obj->position;
  obj->saved_position = obj->position;
  obj->velocity = v000;
  InitSurfaceInfo(obj);
  if (check_terrain)
    SetObjOnSurface(obj, 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00457d70
static i32 Action_SnapToOrigin(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = NULL;
  i32 check_terrain = 1;
  AICREATURE_s *creature;
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character");
    if (value != NULL)
      obj = GetNamedGameObjectInl(sys, value + 10);
    else if (NuStrIStr(args[i], "dont_check_terrain") != NULL)
      check_terrain = 0;
  }
  if (obj == NULL || (obj->flags1f8 & 0x400) == 0 || obj->b3c8 == 0xff)
    return 1;
  creature = &(*(AICREATURE_s **)((u8 *)sys + 0x224))[obj->b3c8];
  obj->position = creature->position;
  obj->u246 = creature->y_rotation;
  obj->yaw58 = creature->y_rotation;
  obj->facing_angle = creature->y_rotation;
  obj->path_flags3f6 &= ~1;
  obj->v80 = obj->position;
  obj->v98 = obj->position;
  plr_lastpos = obj->v80;
  obj->v8c = obj->v80;
  ((APIOBJECT_s *)obj)->respawn_position = obj->position;
  ((APIOBJECT_s *)obj)->last_safe_position = obj->position;
  obj->saved_position = obj->position;
  obj->velocity = v000;
  InitSurfaceInfo(obj);
  if (check_terrain)
    SetObjOnSurface(obj, 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00457ff0
static i32 Action_SnapToSockPosition(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **params,
                                     i32 count, i32 first_time, f32 elapsed) {
  GameObject_s *object = NULL;
  SOCKPOSITION_s sock_position;
  nuvec_s offset = {0.0f, 0.0f, 0.0f};
  nuvec_s ring_offset;
  f32 distance = 0.0f;
  i32 party = 0;
  i32 from_end = 0;
  i32 sock_index = 0;
  i32 index;
  i32 spread;
  i32 random_angle;
  i32 heading;
  f64 weighted_term;
  f32 base_dx;
  f32 base_dy;
  f32 dx;
  f32 dy;
  char *value;

  if (first_time != 0) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      object = packet->owner->obj;
    for (index = 0; index < count; ++index) {
      if (NuStrIStr(params[index], "player1") != NULL ||
          NuStrIStr(params[index], "player") != NULL) {
        object = player;
      } else if (NuStrIStr(params[index], "player2") != NULL) {
        object = player2;
      } else if (NuStrIStr(params[index], "party") != NULL) {
        party = 1;
      } else if ((value = NuStrIStr(params[index], "roty")) != NULL) {
        AIParamToFloat(process, value + 5);
      } else if ((value = NuStrIStr(params[index], "distance_from_end")) !=
                 NULL) {
        distance = AIParamToFloat(process, value + 18);
        from_end = 1;
      } else if ((value = NuStrIStr(params[index], "distance")) != NULL) {
        distance = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "sock")) != NULL) {
        sock_index = (i32)AIParamToFloat(process, value + 5);
      } else if ((value = NuStrIStr(params[index], "dx")) != NULL) {
        AIParamToFloat(process, value + 3);
      } else if ((value = NuStrIStr(params[index], "dy")) != NULL) {
        AIParamToFloat(process, value + 3);
      }
    }
    if (from_end != 0) {
      sock_position.sock_index = -1;
      if (WORLD->sock_sys != NULL && (u32)sock_index <= 31u) {
        SetSockPostion(WORLD->sock_sys, &sock_position, sock_index,
                       WORLD->sock_sys->socks[sock_index].length - 1, 1.0f);
      }
      if (sock_position.sock_index == -1)
        return 1;
    } else {
      SetSockPostion(WORLD->sock_sys, &sock_position, sock_index, 0, 0.0f);
      if (sock_position.sock_index == -1)
        return 1;
    }
    MoveSockPosition(WORLD->sock_sys, &sock_position, distance, &sock_position);
    weighted_term = (1.0 - (f64)NuRandFloat()) * 0.0;
    base_dx = NuRandFloat() * 0.0 + weighted_term;
    weighted_term = (1.0 - (f64)NuRandFloat()) * 0.0;
    base_dy = NuRandFloat() * 0.0 + weighted_term;
    heading = sock_position.midpoint_rotation.y;
    random_angle = NuRand(NULL) % 65536;
    for (index = 0, spread = 0; index < 8; ++index, spread += 65536) {
      if (party != 0)
        object = Player[index];
      if (object != NULL && (object->flags1fc & 1) != 0 &&
          (object->flags1fc & 0x1000) != 0) {
        dx = base_dx;
        dy = base_dy;
        if (index > 1) {
          ring_offset.x = 1.0f;
          ring_offset.y = 0.0f;
          ring_offset.z = 0.0f;
          NuVecRotateZ(&ring_offset, &ring_offset,
                       NuAngAdd(random_angle, spread / 3));
          dx = ring_offset.x + base_dx;
          dy = ring_offset.y + base_dy;
        }
        if (dx != 0.0f || dy != 0.0f) {
          offset.x = dx;
          offset.y = dy;
          offset.z = 0.0f;
          NuVecRotateX(&offset, &offset, sock_position.midpoint_rotation.x);
          NuVecRotateY(&offset, &offset, NuAngAdd(heading, 0x8000));
        } else {
          offset.x = offset.y = offset.z = 0.0f;
        }
        NuVecAdd(&offset, &offset, &sock_position.midpoint);
        object->position = offset;
        object->u246 = heading;
        object->v80 = object->position;
        object->v98 = object->position;
        object->u246 = heading;
        object->yaw58 = heading;
        object->facing_angle = heading;
        plr_lastpos = object->v80;
        object->v8c = object->v80;
        ((APIOBJECT_s *)object)->respawn_position = object->position;
        ((APIOBJECT_s *)object)->last_safe_position = object->position;
        object->saved_position = object->position;
        object->velocity = v000;
        InitSurfaceInfo(object);
        SetObjOnSurface(object, 0);
      }
      if (party == 0)
        break;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004586e0
static i32 Action_SetOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GameObject_s *opponent = NULL;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags == 0)
    return 1;
  GameObject_s *droids[8];
  i32 droid_count = 0;
  // GLOBAL: LEGOBATMAN 0x009c61d0
  static i32 prev_droid_ix;
  for (i32 i = 0; i < argc; i++) {
    char *value;
    if (NuStrIStr(args[i], "opponent=droid") != NULL) {
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *player = Player[j];
        if (player != NULL && (player->flags1fc & 1) &&
            (player->flags1fc & 0x1000) &&
            (player->b257 == 0 || player->f1544 > 0.0f) &&
            !player->not_with_party && (player->p54->model_flags & 0x10))
          droids[droid_count++] = player;
      }
      if (droid_count != 0) {
        prev_droid_ix = (prev_droid_ix + 1) % droid_count;
        opponent = droids[prev_droid_ix];
      }
    } else if (NuStrIStr(args[i], "opponent=nearest_enemy") != NULL) {
      obj->opponent = NULL;
    } else if (NuStrIStr(args[i], "opponent=nearest_player") != NULL) {
      f32 best = 1e9f;
      GameObject_s *nearest = NULL;
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *player = Player[j];
        if (player != NULL && (player->flags1fc & 1) &&
            (player->flags1fc & 0x1000) && (player->flags1fc & 0x80) != 0 &&
            (player->b257 == 0 || player->f1544 > 0.0f) &&
            !player->not_with_party) {
          nuvec_s d;
          f32 dist = NuVecDist(&obj->v80, &player->v80, &d);
          if (dist < best) {
            nearest = Player[j];
            best = dist;
          }
        }
      }
      if (nearest != NULL)
        opponent = nearest;
    } else if (NuStrICmp(args[i], "opponent=opponent") == 0) {
      if (packet->opponent != NULL && packet->opponent->ai != NULL)
        opponent = packet->opponent->obj;
    } else if ((value = NuStrIStr(args[i], "opponent=")) != NULL) {
      opponent = GetNamedGameObject(sys, value + 9);
    } else if (NuStrIStr(args[i], "super_carrying") != NULL) {
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *player = Player[j];
        if (player != NULL && (player->flags1fc & 1) &&
            (player->flags1fc & 0x1000) &&
            (player->b257 == 0 || player->f1544 > 0.0f) &&
            SuperCarry_Carrying(player))
          opponent = Player[j];
      }
    } else if (NuStrICmp(args[i], "last_attacker") == 0) {
      opponent = obj->last_attacker;
    } else if ((value = NuStrIStr(args[i], "opponentType")) != NULL) {
      i32 type = 0xff;
      if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
        type = g_unk00ad68ec(value + 13);
        if (type != 0xff)
          type = g_unk00ad68fc(type);
      }
      // The original increments the argument index instead of j: it only
      // ever compares Obj[0] (and spins if that does not match).
      for (i32 j = 0; j < HIGHGAMEOBJECT; i++) {
        if (Obj[j].character_id == type) {
          opponent = &Obj[j];
          break;
        }
      }
    }
  }
  obj->opponent = opponent;
  return 1;
}
// GLOBAL: LEGOBATMAN 0x009c5fec
extern i32 ai_fighting;
// GLOBAL: LEGOBATMAN 0x0093b118
extern f32 aitol;
extern i32 g_unk009c61c4;
i32 SpecialMove_IsInMultiPhase(GameObject_s *object);
i32 oneAtOnce_CanAttack(GameObject_s *object, GameObject_s *opponent);
f32 oneAtOnce_GetHoldRange(GameObject_s *object);
i64 GetUnk5f10f0(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x00458c40
static i32 OpponentShouldntBeAttacked(GameObject_s *opponent) {
  if (opponent != NULL) {
    if (!(opponent->flags1fc & 1) || !(opponent->flags1fc & 0x1000) ||
        opponent->b257 != 0 ||
        (CInfo[opponent->b9db].flags & 0x20000000000) != 0 ||
        SpecialMove_IsInMultiPhase(opponent))
      return 1;
    if ((opponent->flags1fc & 0x80) && opponent->f1534 > 1.5f)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00458cd0
static i32 Action_AttackOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  ai_fighting = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "goalrange");
      if (value != NULL) {
        packet->movement_instruction_parameter =
            AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(args[i], "range")) != NULL) {
        packet->movement_instruction_parameter =
            AIParamToFloat(process, value + 6);
      } else if (NuStrICmp(args[i], "jediGoodie_attack") == 0) {
        process->action_data_2 = 1;
      } else if (NuStrICmp(args[i], "opponent=nearest_opponent") == 0) {
        process->action_data_1 |= 0x40;
      } else if ((value = NuStrIStr(args[i], "attack_override")) != NULL) {
        value += 16;
        if (NuStrICmp(value, "PUNCH_1") == 0)
          process->action_data_6 = 1;
        else if (NuStrICmp(value, "PUNCH_2") == 0)
          process->action_data_6 = 2;
        else if (NuStrICmp(value, "PUNCH_3") == 0)
          process->action_data_6 = 3;
        else if (NuStrICmp(value, "PUNCH_BEHIND") == 0)
          process->action_data_6 = 4;
        else if (NuStrICmp(value, "PUNCH_SPECIAL") == 0)
          process->action_data_6 = 5;
        else if (NuStrICmp(value, "BLOCK") == 0)
          process->action_data_6 = 6;
        else
          process->action_data_6 = NuStrICmp(value, "SHOOT") == 0 ? 7 : 0;
      }
    }
    process->action_data_4 = 0.2f;
  }
  if (process->action_data_6 != 0)
    obj->attack_override = (u8)process->action_data_6;

  GameObject_s *opponent = NULL;
  if (process->action_data_1 & 0x40) {
    if (packet->nearest_opponent != NULL &&
        packet->nearest_opponent->ai != NULL)
      opponent = packet->nearest_opponent->obj;
    obj->opponent = opponent;
  } else {
    if (packet->opponent == NULL || packet->opponent->ai == NULL)
      return 0;
    opponent = packet->opponent->obj;
  }
  if (opponent == NULL)
    return 0;
  obj->flags140c |= 0x200;
  if (OpponentShouldntBeAttacked(opponent)) {
    if ((opponent->flags1fc & 1) && (opponent->flags1fc & 0x1000))
      packet->movement_look_target = &opponent->position;
  } else if (MiniCutCam == 0 || g_unk009c61c4 != 0) {

    nuvec_s difference;
    f32 dist = NuVecDistSqr(&opponent->position, &packet->owner->position,
                            &difference);
    if (obj->use_one_at_once) {
      if (oneAtOnce_CanAttack(obj,
                              ((AIPACKET_s *)obj->process290)->opponent->obj)) {
        if (process->action_timer > 0.0f && (process->action_data_1 & 2)) {
          process->action_timer = process->action_timer - FRAMETIME;
        } else {
          packet->movement_instruction_parameter = 0.0f;
          process->action_data_1 &= ~2;
        }
      } else {
        packet->movement_instruction_parameter = oneAtOnce_GetHoldRange(obj);
        process->action_data_1 |= 2;
        if (GetUnk5f10f0(((AIPACKET_s *)obj->process290)->opponent->obj) & 4) {
          packet->movement_instruction_parameter =
              packet->movement_instruction_parameter + 1.0;
          process->action_timer = 2.0f;
        } else {
          process->action_timer = 0.0f;
        }
      }
    }

    AIPACKET_s *opp_packet = (AIPACKET_s *)opponent->process290;
    f32 range;
    if (process->action_data_1 & 2) {
      if (dist < (packet->movement_instruction_parameter - aitol) *
                     (packet->movement_instruction_parameter - aitol)) {

        AIMoveInstruction(packet, &opp_packet->last_path_position,
                          packet->mover_height,
                          (AIPATHINFO *)&opp_packet->path_info.path, 2,
                          packet->movement_instruction_parameter);
        packet->goal_speed_mode = 0;
      } else if (dist > (packet->movement_instruction_parameter + aitol) *
                            (packet->movement_instruction_parameter + aitol)) {
        AIMoveInstruction(packet, &opp_packet->last_path_position,
                          packet->mover_height,
                          (AIPATHINFO *)&opp_packet->path_info.path, 1,
                          packet->movement_instruction_parameter);
        packet->goal_speed_mode = 0;
      } else {
        packet->movement_look_target = &opponent->position;
      }
    } else {
      range = opp_packet->mover_height +
              packet->movement_instruction_parameter + packet->mover_height;
      AIMoveInstruction(packet, &opp_packet->last_path_position, 0.0f,
                        (AIPATHINFO *)&opp_packet->path_info.path, 1, range);
      packet->goal_speed_mode = 0;
    }

    if (process->action_data_4 > 0.0f) {
      if (opponent->b9db == 0x5a)
        return 0;
      dist = NuVecDistSqr(&opponent->position, &packet->owner->position,
                          &difference);
      range = process->action_data_4;
      if (!(opponent->path_flags3f6 & 1)) {
        if (0.4f > range)
          range = 0.4f;
      }
      range = opp_packet->mover_height + range +
              ((AIPACKET_s *)obj->process290)->mover_height;
      range = range * range;
      if (dist < range) {
        obj->p112c->buttons8 |= g_unk0095f72c;
        if (process->action_data_2 != 0)
          obj->flags140c |= 0x4000;
      }
    } else {
      obj->p112c->flags5a |= 2;
      obj->p112c->buttons8 |= g_unk0095f72c;
      if (process->action_data_2 != 0)
        obj->flags140c |= 0x4000;
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0093b114
extern f32 engagefiretime;
// GLOBAL: LEGOBATMAN 0x0093b110
extern f32 idealgoalrange;
// GLOBAL: LEGOBATMAN 0x009c5a08
extern i32 LSW1;
i32 PartyMemberInWay(GameObject_s *object, GameObject_s *opponent);

// FUNCTION: LEGOBATMAN 0x00459330
static i32 Action_EngageOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                 AIPACKET_s *packet, char **params, i32 param_4,
                                 i32 param_5, f32 param_6) {
  GameObject_s *object;
  f32 initial_fire_fraction;
  i32 explicit_fire_range = 0;
  i32 index;
  char *value;
  GameObject_s *opponent = NULL;
  APIOBJECT_s *api_opponent;
  nuvec_s difference;
  f32 distance_squared;
  f32 goal_range;
  f32 stopping_distance;
  f32 retreat_parameter;
  u32 character_flags_2;

  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
    return 1;
  }

  object = packet->owner->obj;
  ai_fighting = 1;
  if (param_5 != 0) {
    processor->action_data_5 = engagefiretime;
    packet->movement_instruction_parameter = idealgoalrange;
    initial_fire_fraction = NuRandFloat();

    for (index = 0; index < param_4; ++index) {
      value = NuStrIStr(params[index], "firerange");
      if (value != NULL) {
        processor->action_data_4 = AIParamToFloat(processor, value + 10);
        explicit_fire_range = 1;
      } else if ((value = NuStrIStr(params[index], "goalrange")) != NULL) {
        packet->movement_instruction_parameter =
            AIParamToFloat(processor, value + 10);
      } else if ((value = NuStrIStr(params[index], "minrange=")) != NULL) {
        packet->movement_instruction_parameter =
            AIParamToFloat(processor, value + 9);
        processor->action_data_1 |= 2;
      } else if (NuStrIStr(params[index], "static") != NULL) {
        packet->movement_instruction_parameter = 0.0f;
      } else if (NuStrIStr(params[index], "offscreen") != NULL) {
        processor->action_data_1 |= 1;
      } else if (NuStrIStr(params[index], "no_los_check") != NULL) {
        processor->action_data_1 |= 0x80;
      } else if (NuStrIStr(params[index], "no_fire_in_minicut") != NULL) {
        processor->action_data_1 |= 4;
      } else if (NuStrIStr(params[index], "circle") != NULL) {
        packet->circle_clockwise = !packet->circle_clockwise;
        processor->action_data_1 |= 8;
      } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
        processor->action_data_5 = AIParamToFloat(processor, value + 13);
      } else if (NuStrIStr(params[index], "opponent=nearest_opponent") !=
                 NULL) {
        processor->action_data_1 |= 0x40;
      } else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
        processor->action_data_3 = GetNamedGameObject(sys, value + 9);
      } else if (NuStrIStr(params[index], "instant") != NULL) {
        initial_fire_fraction = 0.0f;
      } else if ((value = NuStrIStr(params[index], "attack_override")) !=
                 NULL) {
        value += 16;
        if (NuStrICmp(value, "PUNCH_1") == 0) {
          processor->action_data_6 = 1;
        } else if (NuStrICmp(value, "PUNCH_2") == 0) {
          processor->action_data_6 = 2;
        } else if (NuStrICmp(value, "PUNCH_3") == 0) {
          processor->action_data_6 = 3;
        } else if (NuStrICmp(value, "PUNCH_BEHIND") == 0) {
          processor->action_data_6 = 4;
        } else if (NuStrICmp(value, "PUNCH_SPECIAL") == 0) {
          processor->action_data_6 = 5;
        } else if (NuStrICmp(value, "BLOCK") == 0) {
          processor->action_data_6 = 6;
        } else if (NuStrICmp(value, "SHOOT") == 0) {
          processor->action_data_6 = 7;
        } else {
          processor->action_data_6 = 0;
        }
      }
    }
    if (LSW1 != 0) {
      processor->action_data_1 |= 0x20;
    }
    processor->action_timer =
        (f32)(initial_fire_fraction * processor->action_data_5 * 0.5);
    if (!explicit_fire_range) {
      if (packet->movement_instruction_parameter == 0.0f) {
        processor->action_data_4 = 9999.9f;
      } else {
        processor->action_data_4 =
            packet->movement_instruction_parameter + aitol;
      }
    }
  }

  if (processor->action_data_6 != 0) {
    object->attack_override = (u8)(processor->action_data_6);
  }
  if (processor->action_data_3 != NULL) {
    opponent = (GameObject_s *)processor->action_data_3;
    if (!(opponent->flags1fc & 1) || !(opponent->flags1fc & 0x1000) ||
        (opponent->b257 != 0 && !(opponent->f1544 > 0.0f))) {
      opponent = NULL;
    }
  }
  if (opponent == NULL) {
    api_opponent = (processor->action_data_1 & 0x40) ? packet->nearest_opponent
                                                     : packet->opponent;
    if (api_opponent == NULL || api_opponent->ai == NULL ||
        (opponent = api_opponent->obj) == NULL) {
      return 0;
    }
  }
  object->flags140c |= 0x200;
  if (OpponentShouldntBeAttacked(opponent)) {
    if ((opponent->flags1fc & 1) && (opponent->flags1fc & 0x1000)) {
      packet->movement_look_target = &opponent->position;
    }
  } else {
    if (opponent == NULL || (MiniCutCam != 0 && g_unk009c61c4 == 0)) {
      return 0;
    }

    distance_squared = NuVecDistSqr(&opponent->position,
                                    &packet->owner->position, &difference);

    if (object->use_one_at_once) {
      if (oneAtOnce_CanAttack(
              object, ((AIPACKET_s *)object->process290)->opponent->obj)) {
        processor->action_data_1 &= (u8)(~2);
        goal_range = 0.1f;
      } else {
        goal_range = oneAtOnce_GetHoldRange(object);
        processor->action_data_1 |= 2;
      }
    } else if (packet->movement_instruction_parameter != 0.0f &&
               (((opponent->flags1fc & 0x80) != 0 && object->b254 == 0) ||
                (((unsigned __int64)1 << opponent->b259) &
                 WORLD->api_object_sys
                     ->line_of_sight[packet->owner->object_id]) == 0)) {
      goal_range = 0.1f;
    } else {
      goal_range = packet->movement_instruction_parameter;
    }

    if (goal_range == 0.0f) {
      if ((object->p54->p24->flags13c & 0x100) == 0) {
        packet->movement_look_target = &opponent->position;
      }
    } else {
      stopping_distance =
          goal_range < ((AIPACKET_s *)opponent->process290)->mover_height
              ? goal_range
              : ((AIPACKET_s *)opponent->process290)->mover_height;
      if ((object->flags1410 & 0x100000) == 0) {
        processor->action_data_1 &= (u8)(~0x10);
      }
      if ((object->flags1410 & 0x100000) != 0 &&
          (object->p54->p24->flags13c & 0x100) != 0) {
        if ((processor->action_data_1 & 0x10) != 0) {
          if (distance_squared > (goal_range + aitol) * (goal_range + aitol)) {
            processor->action_data_1 &= (u8)(~0x10);
          }
        } else if (distance_squared <
                   (goal_range - aitol) * (goal_range - aitol)) {
          processor->action_data_1 |= 0x10;
        }
        if ((processor->action_data_1 & 0x10) != 0) {
          AIMoveInstruction(
              packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
              stopping_distance,
              (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)
                  ->path_info.path,
              2, goal_range);
          packet->goal_speed_mode = 1;
          object->flags1410 |= 0x80000;
        } else {
          AIMoveInstruction(
              packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
              0.0f,
              (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)
                  ->path_info.path,
              1, 0.01f);
          packet->goal_speed_mode = 0;
        }
      } else if ((object->p54->p24->flags13c & 0x100) != 0 &&
                 distance_squared <
                     (goal_range - aitol) * (goal_range - aitol)) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_info.path,
            2, goal_range);
        packet->goal_speed_mode = 1;
        if ((object->p54->p24->flags13c & 0x100) != 0) {
          object->flags1410 |= 0x80000;
        }
      } else if ((processor->action_data_1 & 0x20) != 0 &&
                 distance_squared <
                     (goal_range - aitol) * (goal_range - aitol)) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_info.path,
            2, goal_range);
        packet->goal_speed_mode = 1;
      } else if (g_unk009c5a04 == 0 && g_unk009c5a00 == 0 &&
                 distance_squared + distance_squared / 10.0 <
                     (goal_range + aitol) * (goal_range + aitol) &&
                 (processor->action_data_1 & 2) != 0) {
        retreat_parameter = aitol + packet->movement_instruction_parameter;
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_info.path,
            2, retreat_parameter);
        packet->goal_speed_mode = 0;
      } else if (g_unk009c5a04 == 0 &&
                 distance_squared >
                     (goal_range + aitol) * (goal_range + aitol)) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_info.path,
            1, goal_range);
        packet->goal_speed_mode = 0;
      } else if (g_unk009c5a04 != 0 &&
                 distance_squared >
                     (goal_range + aitol) * (goal_range + aitol) &&
                 (processor->action_data_1 & 2) == 0) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_info.path,
            1, goal_range);
        packet->goal_speed_mode = 0;
      } else if ((processor->action_data_1 & 8) != 0) {
        AIMoveInstruction(
            packet, &((AIPACKET_s *)opponent->process290)->last_path_position,
            stopping_distance,
            (AIPATHINFO *)&((AIPACKET_s *)opponent->process290)->path_info.path,
            3, goal_range);
        packet->goal_speed_mode = 0;
      } else if ((object->p54->p24->flags13c & 0x100) == 0) {
        packet->movement_look_target = &opponent->position;
      }
    }

    if (MiniCutCam != 0 && (processor->action_data_1 & 4) != 0) {
      processor->action_timer =
          (f32)(NuRandFloat() * processor->action_data_5 + 2.0);
    } else {
      processor->action_timer -= param_6;
    }
    if ((((unsigned __int64)1 << opponent->b259) &
         WORLD->api_object_sys->line_of_sight[object->b259]) == 0 &&
        (processor->action_data_1 & 0x80) == 0) {
      return 0;
    }
    character_flags_2 = object->p54->p24->flags13c & 0x100;
    if (character_flags_2 != 0 && (object->flags1410 & 0x100000) != 0) {
      return 0;
    }
    if (object->b254 == 0 && (processor->action_data_1 & 1) == 0) {
      return 0;
    }
    if (!(distance_squared <
          processor->action_data_4 * processor->action_data_4)) {
      return 0;
    }
    if (character_flags_2 == 0) {
      packet->movement_look_target = &opponent->position;
    }
    if (opponent->b257 == 0) {
      object->fire_target13b8 = opponent;
      if (processor->action_timer <= 0.0f) {
        processor->action_timer =
            (f32)(NuRandFloat() * processor->action_data_5 +
                  processor->action_data_5 * 0.5);
        if (PartyMemberInWay(object, opponent) == 0) {
          if (oneAtOnce_CanAttack(object, opponent)) {
            if (g_unk00962144 != 0) {
              if (PlayerItems_GetAllCarriedItemFlags(object) & 0x10000000)
                object->p112c->buttons8 |= g_unk0095f730;
              else
                object->p112c->buttons8 |= g_unk0095f72c;
            } else if (object->p54->p24->flags144 & 2) {
              object->p112c->buttons8 |= g_unk0095f730;
            } else {
              object->p112c->buttons8 |= g_unk0095f72c;
            }
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00459fb0
static i32 Action_ShootAtOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_4, i32 param_5, f32 param_6) {
  GameObject_s *object;
  f32 fraction;
  i32 explicit_range;
  i32 index;
  char *value;
  GameObject_s *opponent;
  nuvec_s difference;
  f32 distance;
  i32 outside_arc;
  nuvec_s relative;

  explicit_range = 0;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
    return 1;
  }
  object = packet->owner->obj;
  if (param_5 != 0) {
    processor->action_data_5 = engagefiretime;
    fraction = NuRandFloat();
    for (index = 0; index < param_4; ++index) {
      if ((value = NuStrIStr(params[index], "firerange")) != NULL) {
        processor->action_data_4 = AIParamToFloat(processor, value + 10);
        explicit_range = 1;
      } else if (NuStrIStr(params[index], "offscreen") != NULL) {
        processor->action_data_1 |= 1;
      } else if (NuStrIStr(params[index], "no_fire_in_minicut") != NULL) {
        processor->action_data_1 |= 4;
      } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
        processor->action_data_5 = AIParamToFloat(processor, value + 13);
      } else if ((value = NuStrIStr(params[index], "opponent=")) != NULL) {
        processor->action_data_3 = GetNamedGameObject(sys, value + 9);
      } else if (NuStrIStr(params[index], "instant") != NULL) {
        fraction = 0.0f;
      } else if (NuStrICmp(params[index], "frontArcOnly") == 0) {
        processor->action_data_2 = 1;
      } else if (NuStrIStr(params[index], "no_los_check") != NULL) {
        processor->action_data_1 |= 0x80;
      }
    }
    processor->action_timer = fraction * processor->action_data_5;
    if (!explicit_range) {
      if (packet->movement_instruction_parameter == 0.0f) {
        processor->action_data_4 = 9999.9f;
      } else {
        processor->action_data_4 =
            packet->movement_instruction_parameter + aitol;
      }
    }
  }
  opponent = (GameObject_s *)processor->action_data_3;
  if (opponent == NULL || !(opponent->flags1fc & 1) ||
      !(opponent->flags1fc & 0x1000) ||
      (opponent->b257 != 0 && !(opponent->f1544 > 0.0f))) {
    if (packet->opponent == NULL || packet->opponent->ai == NULL ||
        (opponent = packet->opponent->obj) == NULL) {
      return 0;
    }
  }

  distance =
      NuVecDistSqr(&packet->owner->position, &opponent->position, &difference);
  object->flags140c |= 0x200;
  outside_arc = processor->action_data_2;
  if (outside_arc != 0) {
    NuVecSub(&relative, &opponent->position, &packet->owner->position);
    NuVecRotateY(&relative, &relative,
                 -(i32) * (u16 *)((char *)packet->owner + 0x246));
    if (relative.z > 0.0f) {
      outside_arc = 0;
    }
  }
  if ((((unsigned __int64)1 << opponent->b259) &
       WORLD->api_object_sys->line_of_sight[object->b259]) == 0 &&
      !(processor->action_data_1 & 0x80)) {
    return 0;
  }
  if (object->b254 == 0 && (processor->action_data_1 & 1) == 0) {
    return 0;
  }
  if (!(distance < processor->action_data_4 * processor->action_data_4)) {
    return 0;
  }
  if (opponent->b257 != 0 && !(opponent->f1544 > 0.0f)) {
    return 0;
  }
  if (outside_arc != 0) {
    return 0;
  }
  packet->movement_look_target = &opponent->position;
  if (MiniCutCam != 0 && (processor->action_data_1 & 4) != 0) {
    processor->action_timer =
        (f32)(NuRandFloat() * processor->action_data_5 + 2.0);
  } else {
    processor->action_timer -= param_6;
  }
  if (opponent->b257 == 0 && processor->action_timer <= 0.0f) {
    processor->action_timer = (f32)(NuRandFloat() * processor->action_data_5 +
                                    processor->action_data_5 * 0.5);
    if (PartyMemberInWay(object, opponent) == 0) {
      object->p112c->buttons8 |= g_unk0095f72c;
      object->fire_target13b8 = opponent;
    }
  }
  return 0;
}

int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        int capacity, int flags);

// FUNCTION: LEGOBATMAN 0x0045a490
static i32 Action_EngageObject(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                               AIPACKET_s *packet, char **params, i32 param_4,
                               i32 param_5, f32 param_6) {
  GameObject_s *object;
  i32 nearest = 0;
  char *name = NULL;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
    return 1;
  }

  object = packet->owner->obj;
  if (param_5 != 0) {
    i32 index;
    nuhspecial_s special;
    packet->movement_instruction_parameter = idealgoalrange;
    processor->action_data_5 = engagefiretime;

    for (index = 0; index < param_4; ++index) {
      char *value = NuStrIStr(params[index], "name");
      if (value != NULL) {
        name = value + 5;
      } else if ((value = NuStrIStr(params[index], "fireinterval")) != NULL) {
        processor->action_data_5 = AIParamToFloat(processor, value + 13);
      } else if (NuStrIStr(params[index], "nearest") != NULL) {
        nearest = 1;
      } else if (NuStrIStr(params[index], "predictive") != NULL) {
        processor->action_data_1 = 1;
      }
    }

    processor->action_timer = NuRandFloat() * processor->action_data_5;
    if (name != NULL) {
      if (nearest != 0) {
        nuhspecial_s specials[50];
        i32 special_count =
            NuSpecialFindSubstr(WORLD->scn140, specials, name, 50, 0);
        if (special_count != 0) {
          f32 nearest_distance = 1.0e9f;
          nuvec_s difference;
          for (index = 0; index < special_count; ++index) {
            nuvec_s *position = NuSpecialGetDrawPos(&specials[index]);
            f32 distance =
                NuVecDistSqr(&packet->owner->position, position, &difference);
            if (distance < nearest_distance) {
              nearest_distance = distance;
              processor->action_data_3 = position;
            }
          }
        }
      } else {
        if (NuSpecialFind(WORLD->scn140, &special, name, 1) != 0) {
          processor->action_data_3 = NuSpecialGetDrawPos(&special);
        }
      }
    }

    if (processor->action_data_3 != NULL) {
      object->flags140c |= 0x100000;
      object->f1204 = NuRandFloat() * processor->action_data_5;
    }
  }

  if (processor->action_data_3 == NULL) {
    return 0;
  }

  packet->movement_look_target = (nuvec_s *)processor->action_data_3;
  processor->action_timer -= param_6;
  object->aim_target = *(nuvec_s *)processor->action_data_3;
  object->flags140c |= 0x80000;
  object->flags140c |= 0x200;
  if (processor->action_timer <= 0.0f) {
    object->predictive_aim = processor->action_data_1;
    processor->action_timer = NuRandFloat() * processor->action_data_5 +
                              processor->action_data_5 * 0.5;
    object->p112c->buttons8 |= g_unk0095f72c;
  }
  return 0;
}

void GrabVictim(GameObject_s *o_, i32 v);

// FUNCTION: LEGOBATMAN 0x0045a830
static i32 Action_GrabVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  GameObject_s *victim = 0;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    APIOBJECT_s *opponent = *(APIOBJECT_s **)(obj->process290 + 0xe4);
    if (opponent != 0)
      victim = opponent->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "victim=");
      if (s != 0)
        victim = GetNamedGameObjectInl(sys, s + 7);
    }
    if (victim != 0)
      GrabVictim(obj, (i32)victim);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045a990
static i32 Action_FollowDirection(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_count, i32 first_time, f32 dt) {
  AILOCATOR_s *start = NULL;
  AILOCATOR_s *end = NULL;
  GameObject_s *obj;
  f32 random;
  nuvec_s dest;
  nuvec_s diff;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (first_time) {
    process->action_pos.x = 0.0f;
    process->action_pos.y = 0.0f;
    process->action_pos.z = 1.0f;
    random = NuRandFloat();
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "start=")) != NULL)
        start = AIPathFindLocator(sys, value + 6);
      else if ((value = NuStrIStr(params[i], "end=")) != NULL)
        end = AIPathFindLocator(sys, value + 4);
      else if ((value = NuStrIStr(params[i], "firerange")) != NULL)
        process->follow_direction_fire_range =
            AIParamToFloat(process, value + 10);
      else if ((value = NuStrIStr(params[i], "fireinterval")) != NULL)
        process->follow_direction_fire_interval =
            AIParamToFloat(process, value + 13);
    }
    if (start != NULL && end != NULL) {
      NuVecSub(&process->action_pos, (nuvec_s *)((u8 *)end + 0x10),
               (nuvec_s *)((u8 *)start + 0x10));
      NuVecNorm(&process->action_pos, &process->action_pos);
    }
    process->action_timer = process->follow_direction_fire_interval * random;
    NuVecScale(&process->action_pos, &process->action_pos, direction_scale);
  }
  NuVecAdd(&dest, &obj->position, &process->action_pos);
  AIMoveInstruction(packet, &dest, 0.0f, NULL, 1, 0.0f);
  if (process->follow_direction_fire_range > 0.0f) {
    APIOBJECT_s *opp = packet->opponent;
    if (opp != NULL && opp->ai != NULL && opp->obj != NULL) {
      f32 dist = NuVecDistSqr(&packet->owner->position, &opp->position, &diff);
      if ((WORLD->api_object_sys->line_of_sight[obj->b259] &
           ((unsigned __int64)1 << packet->opponent->object_id)) != 0 &&
          obj->b254 != 0 &&
          dist < process->follow_direction_fire_range *
                     process->follow_direction_fire_range) {
        if (packet->opponent->dead == 0 ||
            packet->opponent->obj->f1544 > 0.0f) {
          process->action_timer -= dt;
          if (packet->opponent->dead == 0 && process->action_timer <= 0.0f) {
            process->action_timer =
                process->follow_direction_fire_interval * 0.5 +
                NuRandFloat() * process->follow_direction_fire_interval;
            obj->p112c->buttons8 |= g_unk0095f72c;
            obj->fire_target13b8 = packet->opponent->obj;
          }
        }
      }
    }
  }
  return 0;
}

void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);

// FUNCTION: LEGOBATMAN 0x0045ad50
static i32 Action_PressSpecialButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (obj == 0)
    return 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "hold_button") == 0)
        process->hold_special_button = 1;
    }
  }
  GameObjectSetCanUse(obj, 0, 9, 2, 0.0f);
  *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f730;
  if (process->hold_special_button != 0) {
    *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    return 0;
  }
  return 1;
}

// Pad button bits ORed into the AI pad (+0x112c, +8).
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;

// FUNCTION: LEGOBATMAN 0x0045ae40
static i32 Action_PressTagButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0) {
    GameObject_s *object = packet->owner->obj;
    if (object != 0)
      *(u32 *)((u8 *)object->p112c + 8) |= g_unk0095f734;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045ae80
static i32 Action_PressActionButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0) {
    GameObject_s *object = packet->owner->obj;
    if (object != 0) {
      *(u32 *)((u8 *)object->p112c + 8) |= g_unk0095f72c;
      object->flags140c |= 0x4200;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045aed0
static i32 Action_UseWeapon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0) {
    GameObject_s *object = packet->owner->obj;
    if (object != 0)
      *(u32 *)((u8 *)object + 0x1410) |= 2;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045af10
static i32 Action_SetIgnorePlayerItemsTargetting(AISYS_s *sys,
                                                 AISCRIPTPROCESS_s *process,
                                                 AIPACKET_s *packet,
                                                 char **args, int argc,
                                                 int flags, f32 time) {
  GameObject_s *obj = 0;
  u32 ignore = 0;
  i32 reset = 0;
  APIOBJECT_s *api;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->owner && packet->owner->obj)
      obj = packet->owner->obj;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10)))
          obj = api->obj;
        else
          obj = 0;
      } else if (NuStrIStr(args[i], "RESET")) {
        reset = 1;
      } else if ((s = NuStrIStr(args[i], "ignore="))) {
        if (!NuStrICmp(s + 7, "all"))
          ignore |= 1;
      }
    }
    if (reset == 1)
      obj->flags1430 = ignore;
    else if (obj)
      obj->flags1430 |= ignore;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045b070
static i32 Action_SetInvulnerable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  u32 except = 0;
  i32 enabled = 1;
  i32 type_count = 0;
  i32 still_take_hit = 0;
  GameObject_s *obj = NULL;
  i32 types[10];
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "type");
    if (value != NULL) {
      if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
        i32 local_type = g_unk00ad68ec(value + 5);
        if (local_type != 0xff) {
          i32 global_type = g_unk00ad68fc(local_type);
          if (global_type != -1 && type_count < 10)
            types[type_count++] = global_type;
        }
      }
    } else if ((value = NuStrIStr(args[i], "character=")) != NULL) {
      obj = GetNamedGameObjectInl(sys, value + 10);
    } else if ((value = NuStrIStr(args[i], "except=")) != NULL) {
      value += 7;
      if (NuStrICmp(value, "ALL") == 0)
        except = 0xffffffff;
      else if (NuStrICmp(value, "HIT_BY_AI") == 0)
        except |= 2;
      else if (NuStrICmp(value, "HIT_BY_PLAYER") == 0)
        except |= 4;
      else if (NuStrICmp(value, "HIT_BY_GOODY") == 0)
        except |= 8;
      else if (NuStrICmp(value, "HIT_BY_BADDY") == 0)
        except |= 0x10;
      else if (NuStrICmp(value, "HIT_BY_NEUTRAL") == 0)
        except |= 0x20;
      else if (NuStrICmp(value, "PUNCH") == 0)
        except |= 0x40;
      else if (NuStrICmp(value, "BOLT") == 0)
        except |= 0x80;
      else if (NuStrICmp(value, "STREAK") == 0)
        except |= 0x100;
      else if (NuStrICmp(value, "SLAM") == 0)
        except |= 0x200;
      else if (NuStrICmp(value, "ZAP") == 0)
        except |= 0x400;
      else if (NuStrICmp(value, "BASH") == 0)
        except |= 0x2000;
      else if (NuStrICmp(value, "HITBYWHIP") == 0)
        except |= 0x8000;
      else if (NuStrICmp(value, "HITBYTHROWNITEM") == 0)
        except |= 0x20000;
      else if (NuStrICmp(value, "TORPEDO") == 0)
        except |= 0x100000;
      else if (NuStrICmp(value, "DRAGBOMB") == 0)
        except |= 0x200000;
    } else if ((value = NuStrIStr(args[i], "include=")) != NULL) {
      value += 8;
      if (NuStrICmp(value, "HIT_BY_AI") == 0)
        except &= ~2;
      else if (NuStrICmp(value, "HIT_BY_PLAYER") == 0)
        except &= ~4;
      else if (NuStrICmp(value, "HIT_BY_GOODY") == 0)
        except &= ~8;
      else if (NuStrICmp(value, "HIT_BY_BADDY") == 0)
        except &= ~0x10;
      else if (NuStrICmp(value, "HIT_BY_NEUTRAL") == 0)
        except &= ~0x20;
      else if (NuStrICmp(value, "PUNCH") == 0)
        except &= ~0x40;
      else if (NuStrICmp(value, "BOLT") == 0)
        except &= ~0x80;
      else if (NuStrICmp(value, "STREAK") == 0)
        except &= ~0x100;
      else if (NuStrICmp(value, "SLAM") == 0)
        except &= ~0x200;
      else if (NuStrICmp(value, "ZAP") == 0)
        except &= ~0x400;
      else if (NuStrICmp(value, "BASH") == 0)
        except &= ~0x2000;
      else if (NuStrICmp(value, "HITBYWHIP") == 0)
        except &= ~0x8000;
      else if (NuStrICmp(value, "HITBYTHROWNITEM") == 0)
        except &= ~0x20000;
      else if (NuStrICmp(value, "TORPEDO") == 0)
        except &= ~0x100000;
      else if (NuStrICmp(value, "DRAGBOMB") == 0)
        except &= ~0x200000;
    } else if (NuStrICmp(args[i], "FALSE") == 0) {
      enabled = 0;
    } else if (NuStrICmp(args[i], "still_do_take_hit_anim") == 0) {
      still_take_hit = 1;
    }
  }
  if (type_count != 0) {
    GameObject_s *candidate = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
      if (!(candidate->flags1fc & 1) || !(candidate->flags1fc & 0x1000))
        continue;
      for (i32 j = 0; j < type_count; j++) {
        if (candidate->character_id == types[j]) {
          candidate->invulnerable_except = except;
          if (enabled) {
            candidate->invulnerable = 1;
            candidate->still_do_take_hit_anim = still_take_hit;
          } else {
            candidate->invulnerable = 0;
          }
        }
      }
    }
  } else if (obj != NULL) {
    obj->invulnerable_except = except;
    if (enabled) {
      obj->invulnerable = 1;
      obj->still_do_take_hit_anim = still_take_hit;
    } else {
      obj->invulnerable = 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045b7e0
static i32 Action_DontAvoidCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  i32 enabled = 1;
  GameObject_s *dont_avoid = 0;
  GameObject_s *obj = 0;
  APIOBJECT_s *api;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->owner && packet->owner->obj)
      obj = packet->owner->obj;
    for (i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "character=myself")) {
      } else if ((s = NuStrIStr(args[i], "character="))) {
        if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10)))
          obj = api->obj;
        else
          obj = 0;
      } else if (NuStrIStr(args[i], "dont_avoid=myself")) {
        dont_avoid = obj;
      } else if ((s = NuStrIStr(args[i], "dont_avoid="))) {
        if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 11)))
          dont_avoid = api->obj;
        else
          dont_avoid = 0;
      } else if (!NuStrICmp(args[i], "FALSE")) {
        enabled = 0;
      }
    }
    if (obj && dont_avoid)
      *(GameObject_s **)(obj->process290 + 0xf4) = enabled ? dont_avoid : 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045b990
static i32 Batman_Action_DontPush(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  i32 on = 1;
  i32 count = 0;
  GameObject_s *obj = 0;
  i32 types[10];
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "type");
    if (s != 0) {
      if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
        i32 type = g_unk00ad68ec(s + 5);
        if (type != 0xff) {
          type = g_unk00ad68fc(type);
          if (type != -1 && count < 10)
            types[count++] = type;
        }
      }
    } else if ((s = NuStrIStr(args[i], "character=")) != 0) {
      obj = GetNamedGameObjectInl(sys, s + 10);
    } else if (NuStrICmp(args[i], "FALSE") == 0) {
      on = 0;
    }
  }
  if (count != 0) {
    GameObject_s *o = Obj;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
      if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
          (o->flags1f8 & 0x400) != 0) {
        for (i32 k = 0; k < count; k++) {
          if (o->character_id == types[k])
            o->dont_push = on;
        }
      }
    }
  } else if (obj != 0) {
    obj->dont_push = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bbb0
static i32 Action_PressJumpButton(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0) {
    GameObject_s *object = packet->owner->obj;
    if (object != 0)
      *(u32 *)((u8 *)object->p112c + 8) |= g_unk0095f728;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bbf0
static i32 Action_AddToSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  GameObject_s *obj;
  i32 i;
  if (flags == 0 || packet == NULL || packet->owner == NULL ||
      packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (obj != NULL) {
    for (i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "Reset") == 0) {
        obj->process290[0xb4] = 0;
        continue;
      }
      i32 set = (i32)AIParamToFloat(process, args[i]);
      if ((u32)(set - 1) <= 15) {
        obj->process290[0xb4] = (u8)set;
        aicreature_sets_alive[set - 1]++;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bcb0
static i32 Action_SetControlSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    obj->control_rotational = 0;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "rotational") == 0)
        obj->control_rotational = 1;
    }
  }
  return 1;
}

struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline,
                        f32 distance, i32 looping);

struct Unk0045bd40SplinePos {
  char pad0[0x20];
};

// FUNCTION: LEGOBATMAN 0x0045bd40
static i32 Action_SetSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  i32 index;
  GameObject_s *object;
  struct nugspline_s *spline;
  i32 looping;
  char *value;
  Unk0045bd40SplinePos *position;

  spline = 0;
  looping = 0;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0) {
    return 1;
  }
  object = packet->owner->obj;
  if (flags != 0) {
    for (index = 0; index < argc; ++index) {
      value = NuStrIStr(args[index], "spline=");
      if (value != 0) {
        spline = NuSplineFind(WORLD->scn140, value + 7);
      } else if (NuStrICmp(args[index], "looping") == 0) {
        looping = 1;
      }
    }

    position = (Unk0045bd40SplinePos *)&object->movement_spline;
    memset(position, 0, sizeof(*position));
    if (spline != 0) {
      InitSplinePosition((SPLINEPOS_s *)position, spline, 0.0f, looping);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045be70
static i32 Action_SetZeroAcceleration(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  i32 on = 1;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "player1") != 0 ||
          NuStrIStr(args[i], "player") != 0)
        obj = player;
      else if (NuStrIStr(args[i], "player2") != 0)
        obj = player2;
      else if (NuStrIStr(args[i], "FALSE") != 0)
        on = 0;
    }
    if (obj != 0)
      obj->zero_acceleration = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bf80
static i32 Action_BreakFormation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  // 0x144: the packet's formation; +0x50 bit 3: moving.
  if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0)
    *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) &= ~8;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bfb0
static i32 Action_FormationMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet != 0 && *(u8 **)((u8 *)packet + 0x144) != 0)
    *(u32 *)(*(u8 **)((u8 *)packet + 0x144) + 0x50) |= 8;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045bfe0
static i32 Action_SetFormationCommander(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0 ||
      packet->group == 0)
    return 1;
  AIGROUP_s *group = packet->group;
  if (packet->group_member_index != group->member_count - 1)
    return 1;
  if (group->count_across != 1 &&
      group->member_count % group->count_across != 1)
    return 1;
  packet->flags |= 0x1000000;
  return 1;
}

extern PART_s *Part;
extern i32 MAXPARTS;
void KillPart(PART_s *part, i32 reason);
void PartKill_ForceThrow(PART_s *part, i32 reason);

// FUNCTION: LEGOBATMAN 0x0045c050
static i32 Action_RemoveThrownForceObjects(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time) {
  PART_s *part = Part;
  for (i32 i = 0; i < MAXPARTS; i++, part++) {
    if ((part->flags148 & 1) != 0 && part->kill_callback == PartKill_ForceThrow)
      KillPart(part, 0);
  }
  return 1;
}

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};
void LoseHitPoints(GameObject_s *obj, i32 amount);

float SeekValF(float current, float target, float step);

static inline f32 RunSpeedFabs(f32 f) {
  u32 bits = *(u32 *)&f & 0x7fffffff;
  return *(f32 *)&bits;
}

struct Unk0045c150Item {
  char pad0[0x80];
  char name[0x10];        // 0x80
  nuvec_s lower_position; // 0x90
  nuvec_s hook_origin;    // 0x9c
  nuvec_s upper_position; // 0xa8
  char padb4[0xe8 - 0xb4];
  u16 unknown_bits : 6;
  u16 active : 1; // 0xe8:6
  u16 visible : 1;
  u16 in_use : 1; // 0xe8:8
  char padea[0x104 - 0xea];
};
struct Unk0045c150World {
  char pad0[0x4798];
  Unk0045c150Item *items;
  i32 count;
};

// FUNCTION: LEGOBATMAN 0x0045c0b0
static Unk0045c150Item *LocalGetRandomSpawnZipUp(Unk0045c150Item **zipups,
                                                 i32 count) {
  i32 index;
  i32 selection;
  Unk0045c150Item *result;
  i32 eligible[32];
  i32 eligible_count;
  eligible_count = 0;
  result = 0;
  if (count > 32) {
    count = 32;
  }
  for (index = 0; index < count; ++index) {
    if (zipups[index] != 0 && zipups[index]->active) {
      eligible[eligible_count++] = index;
    }
  }
  if (eligible_count != 0) {
    selection = qrand() / (65535 / eligible_count + 1);
    result = zipups[selection];
    zipups[selection] = 0;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0045c150
static Unk0045c150Item *FindSpawnZipUp(char *name) {
  i32 index;
  Unk0045c150Item *zipup = ((Unk0045c150World *)WORLD)->items;
  for (index = 0; index < ((Unk0045c150World *)WORLD)->count;
       ++index, ++zipup) {
    if (zipup->active && zipup->visible && NuStrICmp(name, zipup->name) == 0) {
      return zipup;
    }
  }
  return 0;
}

GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle,
                                 char *script_name, AIPATHINFO_s *path_info_,
                                 struct DynGroup *group, i32 set_on_surface,
                                 struct nugspline_s *spline,
                                 NUVEC *spline_offset, i32 spline_mode,
                                 i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item);
i32 RailSys_CreateRailCreature(struct RailSys00632230 *sys, char *obj, i32 arg);
void Rail_SetRailSpecial(struct EntryList00632630 *list, i32 index, u32 *pos);

typedef i16 (*GlobalTypeFn_0045c1d0)(i16 id);

// FUNCTION: LEGOBATMAN 0x0045c1d0
static i32 Action_CreateRailCreature(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  i16 driver = -1;
  i16 passenger = -1;
  nuhspecial_s special = {0};
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  char name[0x40] = "default";
  i32 set = -1;
  if (flags != 0 && argc > 0) {
    i32 i = 0;
    do {
      char *value;
      if ((value = NuStrIStr(args[i], "driver_type")) != NULL) {
        value += NuStrLen("driver_type") + 1;
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          driver = g_unk00ad68ec(value);
          if (driver != 0xff)
            driver = ((GlobalTypeFn_0045c1d0)g_unk00ad68fc)(driver);
        }
      } else if ((value = NuStrIStr(args[i], "passenger_type")) != NULL) {
        value += NuStrLen("passenger_type") + 1;
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          passenger = g_unk00ad68ec(value);
          if (passenger != 0xff)
            passenger = ((GlobalTypeFn_0045c1d0)g_unk00ad68fc)(passenger);
        }
      } else if ((value = NuStrIStr(args[i], "obj")) != NULL) {
        NuSpecialFind(world->scn140, &special, value + 4, 0);
      } else if ((value = NuStrIStr(args[i], "scriptname")) != NULL) {
        value += NuStrLen("scriptname") + 1;
        NuStrNCpy(name, value, 0x40);
      } else if ((value = NuStrIStr(args[i], "addtoset=")) != NULL) {
        set = (i32)AIParamToFloat(process, value + 9);
      }
      i++;
    } while (i < argc);
    if (driver != -1 && NuSpecialExistsFn(&special)) {
      GameObject_s *obj = AddDynamicCreature(driver, &v000, 0, name, NULL, NULL,
                                             0, NULL, NULL, 0, set, NULL);
      i32 idx = RailSys_CreateRailCreature(
          (struct RailSys00632230 *)(*(void **)((u8 *)world + 0x528c)),
          (char *)obj, passenger);
      if (idx != -1)
        Rail_SetRailSpecial(
            (struct EntryList00632630 *)(*(void **)((u8 *)world + 0x528c)), idx,
            (u32 *)&special);
    }
  }
  return 1;
}

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
int NuSplineFindAllBeg(nugscn_s *scene, char *name,
                       struct nugspline_s **results, int max);

// GLOBAL: LEGOBATMAN 0x009c61c8
extern struct nugspline_s *script_spline_selected;

// FUNCTION: LEGOBATMAN 0x0045c570
static i32 Action_SelectRandomSpline(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  i32 index;
  struct nugspline_s *splines[32];
  struct nugspline_s *unused_splines[32];
  i32 count = 0;
  i32 unused = 0;
  char *value;
  struct nugspline_s *spline;
  GameObject_s *object;
  i32 unused_count = 0;
  if (flags) {
    script_spline_selected = NULL;
    for (index = 0; index < argc; ++index) {
      value = NuStrIStr(args[index], "splines=");
      if (value != NULL) {
        count += NuSplineFindAllBeg(WORLD->scn140, value + 8, &splines[count],
                                    32 - count);
      } else if ((value = NuStrIStr(args[index], "spline=")) != NULL) {
        spline = NuSplineFind(WORLD->scn140, value + 7);
        if (spline != NULL && count < 32) {
          splines[count++] = spline;
        }
      } else if (NuStrIStr(args[index], "unused") != NULL) {
        unused = 1;
      }
    }
    if (count != 0) {
      if (unused) {
        object = Obj;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
          if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
              object->b257 == 0 && object->movement_spline != NULL) {
            ((struct nugspline_s *)object->movement_spline)->length |= 0x8000;
          }
        }
        for (index = 0; index < count; ++index) {
          if (!(splines[index]->length & 0x8000)) {
            unused_splines[unused_count++] = splines[index];
          }
        }
        object = Obj;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
          if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
              object->b257 == 0 && object->movement_spline != NULL) {
            ((struct nugspline_s *)object->movement_spline)->length &= 0x7fff;
          }
        }
        if (unused_count != 0) {
          script_spline_selected =
              unused_splines[qrand() / (0xffff / unused_count + 1)];
        }
      } else {
        script_spline_selected = splines[qrand() / (0xffff / count + 1)];
      }
    }
  }
  return 1;
}

void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

void TakeOverGameObject(GameObject_s *rider, GameObject_s *vehicle,
                        i32 blend_camera, i32 immediate);

// GameObject_s fields that Action_CreateSplineCreatures sets.
struct SplineCreature_s {
  u8 pad0[0x58];
  u16 movement_facing_angle; // 0x58
  u16 facing_angle;          // 0x5a
  nuvec_s position;          // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c
  nuvec_s initial_position;   // 0x98
  u8 pada4[0x1b4 - 0xa4];
  nuvec_s last_safe_position; // 0x1b4
  u8 pad1c0[0x244 - 0x1c0];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u8 pad248[0x137c - 0x248];
  SPLINEPOS_s movement_spline_position; // 0x137c
  nuvec_s movement_spline_offset;       // 0x139c
  u8 pad13a8[0x1608 - 0x13a8];
  nuvec_s ai_update_position; // 0x1608
};

void Unk005b0510(nuvec_s *origin, SPLINEPOS_s *result,
                 struct nugspline_s *spline, i32 looping, i16 first_point,
                 i16 last_point);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
void TakeOverGameObject(GameObject_s *obj, GameObject_s *target, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x0045c810
static i32 Action_CreateSplineCreatures(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  u16 angle;
  u16 pitch;
  i32 min_group_size = -1;
  i32 max_group_size = -1;
  i32 group_size = 1;
  i32 model_count = 0;
  i32 use_selected = 0;
  i32 looping = 0;
  i32 relative_to_player = 0;
  char script_name[64] = "default";
  f32 distance = 0.0f;
  f32 min_distance = 1000000000.0f;
  GameObject_s *rider = NULL;
  f32 max_distance = 1000000000.0f;
  i32 spline_count = 0;
  i32 creature_set = 0;
  AILOCATOR_s *relative_locator = NULL;
  nuvec_s spline_offset = {0.0f, 0.0f, 0.0f};
  i32 i;
  struct nugspline_s *spline;
  i16 model;
  i16 models[10];
  struct nugspline_s *splines[32];
  SPLINEPOS_s spline_position;
  nuvec_s position;
  nuvec_s offset;
  i16 start;
  i16 end;
  if (flags) {
    for (i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "mingroupsize");
      if (value != NULL) {
        min_group_size = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(args[i], "maxgroupsize")) != NULL) {
        max_group_size = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(args[i], "groupsize")) != NULL) {
        group_size = (i32)AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(args[i], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          u16 type = g_unk00ad68ec(value + 5);
          if (type != 0xff) {
            i16 id = ((i32 (*)(u8))g_unk00ad68fc)(type);
            if (id != -1 && model_count < 10)
              models[model_count++] = id;
          }
        }
      } else if ((value = NuStrIStr(args[i], "script")) != NULL) {
        NuStrCpy(script_name, value + 7);
      } else if ((value = NuStrIStr(args[i], "mindistance")) != NULL) {
        min_distance = AIParamToFloat(process, value + 12);
      } else if ((value = NuStrIStr(args[i], "maxdistance")) != NULL) {
        max_distance = AIParamToFloat(process, value + 12);
      } else if ((value = NuStrIStr(args[i], "distance")) != NULL) {
        distance = AIParamToFloat(process, value + 9);
      } else if (script_spline_selected != NULL &&
                 NuStrICmp("use_selected_spline", args[i]) == 0) {
        use_selected = 1;
      } else if ((value = NuStrIStr(args[i], "splines=")) != NULL) {
        spline_count +=
            NuSplineFindAllBeg(WORLD->scn140, value + 8, &splines[spline_count],
                               32 - spline_count);
      } else if (NuStrIStr(args[i], "spline=myspline") != NULL) {
        if (process->unknown_ac != NULL)
          splines[spline_count++] = (struct nugspline_s *)process->unknown_ac;
      } else if ((value = NuStrIStr(args[i], "spline=")) != NULL) {
        struct nugspline_s *found = NuSplineFind(WORLD->scn140, value + 7);
        if (found != NULL && spline_count < 32)
          splines[spline_count++] = found;
      } else if ((value = NuStrIStr(args[i], "x_offset=")) != NULL) {
        spline_offset.x = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(args[i], "y_offset=")) != NULL) {
        spline_offset.y = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(args[i], "z_offset=")) != NULL) {
        spline_offset.z = AIParamToFloat(process, value + 9);
      } else if (NuStrICmp(args[i], "looping") == 0) {
        looping = 1;
      } else if (NuStrIStr(args[i], "addtoset=myset") != NULL) {
        creature_set = process->creature_set;
      } else if ((value = NuStrIStr(args[i], "addtoset=")) != NULL) {
        creature_set = (i32)AIParamToFloat(process, value + 9);
      } else if (NuStrICmp(args[i], "relative_to_player") == 0) {
        relative_to_player = 1;
      } else if ((value = NuStrIStr(args[i], "relative_to_locator=")) != NULL) {
        relative_locator = AIPathFindLocator(sys, value + 20);
      } else if (NuStrIStr(args[i], "ridden_by=myself") != NULL) {
        if (packet != NULL && packet->owner != NULL)
          rider = packet->owner->obj;
      } else if ((value = NuStrIStr(args[i], "ridden_by=")) != NULL) {
        rider = GetNamedGameObject(sys, value + 10);
      }
    }
    if (min_group_size >= 0 && max_group_size > min_group_size)
      group_size =
          NuRand(NULL) % (max_group_size + 1 - min_group_size) + min_group_size;
    if (min_distance != 1000000000.0 && max_distance != 1000000000.0) {
      f32 fraction = NuRandFloat();
      distance = (1.0f - fraction) * min_distance + fraction * max_distance;
    }
    if ((use_selected != 0 || spline_count != 0) && model_count != 0 &&
        group_size > 0) {
      spline = use_selected ? script_spline_selected
                            : splines[qrand() / (0xffff / spline_count + 1)];
      model = models[NuRand(NULL) % model_count];
      for (i = 0; i < group_size; i++) {
        SplineCreature_s *object = (SplineCreature_s *)AddDynamicCreature(
            model, NULL, 0, script_name, NULL, NULL, 0, (nugspline_s *)spline,
            &spline_offset, looping, creature_set, NULL);
        if (object == NULL)
          continue;
        if (relative_to_player || relative_locator != NULL) {
          start = -1;
          end = -1;
          if (relative_to_player) {
            Unk005b0510(&player->v80, &spline_position, spline, looping, start,
                        end);
            object->movement_spline_position = spline_position;
          } else if (relative_locator != NULL) {
            Unk005b0510((nuvec_s *)((u8 *)relative_locator + 0x10),
                        &spline_position, spline, looping, start, end);
            object->movement_spline_position = spline_position;
          }
        }
        if (distance != 0.0f) {
          MoveSplinePosition(&object->movement_spline_position, distance);
          PointAlongSpline(object->movement_spline_position.spline,
                           object->movement_spline_position.along, &position,
                           &angle, &pitch,
                           object->movement_spline_position.looping);
          object->facing_angle = angle;
          object->movement_facing_angle = angle;
          object->movement_angle = angle;
          object->pitch_angle = -pitch;
          if (object->movement_spline_offset.x != 0.0f ||
              object->movement_spline_offset.y != 0.0f ||
              object->movement_spline_offset.z != 0.0f) {
            NuVecRotateX(&offset, &object->movement_spline_offset,
                         object->pitch_angle);
            NuVecRotateY(&offset, &offset, object->movement_angle);
            NuVecAdd(&position, &position, &offset);
          }
          object->position = position;
          object->initial_position = position;
          object->collision_position = position;
          plr_lastpos = position;
          object->start_position = plr_lastpos;
          GameObjectOrigin((GameObject_s *)object);
          object->last_safe_position = object->position;
          object->ai_update_position = object->position;
        }
        if (rider != NULL)
          TakeOverGameObject(rider, (GameObject_s *)object, 0, 1);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045d330
static i32 Action_SetCurrentSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  f32 speed = 0.0f;
  i32 mode = -1;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags == 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0)
      obj = GetNamedGameObjectInl(sys, s + 10);
    else if (NuStrICmp("speed=TIPTOE", args[i]) == 0)
      mode = 2;
    else if (NuStrICmp("speed=WALK", args[i]) == 0)
      mode = 1;
    else if (NuStrICmp("speed=RUN", args[i]) == 0)
      mode = 0;
    else
      speed = AIParamToFloat(process, args[i]);
  }
  if (obj != 0) {
    if (mode == 2) {
      speed = obj->p54->p24->tiptoe_speed;
    } else if (mode == 1) {
      speed = obj->p54->p24->walk_speed;
    } else if (mode == 0) {
      speed = obj->p54->p24->run_speed;
      obj->f1254 = 1.0f;
    }
    obj->velocity.x = 0.0f;
    obj->velocity.y = 0.0f;
    obj->velocity.z = speed;
    NuVecRotateY(&obj->velocity, &obj->velocity, obj->yaw58);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045d520
static i32 Action_SetRunSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  f32 multiplier = 1.0f;
  f32 maximum = 1000000000.0f;
  i32 multiply = 0;
  f32 minimum = 0.0f;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    f32 speed = 1000000000.0f;
    if (argc != 0)
      for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "multiply=");
        if (value != NULL) {
          multiplier = AIParamToFloat(process, value + 9);
          multiply = 1;
        } else if (NuStrICmp(args[i], "max=default") == 0)
          maximum = obj->p54->p24->run_speed;
        else if (NuStrICmp(args[i], "default") == 0)
          speed = obj->p54->p24->run_speed;
        else if (NuStrICmp(args[i], "clear") == 0) {
        } else if ((value = NuStrIStr(args[i], "max=")) != NULL)
          maximum = AIParamToFloat(process, value + 4);
        else if ((value = NuStrIStr(args[i], "min=")) != NULL)
          minimum = AIParamToFloat(process, value + 4);
        else if ((value = NuStrIStr(args[i], "seek=")) != NULL)
          process->action_data_4 = AIParamToFloat(process, value + 5);
        else if (NuStrIStr(args[i], "player_run_speed") != NULL)
          speed = player->p54->p24->run_speed;
        else
          speed = AIParamToFloat(process, args[i]);
      }
    minimum = RunSpeedFabs(minimum);
    maximum = RunSpeedFabs(maximum);
    if (process->action_data_4 == 0.0f) {
      if (multiply) {
        if (obj->run_speed_override == 1000000000.0f)
          obj->run_speed_override = obj->p54->p24->run_speed;
        obj->run_speed_override = multiplier * obj->run_speed_override;
        if (obj->run_speed_override < 0.0f) {
          if (obj->run_speed_override < -maximum)
            obj->run_speed_override = -maximum;
          else if (maximum > minimum && obj->run_speed_override > -minimum)
            obj->run_speed_override = -minimum;
        } else {
          if (obj->run_speed_override > maximum)
            obj->run_speed_override = maximum;
          else if (maximum > minimum && obj->run_speed_override < minimum)
            obj->run_speed_override = minimum;
        }
      } else
        obj->run_speed_override = speed;
      return 1;
    }
    if (multiply) {
      if (obj->run_speed_override == 1000000000.0f)
        process->action_data_5 = obj->p54->p24->run_speed;
      process->action_data_5 *= multiplier;
      if (process->action_data_5 < 0.0f) {
        if (process->action_data_5 < -maximum)
          process->action_data_5 = -maximum;
        else if (maximum > minimum && process->action_data_5 > -minimum)
          process->action_data_5 = -minimum;
      } else {
        if (process->action_data_5 > maximum)
          process->action_data_5 = maximum;
        else if (maximum > minimum && process->action_data_5 < minimum)
          process->action_data_5 = minimum;
      }
    } else
      process->action_data_5 = speed;
  }
  if (process->action_data_4 > 0.0f &&
      obj->run_speed_override < 1000000000.0f) {
    obj->run_speed_override =
        SeekValF(obj->run_speed_override, process->action_data_5,
                 process->action_data_4);
    if (RunSpeedFabs(obj->run_speed_override - process->action_data_5) <
        0.01f) {
      obj->run_speed_override = process->action_data_5;
      return 1;
    }
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045db00
static i32 Action_SetWalkSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    obj->walk_speed_override = 1000000000.0f;
    if (argc != 0 && NuStrICmp(args[0], "default") != 0)
      obj->walk_speed_override = AIParamToFloat(process, args[0]);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045db90
static i32 Action_SetMaxYRotSeek(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  f32 seek = 0.0f;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    seek = 1000000000.0f;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "clear") != 0)
          seek = AIParamToFloat(process, args[i]);
      }
      if (seek < 0.0f)
        seek = 0.0f;
    }
  }
  obj->max_y_rot_seek = seek;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045dc80
static i32 Action_SetHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **params,
                               i32 param_count, i32 first_time, f32 dt) {
  GameObject_s *obj = NULL;
  i32 set_max = 1;
  i32 hp = -1;
  i32 min = -1;
  i32 max = -1;
  i32 decrement = 0;
  i32 max_hp = -1;
  if (!first_time)
    return 1;
  if (packet != NULL && packet->owner != NULL)
    obj = packet->owner->obj;
  for (i32 i = 0; i < param_count; i++) {
    char *value;
    if ((value = NuStrIStr(params[i], "character=")) != NULL) {
      value += NuStrLen("character=");
      APIOBJECT_s *api;
      if (GetNamedAPIObjectFn != NULL &&
          (api = GetNamedAPIObjectFn(sys, value)) != NULL)
        obj = api->obj;
      else
        obj = NULL;
    } else if ((value = NuStrIStr(params[i], "messageval=")) != NULL) {
      value += NuStrLen("messageval=");
      GIZAIMESSAGE_s *msg = CheckGizAIMessage(gizaimessagesys, value, NULL);
      if (msg != NULL)
        hp = (i32)msg->value;
    } else if ((value = NuStrIStr(params[i], "decrement=")) != NULL) {
      value += NuStrLen("decrement=");
      decrement = (i32)AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "max_hit_points=")) != NULL) {
      value += NuStrLen("max_hit_points=");
      max_hp = (i32)AIParamToFloat(process, value);
    } else if (NuStrICmp(params[i], "dont_set_max") == 0) {
      set_max = 0;
    } else if ((value = NuStrIStr(params[i], "min")) != NULL) {
      value += NuStrLen("min") + 1;
      min = (i32)AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "max")) != NULL) {
      value += NuStrLen("max") + 1;
      max = (i32)AIParamToFloat(process, value);
    } else if (NuStrICmp(params[i], "default") != 0) {
      hp = (i32)AIParamToFloat(process, params[i]);
    }
  }
  if (obj != NULL) {
    i32 lose = 0;
    if (decrement != 0) {
      i32 cur = obj->current_hp;
      hp = cur - decrement;
      if (hp < 0)
        hp = 0;
      lose = cur - hp;
    } else if (min != -1 && max != -1 && max >= min) {
      hp = qrand() / (0xffff / (max - min + 1) + 1) + min;
    } else if (hp == -1 && max_hp == -1) {
      hp = obj->p54->p24->b226;
    }
    if (max_hp >= 0)
      obj->hitpoints = max_hp;
    else if (set_max)
      obj->hitpoints = hp;
    if (hp >= 0) {
      if (lose != 0) {
        LoseHitPoints(obj, lose);
        return 1;
      }
      obj->current_hp = hp;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e090
static i32 Action_SetShieldHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 hitpoints = -1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else
        hitpoints = (i32)AIParamToFloat(process, args[i]);
    }
    if (obj != 0) {
      if (hitpoints == -1)
        hitpoints = obj->p54->p24->shield_hitpoints;
      obj->shield_hitpoints = hitpoints;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e190
static i32 Action_SetMessage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 dt) {
  f32 amount = 0.0f;
  i32 op = 0;
  char *name = NULL;
  if (first_time && gizaimessagesys != NULL && param_count > 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "name=")) != NULL) {
        name = value + NuStrLen("name=");
      } else if (NuStrICmp(params[i], "value=hitpoints") == 0) {
        if (packet != NULL && packet->owner != NULL)
          amount = packet->owner->obj->current_hp;
      } else if ((value = NuStrIStr(params[i], "value=")) != NULL) {
        value += NuStrLen("value=");
        amount = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[i], "increment=")) != NULL) {
        value += NuStrLen("increment=");
        amount = AIParamToFloat(process, value);
        op = 1;
      } else if ((value = NuStrIStr(params[i], "decrement=")) != NULL) {
        value += NuStrLen("decrement=");
        amount = AIParamToFloat(process, value);
        op = -1;
      } else if ((value = NuStrIStr(params[i], "bit=")) != NULL) {
        value += NuStrLen("bit=");
        amount = AIParamToFloat(process, value);
        op = 2;
      } else if (NuStrICmp(params[i], "negate") == 0) {
        op = 3;
      }
    }
    if (name != NULL) {
      GIZAIMESSAGE_s *msg = CheckGizAIMessage(gizaimessagesys, name, NULL);
      if (msg != NULL) {
        switch (op) {
        case -1:
          msg->value -= amount;
          break;
        case 0:
          msg->value = amount;
          break;
        case 1:
          msg->value = msg->value + amount;
          break;
        case 2: {
          i32 bit = (i32)amount - 1;
          if ((u32)bit <= 31)
            msg->value = (f32)((1 << bit) | (i32)msg->value);
          break;
        }
        case 3:
          msg->value = -msg->value;
          break;
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e500
static i32 Action_SetScriptParam(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  f32 amount = 0.0f;
  i32 operation = 0;
  i32 index = -1;
  if (flags && argc != 0 && process->script != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "name=");
      if (value != 0) {
        value += 5;
        for (i32 j = 0; j < 4; j++) {
          if (NuStrICmp(process->script->params[j].name, value) == 0) {
            index = j;
            break;
          }
        }
      } else if ((value = NuStrIStr(args[i], "ix=")) != 0) {
        index = (i32)AIParamToFloat(process, value + 3);
        if (index >= 4)
          index = -1;
      } else if ((value = NuStrIStr(args[i], "value=")) != 0) {
        amount = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(args[i], "increment=")) != 0) {
        amount = AIParamToFloat(process, value + 10);
        operation = 1;
      } else if ((value = NuStrIStr(args[i], "decrement=")) != 0) {
        amount = AIParamToFloat(process, value + 10);
        operation = -1;
      }
    }
    if (index >= 0) {
      switch (operation) {
      case 0:
        process->params[index] = amount;
        break;
      case 1:
        process->params[index] = process->params[index] + amount;
        break;
      case -1:
        process->params[index] -= amount;
        break;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045e740
static i32 Action_CopyMessage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  char *from = 0;
  char *to = 0;
  if (flags != 0 && gizaimessagesys != 0 && argc > 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "from=");
      if (s != 0)
        from = s + 5;
      else if ((s = NuStrIStr(args[i], "to=")) != 0)
        to = s + 3;
    }
    if (from != 0 && to != 0) {
      GIZAIMESSAGE_s *src = CheckGizAIMessage(gizaimessagesys, from, 0);
      GIZAIMESSAGE_s *dst = CheckGizAIMessage(gizaimessagesys, to, 0);
      if (src != 0 && dst != 0)
        dst->value = src->value;
    }
  }
  return 1;
}

// PART view for GuidedMissile_Move (LB1 PART_s is 0x250 bytes; offsets from
// the disassembly).
struct Unk0045ef10Part {
  nuvec_s mtx_rows[3]; // 0x00, transform rows
  nuvec_s pad_rows;    // 0x24..0x30
  nuvec_s position;    // 0x30
  u8 pad3c[0x80 - 0x3c];
  nuvec_s velocity; // 0x80
  u8 pad8c[0xd8 - 0x8c];
  GameObject_s *recipient; // 0xd8
  u8 padd8[0xe8 - 0xdc];
  f32 gravity; // 0xe8
  u8 padec[0xfc - 0xec];
  f32 scale_time; // 0xfc
  u8 pad100[0x10c - 0x100];
  u32 flags; // 0x10c
  u8 pad110[0x134 - 0x110];
  i32 spin_rate; // 0x134
  u8 pad138[0x13c - 0x138];
  u16 rot_x; // 0x13c
  u16 rot_y; // 0x13e
  u16 rot_z; // 0x140
  u8 pad142[0x148 - 0x142];
  u32 active; // 0x148
};

struct ADDPART_s {
  numtx_s *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity; // 0x08
  u32 padc;
  GameObject_s *recipient; // 0x10
  f32 f14;                 // 0x14, start radius
  f32 f18;                 // 0x18, end radius
  f32 gravity;             // 0x1c
  u32 pad20;
  nuhspecial_s *special; // 0x24
  i32 part_id;           // 0x28
  u32 flags;             // 0x2c
  u32 pad30;
  void (*move)(Unk0045ef10Part *part, f32 time); // 0x34
  void (*deflect)(Unk0045ef10Part *part);        // 0x38
  u32 pad3c;
  void (*collide)(PART_s *part);                // 0x40
  void (*kill)(Unk0045ef10Part *part, i32 why); // 0x44
  u32 pad48[(0x9c - 0x48) / 4];
  f32 time_step; // 0x9c
  u32 pada0[(0xd0 - 0xa0) / 4];
  f32 model_scale; // 0xd0
  u32 padd4;
};

struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;

struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
void PartCollide_3D(PART_s *part);

// GLOBAL: LEGOBATMAN 0x00941728
extern f32 ForceThrowGravity;
// GLOBAL: LEGOBATMAN 0x0094172c
extern f32 ForceThrowSpeed;

void MakeThrowVector(nuvec_s *out, nuvec_s *from, nuvec_s *to, nuvec_s *vel,
                     f32 speed, f32 gravity);

// FUNCTION: LEGOBATMAN 0x0045e830
static i32 Action_AddPart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (flags != 0) {
    nuhspecial_s special;
    nuvec_s pos;
    memset(&special, 0, sizeof(special));
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
      else if ((s = NuStrIStr(args[i], "x")) != 0)
        pos.x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y")) != 0)
        pos.y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z")) != 0)
        pos.z = AIParamToFloat(process, s + 2);
    }
    if (NuSpecialExistsFn(&special) != 0) {
      nuvec_s vel;
      numtx_s mtx;
      MakeThrowVector(&vel, &pos, &player->v80, &player->velocity,
                      ForceThrowSpeed, ForceThrowGravity);
      NuMtxSetTranslation(&mtx, &pos);
      ADDPART_s part = (*(ADDPART_s *)&Default_ADDPART);
      part.f14 = 0.1f;
      part.f18 = 0.1f;
      part.gravity = ForceThrowGravity;
      part.time_step = FRAMETIME;
      part.matrix = &mtx;
      part.velocity = &vel;
      part.special = &special;
      part.flags = 0x29b;
      part.collide = PartCollide_3D;
      AddPart((AddPartParams *)&part);
      NewRumble(player->p112c->pad0, 0.5f, 0);
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009c596c
extern f32 DEFAULT_MOVE_RANGE;

i32 PARTLookupType(char *name);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);

// FUNCTION: LEGOBATMAN 0x0045eac0
static i32 Action_AddPartDebris(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 dt) {
  nuvec_s offset;
  nuvec_s pos;
  i32 type = -1;
  GameObject_s *obj = NULL;
  offset.x = 0.0f;
  offset.y = 0.0f;
  offset.z = 0.0f;
  if (first_time) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "name")) != NULL)
        type = PARTLookupType(value + 5);
      else if ((value = NuStrIStr(params[i], "dx=")) != NULL)
        offset.x = AIParamToFloat(process, value + 3);
      else if ((value = NuStrIStr(params[i], "dy=")) != NULL)
        offset.y = AIParamToFloat(process, value + 3);
      else if ((value = NuStrIStr(params[i], "dz=")) != NULL)
        offset.z = AIParamToFloat(process, value + 3);
      else if ((value = NuStrIStr(params[i], "x=")) != NULL)
        pos.x = AIParamToFloat(process, value + 2);
      else if ((value = NuStrIStr(params[i], "y=")) != NULL)
        pos.y = AIParamToFloat(process, value + 2);
      else if ((value = NuStrIStr(params[i], "z=")) != NULL)
        pos.z = AIParamToFloat(process, value + 2);
      else if ((value = NuStrIStr(params[i], "character=")) != NULL) {
        obj = GetNamedGameObject(sys, value + 10);
        if (obj != NULL)
          pos = obj->v80;
      } else if (NuStrIStr(params[i], "me") != NULL) {
        if (packet != NULL && packet->owner != NULL &&
            packet->owner->obj != NULL)
          obj = packet->owner->obj;
        pos = obj->v80;
      } else if ((value = NuStrIStr(params[i], "locator=")) != NULL) {
        AILOCATOR_s *loc = AIPathFindLocator(sys, value + 8);
        if (loc != NULL)
          pos = *(nuvec_s *)((u8 *)loc + 0x10);
      }
    }
    if (type != -1) {
      NuVecAdd(&pos, &pos, &offset);
      AddFiniteShotPART(type, &pos, 1);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045edf0
static i32 Action_AddExplosion(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  i32 type = -1;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0) {
        type = GizmoBlowupTypeGetIndexFromName(WORLD, s + 5);
      } else if ((s = NuStrIStr(args[i], "character=")) != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      }
    }
    if (type != -1 && obj != 0)
      GizmoBlowUpTypeBlowUp(WORLD, type, &obj->v80);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0093b120
extern f32 guided_speed;
// GLOBAL: LEGOBATMAN 0x0093b124
extern f32 guided_life;
// GLOBAL: LEGOBATMAN 0x0093b128
extern f32 guided_start_time;
// GLOBAL: LEGOBATMAN 0x0093b12c
extern i32 guided_rotate_speed;

i32 NuAtan2D(f32 dx, f32 dy);
u16 SeekRot(u16 current, u16 target, f32 rate);
i32 ParticlesPerFrame(f32 particles_per_frame, f32 frame_time);
i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, nuvec_s *momentum);

struct APIDEBRISSYS_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void Game_KillPart(char *obj, i32 mode);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);

// FUNCTION: LEGOBATMAN 0x0045ef10
void GuidedMissile_Move(Unk0045ef10Part *part, f32 time) {
  nuvec_s position;
  nuvec_s scale;
  GameObject_s *recipient = part->recipient;
  if (part->scale_time > guided_life) {
    part->spin_rate = (i32)SeekValF((f32)part->spin_rate, 0.0f, 2.0f);
  } else if (recipient != NULL && part->scale_time > guided_start_time) {
    nuvec_s direction;
    i32 yaw;
    i32 pitch;
    NuVecSub(&direction, (nuvec_s *)((u8 *)recipient + 0x80), &part->position);
    yaw = NuAtan2D(direction.x, direction.z);
    NuVecRotateY(&direction, &direction, -yaw);
    direction.y = *(f32 *)((u8 *)recipient + 0x84) + 0.5 - part->position.y;
    pitch = -NuAtan2D(direction.y, direction.z);
    part->rot_x = SeekRot(part->rot_x, (u16)pitch, 1.0f);
    part->rot_y = SeekRot(part->rot_y, (u16)yaw, 3.0f);
    part->spin_rate = guided_rotate_speed;
  } else {
    part->spin_rate = guided_rotate_speed;
  }
  f32 rotate_speed = (f32)part->spin_rate;
  part->rot_z += (i32)(rotate_speed * FRAMETIME);
  part->velocity.x = 0.0f;
  part->velocity.y = 0.0f;
  part->velocity.z = guided_speed;
  NuVecRotateX(&part->velocity, &part->velocity, part->rot_x);
  NuVecRotateY(&part->velocity, &part->velocity, part->rot_y);
  {
    position.x = part->position.x + part->velocity.x * time;
    position.y =
        part->position.y + part->velocity.y * time + part->gravity * time;
    position.z = part->position.z + part->velocity.z * time;
    NuMtxSetRotationX((numtx_s *)part, NuAngAdd(part->rot_x, 0x4000));
    NuMtxRotateY((numtx_s *)part, part->rot_y);
    NuMtxPreRotateY((numtx_s *)part, part->rot_z);
    NuMtxTranslate((numtx_s *)part, &position);
    if (part->scale_time < 0.2f) {
      scale.x = scale.y = scale.z = part->scale_time / 0.2f;
      NuMtxPreScale((numtx_s *)part, &scale);
    }
    if ((part->active & 0x80) != 0) {
      i32 count = ParticlesPerFrame(1.0f, FRAMETIME);
      nuvec_s momentum;
      momentum.x = -part->velocity.x;
      momentum.y = -part->velocity.y;
      momentum.z = -part->velocity.z;
      AddGameDebrisMom((APIDEBRISSYS_s *)*(void **)((u8 *)WORLD + 0x138), 5,
                       &position, count, &momentum);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0045f290
void GuidedMissile_Kill(Unk0045ef10Part *part, i32 reason) {
  AddGameDebris(*(APIDEBRISSYS_s **)((u8 *)WORLD + 0x138), 0x40,
                &part->position);
  AddGameDebris(*(APIDEBRISSYS_s **)((u8 *)WORLD + 0x138), 0x10,
                &part->position);
  GameCam_Judder(GameCam, 0.2f, 0, NULL);
  Game_KillPart((char *)part, reason);
  NewRumbleAllPlayers(0.7f, 0.1f, 0, 0);
}

void PartRandomizeSeedsUnk(char *p);

// FUNCTION: LEGOBATMAN 0x0045f340
void FUN_0045f340(Unk0045ef10Part *part) {
  part->flags = (part->flags & ~0x4000) | 0x80;
  PartRandomizeSeedsUnk((char *)part);
}
// GLOBAL: LEGOBATMAN 0x0093b130
extern f32 test_missile_scale;
void FUN_0045f340(Unk0045ef10Part *part);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);

// FUNCTION: LEGOBATMAN 0x0045f370
static i32 Action_LaunchGuidedMissile(AISYS_s *sys,
                                      AISCRIPTPROCESS_s *processor,
                                      AIPACKET_s *packet, char **params,
                                      int count, int first_time, f32 elapsed) {
  nuvec_s offset = {0.0f, 0.0f, 0.0f};
  if (first_time != 0) {
    nuhspecial_s source;
    i32 index;
    char *value;
    memset(&source, 0, sizeof(source));
    for (index = 0; index < count; ++index) {
      value = NuStrIStr(params[index], "from=");
      if (value != NULL) {
        NuSpecialFind(WORLD->scn140, &source, value + 5, 1);
      } else if ((value = NuStrIStr(params[index], "dx=")) != NULL) {
        offset.x = AIParamToFloat(processor, value + 3);
      } else if ((value = NuStrIStr(params[index], "dy=")) != NULL) {
        offset.y = AIParamToFloat(processor, value + 3);
      } else if ((value = NuStrIStr(params[index], "dz=")) != NULL) {
        offset.z = AIParamToFloat(processor, value + 3);
      }
    }
    if (NuSpecialExistsFn(&source)) {
      numtx_s matrix = *NuSpecialGetDrawMtx(&source);
      nuvec_s scale;
      nuvec_s direction;
      nuvec_s centre;
      ADDPART_s part;
      scale = NuMtxGetScale(&matrix);
      scale.x = 1.0f / scale.x;
      scale.y = 1.0f / scale.y;
      scale.z = 1.0f / scale.z;
      NuMtxPreScale(&matrix, &scale);
      if (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f) {
        NuMtxTranslate(&matrix, &offset);
      }
      direction.y = direction.x = 0.0f;
      direction.z = 1.0f;
      NuVecMtxRotate(&direction, &direction, &matrix);
      part = (*(ADDPART_s *)&Default_ADDPART);
      part.matrix = &matrix;
      part.velocity = &direction;
      NuSpecialGetRadius(&WORLD->lev_objs[0xcf].special, &centre, &part.f14);
      part.part_id = 0xcf;
      part.f14 *= test_missile_scale;
      part.f18 = part.f14;
      part.special = &WORLD->lev_objs[0xcf].special;
      part.time_step = FRAMETIME;
      part.gravity = 0.0f;
      part.flags = 0x831b;
      part.kill = GuidedMissile_Kill;
      part.model_scale = test_missile_scale;
      part.move = GuidedMissile_Move;
      part.deflect = FUN_0045f340;
      part.collide = PartCollide_3D;
      part.recipient = player;
      AddPart((AddPartParams *)&part);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045f740
static i32 Action_SetHoverPhase(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    process->action_data_1 = 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        process->action_data_1 = 0;
    }
  }
  if (process->action_data_1 != 0) {
    if (obj->b131c != 1) {
      *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f728;
      return 0;
    }
  } else if (obj->b131c == 1) {
    *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f728;
    return 0;
  }
  return 1;
}

struct SOCKROT_s;
void CurrentStart(GameObject_s *obj, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x0045f830
static i32 Action_UseCurrentSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  i32 snap = 0;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    obj->flags1414 |= 0x800000;
    obj->current_speed_mul = 1.0f;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp(args[i], "FALSE") == 0)
        obj->flags1414 &= ~0x800000;
      else if ((s = NuStrIStr(args[i], "multiplier")) != 0)
        obj->current_speed_mul = AIParamToFloat(process, s + 11);
      else if (NuStrICmp(args[i], "snaptospeed") == 0)
        snap = 1;
    }
    if ((obj->flags1414 & 0x800000) != 0 && (obj->flags140c & 0x40000) == 0) {
      obj->flags140c |= 0x40000;
      if (snap != 0) {
        ComplexSockPosition(WORLD->sock_sys, &obj->position,
                            obj->sock_position.sock_index,
                            obj->sock_position.segment, &obj->sock_position);
        ComplexSockAngles(&obj->sock_angles);
      }
    }
    if (snap != 0)
      CurrentStart(obj, 1, 1);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045f9e0
static i32 Action_SetMaxMovementRange(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  f32 range = 0.0f;
  i32 all_non_party = 0;
  i32 range_type = 1;
  if (flags) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp("Default", args[i]) == 0) {
        range = DEFAULT_MOVE_RANGE;
      } else if (NuStrICmp("All_Non_Party", args[i]) == 0) {
        all_non_party = 1;
      } else if (NuStrICmp("Locator", args[i]) == 0) {
        range_type = 2;
      } else {
        range = AIParamToFloat(process, args[i]);
      }
    }
    if (all_non_party) {
      GameObject_s *object = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, object++) {
        if ((object->flags1fc & 1) && (object->flags1fc & 0x1000) &&
            (object->flags1f8 & 0x400)) {
          object->move_range = range;
          if (range > 0.0f)
            object->move_range_type = 1;
          else
            object->move_range_type = 0;
        }
      }
    } else if (packet && packet->owner && packet->owner->obj) {
      GameObject_s *object = packet->owner->obj;
      object->move_range = range;
      if (range > 0.0f)
        object->move_range_type = range_type;
      else
        object->move_range_type = 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045fbe0
static i32 Action_SetDefaultMovementRange(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char **args,
                                          int argc, int flags, f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++)
      DEFAULT_MOVE_RANGE = AIParamToFloat(process, args[i]);
  }
  return 1;
}

f32 NuRandFloat(void);

// FUNCTION: LEGOBATMAN 0x0045fc50
static i32 Action_SetGravityHeight(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  f32 minimum = 1000000000.0f;
  f32 maximum = 1000000000.0f;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    obj->flags1410_lo &= ~8;
    obj->hover_height_override = 1000000000.0f;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "reset") == 0)
        continue;
      char *s = NuStrIStr(args[i], "min=");
      if (s != 0) {
        minimum = AIParamToFloat(process, s + 4);
      } else if ((s = NuStrIStr(args[i], "max=")) != 0) {
        maximum = AIParamToFloat(process, s + 4);
      } else {
        obj->hover_height_override = AIParamToFloat(process, args[i]);
      }
    }
    if (minimum != 1000000000.0 && maximum != 1000000000.0) {
      f32 r = NuRandFloat();
      obj->hover_height_override = (1.0f - r) * minimum + maximum * r;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045fdf0
static i32 Action_SetScaleOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **params,
                                   i32 num_params, i32 first_time,
                                   f32 elapsed) {
  GameObject_s *object;
  f32 minimum = 1000000000.0f;
  f32 maximum = 1000000000.0f;
  f32 time = 0.0f;
  f32 target = 1000000000.0f;
  f32 random;
  char *value;
  i32 index;

  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  object = packet->owner->obj;
  if (first_time) {
    for (index = 0; index < num_params; index++) {
      if (NuStrICmp(params[index], "reset") == 0) {
        target = 1000000000.0f;
      } else if ((value = NuStrIStr(params[index], "min=")) != NULL) {
        minimum = AIParamToFloat(process, value + 4);
      } else if ((value = NuStrIStr(params[index], "max=")) != NULL) {
        maximum = AIParamToFloat(process, value + 4);
      } else if ((value = NuStrIStr(params[index], "time")) != NULL) {
        value += NuStrLen("time") + 1;
        time = AIParamToFloat(process, value);
      } else {
        target = AIParamToFloat(process, params[index]);
      }
    }
    if (time != 0.0f) {
      if (minimum != 1000000000.0 && maximum != 1000000000.0) {
        random = NuRandFloat();
        target = (1.0f - random) * minimum + random * maximum;
      }
      if (*(f32 *)((u8 *)object + 0x1560) == 1000000000.0)
        *(f32 *)((u8 *)object + 0x1560) = object->f152c;
      process->action_data_4 = time;
      process->action_data_5 =
          (target - *(f32 *)((u8 *)object + 0x1560)) / time;
    } else {
      if (minimum != 1000000000.0 && maximum != 1000000000.0) {
        random = NuRandFloat();
        *(f32 *)((u8 *)object + 0x1560) =
            (1.0f - random) * minimum + random * maximum;
      } else {
        *(f32 *)((u8 *)object + 0x1560) = target;
      }
      return 1;
    }
  }
  if (process->action_data_4 > 0.0f) {
    if (process->action_data_4 > FRAMETIME) {
      *(f32 *)((u8 *)object + 0x1560) += FRAMETIME * process->action_data_5;
      process->action_data_4 -= FRAMETIME;
      return 0;
    }
    *(f32 *)((u8 *)object + 0x1560) +=
        process->action_data_5 * process->action_data_4;
    process->action_data_4 = 0.0f;
    return 1; // both returns are needed: c2 counts them before merging
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460180
static i32 Action_ApplyGravity(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1410) &= ~0x8;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) |= 0x8;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460210
static i32 Action_ConveyorOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1418) |= 0x800000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x800000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004602a0
static i32 Action_IgnoreShoveSystem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1410) |= 0x10;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x10;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460330
static i32 Action_CannotBeForcedBack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004603c0
static i32 Action_CanTurn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x2;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x2;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460450
static i32 Action_NoIdleSpeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 on = 1;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->no_idle_speed = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00460560
static i32 Action_CannotBeSeen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1410) |= 0x20;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x20;
    }
  }
  return 1;
}
extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

// FUNCTION: LEGOBATMAN 0x004605f0
i32 Action_SetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  i32 visible = 1;
  if (flags != 0) {
    nuhspecial_s special;
    memset(&special, 0, sizeof(special));
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
      else if (NuStrIStr(args[i], "FALSE") != 0)
        visible = 0;
    }
    if (NuSpecialExistsFn(&special) != 0)
      NuSpecialSetVisibility(&special, visible);
  }
  return 1;
}

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
void NuSpecialSetDrawPos(nuhspecial_s *special, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x004606e0
i32 Action_SpecialObjSetPos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  nuvec_s pos;
  pos.x = 1000000000.0f;
  pos.y = 1000000000.0f;
  pos.z = 1000000000.0f;
  if (flags != 0) {
    nuhspecial_s special;
    memset(&special, 0, sizeof(special));
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        NuSpecialFind(WORLD->scn140, &special, s + 5, 1);
      else if ((s = NuStrIStr(args[i], "x=")) != 0)
        pos.x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y=")) != 0)
        pos.y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z=")) != 0)
        pos.z = AIParamToFloat(process, s + 2);
    }
    if (NuSpecialExistsFn(&special) != 0) {
      nuvec_s *cur = NuSpecialGetDrawPos(&special);
      if (cur != 0) {
        if (pos.x == 1000000000.0)
          pos.x = cur->x;
        if (pos.y == 1000000000.0)
          pos.y = cur->y;
        if (pos.z == 1000000000.0)
          pos.z = cur->z;
        NuSpecialSetDrawPos(&special, &pos);
      }
    }
  }
  return 1;
}
void SockOn(SOCKSYS_s *sys, i32 index);
void SockOff(SOCKSYS_s *sys, i32 index);

// FUNCTION: LEGOBATMAN 0x004608c0
static i32 Action_EnableSock(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  i32 on = 1;
  i32 index = -1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "ix=");
      if (s != 0) {
        index = (i32)AIParamToFloat(process, s + 3);
      } else if ((s = NuStrIStr(args[i], "name=")) != 0) {
        SOCK_s *sock = FindSock(WORLD->sock_sys, s + 5);
        if (sock != 0)
          index = sock - WORLD->sock_sys->socks;
      } else if (NuStrIStr(args[i], "FALSE") != 0) {
        on = 0;
      }
    }
    if (on != 0)
      SockOn(WORLD->sock_sys, index);
    else
      SockOff(WORLD->sock_sys, index);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ab057c
extern APIDEBRISSYS_s *perm_debrissys;

i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);

// FUNCTION: LEGOBATMAN 0x00460a30
static i32 Action_AddDebris(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  i32 handle = -1;
  i32 type = 0x10;
  nuvec_s pos;
  pos.x = 1000000000.0f;
  pos.y = 1000000000.0f;
  pos.z = 1000000000.0f;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if ((s = NuStrIStr(args[i], "x=")) != 0)
        pos.x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y=")) != 0)
        pos.y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z=")) != 0)
        pos.z = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "type")) != 0)
        type = FindGameDebris(perm_debrissys, s + 5);
    }
    if (pos.x != 1000000000.0 && pos.y != 1000000000.0 &&
        pos.z != 1000000000.0) {
      AddFiniteShotDebrisEffect(
          &handle, ((APIDEBRISSYS_s *)WORLD->p138)->entries[type].effect, &pos,
          1);
      return 1;
    }
    if (obj != 0)
      AddFiniteShotDebrisEffect(
          &handle, ((APIDEBRISSYS_s *)WORLD->p138)->entries[type].effect,
          &obj->v80, 1);
  }
  return 1;
}

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);

// FUNCTION: LEGOBATMAN 0x00460ca0
static i32 Action_JudderGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  f32 amount = 0.1f;
  i32 axis = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrIStr(args[i], "axis=x") != 0)
        axis = 0;
      else if (NuStrIStr(args[i], "axis=y") != 0)
        axis = 1;
      else if (NuStrIStr(args[i], "axis=z") != 0)
        axis = 2;
      else if ((s = NuStrIStr(args[i], "time")) != 0)
        amount = AIParamToFloat(process, s + 5);
    }
    if (axis == 2 && qrand() < 0x8000)
      amount = -amount;
    GameCam_Judder(GameCam, amount, axis, 0);
  }
  return 1;
}

void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

// FUNCTION: LEGOBATMAN 0x00460de0
static i32 Action_CameraShake(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (flags != 0) {
    f32 amount = 1.0f;
    f32 duration = 1.0f;
    f32 speed = 1.0f;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "mul=");
      if (s != 0)
        amount = AIParamToFloat(process, s + 4);
      else if ((s = NuStrIStr(args[i], "time=")) != 0)
        duration = AIParamToFloat(process, s + 5);
      else if ((s = NuStrIStr(args[i], "speed=")) != 0)
        speed = AIParamToFloat(process, s + 6);
    }
    // the parsed values are dead: the shake always uses 1, 1, 1
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
  }
  return 1;
}

void GameCam_Reset(GAMECAMERA_s *camera);

// FUNCTION: LEGOBATMAN 0x00460ec0
static i32 Action_ResetGameCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (flags != 0)
    GameCam_Reset(GameCam);
  return 1;
}
void *NewCutScene(void *info, struct cutsys_s *system, char *name);

// FUNCTION: LEGOBATMAN 0x00460ef0
i32 Action_PlayCutScene(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  char *name = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        name = s + 5;
    }
    if (name != 0)
      ((void *(*)(void *, void *, char *, i32))NewCutScene)(
          0, WORLD->cutscene_sys, name, 0);
  }
  return 1;
}

struct SetPathAIPath_s {
  char name[1];
};

struct SetPathAIPathSys_s {
  u8 path_count;                // 0x00
  SetPathAIPath_s **paths;      // 0x04
  SetPathAIPath_s *active_path; // 0x08
};

struct SetPathAISys_s {
  u8 pad0[0x21c];
  SetPathAIPathSys_s *path_sys; // 0x21c
};

// FUNCTION: LEGOBATMAN 0x00460f70
static i32 Action_SetLevelPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  char *name = 0;
  if (flags != 0 && ((SetPathAISys_s *)sys)->path_sys != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        name = s + 5;
    }
    if (AISysSetLevelPath(sys, name) != 0) {
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *obj = Player[i];
        if (obj != 0 && (obj->flags1fc & 1) != 0 &&
            (obj->flags1fc & 0x1000) != 0) {
          AISysCharacterSetPath(
              (AIPACKET_s *)obj->process290,
              (AIPATH_s *)(((SetPathAISys_s *)sys)->path_sys->active_path));
          AISysGetCharacterPathPos(WORLD->aiSys2bf8, obj,
                                   (AIPACKET_s *)obj->process290, 0xff,
                                   obj->b24d);
        }
      }
    }
  }
  return 1;
}

void Hint_SetHintFromId(i32 id, i32 a, i32 ignore_done_flag);

// FUNCTION: LEGOBATMAN 0x00461080
static i32 Action_SetHint(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 ignore_done_flag = 0;
  i32 id = -1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "id");
      if (s != 0)
        id = (i32)AIParamToFloat(process, s + 3);
      else if (NuStrIStr(args[i], "ignore_done_flag") != 0)
        ignore_done_flag = 1;
    }
    Hint_SetHintFromId(id, 0, ignore_done_flag);
  }
  return 1;
}

void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x00461140
static i32 Action_SetHintComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  i32 id = -1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "id");
      if (s != 0)
        id = (i32)AIParamToFloat(process, s + 3);
    }
    Hint_SetComplete(id);
  }
  return 1;
}

void Hint_CancelCurrent(void);

// FUNCTION: LEGOBATMAN 0x004611c0
static i32 Action_CancelHint(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  Hint_CancelCurrent();
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00a9637c
extern i32 g_unk00a9637c;

// FUNCTION: LEGOBATMAN 0x004611d0
static i32 Action_DisableNarrowSocks(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  if (args != 0 && argc != 0 && args[0] != 0 &&
      NuStrICmp("FALSE", args[0]) == 0) {
    g_unk00a9637c = 0;
    return 1;
  }
  g_unk00a9637c = 1;
  return 1;
}

void AISysCharacterSetPath(AIPACKET_s *ai, AIPATH_s *path);

struct AIPATHCNXHELPER_s {
  u8 pad0[0x10];
  f32 jump_off_dy; // 0x10
};

struct AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);
AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *sys, struct AIPATH_s *path,
                                  char *from, char *to, i32 *dir);
struct AIPATHCNXHELPER_s *AIPathCnxHelperSys_AddHelper(struct Unk5e2220Table *t,
                                                       i32 id, u8 b, i32 c,
                                                       u8 d);
void AddClimbHelper(WORLDINFO_s *world_, AIPATHCNX_s *connection,
                    struct AILOCATOR_s *locator);
void AddLedgeHelper(WORLDINFO_s *world_, struct Unk5e1f10Link *link, i32 id,
                    i32 a, i32 b, i32 mode);

struct AIPATHCNXTYPE_s {
  i32 type;
  char pad[0x44];
  char name[0x24];
};
extern AIPATHCNXTYPE_s aipathcnxtypes[];
extern i32 naipathcnxtypes;

// FUNCTION: LEGOBATMAN 0x00461220
static i32 AIPathCnxTypeFromName(char *name) {
  i32 index;

  for (index = 0; index < naipathcnxtypes; ++index) {
    if (NuStrICmp(aipathcnxtypes[index].name, name) == 0) {
      return aipathcnxtypes[index].type;
    }
  }
  return 0;
}

struct Ai447fb0System;
struct Ai447fb0Ai;

Ai447fb0Controller *FUN_00447fb0(Ai447fb0System *system, Ai447fb0Ai *ai,
                                 void *path, char *from, char *to,
                                 i32 target_type, char *target_name,
                                 i32 fake_animation_id, i32 gizmo_output);
void FUN_004483e0(char *o, i32 first, i32 last);

// FUNCTION: LEGOBATMAN 0x00461280
static i32 Action_CnxController(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                                AIPACKET_s *packet, char **params,
                                i32 param_count, i32 first_time, f32 dt) {
  struct AIPATH_s *path;
  char *from;
  char *to;
  char *target_name;
  i32 target_type;
  i32 fake_animation_id;
  i32 gizmo_output;
  u32 on_flags;
  u32 off_flags;
  i32 both_ways;
  i32 check_visible;
  i32 on_obstacle_open;
  i32 off_obstacle_open;
  i32 index;
  Ai447fb0Controller *controller;
  f32 xz_range;
  target_name = NULL;
  from = NULL;
  to = NULL;
  check_visible = 0;
  on_flags = 0;
  off_flags = 0;
  both_ways = 0;
  on_obstacle_open = 0;
  off_obstacle_open = 0;
  fake_animation_id = -1;
  gizmo_output = 0;
  target_type = 0;
  path = NULL;
  if (first_time != 0) {
    for (index = 0; index < param_count; ++index) {
      char *match;
      u32 *flag_target;
      i32 is_on;
      char *value;
      if (NuStrIStr(params[index], "on_frames") != NULL) {
        continue;
      }
      match = NuStrIStr(params[index], (char *)("from="));
      if (match != NULL) {
        from = match + 5;
        continue;
      }
      match = NuStrIStr(params[index], (char *)("to="));
      if (match != NULL) {
        to = match + 3;
        continue;
      }
      match = NuStrIStr(params[index], "pathname=");
      if (match != NULL) {
        path = AISysFindPath(sys, match + 9);
        continue;
      }
      if (NuStrIStr(params[index], "CheckVisible") != NULL) {
        check_visible = 1;
        continue;
      }
      if (NuStrIStr(params[index], "bothways") != NULL) {
        both_ways = 1;
        continue;
      }

      match = NuStrIStr(params[index], "on_flag");
      if (match == NULL) {
        match = NuStrIStr(params[index], "off_flag");
      }
      if (match == NULL) {
        if ((match = NuStrIStr(params[index], "obj=")) != NULL) {
          target_name = match + 4;
          target_type = 0;
          continue;
        }
        if ((match = NuStrIStr(params[index], "cutscene=")) != NULL) {
          target_name = match + 9;
          target_type = 1;
          continue;
        }
        if ((match = NuStrIStr(params[index], "buildit=")) != NULL) {
          target_name = match + 8;
          target_type = 2;
          continue;
        }
        if ((match = NuStrIStr(params[index], "digmech=")) != NULL) {
          target_name = match + 8;
          target_type = 0xb;
          continue;
        }
        match = NuStrIStr(params[index], "fakeanimid=");
        if (match != NULL) {
          fake_animation_id = (i32)(AIParamToFloat(processor, match + 11));
          target_type = 5;
          continue;
        }
        match = NuStrIStr(params[index], "gizmo_output=");
        if (match != NULL) {
          gizmo_output = (i32)(AIParamToFloat(processor, match + 13));
          continue;
        }
        if ((match = NuStrIStr(params[index], "gizmo=")) != NULL) {
          target_name = match + 6;
          target_type = 3;
        } else if ((match = NuStrIStr(params[index], "flowbox=")) != NULL) {
          target_name = match + NuStrLen("flowbox=");
          target_type = 6;
        } else if ((match = NuStrIStr(params[index], "blowup=")) != NULL) {
          target_name = match + 7;
          target_type = 4;
        } else if ((match = NuStrIStr(params[index], "force=")) != NULL) {
          target_name = match + 6;
          target_type = 7;
        } else if ((match = NuStrIStr(params[index], "obstacle=")) != NULL) {
          target_name = match + 9;
          target_type = 8;
        } else if ((match = NuStrIStr(params[index], "zipup=")) != NULL) {
          target_name = match + 6;
          target_type = 9;
        } else if ((match = NuStrIStr(params[index], "grapple=")) != NULL) {
          target_name = match + 8;
          target_type = 0xa;
        } else if ((match = NuStrIStr(params[index], "xzrange=")) != NULL) {
          target_name = match + 8;
          target_type = 0xc;
          xz_range = AIParamToFloat(processor, target_name);
        }
      } else {
        if (NuStrIStr(params[index], "on_flag") != NULL) {
          is_on = 1;
          flag_target = &on_flags;
          value = match + 8;
        } else {
          is_on = 0;
          flag_target = &off_flags;
          value = match + 9;
        }
        if (NuStrIStr(params[index], "OBSTACLE_OPEN") != NULL) {
          if (is_on) {
            on_obstacle_open = 1;
          } else {
            off_obstacle_open = 1;
          }
        } else if (NuStrIStr(params[index], "OBSTACLE_CLOSED") != NULL) {
          if (is_on) {
            on_obstacle_open = 0;
          } else {
            off_obstacle_open = 0;
          }
        } else {
          *flag_target |= AIPathCnxTypeFromName(value);
        }
      }
    }

    controller =
        FUN_00447fb0((Ai447fb0System *)WORLD->ai_path_cnx_control_sys,
                     (Ai447fb0Ai *)WORLD->aiSys2bf8, path, from, to,
                     target_type, target_name, fake_animation_id, gizmo_output);
    if (controller != NULL) {
      controller->on_flags = on_flags;
      controller->off_flags = off_flags;
      controller->flags_word =
          (u16)((((((off_obstacle_open & 1) << 1 | (on_obstacle_open & 1))
                       << 1 |
                   (check_visible & 1))
                      << 1 |
                  (both_ways & 1))
                 << 1) |
                (controller->flags_word & 0xffe1));
      if (target_type == 0xc) {
        controller->xz_range = xz_range;
      }

      for (index = 0; index < param_count; ++index) {
        char range[64];
        char *separator;
        i32 start_frame;
        i32 end_frame;
        char *match = NuStrIStr(params[index], "on_frames");
        if (match == NULL) {
          continue;
        }
        NuStrCpy(range, match + 10);
        separator = NuStrIStr(range, "to");
        if (separator == NULL) {
          continue;
        }
        *separator = '\0';
        separator += 2;
        start_frame = NuStrICmp(range, "lastframe-1") == 0 ? -2
                      : NuStrICmp(range, "lastframe") == 0
                          ? -1
                          : (i32)(AIParamToFloat(processor, range));
        end_frame = NuStrICmp(separator, "lastframe-1") == 0 ? -2
                    : NuStrICmp(separator, "lastframe") == 0
                        ? -1
                        : (i32)(AIParamToFloat(processor, separator));
        if (end_frame >= start_frame || end_frame == -1 || end_frame == -2) {
          FUN_004483e0((char *)controller, start_frame, end_frame);
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00461af0
static i32 Action_CnxHelper(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 dt) {
  f32 jump_off_dy = 0.0f;
  char *to = NULL;
  i32 both = 0;
  char *from = NULL;
  struct AIPATH_s *path = NULL;
  void *grapple = NULL;
  void *ledge1 = NULL;
  void *ledge2 = NULL;
  AILOCATOR_s *climb = NULL;
  i32 ledge_dir = -1;
  if (!first_time)
    return 1;
  for (i32 i = 0; i < param_count; i++) {
    char *value;
    if ((value = NuStrIStr(params[i], "pathname=")) != NULL) {
      path = AISysFindPath(sys, value + 9);
    } else if (NuStrIStr(params[i], "bothways") != NULL) {
      both = 1;
    } else if ((value = NuStrIStr(params[i], "from=")) != NULL) {
      from = value + NuStrLen("from=");
    } else if ((value = NuStrIStr(params[i], "to=")) != NULL) {
      to = value + NuStrLen("to=");
    } else if ((value = NuStrIStr(params[i], "jump_off_dy=")) != NULL) {
      value += NuStrLen("jump_off_dy=");
      jump_off_dy = AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "grapple=")) != NULL) {
      value += NuStrLen("grapple=");
      GIZMO_s *gizmo =
          GizmoFindByName(WORLD->gizmoSys2b0c, grapple_gizmotype_id, value);
      if (gizmo != NULL)
        grapple = gizmo->object;
    } else if ((value = NuStrIStr(params[i], "ledge1")) != NULL) {
      value += NuStrLen("ledge1") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, value);
      if (gizmo != NULL)
        ledge1 = gizmo->object;
    } else if ((value = NuStrIStr(params[i], "ledge2")) != NULL) {
      value += NuStrLen("ledge2") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, value);
      if (gizmo != NULL)
        ledge2 = gizmo->object;
    } else if ((value = NuStrIStr(params[i], "ledge_dir")) != NULL) {
      value += NuStrLen("ledge_dir") + 1;
      ledge_dir = (i32)AIParamToFloat(process, value);
    } else if ((value = NuStrIStr(params[i], "climb_locator=")) != NULL) {
      value += NuStrLen("climb_locator=");
      climb = AIPathFindLocator(sys, value);
    }
  }
  if (from != NULL && to != NULL) {
    void *cnx = AIPAthFindPathCnx(sys, path, from, to, &first_time);
    if (cnx != NULL) {
      if (both)
        first_time = 0xff;
      if (grapple != NULL) {
        AIPATHCNXHELPER_s *helper = AIPathCnxHelperSys_AddHelper(
            (struct Unk5e2220Table *)WORLD->ai_path_cnx_helper_sys, (i32)cnx,
            first_time, (i32)grapple, 1);
        if (helper != NULL)
          helper->jump_off_dy = jump_off_dy;
      } else if (climb != NULL) {
        AddClimbHelper(WORLD, (AIPATHCNX_s *)cnx, climb);
      } else if (ledge1 != NULL || ledge2 != NULL) {
        first_time = 0xff;
        AddLedgeHelper(WORLD, (struct Unk5e1f10Link *)cnx, first_time,
                       (i32)ledge1, (i32)ledge2, ledge_dir);
      }
    }
  }
  return 1;
}

struct Unk00461f70Cnx {
  u8 pad00[0x10];
  u8 node_a; // 0x10
  u8 node_b; // 0x11
  u8 pad12[0x18 - 0x12];
  f32 length; // 0x18
};

struct Unk00461f70Node { // size 0x5c
  u8 pad00[0x2b];
  u8 flags; // 0x2b
  u16 goal; // 0x2c
  u8 pad2e[0x34 - 0x2e];
  Unk00461f70Cnx **cnx; // 0x34
  u8 pad38[0x5c - 0x38];
};

struct Unk00461f70Path {
  u8 pad00[0x7c];
  Unk00461f70Node *nodes; // 0x7c
  u8 pad80[4];
  u8 **routes; // 0x84
};

// FUNCTION: LEGOBATMAN 0x00461f70
static Unk00461f70Node *Unk_00461f70(Unk00461f70Path *path, i32 index,
                                     f32 *distance) {
  *distance = 0.0f;
  Unk00461f70Node *node = &path->nodes[index];
  while (node != NULL && !(node->flags & 1)) {
    Unk00461f70Cnx *cnx = node->cnx[path->routes[index][node->goal]];
    if (index == cnx->node_a)
      index = cnx->node_b;
    else
      index = cnx->node_a;
    *distance += cnx->length;
    node = &path->nodes[index];
  }
  if (node != NULL && (node->flags & 1))
    return node;
  *distance = 1e9f;
  return NULL;
}

// Keeps Unk_00461f70 alive until its real caller is matched.
i32 Unk_InlineUser_00461f70(Unk00461f70Path *a, Unk00461f70Path *b, i32 i,
                            i32 j) {
  f32 first;
  f32 second;
  Unk00461f70Node *m = Unk_00461f70(a, i, &first);
  Unk00461f70Node *n = Unk_00461f70(b, j, &second);
  return m != n && first < second;
}

// FUNCTION: LEGOBATMAN 0x00461ff0
static i32 Action_SetPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  SetPathAIPathSys_s *path_sys;
  GameObject_s *obj;
  SetPathAIPath_s *path;
  char *value;
  APIOBJECT_s *named;
  i32 index;
  i32 path_index;

  path = NULL;
  obj = NULL;
  if (flags != 0 && sys != NULL && ((SetPathAISys_s *)sys)->path_sys != NULL) {
    path_sys = ((SetPathAISys_s *)sys)->path_sys;
    if (packet != NULL && packet->owner != NULL) {
      obj = packet->owner->obj;
    }
    if (argc != 0) {
      for (index = 0; index < argc; ++index) {
        value = NuStrIStr(args[index], "character=");
        if (value != NULL) {
          named = GetNamedAPIObjectFn != NULL
                      ? GetNamedAPIObjectFn(sys, value + 10)
                      : NULL;
          obj = named != NULL ? named->obj : NULL;
        } else if (NuStrIStr(args[index], "path=LevelPath") != NULL) {
          path = ((SetPathAISys_s *)sys)->path_sys->active_path;
        } else if ((value = NuStrIStr(args[index], "path")) != NULL) {
          value += 5;
          for (path_index = 0; path_index < path_sys->path_count;
               ++path_index) {
            if (NuStrICmp(path_sys->paths[path_index]->name, value) == 0) {
              path = path_sys->paths[path_index];
              break;
            }
          }
        }
      }
    }
    if (obj != NULL && path != NULL) {
      AISysCharacterSetPath((AIPACKET_s *)obj->process290, (AIPATH_s *)path);
      AISysGetCharacterPathPos(WORLD->aiSys2bf8, obj,
                               (AIPACKET_s *)obj->process290, 0xff, 1);
    }
  }
  return 1;
}

struct GoToLevelPathCnx_s {
  u8 pad0[0x28];
};

struct GoToLevelPathPath_s {
  u8 pad0[0x80];
  GoToLevelPathCnx_s *connections; // 0x80
};

struct GoToLevelPathNode_s {
  char *name;  // 0x00
  nuvec_s pos; // 0x04
  u8 pad10[0x14 - 0x10];
  f32 radius_sqr; // 0x14
  u8 pad18[0x2b - 0x18];
  u8 runtime_flags; // 0x2b
  u16 connection;   // 0x2c
};

void AISysCharacterSetPathCnx(AIPACKET_s *packet, nuvec_s *pos,
                              AIPATHCNX_s *cnx, i32 a);

// FUNCTION: LEGOBATMAN 0x004621e0
static i32 Action_GoToLevelPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == 0 || packet->owner == 0)
    return 1;
  if (flags != 0) {
    if (sys != 0 && packet->path_info.path != 0 &&
        packet->path_info.connection != 0) {
      SetPathAIPath_s *active = ((SetPathAISys_s *)sys)->path_sys->active_path;
      if ((SetPathAIPath_s *)packet->path_info.path != active) {
        AISysCharacterSetPath(packet, (AIPATH_s *)active);
        AISysGetCharacterPathPos(WORLD->aiSys2bf8,
                                 (GameObject_s *)packet->owner,
                                 (AIPACKET_s *)packet, 0xff, 1);
      }
      return 1;
    }
  } else {
    GoToLevelPathNode_s *node = (GoToLevelPathNode_s *)process->action_data_3;
    if (node != 0) {
      nuvec_s d;
      f32 dist = NuVecXZDistSqr(&packet->owner->position, &node->pos, &d);
      if (dist < node->radius_sqr) {
        memset(&packet->path_info.path, 0, 0x1c);
        AISysCharacterSetPath(
            packet,
            (AIPATH_s *)(((SetPathAISys_s *)sys)->path_sys->active_path));
        if ((node->runtime_flags & 1) != 0)
          AISysCharacterSetPathCnx(
              packet, &packet->owner->position,
              (AIPATHCNX_s *)(&((GoToLevelPathPath_s *)packet->path_info.path)
                                   ->connections[node->connection]),
              0);
        return 1;
      }
      AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1,
                        packet->movement_instruction_parameter);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004623d0
static i32 Action_MoveAwayFromLastAttacker(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != 0 &&
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(args[i], "face") == 0)
        process->action_data_1 = 1;
      else
        packet->movement_instruction_parameter =
            AIParamToFloat(process, args[i]);
    }
  }
  if (obj != 0 && obj->last_attacker != 0) {
    AIMoveInstruction(packet,
                      (nuvec_s *)(obj->last_attacker->process290 + 0x174),
                      *(f32 *)(obj->last_attacker->process290 + 0x120),
                      (AIPATHINFO *)(obj->last_attacker->process290 + 0x158), 2,
                      packet->movement_instruction_parameter);
    if (process->action_data_1 != 0)
      packet->movement_look_target = &obj->last_attacker->position;
  }
  return 0;
}

struct GoOrigNode_s {
  u8 pad0[4];
  nuvec_s pos; // 0x04
  u8 pad10[0x14 - 0x10];
  f32 radius_sqr; // 0x14
  u8 pad18[0x2b - 0x18];
  u8 runtime_flags; // 0x2b
  u16 connection;   // 0x2c
  u8 pad2e[0x5c - 0x2e];
};

struct GoOrigCnx_s {
  u8 pad0[0x10];
  u8 node_index0; // 0x10
  u8 pad11;
  i16 rotation; // 0x12
  u8 pad14[0x1c - 0x14];
  f32 horizontal_distance; // 0x1c
  u8 pad20[0x28 - 0x20];
};

struct GoOrigPath_s {
  u8 pad0[0x10];
  u8 node_count; // 0x10
  u8 flags;      // 0x11
  u8 pad12[0x7c - 0x12];
  GoOrigNode_s *nodes;      // 0x7c
  GoOrigCnx_s *connections; // 0x80
};

struct GoOrigSysPathSys_s {
  u8 pad0[8];
  GoOrigPath_s *active_path; // 0x08
};

struct GoOrigSys_s {
  u8 pad0[0x21c];
  GoOrigSysPathSys_s *path_sys; // 0x21c
  u8 pad220[0x224 - 0x220];
  u8 *creatures; // 0x224
};

// FUNCTION: LEGOBATMAN 0x00462520
static i32 Action_GoToOriginalPath(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  nuvec_s difference;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  GoOrigSys_s *gsys = (GoOrigSys_s *)sys;
  if (gsys == NULL || gsys->path_sys == NULL || !(obj->flags1f8 & 0x400) ||
      obj->b3c8 == 0xff)
    return 0;
  GoOrigPath_s *original_path = *(
      GoOrigPath_s **)(gsys->creatures + packet->creature_index * 0xa8 + 0x30);
  GoOrigPath_s *current_path = (GoOrigPath_s *)packet->path_info.path;
  if (flags != 0) {
    if (current_path == original_path)
      return 1;
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != NULL)
        AIActionParseSpeedFn(args[i], &packet->goal_speed_mode);
    }
    current_path = (GoOrigPath_s *)packet->path_info.path;
    *(void **)((u8 *)packet + 0x180) = NULL;
    if (current_path == NULL)
      return 0;
    if (current_path != gsys->path_sys->active_path ||
        packet->path_info.connection == NULL || (original_path->flags & 2) == 0)
      return 0;
    for (i32 n = 0; n < original_path->node_count; n++) {
      GoOrigNode_s *node = &original_path->nodes[n];
      if (node->runtime_flags & 1) {
        process->action_data_3 = node;
        AISysCharacterSetPath(packet, (AIPATH_s *)packet->path_info.path);
        process->path_info.connection =
            (AIPATHCNX_s *)&gsys->path_sys->active_path
                ->connections[node->connection];
        *(u16 *)((u8 *)process + 0x92) |= 1;
        process->path_info.direction = 0;
        GoOrigCnx_s *cnx = (GoOrigCnx_s *)process->path_info.connection;
        GoOrigNode_s *target =
            &((GoOrigPath_s *)process->path_info.path)->nodes[cnx->node_index0];
        difference.x = node->pos.x - target->pos.x;
        difference.z = node->pos.z - target->pos.z;
        NuVecRotateY(&difference, &difference, -cnx->rotation);
        process->path_info.distance =
            difference.z /
            ((GoOrigCnx_s *)process->path_info.connection)->horizontal_distance;
        process->path_info.width = difference.x;
        AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1,
                          packet->movement_instruction_parameter);
        return 0;
      }
    }
    return 1;
  }
  GoOrigNode_s *node = (GoOrigNode_s *)process->action_data_3;
  if (node == NULL)
    return 0;
  f32 distance =
      NuVecXZDistSqr(&packet->owner->position, &node->pos, &difference);
  if (distance < node->radius_sqr) {
    memset(&packet->path_info.path, 0, 0x1c);
    AISysCharacterSetPath(packet, (AIPATH_s *)original_path);
    AISysCharacterSetPathCnx(
        packet, &packet->owner->position,
        (AIPATHCNX_s *)*(GoToLevelPathCnx_s **)((u8 *)packet + 0x1d4), 0);
    return 1;
  }
  AIMoveInstruction(packet, &node->pos, 0.0f, &process->path_info, 1,
                    packet->movement_instruction_parameter);
  return 0;
}

i32 ActionFromName(const char *name);
i16 FindAnimIX(struct CHARACTERDATA *character, char *name);
void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x004628c0
static i32 Action_ContextSetAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  i32 ncycles = 0;
  i32 infinite = 0;
  i16 anim = -1;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "action=");
      if (s != 0)
        anim = ActionFromName(s + 7);
      else if ((s = NuStrIStr(args[i], "anim=")) != 0)
        anim =
            FindAnimIX((struct CHARACTERDATA *)packet->owner->character, s + 5);
      else if ((s = NuStrIStr(args[i], "ncycles=")) != 0)
        ncycles = (i32)AIParamToFloat(process, s + 8);
      else if (NuStrIStr(args[i], "infinite") != 0)
        infinite = 1;
      else if (NuStrIStr(args[i], "wait_until_finished") != 0)
        process->action_data_1 = 1;
    }
    if (anim != -1) {
      ResetAnimPacket((struct ANIMPACKET_s *)((u8 *)obj + 8), anim);
      obj->b9db = 0x73;
      obj->s9d0 = anim;
      process->action_data_6 = anim;
      if (infinite != 0)
        obj->f98c = 1000000000.0f;
      else if (ncycles != 0)
        obj->f98c =
            AnimDuration(obj->character_id, anim, 0.0f, 0.0f, 1) * ncycles;
      else
        obj->f98c = AnimDuration(obj->character_id, anim, 0.0f, 0.0f, 1);
    }
  }
  if (process->action_data_1 != 0 && obj->b9db == 0x73 &&
      obj->s9d0 == process->action_data_6)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00462b40
static i32 Action_AIScriptAnimContextReset(AISYS_s *sys,
                                           AISCRIPTPROCESS_s *process,
                                           AIPACKET_s *packet, char **args,
                                           int argc, int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0) {
    GameObject_s *object = packet->owner->obj;
    if (object != 0)
      object->b9db = 0x73;
  }
  return 1;
}

void SetAnimTimeRandom(struct CHARACTERMODEL_s *model,
                       struct ANIMPACKET_s *packet);

// FUNCTION: LEGOBATMAN 0x00462b80
static i32 Action_AnimTimeRandom(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0) {
    GameObject_s *object = packet->owner->obj;
    SetAnimTimeRandom((struct CHARACTERMODEL_s *)object->p50,
                      (struct ANIMPACKET_s *)((u8 *)object + 8));
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00462bc0
static i32 Action_AlwaysTriggerObstacle(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  i32 on = 1;
  GIZOBSTACLE_s *obstacle = 0;
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0) {
          GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                                           obstacle_gizmotype_id, s + 5);
          if (gizmo != 0)
            obstacle = (GIZOBSTACLE_s *)gizmo->object;
        } else if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        }
      }
      if (obstacle != 0)
        obstacle->stay_open = on;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00462cb0
static i32 Action_CanTriggerObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  i32 blocked = 0;
  GIZOBSTACLE_s *obstacle = 0;
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0) {
          GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                                           obstacle_gizmotype_id, s + 5);
          if (gizmo != 0)
            obstacle = (GIZOBSTACLE_s *)gizmo->object;
        } else if (NuStrICmp(args[i], "FALSE") == 0) {
          blocked = 1;
        }
      }
      if (obstacle != 0)
        obstacle->stay_shut = blocked;
    }
  }
  return 1;
}

void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 on);

// FUNCTION: LEGOBATMAN 0x00462db0
static i32 Action_StopObstacleLooping(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  GIZOBSTACLE_s *obstacle = 0;
  i32 on = 1;
  if (flags != 0 && argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        GIZMO_s *gizmo =
            GizmoFindByName(WORLD->gizmoSys2b0c, obstacle_gizmotype_id, s + 5);
        if (gizmo != 0)
          obstacle = (GIZOBSTACLE_s *)gizmo->object;
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        on = 0;
      }
    }
    if (obstacle != 0)
      GizObstacle_StopLooping(obstacle, on);
  }
  return 1;
}

void GizObstacle_JumpToEnd(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE_s *obstacle);

// FUNCTION: LEGOBATMAN 0x00462e90
static i32 Action_PlayGizObstacle(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  i32 stay_shut = 0;
  GIZOBSTACLE_s *obstacle = 0;
  i32 backwards = 0;
  i32 stay_open = 0;
  i32 snap = 0;
  if (flags != 0 && argc != 0) {
    for (i32 index = 0; index < argc; ++index) {
      char *value = NuStrIStr(args[index], "name=");
      if (value != 0) {
        GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                                         obstacle_gizmotype_id, value + 5);
        if (gizmo != 0)
          obstacle = (GIZOBSTACLE_s *)gizmo->object;
      } else if (NuStrICmp(args[index], "backwards") == 0) {
        backwards = 1;
      } else if (NuStrICmp(args[index], "stayopen") == 0) {
        stay_open = 1;
      } else if (NuStrICmp(args[index], "stayshut") == 0) {
        stay_shut = 1;
      } else if (NuStrICmp(args[index], "SNAP") == 0) {
        snap = 1;
      }
    }

    if (obstacle != 0) {
      if (backwards || stay_shut) {
        if (snap)
          GizObstacle_JumpToStart(obstacle);
        else
          GizObstacle_PlayBackwards(obstacle);
      } else if (snap) {
        GizObstacle_JumpToEnd(obstacle);
      } else {
        GizObstacle_PlayForwards(obstacle);
      }
      obstacle->stay_open = stay_open;
      obstacle->stay_shut = stay_shut;
    }
  }
  return 1;
}

struct GAMEANIMSET_s;

struct GIZSPECIAL_s {
  u8 pad0[0x20];
  GAMEANIMSET_s *anim_set; // 0x20
};

i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *set);
i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);
i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);

// FUNCTION: LEGOBATMAN 0x00463060
static i32 Action_PlayGizSpecial(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  GIZSPECIAL_s *special = 0;
  i32 backwards = 0;
  i32 snap = 0;
  i32 restart = 0;
  if (flags != 0 && argc != 0) {
    for (i32 index = 0; index < argc; ++index) {
      char *value = NuStrIStr(args[index], "name=");
      if (value != 0) {
        GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                                         gizspecial_gizmotype_id, value + 5);
        if (gizmo != 0)
          special = (GIZSPECIAL_s *)gizmo->object;
      } else if (NuStrICmp(args[index], "backwards") == 0) {
        backwards = 1;
      } else if (NuStrICmp(args[index], "SNAP") == 0) {
        snap = 1;
      } else if (NuStrICmp(args[index], "Restart") == 0) {
        restart = 1;
      }
    }

    if (special != 0) {
      if (backwards != 0) {
        if (snap != 0) {
          GameAnimSet_JumpToStart(special->anim_set);
        } else {
          if (restart != 0)
            GameAnimSet_JumpToEnd(special->anim_set);
          GameAnimSet_Play(special->anim_set, -1.0f, 1);
        }
      } else if (snap != 0) {
        GameAnimSet_JumpToEnd(special->anim_set);
      } else {
        if (restart != 0)
          GameAnimSet_JumpToStart(special->anim_set);
        GameAnimSet_Play(special->anim_set, 1.0f, 1);
      }
    }
  }
  return 1;
}

GIZOBSTACLE_s *GizObstacle_FindByName(struct GIZOBSTACLESYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00463260
static i32 Action_SetObstacleToEnd(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  GIZOBSTACLE_s *obstacle = 0;
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != 0)
          obstacle = GizObstacle_FindByName(WORLD->giz_obstacle_sys, s + 5);
      }
      if (obstacle != 0)
        GizObstacle_JumpToEnd(obstacle);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004632f0
static i32 Action_CanOpenDoors(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    obj->flags1580 |= 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "TRUE") == 0)
        obj->flags1580 |= 1;
      else if (NuStrICmp(args[i], "FALSE") == 0)
        obj->flags1580 &= ~1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004633a0
static i32 Action_CanShootOffScreen(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    obj->flags1580 |= 4;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "TRUE") == 0)
        obj->flags1580 |= 4;
      else if (NuStrICmp(args[i], "FALSE") == 0)
        obj->flags1580 &= ~4;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463450
static i32 Action_OnlyActiveWhenTakenOver(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char **args,
                                          int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1580) |= 0x10;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1580) &= ~0x10;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004634e0
static i32 Action_KeepWeaponOut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0)
      obj->keep_weapon_out = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004635e0
static i32 Action_SnapWeaponOut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 keep_out = -1;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if ((s = NuStrIStr(args[i], "keep_out=")) != 0)
          keep_out = NuStrICmp(s + 9, "TRUE") == 0;
        else if (NuStrICmp(args[i], "FALSE") == 0)
          on = 0;
      }
    }
    if (obj != 0) {
      if (on != 0) {
        obj->flags130c |= 0x80000;
        obj->weapon_scale = 1.0f;
        if (keep_out != -1)
          obj->keep_weapon_out = keep_out;
      } else {
        obj->weapon_scale = 0.0f;
        obj->flags130c &= ~0x80000;
        obj->keep_weapon_out = 0;
      }
    }
  }
  return 1;
}

void Player_ResetContexts(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00463780
static i32 Action_ResetContext(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
      }
    }
    if (obj != 0) {
      Player_ClearContext(obj, 1);
      Player_ResetContexts(obj);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463850
static i32 Action_PrefersPlayers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 4;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~4;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004638d0
static i32 Action_SetBoltsDontGetDeflectedBack(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char **args,
                                               int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 0x80;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x80;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463960
static i32 Action_CanShootObstructions(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 0x1;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004639e0
static i32 Action_UseBigJumpToJump(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x1;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463a60
static i32 Action_IgnoreTurnAroundSpline(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x2;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x2;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463ae0
static i32 Action_CanMoveWhenDeactivated(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x4;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x4;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463b60
static i32 Action_ProcessScriptWhenDeactivated(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char **args,
                                               int argc, int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
  }
  if (obj != 0)
    obj->process_when_deactivated = on;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463c50
static i32 Action_DontAttack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x10;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x10;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463cd0
static i32 Action_CanPullLevers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1410) |= 0x8000000;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1410) &= ~0x8000000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463d60
static i32 Action_CanHitForceObjects(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x140c) |= 0x400;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x400;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463df0
static i32 Action_AlwaysBackFlip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x140c) |= 0x1000;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x1000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00463e80
static i32 Action_PlayerSpeederHack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  *(u32 *)((u8 *)object + 0x1418) |= 0x40;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1418) &= ~0x40;
    }
  }
  return 1;
}

void SetForceBack(GameObject_s *obj, nuvec_s *position, f32 radius, i32 type);
void ResetForceBack(void);

// FUNCTION: LEGOBATMAN 0x00463f00
static i32 Action_SetAnimSpeedMul(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **params, i32 count,
                                  i32 first, f32 dt) {
  f32 multiply_by = 1.0f;
  f32 minimum = 0.0f;
  f32 maximum = 1.0e9f;
  GameObject_s *object;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  object = packet->owner->obj;
  if (count != 0) {
    for (i32 i = 0; i < count; i++) {
      char *value = NuStrIStr(params[i], "value=");
      if (value != 0) {
        object->anim_speed_mul = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[i], "multiply_by=")) != 0) {
        multiply_by = AIParamToFloat(process, value + 12);
      } else if ((value = NuStrIStr(params[i], "max=")) != 0) {
        maximum = AIParamToFloat(process, value + 4);
      } else if ((value = NuStrIStr(params[i], "min=")) != 0) {
        minimum = AIParamToFloat(process, value + 4);
      }
    }
    if (multiply_by != 1.0f) {
      object->anim_speed_mul *= multiply_by;
      if (object->anim_speed_mul > maximum)
        object->anim_speed_mul = maximum;
      else if (object->anim_speed_mul < minimum)
        object->anim_speed_mul = minimum;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004640d0
static i32 Action_CatchUpForbidden(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if (NuStrICmp(args[i], "FALSE") == 0)
          on = 0;
      }
    }
    if (obj != 0)
      obj->catch_up_forbidden = on;
  }
  return 1;
}

i32 TagCharacter(char *a, char *b, i32 c);
void SetPlayer(void);

// FUNCTION: LEGOBATMAN 0x004641d0
static i32 Action_SetTaggable(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GameObject_s *tag_to = 0;
  i32 disabled = 0;
  GameObject_s *obj = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (argc > 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if ((s = NuStrIStr(args[i], "tag_to=")) != 0)
        tag_to = GetNamedGameObjectInl(sys, s + 7);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        disabled = 1;
    }
  }
  if (obj != 0) {
    if (disabled != 0 && (obj->flags1fc & 0x80) != 0) {
      if (obj->p1158 != 0)
        ReleaseTakeOver(obj, 0);
      else if (TagCharacter((char *)obj, (char *)tag_to, 0) == 0)
        disabled = 0;
      SetPlayer();
    }
    obj->tag_disabled = disabled;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00464380
static i32 Action_CannotDropIn(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if ((s = NuStrIStr(args[i], "tag_to=")) != 0)
        GetNamedGameObjectInl(sys, s + 7);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->cannot_drop_in = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004644c0
static i32 Action_NotWithParty(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->not_with_party = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004645b0
static i32 Action_CanAttack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "FALSE") == 0)
        on = 0;
    }
    if (obj != 0)
      obj->can_attack = on;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 g_unk00ab3988; // player count

// FUNCTION: LEGOBATMAN 0x004646a0
static i32 Action_TakeDamage(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 dt) {
  f32 range = 0.0f;
  GameObject_s *hitter = NULL;
  AIAREA_s *area = NULL;
  i32 damage = 1;
  i32 set = 0;
  GameObject_s *obj = NULL;
  nuvec_s d;
  if (first_time) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      obj = packet->owner->obj;
    if (param_count > 0) {
      for (i32 i = 0; i < param_count; i++) {
        char *value;
        if ((value = NuStrIStr(params[i], "character=")) != NULL) {
          obj = GetNamedGameObjectInl(sys, value + 10);
        } else if ((value = NuStrIStr(params[i], "hitter=")) != NULL) {
          hitter = GetNamedGameObjectInl(sys, value + 7);
        } else if ((value = NuStrIStr(params[i], "damage=")) != NULL) {
          damage = (i32)AIParamToFloat(process, value + 7);
        } else if ((value = NuStrIStr(params[i], "PlayersInTriggerArea=")) !=
                   NULL) {
          area = AISysFindArea(WORLD->aiSys2bf8, value + 21);
        } else if ((value = NuStrIStr(params[i], "PlayersInRange=")) != NULL) {
          range = AIParamToFloat(process, value + 15);
        } else if (NuStrIStr(params[i], "opponent") != NULL) {
          if (packet != NULL && packet->opponent != NULL &&
              packet->opponent->obj != NULL) {
            obj = packet->opponent->obj;
            if (packet->owner != NULL && packet->owner->obj != NULL)
              hitter = packet->owner->obj;
          }
        } else if ((value = NuStrIStr(params[i], "set=")) != NULL) {
          set = (i32)AIParamToFloat(process, value + 4);
          if (set < 0 || set > 16)
            set = 0;
        }
      }
    }
    if (set != 0) {
      GameObject_s *o = Obj;
      for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->flags1fc & 1) && o->process290[0xb4] == set)
          ObjHitObj(hitter, o, damage, 0, 0, 1);
      }
    } else if (area != NULL) {
      for (i32 i = 0; i < g_unk00ab3988; i++) {
        GameObject_s *p = Player[i];
        if (p != NULL && (p->flags1fc & 1) && (p->flags1fc & 0x1000) &&
            p->b257 == 0 && (p->flags1fc & 0x80) &&
            (p->area_mask &
             ((unsigned __int64)1 << (area - area->system->areas))) != 0) {
          ObjHitObj(hitter, p, damage, 0, 0, 1);
          NewRumble(p->p112c->pad0, 0.5f, 0);
          NewBuzz(p->p112c->pad0, 0.1f, 0);
        }
      }
    } else if (range != 0.0f) {
      for (i32 i = 0; i < g_unk00ab3988; i++) {
        GameObject_s *p = Player[i];
        if (p != NULL && (p->flags1fc & 1) && (p->flags1fc & 0x1000) &&
            p->b257 == 0 && (p->flags1fc & 0x80) &&
            NuVecDistSqr(&p->position, &packet->owner->position, &d) < range)
          ObjHitObj(hitter, p, damage, 0, 0, 1);
      }
    } else if (obj != NULL) {
      ObjHitObj(hitter, obj, damage, 0, 0, 1);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00464be0
static i32 Action_TagCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *target = 0;
  GameObject_s *obj = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else {
        s = NuStrIStr(args[i], "tag_to=");
        if (s != 0)
          target = GetNamedGameObjectInl(sys, s + 7);
      }
    }
    if (obj != 0) {
      TagCharacter((char *)obj, (char *)target, 0);
      SetPlayer();
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00464d10
static i32 Action_UseForce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **params, i32 count,
                           i32 first, f32 dt) {
  GameObject_s *object;
  i32 triggered_by_hit = 0;
  i32 candidate_count = 0;
  GIZFORCE_s *force;

  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  object = packet->owner->obj;

  if (first != 0) {
    process->action_data_3 = 0;
    {
      GIZFORCE_s *candidates[16];
      for (i32 i = 0; i < count; i++) {
        if (NuStrICmp(params[i], "throwable") == 0) {
          process->action_data_1 = 1;
        } else if (NuStrICmp(params[i], "inrange") == 0) {
          process->action_data_2 = 1;
        } else if (NuStrICmp(params[i], "triggered_by_hit") == 0) {
          triggered_by_hit = 1;
        } else {
          char *name = NuStrIStr(params[i], "name");
          if (name != 0)
            name += 5;
          else
            name = params[i];
          if (name != 0 && candidate_count < 16) {
            GIZMO_s *gizmo =
                GizmoFindByName(WORLD->gizmoSys2b0c, force_gizmotype_id, name);
            if (gizmo != 0 && gizmo->object != 0) {
              force = (GIZFORCE_s *)gizmo->object;
              candidates[candidate_count] = force;
              if ((force->flags & 2) && !(force->flags & 0x10000))
                candidate_count++;
            }
          }
        }
      }
      if (candidate_count != 0)
        process->action_data_3 =
            candidates[qrand() / (0xffff / candidate_count + 1)];
    }
  }

  force = (GIZFORCE_s *)process->action_data_3;
  if (force == 0)
    return 1;
  if (force->flags & 1) {
    if (triggered_by_hit != 0) {
      force->flags |= 0x8000;
    } else {
      packet->movement_look_target = &force->position;
      object->p112c->flags5a |= 4;
      object->gizforce_target = force;
      if (process->action_data_1 != 0) {
        if (packet->nearest_opponent == 0) {
          object->p112c->flags5a &= ~4;
          object->gizforce_target = 0;
        }
        return 1;
      }
      if (GizForce_Complete(force) != 0)
        return 1;
    }
  }
  return 0;
}

struct GIZMOBLOWUPTYPE_s {
  u8 pad0[0x106];
  i8 b106; // 0x106
};

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);

// FUNCTION: LEGOBATMAN 0x00464f80
static i32 Action_TriggerBlowUp(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  GIZMOBLOWUP_s *blowup = NULL;
  if (flags != 0) {
    i32 i;
    for (i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "name=");
      if (value != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                                         blowup_gizmotype_id, value + 5);
        if (gizmo != NULL)
          blowup = (GIZMOBLOWUP_s *)gizmo->object;
      }
    }
    if (blowup != NULL && (blowup->output_flags & 1) == 0)
      GizmoBlowupBlowup(blowup, 1, -1, 1, NULL, 1);
  }
  return 1;
}

void SlowWeaponIn(GameObject_s *object);

struct MoveObj;
void FindForcePushTarget(MoveObj *object, i32 activate, i32 target_filter);

struct ForcePushFlags {
  u32 pad0 : 10;
  u32 highlight_only : 1; // 0x400
};

// FUNCTION: LEGOBATMAN 0x00465030
static i32 Action_ForcePush(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags) {
    process->action_data_3 = NULL;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "target=opponent") == 0) {
        process->action_data_3 = packet->opponent;
        if (process->action_data_3 == NULL)
          return 1;
      } else if (NuStrICmp(args[i], "target=nearestplayer") == 0) {
        GameObject_s *nearest = NULL;
        f32 best = 1e9f;
        i32 j;
        for (j = 0; j < 2; j++) {
          if (Player[j] != NULL && (Player[j]->b1fc & 0x80)) {
            f32 dist = NuVecDistSqr(&obj->v80, &Player[j]->v80, NULL);
            if (dist < best) {
              nearest = Player[j];
              best = dist;
            }
          }
        }
        if (nearest != NULL)
          process->action_data_3 = nearest;
      } else if (NuStrICmp(args[i], "target=nearestparty") == 0) {
        GameObject_s *nearest = NULL;
        f32 best = 1e9f;
        i32 j;
        for (j = 0; j < 8; j++) {
          if (Player[j] != NULL) {
            f32 dist = NuVecDistSqr(&obj->v80, &Player[j]->v80, NULL);
            if (dist < best) {
              nearest = Player[j];
              best = dist;
            }
          }
        }
        if (nearest != NULL)
          process->action_data_3 = nearest;
      } else {
        char *value = NuStrIStr(args[i], "target=");
        if (value != NULL) {
          process->action_data_3 = GetNamedGameObject(sys, value + 7);
          if (process->action_data_3 == NULL)
            return 1;
        } else if (NuStrICmp(args[i], "forcepush_highlight_only") == 0) {
          process->action_data_1 = 1;
        }
      }
    }
    if (obj->b9db == 0x1b && process->action_data_1 == 0 &&
        obj->force_target != NULL && process->action_data_3 == NULL) {
      obj->p112c->flags5a |= 0x10;
      obj->i11bc = (i32)obj->force_target;
      ((ForcePushFlags *)&obj->flags130c)->highlight_only =
          process->action_data_1;
      obj->b9db = -1;
      obj->flags130c &= ~0x100000;
      FindForcePushTarget((MoveObj *)obj, 0, 0);
    }
  }
  obj->p112c->flags5a |= 0x10;
  obj->p112c->buttons8 |= g_unk0095f730;
  obj->i11bc = (i32)process->action_data_3;
  ((ForcePushFlags *)&obj->flags130c)->highlight_only = process->action_data_1;
  if (process->action_object != NULL) {
    if (process->action_object != obj->force_target)
      return 1;
  } else if (obj->b9db == 0x1b && obj->force_target != NULL) {
    process->action_object = obj->force_target;
  }
  return 0;
}
static inline GameObject_s *NamedGameObject(AISYS_s *sys, char *name);
void FastWeaponIn(GameObject_s *obj, i32 force_sound);

// FUNCTION: LEGOBATMAN 0x004653d0
static i32 Action_ZapOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    process->action_data_3 = packet->opponent;
    process->action_data_4 = 1.5f;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "target=")) != NULL) {
        process->action_data_3 = NamedGameObject(sys, s + 7);
        if (process->action_data_3 == NULL)
          return 1;
      } else if ((s = NuStrIStr(args[i], "duration=")) != NULL) {
        process->action_data_4 = (f32)(i32)AIParamToFloat(process, s + 9);
      }
    }
  }
  if (*(i32 *)((u8 *)obj->p50->p0c + 0x45c) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        obj->p112c->buttons8 |= g_unk0095f73c;
      }
      return 0;
    }
  } else {
    GameObject_s *target = (GameObject_s *)process->action_data_3;
    if (target != NULL && (target->flags1fc & 0x1000) != 0 &&
        target->b257 == 0 && target->f1544 <= 0.0f) {
      obj->b9db = 0x7b;
      obj->s9d0 = 0x117;
      obj->force_target = target;
      f32 duration = process->action_data_4;
      obj->f98c = duration;
      if (duration == 0.0f)
        obj->f98c = 2.0f;
      obj->flags9e4 &= ~0x41;
      obj->f988 = 0.0f;
      target->b9db = 0x71;
      target->force_target = obj;
      target->s9d0 = *(i32 *)((u8 *)target->p50->p0c + 0x45c) != 0 ? 0x117 : 5;
      target->flags9e4 &= ~1;
      if ((obj->flags130c & 0x80000) != 0 && obj->weapon_scale_state == 0 &&
          obj->b9db != 6 && obj->b9db != 7) {
        if (obj->b24d != 0 && obj->p112c->f28 == 0.0f &&
            ((void **)obj->p50->p0c)[*(i16 *)((u8 *)obj + 0x1634)] != NULL &&
            (obj->b9db == -1 || (CInfo[obj->b9db].flags & 4) != 0))
          SlowWeaponIn(obj);
        else
          FastWeaponIn(obj, 1);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00465730
static i32 Action_DeflectPlayersPart(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  if (flags != 0) {
    GameObject_s *obj = packet->owner->obj;
    obj->flags1410_lo |= 0x1000;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0)
          obj->flags1410_lo &= ~0x1000;
      }
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00ab082c
extern u32 LEGO_AIPATHCNX_JUMP_NOW;
// GLOBAL: LEGOBATMAN 0x00ab0830
extern u32 LEGO_AIPATHCNX_DONT_JUMP_NOW;

AIPATHCNXOBS_s *AIPAthFindPathCnx(AISYS_s *sys, AIPATH_s *path, char *from,
                                  char *to, i32 *direction);

// FUNCTION: LEGOBATMAN 0x004657c0
static i32 Action_SetPathCnxFlag(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  i32 direction;
  i32 both_ways = 0;
  i32 set = 1;
  char *from = 0;
  char *to = 0;
  u32 add = 0;
  u32 remove = 0;
  SetPathAISys_s *ai = (SetPathAISys_s *)sys;
  if (sys == 0 || ai->path_sys == 0 || ai->path_sys->path_count == 0 ||
      flags == 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "from");
    if (s != 0) {
      from = s + 5;
      continue;
    }
    s = NuStrIStr(args[i], "to");
    if (s != 0) {
      to = s + 3;
      continue;
    }
    u32 flag = AIPathCnxTypeFromName(args[i]);
    if (flag != 0) {
      add |= flag;
      if (flag == LEGO_AIPATHCNX_JUMP_NOW)
        remove |= LEGO_AIPATHCNX_DONT_JUMP_NOW;
      else if (flag == LEGO_AIPATHCNX_DONT_JUMP_NOW)
        remove |= LEGO_AIPATHCNX_JUMP_NOW;
      else if (flag == 0x20000000)
        both_ways = 1;
      continue;
    }
    if (NuStrICmp(args[i], "bothways") == 0)
      both_ways = 1;
    else if (NuStrICmp(args[i], "FALSE") == 0)
      set = 0;
  }
  if (from != 0 && to != 0) {
    u32 *cnx = (u32 *)AIPAthFindPathCnx(
        sys, (AIPATH_s *)ai->path_sys->active_path, from, to, &direction);
    if (cnx != 0) {
      if (set != 0) {
        cnx[direction] |= add;
        cnx[direction] &= ~remove;
      } else {
        cnx[direction] &= ~add;
      }
      if (both_ways != 0) {
        if (set != 0) {
          cnx[!direction] |= add;
          cnx[!direction] &= ~remove;
        } else {
          cnx[!direction] &= ~add;
        }
      }
    }
  }
  return 1;
}

extern "C" u16 GetSfxId(char *name);

// FUNCTION: LEGOBATMAN 0x00465a10
static i32 Action_SetLoopingSfx(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  i32 sfx = -1;
  char *name = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0)
        name = s + 5;
    }
  }
  GameObject_s *obj = packet->owner->obj;
  if (obj != 0) {
    if (name != 0)
      sfx = GetSfxId(name);
    obj->looping_sfx = sfx;
  }
  return 1;
}

void PlayRepeatSfx(char *name, i32 sfx_id, f32 initial_delay, char play_count,
                   f32 repeat_delay, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x00465ab0
static i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  f32 start_delay = 0.0f;
  f32 repeat_delay = 0.0f;
  nuvec_s pos;
  pos.x = 1000000000.0f;
  pos.y = 1000000000.0f;
  pos.z = 1000000000.0f;
  char play_count = 1;
  char *name = 0;
  nuvec_s *pos_ptr = 0;
  if (flags == 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0)
      name = s + 5;
    else if ((s = NuStrIStr(args[i], "playcount=")) != 0)
      play_count = (char)AIParamToFloat(process, s + 10);
    else if ((s = NuStrIStr(args[i], "repdelay=")) != 0)
      repeat_delay = AIParamToFloat(process, s + 9);
    else if ((s = NuStrIStr(args[i], "startdelay=")) != 0)
      start_delay = AIParamToFloat(process, s + 11);
    else if ((s = NuStrIStr(args[i], "x=")) != 0)
      pos.x = AIParamToFloat(process, s + 2);
    else if ((s = NuStrIStr(args[i], "y=")) != 0)
      pos.y = AIParamToFloat(process, s + 2);
    else if ((s = NuStrIStr(args[i], "z=")) != 0)
      pos.z = AIParamToFloat(process, s + 2);
    else if ((s = NuStrIStr(args[i], "character_pos=")) != 0)
      pos_ptr = &GetNamedGameObject(sys, s + 14)->v80;
  }
  if (pos_ptr == 0 && pos.x != 1000000000.0 && pos.y != 1000000000.0 &&
      pos.z != 1000000000.0)
    pos_ptr = &pos;
  if (name != 0)
    PlayRepeatSfx(name, -1, start_delay, play_count, repeat_delay, pos_ptr);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00acb118
extern f32 ObstacleCamEnd;
// GLOBAL: LEGOBATMAN 0x00acb11c
extern f32 ObstacleCamBlendOutTime;
// GLOBAL: LEGOBATMAN 0x00acb690
extern f32 ObstacleCamTime;

struct CameraCutPickup_s {
  u8 pad0[8];
  nuvec_s position; // 0x8
};
struct CameraCutMtx_s {
  u8 pad0[0x30];
  nuvec_s translation; // 0x30
};
numtx_s *NuCameraGetMtx(void);
void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 zero, f32 start,
                      f32 end, f32 blend_in, f32 blend_out, i32 follow,
                      i32 zero2, i32 borders);

// FUNCTION: LEGOBATMAN 0x00465d60
i32 Action_CameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **params, i32 param_count,
                     i32 first_time, f32 elapsed) {
  nuvec_s target_position;
  nuvec_s camera_position;
  nuvec_s camera_delta;
  f32 range;
  i32 rotation_x;
  i32 rotation_y;
  i32 relative_rotation;
  i16 relative_yrot;
  char *target_locator;
  char *target_character;
  char *target_object;
  char *target_blowup;
  char *camera_locator;
  i32 follow_target;
  i32 borders;
  i32 use_current_camera;
  f32 start;
  f32 end;
  f32 blend_in;
  f32 blend_out;
  char *value;
  nuvec_s *target;
  AILOCATOR_s *locator;
  GameObject_s *object;
  nuhspecial_s special;
  CameraCutMtx_s *matrix;
  i32 index;

  start = 0.0f;
  end = 30.0f;
  blend_in = 0.0f;
  blend_out = 0.0f;
  target_position.x = 1000000000.0f;
  target_position.y = 1000000000.0f;
  target_position.z = 1000000000.0f;
  camera_position.x = 1000000000.0f;
  camera_position.y = 1000000000.0f;
  camera_position.z = 1000000000.0f;
  camera_delta.x = 0.0f;
  camera_delta.y = 0.0f;
  camera_delta.z = 0.0f;
  range = 1.0f;
  follow_target = 0;
  use_current_camera = 0;
  borders = 1;
  target_locator = NULL;
  target_character = NULL;
  target_object = NULL;
  target_blowup = NULL;
  camera_locator = NULL;
  rotation_y = 0;
  rotation_x = 0;
  object = NULL;
  relative_rotation = 0;
  relative_yrot = 0;
  if (first_time != 0) {
    for (index = 0; index < param_count; ++index) {
      if (NuStrICmp("Reset", params[index]) == 0) {
        Door_SetCamState(NULL, NULL, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        return 1;
      } else if (NuStrICmp("use_current_campos", params[index]) == 0) {
        use_current_camera = 1;
      } else if ((value = NuStrIStr(params[index], "start_time=")) != NULL) {
        start = AIParamToFloat(process, value + 11);
      } else if (NuStrICmp("end_time=infinite", params[index]) == 0) {
        end = 1000000000.0f;
      } else if ((value = NuStrIStr(params[index], "end_time=")) != NULL) {
        end = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "blend_in_time=")) != NULL) {
        blend_in = AIParamToFloat(process, value + 14);
      } else if ((value = NuStrIStr(params[index], "blend_out_time=")) !=
                 NULL) {
        blend_out = AIParamToFloat(process, value + 15);
      } else if ((value = NuStrIStr(params[index], "tgt_locator=")) != NULL) {
        target_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "tgt_character=")) != NULL) {
        target_character = value + 14;
      } else if ((value = NuStrIStr(params[index], "tgt_obj=")) != NULL) {
        target_object = value + 8;
      } else if ((value = NuStrIStr(params[index], "tgt_blowup=")) != NULL) {
        target_blowup = value + 11;
      } else if ((value = NuStrIStr(params[index], "tgt_pickup=")) != NULL) {
        CameraCutPickup_s *pickup =
            (CameraCutPickup_s *)GizmoPickup_FindByName(WORLD, value + 11);
        if (pickup != NULL) {
          target_position = pickup->position;
        }
      } else if ((value = NuStrIStr(params[index], "cam_locator=")) != NULL) {
        camera_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
        range = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[index], "roty=")) != NULL) {
        rotation_y = (i32)AIParamToFloat(process, value + 5) * (65536 / 360.0f);
      } else if ((value = NuStrIStr(params[index], "rotx=")) != NULL) {
        rotation_x =
            -(i32)AIParamToFloat(process, value + 5) * (65536 / 360.0f);
      } else if ((value = NuStrIStr(params[index], "relative_yrot=")) != NULL) {
        relative_rotation = 1;
        relative_yrot =
            (i16)(-(i32)AIParamToFloat(process, value + 14)) * (65536 / 360.0f);
      } else if (NuStrICmp(params[index], "FollowTgt") == 0) {
        follow_target = 1;
      } else if ((value = NuStrIStr(params[index], "dcampos_x=")) != NULL) {
        camera_delta.x = AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "dcampos_y=")) != NULL) {
        camera_delta.y = AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "dcampos_z=")) != NULL) {
        camera_delta.z = AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "campos_x=")) != NULL) {
        camera_position.x = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "campos_y=")) != NULL) {
        camera_position.y = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "campos_z=")) != NULL) {
        camera_position.z = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "tgtpos_x=")) != NULL) {
        target_position.x = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "tgtpos_y=")) != NULL) {
        target_position.y = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "tgtpos_z=")) != NULL) {
        target_position.z = AIParamToFloat(process, value + 9);
      } else if (NuStrICmp("no_borders", params[index]) == 0) {
        borders = 0;
      }
    }

    target = NULL;
    if (target_locator != NULL) {
      locator = AIPathFindLocator(sys, target_locator);
      if (locator == NULL) {
        return 1;
      }
      target = (nuvec_s *)((u8 *)locator + 0x10);
    } else if (target_character != NULL) {
      if (packet != NULL && packet->owner != NULL &&
          NuStrICmp(target_character, "myself") == 0) {
        object = packet->owner->obj;
      } else if (GetNamedAPIObjectFn != NULL) {
        APIOBJECT_s *named = GetNamedAPIObjectFn(sys, target_character);
        if (named != NULL) {
          object = named->obj;
        }
      }
      if (object == NULL) {
        return 1;
      }
      target = &object->v80;
    } else if (target_object != NULL) {
      if (NuSpecialFind(*(nugscn_s **)((u8 *)WORLD + 0x140), &special,
                        target_object, 1) == 0) {
        return 1;
      }
      target = NuSpecialGetDrawPos(&special);
    } else if (target_blowup != NULL) {
      GIZMO_s *gizmo = GizmoFindByName(*(GIZMOSYS_s **)((u8 *)WORLD + 0x2b0c),
                                       blowup_gizmotype_id, target_blowup);
      if (gizmo == NULL) {
        return 1;
      }
      target = (nuvec_s *)((u8 *)gizmo->object + 0x58);
    } else {
      if (target_position.x == 1000000000.0f ||
          target_position.y == 1000000000.0f ||
          target_position.z == 1000000000.0f) {
        return 1;
      }
      target = &target_position;
    }
    if (target != NULL) {

      if (use_current_camera != 0) {
        matrix = (CameraCutMtx_s *)NuCameraGetMtx();
        if (matrix != NULL) {
          camera_position = matrix->translation;
          NuVecAdd(&camera_position, &camera_position, &camera_delta);
          goto camera_ready;
        }
      } else {
        if (camera_position.x != 1000000000.0f &&
            camera_position.y != 1000000000.0f &&
            camera_position.z != 1000000000.0f) {
          goto camera_ready;
        }
        if (camera_locator != NULL) {
          locator = AIPathFindLocator(sys, camera_locator);
          if (locator != NULL) {
            camera_position = *(nuvec_s *)((u8 *)locator + 0x10);
            goto camera_ready;
          }
        }
      }
      if (object != NULL && relative_rotation != 0) {
        rotation_y = (u16)object->facing_angle + relative_yrot;
      }
      camera_position.x = 0.0f;
      camera_position.y = 0.0f;
      camera_position.z = range;
      NuVecRotateX(&camera_position, &camera_position, rotation_x);
      NuVecRotateY(&camera_position, &camera_position, rotation_y);
      NuVecAdd(&camera_position, &camera_position, target);
    camera_ready:
      Door_SetCamState(&camera_position, target, 0, start, end, blend_in,
                       blend_out, follow_target, 0, borders);
    }
  }
  return 1;
}

void PointAlongSpline(struct nugspline_s *spline, f32 along, nuvec_s *position,
                      u16 *angle, u16 *pitch, i32 looping);
struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);
void GameCameraMakeMiniCut3(i32 flags, f32 distance, i32 pitch, i32 yaw,
                            i32 roll, nuvec_s *focus, i32 target_guid,
                            nuvec_s *position, f32 start_time,
                            f32 blend_in_time, f32 end_time, f32 blend_out_time,
                            f32 blend_time, f32 hold_time, f32 max_time,
                            i32 borders, i32 spline, i8 mode, i8 easing);

// The game measures "spline_dist_offset=" with the length of
// "attach_to_spline=", so its value starts two characters early.
// FUNCTION: LEGOBATMAN 0x00466830
i32 Action_DynamicCameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **params, i32 param_count,
                            i32 first_time, f32 elapsed) {
  nuvec_s target_position;
  nuvec_s camera_position;
  nuvec_s camera_offset;
  i32 flags;
  f32 range;
  i32 rotation_x;
  i32 rotation_y;
  i32 rotation_z;
  f32 start_time;
  f32 blend_in_time;
  f32 end_time;
  f32 blend_out_time;
  f32 blend_time;
  f32 hold_time;
  f32 max_time;
  i32 borders;
  i32 use_current_position;
  i8 mode;
  i8 interpolation;
  struct nugspline_s *spline;
  char *target_locator;
  char *target_character;
  char *target_object;
  char *target_blowup;
  char *camera_locator;
  char *value;
  nuvec_s *target;
  AILOCATOR_s *locator;
  GameObject_s *object;
  nuhspecial_s special;
  i32 have_camera_position;
  CameraCutMtx_s *matrix;
  i32 index;

  start_time = 0.0f;
  end_time = 1000000000.0f;
  have_camera_position = 0;
  use_current_position = 0;
  borders = 1;
  blend_time = 0.0f;
  hold_time = 0.0f;
  max_time = 30.0f;
  blend_in_time = 0.0f;
  blend_out_time = 0.0f;
  target = NULL;
  target_locator = NULL;
  target_position.x = 1000000000.0f;
  target_character = NULL;
  target_position.y = 1000000000.0f;
  target_object = NULL;
  target_blowup = NULL;
  target_position.z = 1000000000.0f;
  camera_locator = NULL;
  camera_position.x = 1000000000.0f;
  mode = -1;
  camera_position.y = 1000000000.0f;
  interpolation = -1;
  camera_position.z = 1000000000.0f;
  rotation_y = 0;
  rotation_x = 0;
  rotation_z = 0;
  camera_offset.x = 0.0f;
  spline = NULL;
  flags = 0;
  camera_offset.y = 0.0f;
  camera_offset.z = 0.0f;
  range = 1.0f;
  if (first_time != 0) {
    for (index = 0; index < param_count; ++index) {
      if (NuStrICmp("use_current_campos", params[index]) == 0) {
        use_current_position = 1;
        flags |= 0x100;
      } else if ((value = NuStrIStr(params[index], "attach_to_spline=")) !=
                 NULL) {
        flags |= 0x2000;
        value += NuStrLen("attach_to_spline=");
        spline = NuSplineFind(WORLD->scn140, value);
      } else if ((value = NuStrIStr(params[index], "spline_dist_offset=")) !=
                 NULL) {
        flags |= 0x4000;
        value += NuStrLen("attach_to_spline=");
        range = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "start_time=")) != NULL) {
        flags |= 0x200;
        value += NuStrLen("start_time=");
        start_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "blend_time=")) != NULL) {
        flags |= 0x800;
        value += NuStrLen("blend_time=");
        blend_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "blend_in_time=")) != NULL) {
        value += NuStrLen("blend_in_time=");
        blend_in_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "blend_out_time=")) !=
                 NULL) {
        value += NuStrLen("blend_out_time=");
        blend_out_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "end_time=")) != NULL) {
        flags |= 0x400;
        value += NuStrLen("end_time=");
        end_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "max_time=")) != NULL) {
        value += NuStrLen("max_time=");
        max_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "hold_time=")) != NULL) {
        flags |= 0x1000;
        value += NuStrLen("hold_time=");
        hold_time = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgt_locator=")) != NULL) {
        target_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "tgt_character=")) != NULL) {
        target_character = value + 14;
      } else if ((value = NuStrIStr(params[index], "tgt_obj=")) != NULL) {
        target_object = value + 8;
      } else if ((value = NuStrIStr(params[index], "tgt_blowup=")) != NULL) {
        target_blowup = value + 11;
      } else if ((value = NuStrIStr(params[index], "cam_locator=")) != NULL) {
        camera_locator = value + 12;
      } else if ((value = NuStrIStr(params[index], "range=")) != NULL) {
        flags |= 0x1;
        value += NuStrLen("range=");
        range = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "cont_roty=")) != NULL) {
        flags |= 0x20;
        value += NuStrLen("cont_roty=");
        rotation_y =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "roty=")) != NULL) {
        flags |= 0x4;
        value += NuStrLen("roty=");
        rotation_y =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "cont_rotx=")) != NULL) {
        flags |= 0x10;
        value += NuStrLen("cont_rotx=");
        rotation_x =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "rotx=")) != NULL) {
        flags |= 0x2;
        value += NuStrLen("rotx=");
        rotation_x =
            (i32)(-(i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "cont_rotz=")) != NULL) {
        flags |= 0x40;
        value += NuStrLen("cont_rotz=");
        rotation_z =
            (i32)((i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "rotz=")) != NULL) {
        flags |= 0x8;
        value += NuStrLen("rotz=");
        rotation_z =
            (i32)(-(i32)AIParamToFloat(process, value) * (65536 / 360.0f));
      } else if ((value = NuStrIStr(params[index], "campos_x=")) != NULL) {
        value += NuStrLen("campos_x=");
        camera_position.x = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "campos_y=")) != NULL) {
        value += NuStrLen("campos_y=");
        camera_position.y = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "campos_z=")) != NULL) {
        value += NuStrLen("campos_z=");
        camera_position.z = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgtpos_x=")) != NULL) {
        value += NuStrLen("tgtpos_x=");
        target_position.x = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgtpos_y=")) != NULL) {
        value += NuStrLen("tgtpos_y=");
        target_position.y = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "tgtpos_z=")) != NULL) {
        value += NuStrLen("tgtpos_z=");
        target_position.z = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "dcampos_x=")) != NULL) {
        value += NuStrLen("dcampos_x=");
        camera_offset.x = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "dcampos_y=")) != NULL) {
        value += NuStrLen("dcampos_y=");
        camera_offset.y = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(params[index], "dcampos_z=")) != NULL) {
        value += NuStrLen("dcampos_z=");
        camera_offset.z = AIParamToFloat(process, value);
      } else if (NuStrICmp("no_borders", params[index]) == 0) {
        borders = 0;
      } else if (NuStrICmp("mode=follow", params[index]) == 0) {
        mode = 0;
      } else if (NuStrICmp("mode=static", params[index]) == 0) {
        mode = 1;
      } else if (NuStrICmp("linear", params[index]) == 0) {
        interpolation = 0;
      } else if (NuStrICmp("slowfastslow", params[index]) == 0) {
        interpolation = 2;
      } else if (NuStrICmp("slowfast", params[index]) == 0) {
        interpolation = 1;
      } else if (NuStrICmp("fastslowfast", params[index]) == 0) {
        interpolation = 4;
      } else if (NuStrICmp("fastslow", params[index]) == 0) {
        interpolation = 3;
      }
    }
    if (target_locator != NULL) {
      locator = AIPathFindLocator(sys, target_locator);
      if (locator != NULL) {
        target = (nuvec_s *)((u8 *)locator + 0x10);
      }
    } else if (target_character != NULL) {
      if (packet != NULL && packet->owner != NULL &&
          NuStrICmp(target_character, "myself") == 0) {
        object = packet->owner->obj;
      } else {
        object = GetNamedGameObjectInl(sys, target_character);
      }
      if (object != NULL) {
        target = &object->v80;
      }
    } else if (target_object != NULL) {
      if (NuSpecialFind(WORLD->scn140, &special, target_object, 1) != 0) {
        target = NuSpecialGetDrawPos(&special);
      }
    } else if (target_blowup != NULL) {
      GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id,
                                       target_blowup);
      if (gizmo != NULL) {
        target = (nuvec_s *)((u8 *)gizmo->object + 0x58);
      }
    } else if (target_position.x != 1000000000.0f &&
               target_position.y != 1000000000.0f &&
               target_position.z != 1000000000.0f) {
      target = &target_position;
    }
    if (target != NULL) {
      flags |= 0x80;
    }

    if (use_current_position != 0) {
      matrix = (CameraCutMtx_s *)NuCameraGetMtx();
      if (matrix != NULL) {
        camera_position = matrix->translation;
        have_camera_position = 1;
      }
    } else if (camera_position.x != 1000000000.0f &&
               camera_position.y != 1000000000.0f &&
               camera_position.z != 1000000000.0f) {
      have_camera_position = 1;
    } else if (camera_locator != NULL) {
      locator = AIPathFindLocator(sys, camera_locator);
      if (locator != NULL) {
        camera_position = *(nuvec_s *)((u8 *)locator + 0x10);
        have_camera_position = 1;
      }
    }
    if (spline != NULL) {
      PointAlongSpline(spline, 0.0f, &camera_position, NULL, NULL, 0);
      if (mode == -1) {
        mode = 2;
      }
    } else if (have_camera_position != 0) {
      flags |= 0x100;
      NuVecAdd(&camera_position, &camera_position, &camera_offset);
      if (mode == -1) {
        mode = 1;
      }
    } else {
      if (target != NULL) {
        camera_position.x = 0.0f;
        camera_position.y = 0.0f;
        camera_position.z = range;
        NuVecRotateX(&camera_position, &camera_position, rotation_x);
        NuVecRotateY(&camera_position, &camera_position, rotation_y);
        NuVecAdd(&camera_position, &camera_position, target);
      }
      if (mode == -1) {
        mode = 0;
      }
    }
    GameCameraMakeMiniCut3(flags, range, rotation_x, rotation_y, rotation_z,
                           target, 0, &camera_position, start_time,
                           blend_in_time, end_time, blend_out_time, blend_time,
                           hold_time, max_time, borders, (i32)spline, mode,
                           interpolation);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004677c0
i32 Action_EndCameraCut(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  if (flags != 0 && MiniCutCam != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "end_time=");
      if (s != 0) {
        ObstacleCamEnd = AIParamToFloat(process, s + 9);
        ObstacleCamEnd += ObstacleCamTime;
      } else {
        s = NuStrIStr(args[i], "blend_out_time=");
        if (s != 0)
          ObstacleCamBlendOutTime = AIParamToFloat(process, s + 15);
      }
    }
  }
  return 1;
}

struct MINICAM_ADDSUBTITLE_s {
  i16 id;        // 0x00
  u8 r;          // 0x02
  u8 g;          // 0x03
  u8 b;          // 0x04
  u8 a;          // 0x05
  u8 align;      // 0x06, 0 centre, 1 top, 2 left, 4 bottom, 8 right
  u8 flags;      // 0x07, 1/2: start/end times are relative
  f32 start;     // 0x08
  f32 end;       // 0x0c
  f32 x;         // 0x10
  f32 y;         // 0x14
  f32 scale_x;   // 0x18
  f32 scale_y;   // 0x1c
  f32 fit_width; // 0x20
  f32 fade_time; // 0x24
};
void Minicam_AddSubtitle(const MINICAM_ADDSUBTITLE_s *add);
struct CUT_LOAD_SUBTITLE;
// GLOBAL: LEGOBATMAN 0x00963860
extern CUT_LOAD_SUBTITLE g_unk00963860;

// FUNCTION: LEGOBATMAN 0x004678a0
static i32 Action_DynamicCameraCut_AddSubtitle(AISYS_s *sys,
                                               AISCRIPTPROCESS_s *process,
                                               AIPACKET_s *packet, char **args,
                                               int argc, int flags, f32 time) {
  if (flags != 0) {
    MINICAM_ADDSUBTITLE_s sub = *(MINICAM_ADDSUBTITLE_s *)&g_unk00963860;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "text_id=")) != 0) {
        s += NuStrLen("text_id=");
        sub.id = (i16)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "r=")) != 0) {
        s += NuStrLen("r=");
        sub.r = (u8)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "g=")) != 0) {
        s += NuStrLen("g=");
        sub.g = (u8)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "b=")) != 0) {
        s += NuStrLen("b=");
        sub.b = (u8)AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "a=")) != 0) {
        s += NuStrLen("a=");
        sub.a = (u8)AIParamToFloat(process, s);
      } else if (NuStrICmp(args[i], "align=CENTRE") == 0) {
        sub.align = 0;
      } else if (NuStrICmp(args[i], "align=TOP") == 0) {
        sub.align = 1;
      } else if (NuStrICmp(args[i], "align=LEFT") == 0) {
        sub.align = 2;
      } else if (NuStrICmp(args[i], "align=BOTTOM") == 0) {
        sub.align = 4;
      } else if (NuStrICmp(args[i], "align=RIGHT") == 0) {
        sub.align = 8;
      } else if ((s = NuStrIStr(args[i], "relative_start_time=")) != 0) {
        s += NuStrLen("relative_start_time=");
        sub.start = AIParamToFloat(process, s);
        sub.flags |= 1;
      } else if ((s = NuStrIStr(args[i], "start_time=")) != 0) {
        s += NuStrLen("start_time=");
        sub.start = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "relative_end_time=")) != 0) {
        s += NuStrLen("relative_end_time=");
        sub.end = AIParamToFloat(process, s);
        sub.flags |= 2;
      } else if ((s = NuStrIStr(args[i], "end_time=")) != 0) {
        s += NuStrLen("end_time=");
        sub.end = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "scale_x=")) != 0) {
        s += NuStrLen("scale_x=");
        sub.scale_x = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "scale_y=")) != 0) {
        s += NuStrLen("scale_y=");
        sub.scale_y = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "scale=")) != 0) {
        s += NuStrLen("scale=");
        sub.scale_y = sub.scale_x = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "x=")) != 0) {
        s += NuStrLen("x=");
        sub.x = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "y=")) != 0) {
        s += NuStrLen("y=");
        sub.y = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "fit_width=")) != 0) {
        s += NuStrLen("fit_width=");
        sub.fit_width = AIParamToFloat(process, s);
      } else if ((s = NuStrIStr(args[i], "fade_time=")) != 0) {
        s += NuStrLen("fade_time=");
        sub.fade_time = AIParamToFloat(process, s);
      }
    }
    Minicam_AddSubtitle(&sub);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00467eb0
static i32 Action_DontRaycastLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (flags != 0 && WORLD->api_object_sys != 0) {
    WORLD->api_object_sys->flags210 |= 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        WORLD->api_object_sys->flags210 &= ~1;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00467f50
static i32 Action_SetForceBack(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 enabled = 1;
  i32 type = 0;
  nuvec_s *position = 0;
  f32 radius = 1.5f;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->owner && packet->owner->obj)
      obj = packet->owner->obj;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else if ((s = NuStrIStr(args[i], "locator="))) {
        u8 *locator = (u8 *)AIPathFindLocator(sys, s + 8);
        if (locator)
          position = (nuvec_s *)(locator + 0x10);
      } else if ((s = NuStrIStr(args[i], "radius="))) {
        radius = AIParamToFloat(process, s + 7);
      } else if (!NuStrICmp(args[i], "FALSE")) {
        enabled = 0;
      } else if (!NuStrICmp(args[i], "type=CHOKE")) {
        type = 1;
      } else if (!NuStrICmp(args[i], "type=DROID")) {
        type = 2;
      } else if (!NuStrICmp(args[i], "type=ComboOpponent")) {
        type = 3;
      }
    }
    if (enabled) {
      if (obj || position)
        SetForceBack(obj, position, radius, type);
    } else {
      ResetForceBack();
    }
  }
  return 1;
}

numtx_s *NuCameraGetMtx(void);
void SetHeadTarget(struct HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6);

// FUNCTION: LEGOBATMAN 0x00468190
static i32 Action_FaceCamera(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp("look_at_camera", args[i]) == 0)
        process->hold_special_button = 1;
      else if ((s = NuStrIStr(args[i], "mintime")) != 0)
        min_time = AIParamToFloatEx(packet, process, s + 8);
      else if ((s = NuStrIStr(args[i], "maxtime")) != 0)
        max_time = AIParamToFloatEx(packet, process, s + 8);
      else
        process->action_timer = AIParamToFloat(process, args[i]);
    }
    if (process->action_timer == 0.0f && max_time > min_time)
      process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
  }
  numtx_s *cam = NuCameraGetMtx();
  if (cam != 0) {
    packet->movement_look_target = (nuvec_s *)&cam->m30;
    if (process->hold_special_button != 0)
      SetHeadTarget((struct HeadObj *)obj, obj->look_target, 7, 1.0f, 0.0f,
                    0.0f);
  }
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004683d0
static i32 Action_FaceCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        process->action_data_3 = GetNamedGameObjectInl(sys, s + 10);
      else
        process->action_timer = AIParamToFloat(process, args[i]);
    }
  }
  if (packet != 0 && process->action_data_3 != 0)
    packet->movement_look_target =
        &((GameObject_s *)process->action_data_3)->position;
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004684e0
static i32 Action_TurnToFaceOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  nuvec_s dir;
  nuvec_s fwd;
  nuvec_s tgt;
  if (packet == 0)
    return 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "speed")) != 0) {
        process->action_data_4 = AIParamToFloatEx(packet, process, s + 6);
      } else if (NuStrICmp(args[i], "nearest_opponent") == 0) {
        process->action_data_1 = 1;
      } else if ((s = NuStrIStr(args[i], "turret")) != 0) {
        GIZMO_s *gizmo =
            GizmoFindByName(WORLD->gizmoSys2b0c, turret_gizmotype_id, s + 7);
        if (gizmo != 0 && gizmo->object != 0)
          process->action_data_3 = gizmo->object;
      } else {
        process->action_timer = AIParamToFloatEx(packet, process, args[i]);
      }
    }
    if (process->action_timer == 0.0f)
      process->action_timer = 1.0f;
  }
  if (process->action_data_1 != 0) {
    tgt = packet->nearest_opponent->position;
  } else if (process->action_data_3 != 0) {
    tgt = *(nuvec_s *)((u8 *)process->action_data_3 + 0x24);
  } else {
    if (packet->opponent == 0)
      return 0;
    tgt = packet->opponent->position;
  }
  dir.x = tgt.x - packet->owner->position.x;
  dir.z = tgt.z - packet->owner->position.z;
  dir.y = 0.0f;
  NuVecNorm(&dir, &dir);
  fwd.y = 0.0f;
  fwd.x = 0.0f;
  fwd.z = 1.0f;
  NuVecRotateY(&fwd, &fwd, *(u16 *)((u8 *)packet->owner + 0x246));
  NuVecNorm(&fwd, &fwd);
  if (fwd.x * dir.x + fwd.z * dir.z >= 0.95f)
    return 1;
  NuVecScale(&dir, &dir, process->action_data_4);
  process->action_pos.x = packet->owner->position.x + dir.x + fwd.x;
  process->action_pos.y = tgt.y;
  process->action_pos.z = packet->owner->position.z + dir.z + fwd.z;
  packet->movement_look_target = &process->action_pos;
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004687f0
static i32 Action_PlayOverlay(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  char *name = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != 0)
        name = s + NuStrLen("name") + 1;
    }
    if (name != 0) {
      i32 handle = music_man.GetTrackHandle(8, name);
      if (handle != -1) {
        music_man.SelectTrackByHandle(8, handle);
        music_man.PlayTrack(8);
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004688a0
static i32 Action_SpinOnSpot(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **args, int argc,
                             int flags, f32 time) {
  f32 min_time = 0.0f;
  f32 max_time = 0.0f;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "mintime=");
      if (s != 0)
        min_time = AIParamToFloatEx(packet, process, s + 8);
      else if ((s = NuStrIStr(args[i], "maxtime=")) != 0)
        max_time = AIParamToFloatEx(packet, process, s + 8);
      else if ((s = NuStrIStr(args[i], "time=")) != 0)
        process->action_timer = AIParamToFloatEx(packet, process, s + 5);
      else if ((s = NuStrIStr(args[i], "rot_rate=")) != 0)
        process->action_data_4 =
            (f32)(i32)(AIParamToFloatEx(packet, process, s + 9) *
                       182.04444885253906);
    }
    if (min_time != max_time)
      process->action_timer = NuRandFloat() * (max_time - min_time) + min_time;
    process->action_data_6 = obj->u246;
  }
  process->action_data_6 += (i16)(process->action_data_4 * time);
  process->action_pos.x = 0.0f;
  process->action_pos.y = 0.0f;
  process->action_pos.z = 1.0f;
  NuVecRotateY(&process->action_pos, &process->action_pos,
               process->action_data_6);
  NuVecAdd(&process->action_pos, &process->action_pos, &obj->v80);
  packet->movement_look_target = &process->action_pos;
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00468b60
static i32 Batman_Action_FaceLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    process->action_data_3 = process->locator;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "locator");
      if (s != 0)
        process->action_data_3 = AIPathFindLocator(sys, s + 8);
      else if ((s = NuStrIStr(args[i], "time")) != 0)
        process->action_timer = AIParamToFloat(process, s + 5);
    }
  }
  AILOCATOR_s *locator = (AILOCATOR_s *)process->action_data_3;
  if (locator != 0) {
    packet->movement_look_target = (nuvec_s *)((u8 *)locator + 0x10);
    SetHeadTarget((struct HeadObj *)obj, obj->look_target, 7, 1.0f, 0.0f, 0.0f);
  }
  if (process->action_timer > 0.0f) {
    process->action_timer -= time;
    if (process->action_timer <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

void FollowAPIObject(APIOBJECT_s *api, void *target_, u8 flags,
                     f32 movement_parameter);

// FUNCTION: LEGOBATMAN 0x00468ce0
static i32 Action_FollowCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (packet == 0)
    return 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != 0 &&
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) != 0)
        continue;
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        process->action_data_3 = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp(args[i], "ignore_radius") == 0)
        process->action_data_1 |= 2;
      else if (NuStrICmp(args[i], "can_go_off_path") == 0)
        process->action_data_1 |= 1;
      else if (NuStrICmp(args[i], "Opponent") == 0)
        process->action_data_3 = packet->opponent;
      else if (NuStrICmp(args[i], "TakeOverTarget") == 0)
        process->action_data_3 = packet->owner->obj->takeover_target;
      else
        packet->movement_instruction_parameter =
            AIParamToFloat(process, args[i]);
    }
  }
  void *target = process->action_data_3;
  if (target != 0)
    FollowAPIObject(packet->owner, target, process->action_data_1,
                    packet->movement_instruction_parameter);
  return 0;
}

struct GFPPacket {
  u8 pad0[0xd0];
  u8 *owner;
  u8 pad1[0x13f - 0xd4];
  u8 goal_speed[0x45];
  f32 param;
};
struct GFPProc {
  u8 pad0[0x68];
  u8 data1;
  u8 data2;
  u8 pad6a[2];
  void *data3;
};
struct GFPPad {
  u8 pad0[4];
  u32 b4;
  u32 b8;
};
struct GFPObj {
  u8 pad0[0x112c];
  GFPPad *pad;
};
extern f32 party_follow_offsets[];
void FollowAPIObject(APIOBJECT_s *api, void *target_, u8 flags,
                     f32 movement_parameter);

#define packet ((GFPPacket *)packet_)
#define processor ((GFPProc *)processor_)

// FUNCTION: LEGOBATMAN 0x00468ea0
i32 Action_GameFollowPlayer(AISYS_s *sys, AISCRIPTPROCESS_s *processor_,
                            AIPACKET_s *packet_, char **params, i32 count,
                            i32 first_time, f32 elapsed) {
  u8 *object;
  i32 index;
  if (packet == NULL || packet->owner == NULL ||
      *(u8 **)packet->owner == NULL || sys == NULL ||
      *(void **)((u8 *)sys + 0x1698) == NULL) {
    return 1;
  }
  object = *(u8 **)packet->owner;
  if (first_time != 0) {
    for (index = 0; index < count; index++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(params[index], packet->goal_speed) != 0) {
        continue;
      }
      if (NuStrICmp(params[index], "ignore_radius") == 0) {
        processor->data1 |= 2;
      } else if (NuStrICmp(params[index], "can_go_off_path") == 0) {
        processor->data1 |= 1;
      } else if (NuStrICmp(params[index], "hold_special_button") == 0) {
        processor->data2 = 1;
      } else if (NuStrICmp(params[index], "nearest") == 0) {
        if (player != NULL && player2 != NULL) {
          f32 distance = NuVecDist((nuvec_s *)(packet->owner + 0x5c),
                                   (nuvec_s *)((u8 *)player + 0x5c), NULL);
          if (distance <= NuVecDist((nuvec_s *)(packet->owner + 0x5c),
                                    (nuvec_s *)((u8 *)player2 + 0x5c), NULL)) {
            processor->data3 = player;
          } else {
            processor->data3 = player2;
          }
        } else {
          processor->data3 = player;
        }
      } else if (packet->param == 0.0f) {
        packet->param = AIParamToFloat(processor_, params[index]);
      }
    }
  }
  if ((processor->data3 != NULL ? processor->data3 : (void *)player) == NULL) {
    return 0;
  }
  if ((i8)packet->owner[0x24c] != -1 && drop_back_in_timer > 0.0f) {
    FollowAPIObject((APIOBJECT_s *)packet->owner, player, processor->data1,
                    0.01f);
  } else if ((i8)packet->owner[0x24c] != -1) {
    f32 distance =
        party_follow_offsets[(i8)packet->owner[0x24c]] + packet->param;
    FollowAPIObject((APIOBJECT_s *)packet->owner, player, processor->data1,
                    distance);
  } else if (*(f32 *)(object + 0x135c) > 0.0f) {
    f32 distance = packet->param + 0.5;
    FollowAPIObject((APIOBJECT_s *)packet->owner, player, processor->data1,
                    distance);
  } else {
    FollowAPIObject((APIOBJECT_s *)packet->owner, player, processor->data1,
                    packet->param);
  }
  if (processor->data2 != 0) {
    ((GFPPad *)((GFPObj *)object)->pad)->b8 |= g_unk0095f730;
    ((GFPPad *)((GFPObj *)object)->pad)->b4 |= g_unk0095f730;
  }
  return 0;
}
#undef packet
#undef processor

// FUNCTION: LEGOBATMAN 0x004691f0
i32 Action_MoveForward(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                       AIPACKET_s *packet, char **params, i32 count,
                       i32 first_time, f32 elapsed) {
  GameObject_s *object;
  i32 random_direction = 0;
  i32 minimum_turn = 0;
  i32 maximum_turn = 0;
  i32 turn;
  i32 index;
  char *value;
  nuvec_s destination;
  if ((player != NULL) &&
      (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)) {
    object = packet->owner->obj;
    if (first_time != 0) {
      *(f32 *)((u8 *)processor + 0x70) = (f32) * (u16 *)((u8 *)object + 0x246);
      turn = 0;
      for (index = 0; index < count; index++) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) !=
                0) {
          continue;
        }
        value = NuStrIStr(params[index], "min_turn");
        if (value != NULL) {
          minimum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) *
                               (f64)(65536.0f / 360.0f));
          continue;
        }
        value = NuStrIStr(params[index], "max_turn");
        if (value != NULL) {
          maximum_turn = (i32)((i32)AIParamToFloat(processor, value + 9) *
                               (f64)(65536.0f / 360.0f));
          continue;
        }
        if (NuStrIStr(params[index], "rand_turn_dir") != NULL) {
          random_direction = 1;
          continue;
        }
        value = NuStrIStr(params[index], "turn");
        if (value != NULL) {
          turn = (i32)((i32)AIParamToFloat(processor, value + 5) *
                       (f64)(65536.0f / 360.0f));
        }
      }
      if (maximum_turn != 0) {
        turn = (i32)((f32)(maximum_turn - minimum_turn) * NuRandFloat()) +
               minimum_turn;
      }
      if (turn != 0) {
        if (random_direction != 0 && (NuRand(NULL) & 1) != 0) {
          turn = -turn;
        }
        *(f32 *)((u8 *)processor + 0x70) =
            (f32)NuAngAdd((i32) * (f32 *)((u8 *)processor + 0x70), turn);
      }
    }
    if ((*((u8 *)packet + 0x166) & 1) != 0) {
      destination.x = 0.0f;
      destination.y = 0.0f;
      destination.z = 10.0f;
      NuVecRotateY(&destination, &destination,
                   (i32) * (f32 *)((u8 *)processor + 0x70));
      NuVecAdd(&destination, &destination, (nuvec_s *)((u8 *)object + 0x5c));
      AIMoveInstruction(packet, &destination, 0.0f,
                        (AIPATHINFO *)((u8 *)packet + 0x158), 1, 0.01f);
    }
  }
  return 0;
}

extern i32 techno_gizmotype_id;
extern f32 g_unk009ca98c; // GameShadow probe height

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void AISysGetPathPos2(AISYS_s *sys, nuvec_s *pos, AIPATHINFO *info,
                      nuvec_s *out, AIPATH_s *path, i32 a);
i32 GizTechno_CanUseTechno(GameObject_s *obj, TECHNO_s *techno);

typedef struct SPINNER_s SPINNER;
f32 GizSpinner_GetNearestTargetPoint(SPINNER *spinner, nuvec_s *origin,
                                     nuvec_s *position, nuvec_s *direction,
                                     i32 check_direction);
i32 GizTechno_CanUseTechno(GameObject_s *world, TECHNO_s *techno);
void UnkAIReset(struct UnkAIResetView *o);

// FUNCTION: LEGOBATMAN 0x00469510
i32 Action_HelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  AITRIGGERSET_s *set;
  i32 trigger_index;
  GameObject_s *object;
  AITRIGGERTARGET_s *target;
  GIZMO_s *gizmo;
  nuvec_s *spinner_origin;
  nuvec_s offset;
  f32 dist;
  nuvec_s spinner_position;
  nuvec_s spinner_direction;
  if (WORLD->ai_trigger_set_sys != NULL && packet != NULL &&
      packet->owner != NULL && packet->owner->obj != NULL) {
    if (WORLD->ai_trigger_set_sys
            ->assigned_trigger[((GameObject_s *)packet->owner)->b259] == -1)
      return 0;
    object = packet->owner->obj;
    set =
        &WORLD->ai_trigger_set_sys
             ->sets[WORLD->ai_trigger_set_sys
                        ->assigned_set[((GameObject_s *)packet->owner)->b259]];
    trigger_index =
        WORLD->ai_trigger_set_sys
            ->assigned_trigger[((GameObject_s *)packet->owner)->b259];
    target = &set->targets[trigger_index];
    gizmo = set->triggers[trigger_index];
    spinner_origin = NULL;
    if (gizmo->type_id == spinner_gizmotype_id) {
      SPINNER *spinner = (SPINNER *)gizmo->object;
      spinner_origin = &((GameObject_s *)packet->owner)->v80;
      if (GizSpinner_GetNearestTargetPoint(spinner, spinner_origin,
                                           &spinner_position,
                                           &spinner_direction, 1) != -1.0f) {
        NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction,
                      0.5f);
        AIMoveInstruction(packet, &spinner_position, 0.0f,
                          &set->targets[trigger_index].path, 1, 0.0f);
      } else if (GizSpinner_GetNearestTargetPoint(
                     spinner, spinner_origin, &spinner_position,
                     &spinner_direction, 0) != -1.0f) {
        NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction,
                      0.5f);
        AIMoveInstruction(packet, &spinner_position, 0.0f,
                          &set->targets[trigger_index].path, 1, 0.0f);
      }
    } else if (gizmo->type_id == grapple_gizmotype_id) {
      void *grapple = gizmo->object;
      if (object->b9db != -1 &&
          (object->b9db == g_unk009604e0 || object->b9db == g_unk009604e4 ||
           object->b9db == g_unk009604e8) &&
          (void *)object->techno == grapple) {
        GameObject_s *found;
        i32 i;
        object->b15cc = 5;
        GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
        UnkAIReset((UnkAIResetView *)object);
        found = NULL;
        for (i = 0; i < 2; ++i) {
          GameObject_s *other;
          if (found != NULL)
            break;
          other = Player[i];
          if (other != NULL && (other->b9db == 0x46 || other->b9db == 0x6b)) {
            i32 j;
            for (j = 0; j < set->trigger_count; ++j) {
              if (set->triggers[j] != NULL &&
                  set->triggers[j]->object == (void *)other->techno) {
                found = other;
                break;
              }
            }
          }
        }
        if (found != NULL) {
          if (player->position.y > object->position.y + (f64)0.05f) {
            *((u8 *)object + 0x15be) = 1;
          } else if (player->position.y < object->position.y - (f64)0.05f) {
            *((u8 *)object + 0x15be) = 2;
          }
        }
        return 0;
      }
      GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
      AIMoveInstruction(packet, &target->position, 0.0f,
                        &set->targets[trigger_index].path, 1, 0.0f);
    } else {
      AIMoveInstruction(packet, &target->position, 0.0f,
                        &set->targets[trigger_index].path, 1, 0.0f);
    }
    gizmo = set->triggers[trigger_index];
    if (gizmo == NULL)
      return 0;
    if (gizmo->type_id == lever_gizmotype_id) {
      if (*(void **)((u8 *)object->p50->p0c + 0x174) != NULL) {
        u8 *lever = (u8 *)gizmo->object;
        dist =
            NuVecXZDistSqr(&packet->terrain_origin, &target->position, &offset);
        if (dist < ai_moveradius * ai_moveradius) {
          packet->movement_look_target = (nuvec_s *)(lever + 0x68);
          object->p112c->buttons8 |= g_unk0095f730;
          GameObjectSetCanUse(object, 0, 10, 2, 0.0f);
        }
      } else if (FreePlay != 0) {
        process->action_timer -= time;
        if (process->action_timer < 0.0f) {
          process->action_timer = 0.5f;
          object->p112c->buttons8 |= g_unk0095f73c;
        }
      }
    } else if (gizmo->type_id == spinner_gizmotype_id) {
      if (object->b24d != 0 && NuVecXZDistSqr(spinner_origin, &spinner_position,
                                              NULL) < packet->mover_height) {
        NuVecAddScale(&spinner_position, &spinner_position, &spinner_direction,
                      -0.5f);
        AIMoveInstruction(packet, &spinner_position, 0.0f,
                          &set->targets[trigger_index].path, 1, 0.0f);
        object->flags1414 |= 0x80000;
        *(f32 *)((u8 *)object + 0x1d8) = 0.0f;
      }
    } else if (gizmo->type_id == force_gizmotype_id) {
      GIZFORCE_s *force = (GIZFORCE_s *)gizmo->object;
      dist =
          NuVecXZDistSqr(&packet->terrain_origin, &target->position, &offset);
      if (dist < ai_moveradius * ai_moveradius) {
        packet->movement_look_target = (nuvec_s *)((u8 *)force + 0x1c);
        object->p112c->flags5a |= 4;
        object->gizforce_target = force;
      }
    } else if (gizmo->type_id == grapple_gizmotype_id) {
      void *grapple = gizmo->object;
      if (process->action_data_1 != 0) {
        if (object->b9db == 0) {
          GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
          AIMoveInstruction(packet, (nuvec_s *)((u8 *)grapple + 0x24), 0.0f,
                            &set->targets[trigger_index].path, 7,
                            packet->movement_instruction_parameter);
        } else {
          process->action_data_1 = 1;
          if (object->b9db == 0x46 || object->b9db == 0x6b ||
              object->b9db == 0x6c)
            process->action_data_1 = 0;
          else if ((void *)object->techno != grapple)
            process->action_data_1 = 0;
        }
        if (process->action_data_1 != 0)
          return 0;
      }
      dist =
          NuVecXZDistSqr(&packet->terrain_origin, &target->position, &offset);
      if (dist < ai_moveradius * ai_moveradius) {
        process->action_data_1 = 1;
        GameObjectSetCanUse(object, grapple, 1, 50, 0.0f);
        object->p112c->buttons8 |= g_unk0095f728;
      }
    } else if (gizmo->type_id == techno_gizmotype_id) {
      GizTechno_CanUseTechno(object, (TECHNO_s *)gizmo->object);
      if (*(void **)((u8 *)object->p50->p0c + 0x174) != NULL) {
        TECHNO_s *techno = (TECHNO_s *)set->triggers[trigger_index]->object;
        dist =
            NuVecXZDistSqr(&packet->terrain_origin, &target->position, &offset);
        if (dist < ai_moveradius * ai_moveradius) {
          packet->movement_look_target = (nuvec_s *)((u8 *)techno + 0x50);
          GameObjectSetCanUse(object, techno, 2, 1, 0.0f);
        }
      } else if (FreePlay != 0) {
        process->action_timer -= time;
        if (process->action_timer < 0.0f) {
          process->action_timer = 0.5f;
          object->p112c->buttons8 |= g_unk0095f73c;
        }
      }
    }
  }
  return 0;
}

extern void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate);

struct Unk00ad1080 {
  u8 unk0;
  u8 busy; // 0x01
  u8 pad2[0x10 - 2];
  GIZMOBLOWUP_s *blowup; // 0x10
  nuvec_s position;      // 0x14
};
i32 RotDiff(u16 current, u16 target);
// GLOBAL: LEGOBATMAN 0x0093b140
extern f32 g_unk0093b140;
// GLOBAL: LEGOBATMAN 0x0093b140
f32 g_unk0093b140 = 0.1f;

// FUNCTION: LEGOBATMAN 0x00469d80
i32 FUN_00469d80(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet) {
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 0;
  u8 *obj = (u8 *)packet->owner->obj;
  u8 *other = (u8 *)Obj;
  if (obj == other)
    other += 0x1648;
  Unk00ad1080 *carry = SuperCarry_FindCoopCarryByObj((GameObject_s *)other);
  if (carry == NULL)
    return 0;
  if (carry->busy != 0) {
    if (*(f32 *)(*(u8 **)(other + 0x112c) + 0x28) != 0.0f) {
      u16 angle = *(u16 *)(other + 0x246) + 0x8000;
      *(f32 *)(obj + 0x1440) =
          NuSinApprox(angle) *
          *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0xb0) * 0.5;
      *(f32 *)(obj + 0x1448) =
          NuCosApprox(angle) *
          *(f32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0xb0) * 0.5;
    }
  } else {
    nuvec_s delta;
    NuVecSub(&delta, (nuvec_s *)(obj + 0x80), &carry->position);
    f32 distance = NuVecMagSqr(&delta);
    if (distance < g_unk0093b140) {
      if ((u16)RotDiff(*(u16 *)(obj + 0x58), *(u16 *)(other + 0x58) + 0x8000) >
          0x2d8) {
        *(u16 *)(obj + 0x5a) = *(u16 *)(other + 0x58) + 0x8000;
      } else {
        SuperCarry_Start((GameObject_s *)obj, carry->blowup, 0);
      }
    } else {
      AIMoveInstruction(packet, &carry->position, 0.0f, NULL, 7,
                        packet->movement_instruction_parameter);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00469f60
i32 Action_UseTriggerSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GameObject_s *obj;
  AITRIGGERSET_s *set;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL ||
      sys == NULL || *(GameObject_s **)((u8 *)sys + 0x1698) == NULL)
    return 1;
  obj = packet->owner->obj;
  if (flags != 0 && WORLD->ai_trigger_set_sys != NULL) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "set=");
      if (value != NULL) {
        i32 index = (i32)AIParamToFloat(process, value + 4);
        if ((u32)(index - 1) <= 31)
          process->action_data_3 =
              &((AITRIGGERSET_s *)WORLD->ai_trigger_set_sys)[index - 1];
      }
    }
  }
  set = (AITRIGGERSET_s *)process->action_data_3;
  if (set != NULL) {
    obj->active_trigger_set = set;
    set->flags |= 2;
    Action_HelpWithTriggers(sys, process, packet, args, argc, flags, time);
  }
  return 0;
}

// GIZLEVER view for Action_PullLever.
struct Unk0046a0b0Lever {
  u8 pad0[0x40];
  nuvec_s floor_position; // 0x40
  u8 pad4c[0x68 - 0x4c];
  nuvec_s position; // 0x68
  u8 pad74[0x78 - 0x74];
  f32 pull_progress; // 0x78
  u8 pad7c[0x8e - 0x7c];
  u16 animation_frame; // 0x8e
  u8 pad90[0x94 - 0x90];
  u16 flags94; // 0x94
};

// FUNCTION: LEGOBATMAN 0x0046a0b0
i32 Action_PullLever(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  Unk0046a0b0Lever *lever;
  GameObject_s *object;
  i32 instant = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *name = NuStrIStr(args[i], "lever=");
      if (name != NULL) {
        GIZMO_s *gizmo =
            GizmoFindByName(WORLD->gizmoSys2b0c, lever_gizmotype_id, name + 6);
        if (gizmo == NULL || gizmo->object == NULL) {
          continue;
        }
        Unk0046a0b0Lever *found = (Unk0046a0b0Lever *)gizmo->object;
        process->action_data_3 = found;
        if (found->flags94 & 2) {
          continue;
        }
        process->action_pos = found->floor_position;
        f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
        if (h != 2000000.0) {
          process->action_pos.y = h;
        }
        AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                         &process->action_pos, packet->path_info.path, 0xff);
      } else if (NuStrICmp(args[i], "instant") == 0) {
        instant = 1;
      }
    }
  }
  lever = (Unk0046a0b0Lever *)process->action_data_3;
  if (lever == NULL) {
    return 1;
  }
  if (instant != 0) {
    lever->flags94 |= 2;
    lever->animation_frame = 0x8000;
    lever->pull_progress = 0.6f;
    return 1;
  }
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
    return 1;
  }
  object = packet->owner->obj;
  AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info, 1,
                    0.0f);
  if ((object->flags1410 & 0x8000000) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        object->p112c->buttons8 |= g_unk0095f73c;
      }
    }
  } else {
    f32 distance =
        NuVecDistSqr(&packet->terrain_origin, &process->action_pos, NULL);
    if (distance < ai_moveradius * ai_moveradius && !(lever->flags94 & 1)) {
      packet->movement_look_target = &lever->position;
      object->p112c->buttons8 |= g_unk0095f730;
      GameObjectSetCanUse(object, NULL, 10, 2, 0.0f);
    }
  }
  return object->b9db == 0x4a && (void *)object->techno == lever;
}

// GIZPANEL view for Action_UsePanel.
struct Unk0046a3c0Panel {
  u8 pad0[0x50];
  nuvec_s position; // 0x50
  u8 pad5c[0x62 - 0x5c];
  u8 flags62; // 0x62, bit 1: output (used)
  u8 pad63;
  nuvec_s floor_position; // 0x64
};

struct SwObj;
struct SwOther;
i32 Unk_ObjectWeirdTest(SwObj *obj, SwOther *other);
// GLOBAL: LEGOBATMAN 0x0093e710
extern i32 panel_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x0046a3c0
i32 Action_UsePanel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  GameObject_s *object;
  Unk0046a3c0Panel *panel;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
    return 1;
  }
  object = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *name = NuStrIStr(args[i], "name=");
      if (name == NULL) {
        continue;
      }
      GIZMO_s *gizmo =
          GizmoFindByName(WORLD->gizmoSys2b0c, panel_gizmotype_id, name + 5);
      if (gizmo == NULL || gizmo->object == NULL) {
        continue;
      }
      Unk0046a3c0Panel *found = (Unk0046a3c0Panel *)gizmo->object;
      process->action_data_3 = found;
      if (found->flags62 & 2) {
        continue;
      }
      process->action_pos = found->floor_position;
      f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
      if (h != 2000000.0) {
        process->action_pos.y = h;
      }
      AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                       &process->action_pos, packet->path_info.path, 0xff);
    }
  }
  panel = (Unk0046a3c0Panel *)process->action_data_3;
  if (panel == NULL || (panel->flags62 & 2)) {
    return 1;
  }
  AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info, 1,
                    0.0f);
  if (Unk_ObjectWeirdTest((SwObj *)object, (SwOther *)panel) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        object->p112c->buttons8 |= g_unk0095f73c;
      }
    }
  } else {
    f32 distance =
        NuVecDistSqr(&packet->terrain_origin, &process->action_pos, NULL);
    if (distance < ai_moveradius * ai_moveradius) {
      packet->movement_look_target = &panel->position;
      object->p112c->buttons8 |= g_unk0095f730;
    }
  }
  return object->b9db == 0xb && object->techno == (struct TECHNO_s *)panel;
}

struct TECHNO_s {
  u8 pad0[0x50];
  nuvec_s position;        // 0x50
  nuvec_s ground_position; // 0x5c
  u8 pad68[0x8b - 0x68];
  u8 active : 1;  // 0x8b bit 0
  u8 visible : 1; // 0x8b bit 1
  u8 flags8b_b2 : 1;
  u8 complete : 1; // 0x8b bit 3
  u8 flags8b_hi : 4;
};

// FUNCTION: LEGOBATMAN 0x0046a670
i32 Action_UseTechno(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                     AIPACKET_s *packet, char **args, int argc, int flags,
                     f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s == 0)
        continue;
      GIZMO_s *gizmo =
          GizmoFindByName(WORLD->gizmoSys2b0c, techno_gizmotype_id, s + 5);
      if (gizmo == 0 || gizmo->object == 0)
        continue;
      TECHNO_s *techno = (TECHNO_s *)gizmo->object;
      process->action_data_3 = techno;
      process->action_pos = techno->ground_position;
      f32 height = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
      if (height != 2000000.0)
        process->action_pos.y = height;
      AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                       &process->action_pos, packet->path_info.path, 0xff);
    }
  }
  TECHNO_s *techno = (TECHNO_s *)process->action_data_3;
  if (techno == 0 || !techno->active || !techno->visible || techno->complete)
    return 1;
  AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info, 1,
                    0.0f);
  if (GizTechno_CanUseTechno(obj, techno) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f73c;
      }
    }
  } else {
    f32 dist = NuVecDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                            &process->action_pos, 0);
    if (dist < ai_moveradius * ai_moveradius) {
      packet->movement_look_target = &techno->position;
      GameObjectSetCanUse(obj, techno, 2, 1, 0.0f);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046a920
// Walks to a grapple gizmo (name=) or a locator (locator=) and uses it.
i32 Action_UseGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  AILOCATOR_s *locator = NULL;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  void *target;
  if (flags != 0 && (target = NULL, 0 < argc)) {
    i32 i = 0;
    do {
      char *s;
      if ((s = NuStrIStr(args[i], "name=")) != NULL) {
        GIZMO_s *gizmo =
            GizmoFindByName(WORLD->gizmoSys2b0c, grapple_gizmotype_id, s + 5);
        void *object;
        if (gizmo != NULL && (object = gizmo->object) != NULL) {
          process->action_data_3 = object;
          target = object;
        }
      } else if ((s = NuStrIStr(args[i], "locator=")) != NULL) {
        locator = AIPathFindLocator(sys, s + 8);
      }
      i++;
    } while (i < argc);
    if (target != NULL) {
      if (locator != NULL) {
        process->path_info = *(AIPATHINFO *)((u8 *)locator + 0x20);
        process->action_pos = *(nuvec_s *)((u8 *)locator + 0x10);
      } else {
        process->action_pos = *(nuvec_s *)((u8 *)target + 0x24);
        f32 height = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
        if (height != 2000000.0 && process->action_pos.y < height)
          process->action_pos.y = height;
        AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                         &process->action_pos, packet->path_info.path, 0xff);
      }
    }
  }
  void *use = process->action_data_3;
  if (use != NULL) {
    u8 state = obj->b9db;
    if ((state == 0x46 || state == 0x6b || state == 0x6c) &&
        *(void **)((u8 *)obj + 0x9bc) == use) {
      GameObjectSetCanUse(obj, use, 1, 0, 1.0f);
    } else {
      AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info,
                        1, 0.0f);
      if ((*(u32 *)((u8 *)obj + 0x48c) & LEGO_AIPATHCNX_UNK8) == 0) {
        if (FreePlay != 0) {
          f32 left = process->action_timer - time;
          process->action_timer = left;
          if (left < 0.0f) {
            process->action_timer = 0.5f;
            *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f73c;
          }
        }
      } else {
        if (process->action_data_1 != 0) {
          if (obj->b9db != 0) {
            process->action_data_1 = 0;
          } else {
            AIMoveInstruction(packet, (nuvec_s *)((u8 *)use + 0x24), 0.0f,
                              &process->path_info, 7,
                              *(f32 *)((u8 *)packet + 0x184));
            GameObjectSetCanUse(obj, use, 1, 0, 1.0f);
          }
          if (process->action_data_1 != 0)
            return 0;
        }
        f32 dist = NuVecXZDistSqr((nuvec_s *)((u8 *)packet + 0x14c),
                                  &process->action_pos, 0);
        if (dist < ai_moveradius) {
          process->action_data_1 = 1;
          *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f728;
          AIMoveInstruction(packet, (nuvec_s *)((u8 *)use + 0x24), 0.0f,
                            &process->path_info, 7,
                            *(f32 *)((u8 *)packet + 0x184));
          GameObjectSetCanUse(obj, use, 1, 0, 1.0f);
        }
      }
    }
  } else {
    GameObjectSetCanUse(obj, 0, 1, 0, 1.0f);
  }
  return 0;
}
// GLOBAL: LEGOBATMAN 0x00ab0804
extern u32 LEGO_AIPATHCNX_UNK1000000;
i32 Ledge_AttachPoint(void *a, void *b, f32 *pos, f32 *dir, f32 *c, i32 *out,
                      i32 *d, i32 *e, i32 f);
i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);
i32 StartBigJump(struct GameObject_s *object, struct V3_5cfa30 *destination,
                 i32 mode, f32 height, f32 duration_scale, i32 animation,
                 i32 use_dest);
void GameObjectSetCanUse(GameObject_s *obj, void *user, u8 a, u8 b, f32 time);
f32 NuFdiv(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x0046ad50
i32 Action_UseLedge(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  nuvec_s pos;
  i32 snapto = 0;
  AILOCATOR_s *locator = 0;
  u8 *ledge;
  i32 out;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    process->action_data_4 = 1.25f;
    ledge = 0;
    process->action_data_5 = 0.25f;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0) {
        if (*((u8 *)obj + 0x1420) == 6)
          GameObjectSetCanUse(obj, 0, 0, 0, 0.0f);
        return 1;
      }
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        GIZMO_s *gizmo =
            GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, s + 5);
        if (gizmo != 0 && gizmo->object != 0) {
          ledge = (u8 *)(process->action_data_3 = gizmo->object);
        }
      } else if ((s = NuStrIStr(args[i], "locator=")) != 0) {
        locator = AIPathFindLocator(sys, s + 8);
      } else if ((s = NuStrIStr(args[i], "jump_time=")) != 0) {
        process->action_data_4 = AIParamToFloat(process, s + 10);
      } else if ((s = NuStrIStr(args[i], "height_factor=")) != 0) {
        process->action_data_5 = AIParamToFloat(process, s + 14);
      } else if (NuStrICmp(args[i], "snapto") == 0) {
        snapto = 1;
      }
    }
    if (ledge != 0) {
      if (snapto != 0) {
        pos = *(nuvec_s *)(ledge + 8);
        i32 hit = Ledge_AttachPoint(obj, WORLD, (f32 *)&pos, 0, 0, &out, 0, 0,
                                    (i32)ledge);
        if (hit != 0)
          Ledge_AttachTo((struct Unk5e1230Obj *)obj, hit, (nuvec_s *)&pos, out);
        GameObjectSetCanUse(obj, (void *)hit, 6, 0, 1.0f);
        return 1;
      }
      if (locator != 0) {
        process->path_info = *(AIPATHINFO *)((u8 *)locator + 0x20);
        process->action_pos = *(nuvec_s *)((u8 *)locator + 0x10);
      } else {
        process->action_pos = *(nuvec_s *)(ledge + 8);
        f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
        if (h != 2000000.0 && process->action_pos.y > h)
          process->action_pos.y = h;
        AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                         &process->action_pos, packet->path_info.path, 0xff);
      }
    }
  }
  u8 *use = (u8 *)process->action_data_3;
  if (use == 0)
    return 0;
  if ((*(u32 *)((u8 *)obj + 0x48c) & LEGO_AIPATHCNX_UNK1000000) == 0) {
    if (FreePlay != 0) {
      process->action_timer -= time;
      if (process->action_timer < 0.0f) {
        process->action_timer = 0.5f;
        *(u32 *)((u8 *)obj->p112c + 8) |= g_unk0095f73c;
      }
    }
  } else if (process->action_data_1 != 0) {
    if (*((u8 *)obj + 0x9db) != 0x1f || *((u8 *)obj + 0x9d9) != 1) {
      pos = *(nuvec_s *)((u8 *)obj + 0x80);
      i32 hit = Ledge_AttachPoint(obj, WORLD, (f32 *)&pos, 0, 0, &out, 0, 0,
                                  (i32)use);
      if (hit != 0)
        Ledge_AttachTo((struct Unk5e1230Obj *)obj, hit, (nuvec_s *)&pos, out);
      GameObjectSetCanUse(obj, (void *)hit, 6, 0, 1.0f);
      process->action_data_1 = 0;
    }
  } else if (*((u8 *)obj + 0x9db) == 0x5b &&
             *(u8 **)((u8 *)obj + 0x9bc) == use) {
    GameObjectSetCanUse(obj, use, 6, 0, 1.0f);
  } else {
    AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info,
                      1, 0.0f);
    f32 dist = NuVecXZDistSqr(&packet->terrain_origin, &process->action_pos, 0);
    if (dist < ai_moveradius) {
      pos = *(nuvec_s *)(use + 8);
      pos.y =
          pos.y - (*(f32 *)((u8 *)obj + 0x194) - *(f32 *)((u8 *)obj + 0x60));
      StartBigJump(obj, &pos, 0, process->action_data_5, 1.0f, 0, 0);
      if (*((u8 *)obj + 0x9db) == 0x1f) {
        process->action_data_1 = 1;
        *(u16 *)((u8 *)obj + 0x246) = obj->yaw58 = obj->facing_angle =
            *(u16 *)(use + 0x44) + 0x8000;
        f32 dd = NuVecDist(&process->action_pos, &pos, 0);
        if (process->action_data_4 > 0.0f) {
          f32 t = *(f32 *)(*(u8 **)(*(u8 **)((u8 *)obj + 0x54) + 0x24) + 0xb0) *
                  process->action_data_4;
          f32 sp = NuFdiv(dd, t);
          *(f32 *)((u8 *)obj + 0x998) = sp;
          if (sp < 0.5f)
            *(f32 *)((u8 *)obj + 0x998) = 0.5f;
        }
      }
    }
  }
  return 0;
}
extern f32 g_unk009ca98c;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void AISysGetPathPos2(AISYS_s *sys, nuvec_s *pos, AIPATHINFO *info,
                      nuvec_s *out, AIPATH_s *path, i32 a);

// FUNCTION: LEGOBATMAN 0x0046b400
i32 Action_PickUpItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                      AIPACKET_s *packet, char **args, int argc, int flags,
                      f32 time) {
  f32 maxrange = 0.0f;
  f32 best = 1e9f;
  i32 release_blowup = 0;
  i32 instant = 0;
  i32 nearest = 0;
  GIZMOBLOWUP_s *cands[4];
  nuvec_s d;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    i32 ncand = 0;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "item=");
      if (s != 0) {
        if (ncand < 4) {
          GIZMO_s *gizmo =
              GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, s + 5);
          if (gizmo != 0) {
            GIZMOBLOWUP_s *b = (GIZMOBLOWUP_s *)gizmo->object;
            if ((b->sa8 & 4) && !(b->flags & 1) && (b->flags & 0x4000) &&
                (b->flags & 0x800000) && !(b->flags & 0x20000000))
              cands[ncand++] = b;
          }
        }
      } else if ((s = NuStrIStr(args[i], "itemforce=")) != 0) {
        if (ncand < 4) {
          GIZMO_s *gizmo =
              GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, s + 10);
          if (gizmo != 0) {
            GIZMOBLOWUP_s *b = (GIZMOBLOWUP_s *)gizmo->object;
            b->sa8 |= 4;
            if ((b->sa8 & 4) && !(b->flags & 1) && (b->flags & 0x4000) &&
                (b->flags & 0x800000) && !(b->flags & 0x20000000))
              cands[ncand++] = b;
          }
        }
      } else if (NuStrIStr(args[i], "nearest") != 0) {
        nearest = 1;
      } else if (NuStrICmp(args[i], "instant") == 0) {
        instant = 1;
      } else if (NuStrICmp(args[i], "release_blowup") == 0) {
        release_blowup = 1;
      } else if ((s = NuStrIStr(args[i], "maxrange=")) != 0) {
        maxrange = AIParamToFloatEx(packet, process, s + 9);
      } else {
        packet->movement_instruction_parameter =
            AIParamToFloatEx(packet, process, args[i]);
      }
    }
    GIZMOBLOWUP_s *blowup = 0;
    if (nearest != 0) {
      if (maxrange > 0.0f)
        best = maxrange * maxrange;
      for (i32 i = 0; i < WorldInfo_CurrentlyActive()->gizmo_blowup_count;
           i++) {
        GIZMOBLOWUP_s *b =
            (GIZMOBLOWUP_s *)((u8 *)WORLD->gizmo_blowups + i * 0x12c);
        if ((b->flags & 0x800000) && b->type->b106 != -1) {
          f32 dist = NuVecXZDistSqr(&b->mid_position,
                                    (nuvec_s *)((u8 *)obj + 0x80), &d);
          if (dist < best) {
            best = dist;
            blowup = (GIZMOBLOWUP_s *)((u8 *)WORLD->gizmo_blowups + i * 0x12c);
          }
        }
      }
    } else {
      if (ncand != 0)
        blowup = cands[qrand() / (0xffff / ncand + 1)];
    }
    if (blowup != 0) {
      if (instant != 0) {
        SuperCarry_Start(obj, blowup, 1);
        return 1;
      }
      process->action_data_3 = blowup;
      process->action_pos = blowup->mid_position;
      f32 h = GameShadow(0, &process->action_pos, g_unk009ca98c, -1);
      if (h != 2000000.0 && process->action_pos.y < h)
        process->action_pos.y = h;
      AISysGetPathPos2(sys, &process->action_pos, &process->path_info,
                       &process->action_pos, packet->path_info.path, 0xff);
      packet->movement_instruction_parameter += blowup->fb4;
    }
  }
  GIZMOBLOWUP_s *use = (GIZMOBLOWUP_s *)process->action_data_3;
  if (use != 0 && !(use->flags & 1) && (use->flags & 0x4000) &&
      (use->flags & 0x800000) && !(use->flags & 0x20000000)) {
    AIMoveInstruction(packet, &process->action_pos, 0.0f, &process->path_info,
                      1, 0.0f);
    f32 dist = NuVecXZDistSqr(&packet->terrain_origin, &process->action_pos, 0);
    f32 r = packet->movement_instruction_parameter + ai_moveradius;
    if (dist < r * r) {
      SuperCarry_Start(obj, use, 0);
      if (release_blowup != 0) {
        if (*(i8 *)((u8 *)obj + 0x9db) == g_unk00960550 &&
            *((u8 *)obj + 0x9d9) == 0 && *(void **)((u8 *)obj + 0x9bc) == use)
          *(u32 *)((u8 *)obj + 0x9e4) |= 0x8000000;
      }
    } else {
      return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046ba60
i32 Action_ReleaseLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
    }
    if (obj != 0)
      *(void **)(obj->process290 + 0xa8) = 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046bb20
i32 Action_AssignLocatorInSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  i32 assignment = -1;
  GameObject_s *obj = 0;
  AILOCATOR_s *locator = 0;
  AILOCATORSET_s *locator_set = 0;
  char *s;
  i32 i;
  if (flags) {
    if (packet && packet->owner) {
      obj = packet->owner->obj;
      assignment = obj->b259;
    }
    for (i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "locator=mylocator") == 0) {
        if (obj)
          locator = *(AILOCATOR_s **)(obj->process290 + 0xa8);
      } else if ((s = NuStrIStr(args[i], "locator"))) {
        s = s + NuStrLen("locator") + 1;
        locator = AIPathFindLocator(sys, s);
      } else if ((s = NuStrIStr(args[i], "character"))) {
        s = s + NuStrLen("character") + 1;
        obj = GetNamedGameObjectInl(sys, s);
        assignment = obj->b259;
      } else if ((s = NuStrIStr(args[i], "set"))) {
        s = s + NuStrLen("set") + 1;
        locator_set = AIPathFindLocatorSet(sys, s);
      } else if (NuStrICmp(args[i], "reserve") == 0) {
        assignment = 0x80;
      } else if (NuStrICmp(args[i], "unreserve") == 0) {
        assignment = 0xff;
      }
    }
    if (locator_set && locator) {
      i32 count = locator_set->locator_count;
      for (i = 0; i < count; i++) {
        if (&((AssignLocatorAISys_s *)sys)
                 ->locators[locator_set->locator_entries[i]] == locator)
          break;
      }
      locator_set->assigned[i] = assignment;
    }
  }
  return 1;
}

void AlertSurroundingCreatures(GameObject_s *obj, nuvec_s *pos, i32 a);

// GLOBAL: LEGOBATMAN 0x00ad695c
extern APIOBJECT_s *(*GetNamedAPIObjectFn)(AISYS_s *sys, char *name);
struct Unk6af250Obj;
struct Unk6af250Arg;
void AILocatorSet_CheckLocatorsStillAssigned(Unk6af250Obj *obj,
                                             Unk6af250Arg *arg);

// FUNCTION: LEGOBATMAN 0x0044cfb0
// object arrives in edi (register convention: static with a same-TU caller)
static void GizActionNextLocator(APIOBJECT_s *object, AISYS_s *sys,
                                 AILOCATORSET_s *set, i32 looping,
                                 i32 finish_at_end, i32 ignore_assigned) {
  i32 passed_start = 0;
  i32 current;
  i32 direction;
  i32 candidate;
  AILOCATOR_s *locator;
#define locators (((AssignLocatorAISys_s *)sys)->locators)
  if (set == NULL || set->locator_count <= 1 || object == NULL)
    return;
  if (ignore_assigned != 0)
    AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)sys,
                                            (Unk6af250Arg *)set);
  locator = ((AIPACKET_s *)object->ai)->process.locator;
  direction = (object->flags & 0x100000) == 0 ? 1 : -1;
  current = set->locator_count;
  if (locator != NULL) {
    i32 index;
    for (index = 0; index < set->locator_count; ++index) {
      if (&locators[set->locator_entries[index]] == locator) {
        set->assigned[index] = 0xff;
        current = index;
        break;
      }
    }
  }
  if (current == set->locator_count)
    current = qrand() / (0xffff / set->locator_count + 1);
  candidate = current;
  for (;;) {
    i32 count = set->locator_count;
    candidate += direction;
    if (candidate >= count) {
      if (finish_at_end != 0) {
        ((AIPACKET_s *)object->ai)->process.locator = NULL;
        return;
      }
      if (looping != 0) {
        candidate = 0;
      } else {
        direction = -1;
        object->flags |= 0x100000;
        candidate = count - 2;
      }
    } else if (candidate < 0) {
      if (looping != 0) {
        candidate = count - 1;
      } else {
        object->flags &= ~0x100000;
        candidate = 1;
        direction = 1;
      }
    }
    if (candidate == current) {
      if (looping != 0 || ++passed_start > 1)
        break;
    } else if (ignore_assigned == 0 || set->assigned[candidate] == 0xff) {
      break;
    }
  }
  ((AIPACKET_s *)object->ai)->process.locator =
      &locators[set->locator_entries[candidate]];
  set->assigned[candidate] = object->object_id;
#undef locators
}
void AILocatorSet_AssignNearestLocator(AISYS_s *sys, AILOCATORSET_s *set,
                                       GameObject_s *target, f32 max_range,
                                       nuvec_s *reference_position,
                                       nuvec_s *second_position,
                                       f32 off_screen_radius,
                                       i32 ignore_assigned);
void AILocatorSet_AssignFurthestLocator(AISYS_s *sys, AILOCATORSET_s *set,
                                        GameObject_s *target, f32 max_range,
                                        nuvec_s *reference_position,
                                        nuvec_s *second_position,
                                        f32 off_screen_radius,
                                        i32 ignore_assigned);
void AILocatorSet_AssignRandomLocator(AISYS_s *sys, AILOCATORSET_s *set,
                                      GameObject_s *target, f32 max_range,
                                      nuvec_s *reference_position,
                                      f32 off_screen_radius,
                                      i32 ignore_assigned);

// FUNCTION: LEGOBATMAN 0x0046bdd0
i32 Action_GetLocatorFromSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 unused6) {
  APIOBJECT_s *named;
  AILOCATORSET_s *locator_set;
  i32 ignore_assigned;
  i32 next;
  char *set_name;
  i32 use_player;
  i32 use_opponent;
  i32 use_second_player;
  i32 first;
  i32 looping;
  i32 finish_at_end;
  i32 random;
  i32 furthest;
  f32 max_range;
  f32 off_screen_radius;
  i32 index;
  GameObject_s *target;
  nuvec_s *reference_position;
  nuvec_s *second_position;
  GameObject_s *object;
  max_range = 0.0f;
  off_screen_radius = 0.0f;
  object = NULL;
  random = 0;
  next = 0;
  use_player = 0;
  use_opponent = 0;
  furthest = 0;
  use_second_player = 0;
  looping = 0;
  finish_at_end = 0;
  ignore_assigned = -1;
  first = 0;
  set_name = NULL;
  second_position = NULL;
  if (first_time == 0)
    return 1;

  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    object = packet->owner->obj;
  locator_set = process->locator_set;

  for (index = 0; index < param_count; ++index) {
    char *value = NuStrIStr(params[index], "character=");
    if (value != NULL) {
      object = GetNamedAPIObjectFn != NULL &&
                       (named = GetNamedAPIObjectFn(sys, value + 10)) != NULL
                   ? named->obj
                   : NULL;
      continue;
    }
    value = NuStrIStr(params[index], "max_range=");
    if (value != NULL) {
      max_range = AIParamToFloat(process, value + 10);
      continue;
    }
    value = NuStrIStr(params[index], "max_player_range=");
    if (value != NULL) {
      max_range = AIParamToFloat(process, value + 17);
      use_player = 1;
      continue;
    }
    value = NuStrIStr(params[index], "max_opponent_range=");
    if (value != NULL) {
      max_range = AIParamToFloat(process, value + 19);
      use_opponent = 1;
      continue;
    }
    value = NuStrIStr(params[index], "off_screen_radius=");
    if (value != NULL) {
      off_screen_radius = AIParamToFloat(process, value + 18);
      continue;
    }
    value = NuStrIStr(params[index], "name=");
    if (value != NULL) {
      set_name = value + 5;
      continue;
    }

    if (NuStrICmp(params[index], "random") == 0) {
      random = 1;
    } else if (NuStrICmp(params[index], "next") == 0) {
      next = 1;
    } else if (NuStrICmp(params[index], "first") == 0) {
      first = 1;
    } else if (NuStrICmp(params[index], "looping") == 0) {
      looping = 1;
    } else if (NuStrICmp(params[index], "finish_at_end") == 0) {
      finish_at_end = 1;
    } else if (NuStrICmp(params[index], "ignore_assigned=TRUE") == 0) {
      ignore_assigned = 1;
    } else if (NuStrICmp(params[index], "ignore_assigned=FALSE") == 0) {
      ignore_assigned = 0;
    } else if (NuStrICmp(params[index], "furthest_from_opponent") == 0) {
      use_opponent = 1;
      furthest = 1;
    } else if (NuStrICmp(params[index], "furthest_from_either_player") == 0) {
      furthest = 1;
      use_player = use_second_player = 1;
    } else if (NuStrICmp(params[index], "nearest_either_player") == 0) {
      use_player = use_second_player = 1;
    }
  }

  if (ignore_assigned == -1) {
    if (next)
      ignore_assigned = 0;
    else
      ignore_assigned = 1;
  }
  if (object == NULL)
    return 1;
  if (set_name != NULL)
    locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, set_name);
  if (locator_set == NULL)
    return 1;

  target = object;
  if (use_player) {
    reference_position = &player->position;
  } else if (use_opponent &&
             ((AIPACKET_s *)object->process290)->opponent != NULL) {
    reference_position =
        &((AIPACKET_s *)object->process290)->opponent->position;
  } else {
    reference_position = &target->position;
  }
  if (use_second_player && player2 != NULL)
    second_position = &player2->position;

  if (first) {
    if (locator_set->locator_count != 0) {
      ((AIPACKET_s *)((APIOBJECT_s *)object)->ai)->process.locator =
          &((AssignLocatorAISys_s *)sys)
               ->locators[locator_set->locator_entries[0]];
      locator_set->assigned[0] = target->b259;
    }
    return 1;
  }

  if (next) {
    GizActionNextLocator((APIOBJECT_s *)object, sys, locator_set, looping,
                         finish_at_end, ignore_assigned);
  } else {
    if (random) {
      AILocatorSet_AssignRandomLocator(sys, locator_set, target, max_range,
                                       reference_position, off_screen_radius,
                                       ignore_assigned);
    } else if (furthest) {
      AILocatorSet_AssignFurthestLocator(sys, locator_set, target, max_range,
                                         reference_position, second_position,
                                         off_screen_radius, ignore_assigned);
    } else {
      AILocatorSet_AssignNearestLocator(sys, locator_set, target, max_range,
                                        reference_position, second_position,
                                        off_screen_radius, ignore_assigned);
    }
  }
  return 1;
}

// AILOCATOR view for Action_ProbeDroid.
struct Unk0046c380Locator {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x20 - 0x1c];
  AIPATHINFO path_info; // 0x20
};

// GLOBAL: LEGOBATMAN 0x00936040
extern f32 g_unk00936040;

struct CABLE_s {
  GameObject_s *source; // 0x00
  GameObject_s *target; // 0x04
};

CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx,
                     u8 flags);

// FUNCTION: LEGOBATMAN 0x0046c380
static i32 Action_ProbeDroid(AISYS_s *sys, AISCRIPTPROCESS_s *processor,
                             AIPACKET_s *packet, char **params, i32 param_count,
                             i32 first_time, f32 delta) {
  GameObject_s *object;
  GameObject_s *bomb;
  GameObject_s *towing_player;
  nuvec_s difference;
  f32 distance;
  char *engage_params[3];
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL) {
    return 1;
  }
  object = packet->owner->obj;
  if (player->cable157c != NULL && player->cable157c->target != NULL &&
      (player->cable157c->target->p54->p24->flags144 & 8)) {
    bomb = player->cable157c->target;
    towing_player = player;
  } else if (player2 != NULL && player2->cable157c != NULL &&
             player2->cable157c->target != NULL &&
             (player2->cable157c->target->p54->p24->flags144 & 8)) {
    bomb = player2->cable157c->target;
    towing_player = player2;
  } else {
    bomb = NULL;
    towing_player = NULL;
  }
  if (bomb != NULL && towing_player != NULL) {
    if (object->cable157c != NULL && object->cable157c->target != bomb) {
      object->cable157c->source = NULL;
      object->cable157c = NULL;
    }
    if (object->cable157c == NULL) {
      distance = NuVecXZDistSqr(&object->v80, &bomb->v80, &difference);
      if (distance < (f64)g_unk00936040 * g_unk00936040 * 0.5) {
        object->cable157c = CreateCable(object, bomb, 1, 0);
      }
    }
    if (object->cable157c != NULL) {
      Unk0046c380Locator *locator =
          *(Unk0046c380Locator **)((u8 *)object + 0x338);
      if (locator != NULL) {
        AIMoveInstruction(packet, &locator->pos, 0.0f, &locator->path_info, 1,
                          0.0f);
      } else {
        AIPACKET_s *towing_packet = (AIPACKET_s *)towing_player->process290;
        AIMoveInstruction(packet, &towing_packet->last_path_position,
                          towing_packet->mover_height,
                          (AIPATHINFO *)&towing_packet->path_info.path, 2,
                          99.0f);
      }
    } else {
      AIPACKET_s *bomb_packet = (AIPACKET_s *)bomb->process290;
      AIMoveInstruction(packet, &bomb_packet->last_path_position,
                        bomb_packet->mover_height,
                        (AIPATHINFO *)&bomb_packet->path_info.path, 1, 0.0f);
    }
  } else {
    if (object->cable157c != NULL) {
      object->cable157c->source = NULL;
      object->cable157c = NULL;
    }
    AIMoveInstruction(packet, NULL, 0.0f, NULL, 4,
                      packet->movement_instruction_parameter);
  }
  engage_params[0] = "goalrange 10";
  engage_params[1] = "firerange 15";
  engage_params[2] = "fireinterval 1.5";
  Action_EngageOpponent(sys, processor, packet, engage_params, 3, first_time,
                        delta);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046c630
static i32 Action_AlertCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  GameObject_s *obj = NULL;
  if (flags != 0) {
    i32 i;
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      obj = packet->owner->obj;
    for (i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "character=");
      if (value != NULL)
        obj = GetNamedGameObjectInl(sys, value + 10);
    }
    if (obj != NULL)
      AlertSurroundingCreatures(obj, &obj->v80, 1);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046c700
static i32 Action_SetLastAttacker(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  GameObject_s *attacker = NULL;
  GameObject_s *victim = NULL;
  i32 i = 0;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      victim = packet->owner->obj;
    for (; i < argc; i++) {
      char *value = NuStrIStr(args[i], "victim=");
      if (value != NULL) {
        victim = GetNamedGameObjectInl(sys, value + 7);
      } else if (NuStrICmp(args[i], "attacker=opponent") == 0) {
        if (packet != NULL && packet->opponent != NULL)
          attacker = packet->opponent->obj;
      } else if ((value = NuStrIStr(args[i], "attacker=")) != NULL) {
        attacker = GetNamedGameObjectInl(sys, value + 9);
      } else if (NuStrICmp(args[i], "attacker=player") == 0) {
        attacker = (*(APIOBJECT_s **)((u8 *)sys + 0x1698))->obj;
      }
    }
    if (victim != NULL && attacker != NULL)
      victim->last_attacker = attacker;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046c880
static i32 Action_LinkTurretToController(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  GIZTURRET_s *turret = NULL;
  GameObject_s *controller = NULL;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "turret=");
      if (value != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                                         turret_gizmotype_id, value + 7);
        if (gizmo != NULL && gizmo->object != NULL)
          turret = (GIZTURRET_s *)gizmo->object;
      } else if ((value = NuStrIStr(args[i], "controller=")) != NULL) {
        controller = GetNamedGameObjectInl(sys, value + 11);
      }
    }
    if (turret != NULL)
      turret->controller = controller;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046c990
static i32 Action_TakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  i32 release = 0;
  GameObject_s *obj = NULL;
  GameObject_s *target = NULL;
  if (flags == 0)
    return 1;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    obj = packet->owner->obj;
    target = obj->takeover_target;
  }
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character=");
    if (value != NULL) {
      obj = GetNamedGameObjectInl(sys, value + 10);
    } else if ((value = NuStrIStr(args[i], "player=")) != NULL) {
      i32 n = (i32)AIParamToFloat(process, value + 7) - 1;
      if ((u32)n <= 1)
        obj = Player[n];
    } else if ((value = NuStrIStr(args[i], "target=")) != NULL) {
      target = GetNamedGameObjectInl(sys, value + 7);
    } else if (NuStrIStr(args[i], "last") != NULL) {
      target = obj->last_takeover;
    } else if (NuStrIStr(args[i], "Opponent") != NULL) {
      if (packet->opponent != NULL)
        target = packet->opponent->obj;
    } else if (NuStrIStr(args[i], "release") != NULL) {
      release = 1;
    }
  }
  if (obj != NULL) {
    if (target != NULL && !release) {
      if ((target->p54->model_flags & 0x40000000) &&
          (target->b9db == 0x17 || target->b9db == 0x3e))
        return 0;
      if (target->p1158 == NULL && (target->p54->p24->flags13c & 0x40) &&
          !(obj->p54->model_flags & 0x10)) {
        if (!(target->flags1fc & 0x1000))
          return 0;
        TakeOverGameObject(obj, target, 1, 0);
        return 1;
      }
    } else if (release) {
      ReleaseTakeOver(obj, 0);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046cc10
static i32 Action_ReleaseTakeOver(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
    }
    if (obj != 0 && obj->p1158 != 0)
      ReleaseTakeOver(obj, 0);
  }
  return 1;
}

void RegisterTakeOverObject(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x0046cce0
static i32 Action_RegisterTakeOverObject(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  GameObject_s *obj = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0)
      obj = GetNamedGameObjectInl(sys, s + 10);
  }
  if (obj != 0)
    RegisterTakeOverObject(obj);
  return 1;
}

void AddGameMsgCount(nuvec_s *pos, i32 count, i32 total, u8 red, u8 green,
                     u8 blue, f32 scale);

// FUNCTION: LEGOBATMAN 0x0046cd90
static i32 Action_AddGameMsgCount(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  i32 count = 0;
  i32 total = 0;
  u8 red = 0;
  u8 green = 0;
  u8 blue = 0;
  nuvec_s *pos = 0;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp("mypos", args[i]) == 0 && obj != 0) {
        pos = &obj->v80;
      } else if ((s = NuStrIStr(args[i], "total=")) != 0) {
        total = (i32)AIParamToFloat(process, s + 6);
      } else if ((s = NuStrIStr(args[i], "count=")) != 0) {
        count = (i32)AIParamToFloat(process, s + 6);
      } else if ((s = NuStrIStr(args[i], "messageval=")) != 0) {
        GIZAIMESSAGE_s *msg = CheckGizAIMessage(gizaimessagesys, s + 11, 0);
        if (msg != 0)
          count = (i32)msg->value;
      } else if ((s = NuStrIStr(args[i], "Red=")) != 0) {
        red = (u8)AIParamToFloat(process, s + 4);
      } else if ((s = NuStrIStr(args[i], "Green=")) != 0) {
        green = (u8)AIParamToFloat(process, s + 6);
      } else if ((s = NuStrIStr(args[i], "Blue=")) != 0) {
        blue = (u8)AIParamToFloat(process, s + 5);
      }
    }
    if (count != 0 && count <= total)
      AddGameMsgCount(pos, count, total, red, green, blue, 0.75f);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d090
static i32 Action_CanBeCarried(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          enabled = 0;
        } else {
          char *value = NuStrIStr(args[i], "character=");
          if (value != NULL)
            obj = GetNamedGameObjectInl(sys, value + 10);
        }
      }
    }
    if (obj != NULL) {
      if (obj->b9db == 0x3c || obj->p1158 != NULL)
        Player_ClearContext(obj, 1);
      obj->can_be_carried = enabled;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d1b0
static i32 Action_CanBeTargettedByCable(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  GameObject_s *obj = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          enabled = 0;
        } else {
          char *value = NuStrIStr(args[i], "character=");
          if (value != NULL)
            obj = GetNamedGameObjectInl(sys, value + 10);
        }
      }
    }
    if (obj != NULL)
      obj->can_be_targetted_by_cable = enabled;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d2b0
static i32 Action_IgnoreLastSafePathPos(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  GameObject_s *obj = NULL;
  i32 ignore = 1;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          ignore = 0;
        } else {
          char *value = NuStrIStr(args[i], "character=");
          if (value != NULL)
            obj = GetNamedGameObjectInl(sys, value + 10);
        }
      }
    }
    if (obj != NULL) {
      if (obj->b9db == 0x3c || obj->p1158 != NULL)
        Player_ClearContext(obj, 1);
      obj->ignore_last_safe_path_pos = ignore;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d3d0
static i32 Action_AwkwardShapeOverride(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0) {
      if (obj->b9db == 0x3c || obj->p1158 != 0)
        Player_ClearContext(obj, 1);
      obj->awkward_shape_override = on;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d4f0
static i32 Action_IgnoreSlideTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0)
      obj->ignore_slide_terrain = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d5f0
static i32 Action_SplineFollowTerrain(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "FALSE") == 0) {
          on = 0;
        } else {
          char *s = NuStrIStr(args[i], "character=");
          if (s != 0)
            obj = GetNamedGameObjectInl(sys, s + 10);
        }
      }
    }
    if (obj != 0)
      obj->spline_follow_terrain = on;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d6f0
static i32 Action_AddMiscPickups(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 value = 0;
  i32 torpedo = 0;
  APIOBJECT_s *api;
  char *s;
  i32 i;
  if (!flags)
    return 1;
  if (packet && packet->owner && packet->owner->obj)
    obj = packet->owner->obj;
  for (i = 0; i < argc; i++) {
    if ((s = NuStrIStr(args[i], "character="))) {
      if (GetNamedAPIObjectFn && (api = GetNamedAPIObjectFn(sys, s + 10)))
        obj = api->obj;
      else
        obj = 0;
    } else if ((s = NuStrIStr(args[i], "value="))) {
      value = (i32)AIParamToFloat(process, s + 6);
    } else if ((s = NuStrIStr(args[i], "torpedo="))) {
      torpedo = (i32)AIParamToFloat(process, s + 8);
    }
  }
  if (obj && &obj->v80 && (value || torpedo))
    AddMiscPickups(&obj->v80, -1, value, torpedo, 1);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046d870
static i32 Action_SetLayer(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  u32 set_layers = 0;
  u32 clear_layers = 0;
  u32 remove_layers = 0;
  u32 clear_remove_layers = 0;
  GameObject_s *obj = 0;
  char *s;
  i32 layer;
  i32 i;
  if (flags) {
    if (packet && packet->owner && packet->owner->obj)
      obj = packet->owner->obj;
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "character="))) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else if ((s = NuStrIStr(args[i], "set_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 10);
        if ((u32)(layer - 1) <= 31)
          set_layers |= 1 << (layer - 1);
      } else if ((s = NuStrIStr(args[i], "remove_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 13);
        if ((u32)(layer - 1) <= 31)
          remove_layers |= 1 << (layer - 1);
      }
      if ((s = NuStrIStr(args[i], "clear_remove_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 19);
        if ((u32)(layer - 1) <= 31)
          clear_remove_layers |= 1 << (layer - 1);
      } else if ((s = NuStrIStr(args[i], "clear_layer="))) {
        layer = (i32)AIParamToFloat(process, s + 12);
        if ((u32)(layer - 1) <= 31)
          clear_layers |= 1 << (layer - 1);
      }
    }
    if (obj) {
      u32 *layers = (u32 *)((u8 *)obj + 0x1588);
      layers[0] = (layers[0] | set_layers) & ~clear_layers;
      layers[1] = (layers[1] | remove_layers) & ~clear_remove_layers;
    }
  }
  return 1;
}

i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);
TECHNO_s *Technos_FindControllingTechno(GameObject_s *object);

// GLOBAL: LEGOBATMAN 0x009cb0b4
extern i32 lightning_type;
// GLOBAL: LEGOBATMAN 0x00942de8
extern f32 lightning_sizew[2];
// GLOBAL: LEGOBATMAN 0x00942df0
extern f32 lightning_sizel[2];
// GLOBAL: LEGOBATMAN 0x00942df8
extern f32 lightning_sizewab[2];
// GLOBAL: LEGOBATMAN 0x00942e00
extern f32 lightning_endw[2];
// GLOBAL: LEGOBATMAN 0x00942e08
extern i32 lightning_col[2];

void ForceLightning_Origin(GameObject_s *obj, nuvec_s *primary,
                           nuvec_s *secondary);
void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos,
                nuvec_s *dir, i32 col, f32 endw, f32 len);
void PlaySfx(char *name, nuvec_s *pos);
void FastWeaponOut(GameObject_s *obj, i32 force_sound);

// FUNCTION: LEGOBATMAN 0x0046dac0
static i32 Action_CreateRider(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **params,
                              i32 param_count, i32 first_time, f32 dt) {
  nuvec_s pos;
  i32 type = -1;
  i32 takeover_type = -1;
  GameObject_s *obj = NULL;
  char *script = "default";
  char *takeover_script = "default";
  i32 set = 0;
  i32 keep = 0;
  AILOCATOR_s *locator = NULL;
  AILOCATOR_s *locator_after = NULL;
  u16 angle = 0;
  pos.x = 0.0f;
  pos.y = 0.0f;
  pos.z = 0.0f;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    obj = packet->owner->obj;
  if (first_time) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if ((value = NuStrIStr(params[i], "setlocator_afterspawn")) != NULL) {
        locator_after = AIPathFindLocator(sys, value + 22);
      } else if ((value = NuStrIStr(params[i], "locator")) != NULL) {
        locator = AIPathFindLocator(sys, value + 8);
      } else if (NuStrIStr(params[i], "keepLastTakeOver") != NULL) {
        keep = 1;
      } else if ((value = NuStrIStr(params[i], "TakeOverType")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          takeover_type = g_unk00ad68ec(value + 13);
          if (takeover_type != 0xff)
            takeover_type = g_unk00ad68fc(takeover_type);
        }
      } else if ((value = NuStrIStr(params[i], "TakeOverScript")) != NULL) {
        takeover_script = value + 15;
      } else if ((value = NuStrIStr(params[i], "type")) != NULL) {
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          type = g_unk00ad68ec(value + 5);
          if (type != 0xff)
            type = g_unk00ad68fc(type);
        }
      } else if ((value = NuStrIStr(params[i], "script")) != NULL) {
        script = value + 7;
      } else if ((value = NuStrIStr(params[i], "addtoset")) != NULL) {
        set = (i32)AIParamToFloat(process, value + 9);
      }
    }
  }
  if (locator != NULL) {
    pos = *(nuvec_s *)((u8 *)locator + 0x10);
    angle = *(u16 *)((u8 *)locator + 0x1c);
  } else {
    if (packet != NULL && packet->owner != NULL)
      pos = packet->owner->position;
  }
  if (takeover_type != -1) {
    obj = AddDynamicCreature(takeover_type, &pos, angle, takeover_script, NULL,
                             NULL, 0, NULL, NULL, 0, 0, NULL);
    if (obj != NULL) {
      if (locator_after != NULL)
        ((AIPACKET_s *)obj->process290)->process.locator = locator_after;
      else if (locator != NULL)
        ((AIPACKET_s *)obj->process290)->process.locator = locator;
    }
  }
  if (type != 0xff && obj != NULL && obj->p1158 == NULL) {
    GameObject_s *rider = AddDynamicCreature(type, &obj->v80, 0, script, NULL,
                                             NULL, 0, NULL, NULL, 0, set, NULL);
    if (rider != NULL) {
      if (locator_after != NULL)
        ((AIPACKET_s *)rider->process290)->process.locator = locator_after;
      else if (locator != NULL)
        ((AIPACKET_s *)rider->process290)->process.locator = locator;
      if (keep == 1)
        rider->flags1580 |= 8;
      TakeOverGameObject(rider, obj, 0, 1);
    }
  }
  return 1;
}

void FUN_004bd190(struct JumpLinkA *a, struct JumpLinkB *b, u16 i, i16 j);
i32 NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x0046dee0
static i32 Action_CreateCoupled(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  nuvec_s pos;
  f32 scale;
  char *main_script;
  char *trailer_script;
  GameObject_s *obj;
  GameObject_s *trailer;
  u32 main_type;
  u32 trailer_type;
  i32 join_locator;
  i32 couple_point;
  i32 dont_rotate;
  i32 set_on_surface;
  AILOCATORSET_s *locator_set;
  AILOCATOR_s *locator;
  i32 creature_set;
  i32 i;
  char *s;
  pos.x = 0.0f;
  pos.y = 0.0f;
  pos.z = 0.0f;
  scale = (-1.0f);
  obj = 0;
  main_script = "default";
  trailer_script = "default";
  trailer = 0;
  creature_set = 0;
  main_type = 0xffffffff;
  trailer_type = 0xffffffff;
  join_locator = -1;
  couple_point = -1;
  dont_rotate = 0;
  set_on_surface = 1;
  locator_set = 0;
  locator = 0;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (flags != 0 && (i = 0, 0 < argc)) {
    do {
      if ((s = NuStrIStr(args[i], "mainbody")) != 0) {
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          main_type = g_unk00ad68ec(s + 9);
          if (main_type != 0xff)
            main_type = g_unk00ad68fc(main_type);
        }
      } else if ((s = NuStrIStr(args[i], "MBScript")) != 0) {
        main_script = s + 9;
      } else if ((s = NuStrIStr(args[i], "join_locator")) != 0) {
        s += NuStrLen("join_locator") + 1;
        join_locator = NuAToI(s);
      } else if ((s = NuStrIStr(args[i], "trailer")) != 0) {
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          trailer_type = g_unk00ad68ec(s + 8);
          if (trailer_type != 0xff)
            trailer_type = g_unk00ad68fc(trailer_type);
        }
      } else if ((s = NuStrIStr(args[i], "TScript")) != 0) {
        trailer_script = s + 8;
      } else if ((s = NuStrIStr(args[i], "couple_point")) != 0) {
        s += NuStrLen("couple_point") + 1;
        couple_point = NuAToI(s);
      } else if ((s = NuStrIStr(args[i], "addtoset")) != 0) {
        creature_set = (i32)AIParamToFloat(process, s + 9);
      } else if ((s = NuStrIStr(args[i], "locator=")) != 0) {
        locator = AIPathFindLocator(sys, s + 8);
      } else if ((s = NuStrIStr(args[i], "locator_set=")) != 0) {
        locator_set = AIPathFindLocatorSet(sys, s + 12);
      } else if ((s = NuStrIStr(args[i], "scale")) != 0) {
        scale = AIParamToFloat(process, s + 6);
      } else if (NuStrIStr(args[i], "dont_rotate_coupled") != 0) {
        dont_rotate = 1;
      } else if (NuStrICmp("dont_set_on_surface", args[i]) == 0) {
        set_on_surface = 0;
      }
      i++;
    } while (i < argc);
    if (locator_set != 0) {
      AILOCATOR_s *first = 0;
      if (locator_set->locator_count != 0)
        first = (AILOCATOR_s *)((u8 *)((AssignLocatorAISys_s *)sys)->locators +
                                *locator_set->locator_entries * 0x44);
      process->locator_set = locator_set;
      if (first != 0)
        pos = *(nuvec_s *)((u8 *)first + 0x10);
    } else {
      if (locator == 0)
        goto owner_pos;
      pos = *(nuvec_s *)((u8 *)locator + 0x10);
    }
  } else {
  owner_pos:
    if (packet != 0 && packet->owner != 0)
      pos = packet->owner->position;
  }
  if (main_type != 0xffffffff &&
      (obj = AddDynamicCreature(main_type, &pos, 0, main_script, 0, 0,
                                set_on_surface, 0, 0, 0, 0, 0)) != 0 &&
      locator_set != 0)
    *(void **)((u8 *)obj + 0x33c) = locator_set;
  if (trailer_type != 0xff && obj != 0 && *(i32 *)((u8 *)obj + 0x1160) == 0 &&
      (trailer =
           AddDynamicCreature(trailer_type, &obj->v80, 0, trailer_script, 0, 0,
                              set_on_surface, 0, 0, 0, creature_set, 0)) != 0 &&
      locator_set != 0)
    *(void **)((u8 *)trailer + 0x33c) = locator_set;
  if (scale != (-1.0f)) {
    if (obj == 0)
      goto done;
    if (trailer != 0) {
      *(f32 *)((u8 *)obj + 0x152c) = scale;
      *(f32 *)((u8 *)obj + 0x1560) = scale;
      *(f32 *)((u8 *)obj + 0xa8) =
          *(f32 *)(*(u8 **)((u8 *)obj + 0x54) + 0x3c) * scale;
      *(f32 *)((u8 *)trailer + 0x152c) = scale;
      *(f32 *)((u8 *)trailer + 0x1560) = scale;
      *(f32 *)((u8 *)trailer + 0xa8) =
          scale * *(f32 *)(*(u8 **)((u8 *)trailer + 0x54) + 0x3c);
    }
  }
  if (obj != 0 && trailer != 0 && join_locator != -1) {
    if (couple_point > -1)
      FUN_004bd190((struct JumpLinkA *)obj, (struct JumpLinkB *)trailer,
                   join_locator, couple_point);
    else
      FUN_004bd190((struct JumpLinkA *)obj, (struct JumpLinkB *)trailer,
                   join_locator, -1);
  }
done:
  if (dont_rotate)
    *(u32 *)((u8 *)trailer + 0x1310) |= 0x10000000;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046e4e0
static i32 Action_ThrowDetonator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **params,
                                 i32 param_count, i32 first_time, f32 dt) {
  BlowupTarget_s *blowup = NULL;
  i32 explode = 0;
  i32 targettable = 1;
  GameObject_s *opponent = NULL;
  GameObject_s *obj;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (first_time) {
    for (i32 i = 0; i < param_count; i++) {
      char *value;
      if (NuStrIStr(params[i], "opponent=last_attacker") != NULL) {
        opponent = obj->last_attacker;
      } else if (NuStrIStr(params[i], "opponent=opponent") != NULL) {
        if (((AIPACKET_s *)obj->process290)->opponent != NULL)
          opponent = ((AIPACKET_s *)obj->process290)->opponent->obj;
      } else if ((value = NuStrIStr(params[i], "opponent=")) != NULL) {
        opponent = GetNamedGameObject(sys, value + 9);
      } else if ((value = NuStrIStr(params[i], "blowup=")) != NULL) {
        GIZMO_s *gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                                         blowup_gizmotype_id, value + 7);
        if (gizmo != NULL)
          blowup = (BlowupTarget_s *)gizmo->object;
      } else if (NuStrICmp(params[i], "explode_on_impact") == 0) {
        explode = 1;
      } else if (NuStrICmp(params[i], "targettable=FALSE") == 0) {
        targettable = 0;
      }
    }
  }
  obj->b9db = 0x2e;
  memset(&obj->force_target, 0, 0x10);
  if (opponent != NULL)
    obj->force_target = opponent;
  else if (blowup != NULL)
    obj->blowup_target = blowup;
  obj->b9e1 = 0;
  if (targettable)
    obj->b9e1 = 1;
  if (explode)
    obj->b9e1 |= 2;
  if (obj->b9db == 6) {
    FastWeaponIn(obj, 0);
    obj->s9d0 = 0x65;
  } else if (obj->b9db == 7) {
    FastWeaponOut(obj, 0);
    obj->s9d0 = 0x6e;
  } else if (obj->b131c == 1) {
    obj->s9d0 = 0x6f;
  } else if (obj->flags130c & 0x80000) {
    obj->s9d0 = 0x6e;
  } else {
    obj->s9d0 = 0x65;
  }
  if (((void **)obj->p50->p0c)[obj->s9d0] == NULL)
    obj->s9d0 = 0x65;
  obj->flags9e4 &= ~0x40;
  if (((void **)obj->p50->p0c)[obj->s9d0] != NULL)
    obj->f98c = AnimDuration(obj->character_id, obj->s9d0, 0.0f, 0.0f, 1);
  else
    obj->f98c = 1.0f;
  return 1;
}

void UnkSetClampedF32B(f32 dist);

// FUNCTION: LEGOBATMAN 0x0046e840
static i32 Action_UseTimeBasedUpdate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  i32 enabled = 0;
  if (packet != NULL && packet->owner != NULL) {
    GameObject_s *obj = packet->owner->obj;
    if (flags) {
      i32 i;
      for (i = 0; i < argc; i++) {
        if (NuStrICmp(args[i], "TRUE") == 0)
          enabled = 1;
        else if (NuStrICmp(args[i], "FALSE") == 0)
          enabled = 0;
      }
    }
    obj->no_time_based_update = enabled == 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046e900
static i32 Action_WalkBackwards(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet == NULL)
    return 1;
  if (flags != 0) {
    packet->movement_instruction_parameter = 1.0f;
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn == 0 ||
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) == 0)
        packet->movement_instruction_parameter =
            AIParamToFloatEx(packet, process, args[i]);
    }
  }
  if (packet->opponent != NULL && packet->opponent->ai != NULL) {
    GameObject_s *owner = packet->owner->obj;
#define OPPONENT ((u8 *)packet->opponent->ai) // the opponent's AIPACKET_s
    AIMoveInstruction(packet, (nuvec_s *)(OPPONENT + 0x174),
                      *(f32 *)(OPPONENT + 0x120),
                      (AIPATHINFO *)(OPPONENT + 0x158), 2,
                      packet->movement_instruction_parameter);
#undef OPPONENT
    *(u32 *)((u8 *)owner + 0x1410) |= 0x80000;
    owner->goal_speed_mode = 1; // WALK
  }
  return 0;
}

struct GIZFLOW_s;
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow,
                       WORLDINFO_s *world);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default,
                       i32 search_level, i32 search_global);
struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// FUNCTION: LEGOBATMAN 0x0046ea00
static i32 Action_AddScriptProcessor(AISYS_s *system,
                                     AISCRIPTPROCESS_s *processor,
                                     AIPACKET_s *packet, char **params,
                                     i32 count, i32 first_time, f32 elapsed) {
  i32 set = 0;
  char *script_name = NULL;
  char *name = NULL;
  AILOCATORSET_s *locator_set = NULL;
  AILOCATOR_s *locator = NULL;
  AIAREA_s *area = NULL;
  struct nugspline_s *spline = NULL;
  i32 override_count = 0;
  char override_names[4][32];
  f32 override_values[4];
  i32 index;
  i32 slot;
  char *value;
  char *separator;
  AISCRIPTPROCESS_s *created;
  if (first_time != 0) {
    for (index = 0; index < count; ++index) {
      if ((value = NuStrIStr(params[index], "script=")) != NULL) {
        value += 7;
        if (AIScriptFind(WORLD->aiSys2bf8, value, 0, 1, 1) != NULL) {
          script_name = value;
        }
      } else if ((value = NuStrIStr(params[index], "name=")) != NULL) {
        name = value + 5;
      } else if ((value = NuStrIStr(params[index], "area=")) != NULL) {
        area = AISysFindArea(system, value + 5);
      } else if ((value = NuStrIStr(params[index], "locator_set=")) != NULL) {
        locator_set = AIPathFindLocatorSet(system, value + 12);
      } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
        locator = AIPathFindLocator(system, value + 8);
      } else if ((value = NuStrIStr(params[index], "set=")) != NULL) {
        set = (i32)AIParamToFloat(processor, value + 4);
        if (set < 0 || set > 16) {
          set = 0;
        }
      } else if ((value = NuStrIStr(params[index], "spline=")) != NULL) {
        spline = NuSplineFind(WORLD->scn140, value + 7);
      } else if ((value = NuStrIStr(params[index], "param")) != NULL) {
        if (override_count < 4) {
          NuStrNCpy(override_names[override_count], value + 6,
                    sizeof(override_names[override_count]));
          separator = NuStrIStr(override_names[override_count], "=");
          if (separator != NULL) {
            override_values[override_count] =
                AIParamToFloat(processor, separator + 1);
            *separator = '\0';
            ++override_count;
          }
        }
      }
    }
    if (script_name != NULL && WORLD->processor_count < 32) {
      created =
          &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]
               .processor;
      AIScriptProcessorInit(system, NULL, created, NULL, script_name, NULL, 0,
                            NULL, NULL);
      created->locator_set = locator_set;
      created->locator = locator;
      created->unknown_a0 = area;
      created->creature_set = (u8)set;
      created->unknown_ac = (NUGSPLINE *)spline;
      if (name != NULL) {
        NuStrCpy(
            ((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]
                .name,
            name);
      }
      LevelScriptReStoreProgress(
          WORLD,
          &((LEVELSCRIPTPROCESS_s *)WORLD->processors)[WORLD->processor_count]);
      if (override_count != 0 && created->script != NULL) {
        for (index = 0; index < override_count; ++index) {
          for (slot = 0; slot < 4; ++slot) {
            if (NuStrICmp(override_names[index],
                          created->script->params[slot].name) == 0) {
              created->params[slot] = override_values[index];
              break;
            }
          }
        }
      }
      ++WORLD->processor_count;
      GizmoSysAddGizmos(WORLD->gizmoSys2b0c, (GIZFLOW_s *)WORLD->p2b10, WORLD);
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046eee0
static i32 Action_ForceLightning(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **params,
                                 i32 param_count, i32 first_time, f32 dt) {
  GameObject_s *obj = NULL;
  nuvec_s target;
  nuvec_s dir;
  nuvec_s origin[2];
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    obj = packet->owner->obj;
  if (first_time && param_count > 0) {
    for (i32 i = 0; i < param_count; i++) {
      char *value = NuStrIStr(params[i], "locator=");
      if (value != NULL) {
        AILOCATOR_s *loc = AIPathFindLocator(sys, value + 8);
        if (loc != NULL) {
          process->action_pos = *(nuvec_s *)((u8 *)loc + 0x10);
          process->action_data_1 = 1;
        }
      } else if ((value = NuStrIStr(params[i], "randxz=")) != NULL) {
        process->action_data_4 = AIParamToFloat(process, value + 7);
      }
    }
  }
  if (obj == NULL || process->action_data_1 == 0)
    return 0;
  ForceLightning_Origin(obj, &origin[0], &origin[1]);
  target = process->action_pos;
  if (process->action_data_4 > 0.0f) {
    target.x +=
        process->action_data_4 -
        NuRandFloat() * (process->action_data_4 + process->action_data_4);
    target.z +=
        process->action_data_4 -
        NuRandFloat() * (process->action_data_4 + process->action_data_4);
  }
  for (i32 i = 0; i < 2; i++) {
    if (origin[i].y != 1000000000.0) {
      f32 dist = NuVecDist(&target, &origin[i], &dir);
      NuLgtLaser(lightning_type, lightning_sizew[0], lightning_sizel[0],
                 lightning_sizewab[0], &origin[i], &dir, lightning_col[0],
                 lightning_endw[0], dist);
      PlaySfx("ForceLightningLp", &process->action_pos);
    }
  }
  packet->movement_look_target = &process->action_pos;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0046f160
static i32 Action_SetUseOneAtOnce(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  GameObject_s *obj = NULL;
  i32 enabled = 1;
  if (flags != 0) {
    if (packet != NULL)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *value = NuStrIStr(args[i], "character");
        if (value != NULL) {
          value += 10;
          if (NuStrICmp(value, "myself") == 0 && packet != NULL)
            obj = packet->owner->obj;
          else
            obj = GetNamedGameObjectInl(WORLD->aiSys2bf8, value);
        } else if (NuStrICmp(args[i], "FALSE") == 0) {
          enabled = 0;
        }
      }
    }
    if (obj != NULL)
      obj->use_one_at_once = enabled;
  }
  return 1;
}

void oneAtOnce_SetNumAttackers(i32 count);

// FUNCTION: LEGOBATMAN 0x0046f2a0
static i32 Action_SetAO_MaxAttackers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "max");
        if (s != 0)
          oneAtOnce_SetNumAttackers((i32)AIParamToFloat(process, s + 4));
      }
    }
  }
  return 1;
}

void oneAtOnce_SetAttackersPerRow(i32 count);

// FUNCTION: LEGOBATMAN 0x0046f340
static i32 Action_SetAO_AttackersPerRow(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  if (flags != 0) {
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "num");
        if (s != 0)
          oneAtOnce_SetAttackersPerRow((i32)AIParamToFloat(process, s + 4));
      }
    }
  }
  return 1;
}

void UnkSetClampedF32(f32 dist);

// FUNCTION: LEGOBATMAN 0x0046f3e0
static i32 Action_SetAO_RowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "Dist");
      if (s != 0)
        UnkSetClampedF32(AIParamToFloat(process, s + 5));
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046f470
static i32 Action_SetAO_InitRowDist(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "Dist");
      if (s != 0)
        UnkSetClampedF32B(AIParamToFloat(process, s + 5));
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046f500
static i32 Action_SetTechnoComplete(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  i32 complete = 1;
  TECHNO_s *techno = 0;
  GameObject_s *obj = 0;
  APIOBJECT_s *api;
  char *s;
  i32 i;
  if (packet && packet->owner)
    obj = packet->owner->obj;
  if (flags) {
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "techno"))) {
        s = s + NuStrLen("techno") + 1;
        GIZMO_s *gizmo = GizmoFindByName(
            WORLD->gizmoSys2b0c,
            GizmoGetTypeIDByName(WORLD->gizmoSys2b0c, "Techno"), s);
        if (gizmo != 0 && gizmo->object != 0)
          techno = (TECHNO_s *)gizmo->object;
      } else if (!NuStrICmp(args[i], "FALSE")) {
        complete = 0;
      } else if ((s = NuStrIStr(args[i], "controlling"))) {
        s = s + NuStrLen("controlling") + 1;
        obj = GetNamedGameObjectInl(WORLD->aiSys2bf8, s);
      }
    }
    if (obj)
      techno = Technos_FindControllingTechno(obj);
    if (techno)
      techno->complete = complete;
  }
  return 1;
}

void LetGoOfBalloon(GameObject_s *object);
void EatVictim(GameObject_s *object);
void ReleaseEat(GameObject_s *object);
void StartLaunch(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0046f6e0
static i32 Action_LetGoOfBalloon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet != 0 && packet->owner != 0)
    LetGoOfBalloon(packet->owner->obj);
  return 1;
}

void DrawBossHitPoints(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x0046f710
static i32 Action_DrawBossHitPoints(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  GameObject_s *obj2 = 0;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0) {
        s += 10;
        if (obj != 0)
          obj2 = GetNamedGameObjectInl(sys, s);
        else
          obj = GetNamedGameObjectInl(sys, s);
      } else if (NuStrICmp(args[i], "reset") == 0) {
        obj = 0;
      }
    }
    DrawBossHitPoints((i32)obj, (i32)obj2);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009ccae0
extern i32 g_unk009ccae0;

// FUNCTION: LEGOBATMAN 0x0046f820
static i32 Action_AlwaysDrawBossHitPoints(AISYS_s *sys,
                                          AISCRIPTPROCESS_s *process,
                                          AIPACKET_s *packet, char **args,
                                          int argc, int flags, f32 time) {
  g_unk009ccae0 = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        g_unk009ccae0 = 0;
    }
  }
  return 1;
}

LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *index);
void GoToNewLevel(i32 idx);
void CompleteLevel(WORLDINFO_s *world);

// FUNCTION: LEGOBATMAN 0x0046f880
static i32 Action_CompleteLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  char *cutscene = 0;
  LEVELDATA_s *level = 0;
  LEVELDATA_s *freeplay_level = 0;
  if (flags != 0) {
    for (i32 index = 0; index < argc; ++index) {
      char *value = NuStrIStr(args[index], "cutscene=");
      if (value != 0) {
        cutscene = value + NuStrLen("cutscene=");
      } else if ((value = NuStrIStr(args[index], "newlevel=")) != 0) {
        value += NuStrLen("newlevel=");
        level = Level_FindByName(value, 0);
      } else if ((value = NuStrIStr(args[index], "freeplay_level=")) != 0) {
        value += NuStrLen("freeplay_level=");
        freeplay_level = Level_FindByName(value, 0);
      }
    }
    if (FreePlay == 0 && cutscene != 0 &&
        ((void *(*)(void *, void *, char *, i32))NewCutScene)(
            0, WORLD->cutscene_sys, cutscene, 0) != 0)
      return 1;
    if (FreePlay != 0) {
      if (freeplay_level != 0) {
        GoToNewLevel(freeplay_level->index);
        return 1;
      }
      if (level != 0 && (level->flags & 0xe0) != 0)
        level = Area_FindStatusLevel(WORLD->area, 0);
    }
    if (level != 0)
      GoToNewLevel(level->index);
    else
      CompleteLevel(WORLD);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046fa60
static i32 Action_GoToNewLevel(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  LEVELDATA_s *level = 0;
  LEVELDATA_s *freeplay_level = 0;
  char *cutscene = 0;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "freeplay_level=");
      if (s != 0) {
        if (FreePlay != 0) {
          s += NuStrLen("freeplay_level=");
          freeplay_level = Level_FindByName(s, 0);
        }
      } else if ((s = NuStrIStr(args[i], "level=")) != 0) {
        s += NuStrLen("level=");
        level = Level_FindByName(s, 0);
      } else if ((s = NuStrIStr(args[i], "cutscene=")) != 0) {
        cutscene = s + NuStrLen("cutscene=");
      }
    }
  }
  if (FreePlay == 0 && cutscene != 0 &&
      ((void *(*)(void *, void *, char *, i32))NewCutScene)(
          0, WORLD->cutscene_sys, cutscene, 0) != 0)
    return 1;
  if (freeplay_level != 0) {
    GoToNewLevel(freeplay_level->index);
    return 1;
  }
  if (level != 0)
    GoToNewLevel(level->index);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0046fc00
static i32 Action_CircleLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  u8 *locator;
  i32 index;
  char *value;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL ||
      packet->path_info.path == NULL || packet->path_info.connection == NULL) {
    return 1;
  }
  if (flags != 0) {
    process->action_data_1 = 0;
    process->action_data_3 = process->locator;
    if (argc != 0) {
      for (index = 0; index < argc; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(args[index], &packet->goal_speed_mode) != 0) {
          continue;
        }
        value = NuStrIStr(args[index], "name=");
        if (value != NULL ||
            (value = NuStrIStr(args[index], "teleport")) != NULL) {
          value += NuStrLen("name=");
          process->action_data_3 = AIPathFindLocator(sys, value);
        } else if ((value = NuStrIStr(args[index], "goalrange")) != NULL) {
          value += NuStrLen("goalrange") + 1;
          packet->movement_instruction_parameter =
              AIParamToFloatEx(packet, process, value);
        } else if (NuStrICmp(args[index], "reverse") == 0) {
          packet->circle_clockwise = !packet->circle_clockwise;
        } else if (NuStrICmp(args[index], "anticlockwise") == 0) {
          packet->circle_clockwise = 0;
        } else if (NuStrICmp(args[index], "clockwise") == 0) {
          packet->circle_clockwise = 1;
        } else {
          packet->movement_instruction_parameter =
              AIParamToFloatEx(packet, process, args[index]);
        }
      }
    }
  }
  locator = (u8 *)process->action_data_3;
  if (locator == NULL) {
    return 1;
  }
  AIMoveInstruction(packet, (nuvec_s *)(locator + 0x10),
                    packet->movement_instruction_parameter,
                    (AIPATHINFO *)(locator + 0x20), 3,
                    packet->movement_instruction_parameter);
  return 0;
}

void GizmoActivate(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 active, i32 a);

// FUNCTION: LEGOBATMAN 0x0046fe90
static i32 Action_GizmoActivate(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  GIZMO_s *gizmo = 0;
  i32 active = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, -1, s);
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        active = 0;
      }
    }
    if (gizmo != 0)
      GizmoActivate(WORLD->gizmoSys2b0c, gizmo, active, 1);
  }
  return 1;
}

void GizmoSetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 visible, i32 a);

// FUNCTION: LEGOBATMAN 0x0046ff80
static i32 Action_GizmoSetVisibility(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  GIZMO_s *gizmo = 0;
  i32 visible = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        gizmo = GizmoFindByName(WORLD->gizmoSys2b0c, -1, s);
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        visible = 0;
      }
    }
    if (gizmo != 0)
      GizmoSetVisibility(WORLD->gizmoSys2b0c, gizmo, visible, 1);
  }
  return 1;
}

struct Unk_WorldInfo5220Entry;
void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on);

// FUNCTION: LEGOBATMAN 0x00470070
static i32 Action_TurnOnPickup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  Unk_WorldInfo5220Entry *pickup = 0;
  i32 on = 1;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        pickup = GizmoPickup_FindByName(WORLD, s);
      } else if (NuStrICmp(args[i], "OFF") == 0) {
        on = 0;
      }
    }
    if (pickup != 0)
      GizmoPickup_TurnOnPickup(pickup, on);
  }
  return 1;
}
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *packet, char *name);

// FUNCTION: LEGOBATMAN 0x00470140
static i32 Action_CanHelpWithTriggers(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) |= 0x100000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        *(u32 *)((u8 *)object + 0x1414) &= ~0x100000;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004701d0
static i32 Action_IgnoreTriggerSet(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  GameObject_s *obj = 0;
  u32 mask = 0;
  if (flags == 0)
    return 1;
  if (packet != 0 && packet->owner != 0)
    obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "character=");
    if (s != 0) {
      obj = GetNamedGameObjectInl(sys, s + 10);
    } else if ((s = NuStrIStr(args[i], "set=")) != 0) {
      i32 set = (i32)AIParamToFloat(process, s + 4);
      if ((u32)(set - 1) <= 30)
        mask |= 1 << (set - 1);
    }
  }
  if (obj != 0)
    obj->ignore_trigger_sets |= mask;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004702e0
static i32 Action_CanCollideWithObjects(AISYS_s *sys,
                                        AISCRIPTPROCESS_s *process,
                                        AIPACKET_s *packet, char **args,
                                        int argc, int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x1414) &= ~0x200000;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "TRUE") == 0)
        *(u32 *)((u8 *)object + 0x1414) |= 0x200000;
    }
  }
  return 1;
}

struct TORPEDOPACKET_s {
  u8 count;  // 0x00
  u8 flags1; // 0x01
  u8 pad2;
  u8 field_03; // 0x03
  u8 field_04; // 0x04
  u8 pad5[3];
  f32 field_08; // 0x08
  u8 padc[0x3c - 0xc];
  nuvec_s pickup_positions[6]; // 0x3c
  i32 field_84;                // 0x84
};

i32 getMaxTorpedos(struct Unk004fc450Obj *obj);
void FreeTorpedoPacket(struct TORPEDOPACKET **packet);
struct TORPEDOPACKET *GetTorpedoPacket(void);

// FUNCTION: LEGOBATMAN 0x00470370
static i32 Action_AddTorpedoPacket(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 torpedo_count = 0;
  u8 packet_flags = 0;
  char *s;
  if (packet && packet->owner && packet->owner->obj)
    obj = packet->owner->obj;
  if (flags) {
    for (i32 i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "torpedo"))) {
        torpedo_count = (i32)AIParamToFloat((AISCRIPTPROCESS_s *)packet, s + 8);
        if (torpedo_count < 0)
          torpedo_count = 0;
        else if (torpedo_count > getMaxTorpedos(0))
          torpedo_count = getMaxTorpedos(0);
      } else if (NuStrICmp(args[i], "CANBESTOLEN") == 0) {
        packet_flags |= 0x20;
      }
    }
  }
  if (obj) {
    if (obj->torpedo)
      FreeTorpedoPacket((struct TORPEDOPACKET **)&obj->torpedo);
    obj->torpedo = (TORPEDOPACKET_s *)GetTorpedoPacket();
    if (obj->torpedo && torpedo_count) {
      obj->torpedo->count = torpedo_count;
      obj->torpedo->flags1 |= packet_flags;
      for (i32 i = 0; i < torpedo_count; i++) {
        obj->torpedo->pickup_positions[i] = obj->v80;
        obj->torpedo->field_08 = 0.4f;
        obj->torpedo->field_03 = 0;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00470640
static i32 Action_RestockTorpedos(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 count = 0;
  if (packet && packet->owner && packet->owner->obj)
    obj = packet->owner->obj;
  if (flags) {
    count = (i32)AIParamToFloat(process, args[0]);
    if (count < 0)
      count = 0;
    else if (count > getMaxTorpedos(0))
      count = getMaxTorpedos(0);
  }
  if (obj && obj->torpedo && count) {
    if (obj->torpedo->count == 0) {
      obj->torpedo->field_84 = 0;
      obj->torpedo->field_04 = 0;
      obj->torpedo->field_03 = 0;
    }
    if (count > obj->torpedo->count)
      obj->torpedo->count = count;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00470730
static i32 Action_SetShootOpponents(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *object = packet->owner->obj;
  if (flags != 0) {
    *(u32 *)((u8 *)object + 0x140c) |= 0x800;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "false") == 0)
        *(u32 *)((u8 *)object + 0x140c) &= ~0x800;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045a910
static i32 Action_EatVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    EatVictim(packet->owner->obj);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045a950
static i32 Action_ReleaseVictim(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    ReleaseEat(packet->owner->obj);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0045c530
static i32 Action_Launch(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  if (flags != 0 && packet != 0 && packet->owner != 0 &&
      packet->owner->obj != 0)
    StartLaunch(packet->owner->obj);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009c5fe8
extern i32 party_cant_be_under_cover;

// FUNCTION: LEGOBATMAN 0x004707c0
static i32 Action_PartyCanBeUnderCover(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time) {
  if (flags != 0) {
    party_cant_be_under_cover = 0;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp(args[i], "FALSE") == 0)
        party_cant_be_under_cover = 1;
    }
  }
  return 1;
}

AIPATHNODE_s *AIPathFindNode(AISYS_s *sys, AIPATH_s *path, char *name);
void AIPathNodeBeenMoved(AISYS_s *sys, AIPATH_s *path, AIPATHNODE_s *node);

// FUNCTION: LEGOBATMAN 0x00470840
static i32 Action_MoveNode(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  f32 x = 1000000000.0f;
  f32 y = 1000000000.0f;
  f32 z = 1000000000.0f;
  AIPATHNODE_s *node = 0;
  if (flags != 0) {
    AssignLocatorAISys_s *ai = (AssignLocatorAISys_s *)sys;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "node=");
      if (s != 0)
        node = AIPathFindNode(sys, ai->path_sys->active_path, s + 5);
      else if ((s = NuStrIStr(args[i], "x=")) != 0)
        x = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "y=")) != 0)
        y = AIParamToFloat(process, s + 2);
      else if ((s = NuStrIStr(args[i], "z=")) != 0)
        z = AIParamToFloat(process, s + 2);
    }
    if (node != 0) {
      if (x != 1000000000.0)
        node->position.x = x;
      if (y != 1000000000.0)
        node->position.y = y;
      if (z != 1000000000.0)
        node->position.z = z;
      AIPathNodeBeenMoved(sys, ai->path_sys->active_path, node);
    }
  }
  return 1;
}

static inline GameObject_s *NamedGameObject(AISYS_s *sys, char *name) {
  if (GetNamedAPIObjectFn != NULL) {
    APIOBJECT_s *named = GetNamedAPIObjectFn(sys, name);
    if (named != NULL)
      return named->obj;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00470a10
static i32 Action_SetCanBeMindControlled(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  i32 on = 1;
  if (flags != 0) {
    GameObject_s *obj =
        packet != 0 && packet->owner != 0 && packet->owner->obj != 0
            ? packet->owner->obj
            : 0;
    if (obj == 0)
      return 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrICmp("True", args[i]) == 0)
        on = 1;
      else if (NuStrIStr(args[i], "false") != 0)
        on = 0;
    }
    obj->can_be_mind_controlled = on;
  }
  return 1;
}

struct Unk00470ae0Info {
  char pad0[4];
  i32 type;
};
struct Unk00470ae0Node {
  char pad0[8];
  char **args;
  i32 argc;
  Unk00470ae0Info *info;
  NULISTHDR inner;
};
void AddLevSfx(WORLDINFO_s *a, nuvec_s *b, char *s, i32 c);
static i32 Action_PlaySfx(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time);

// FUNCTION: LEGOBATMAN 0x00470ae0
void GameAIScriptAddLevelSfx(i32 a, NULISTHDR *list) {
  if (list == NULL)
    return;
  NULISTLNK *outer = NuListGetHead(list);
  while (outer != NULL) {
    NULISTLNK *mid = NuListGetHead((NULISTHDR *)((char *)outer + 0x14));
    while (mid != NULL) {
      NULISTHDR *h = (NULISTHDR *)((char *)mid + 0x10);
      Unk00470ae0Node *n = (Unk00470ae0Node *)NuListGetHead(h);
      while (n != NULL) {
        if (n->info != NULL && n->info->type == (i32)Action_PlaySfx) {
          for (i32 i = 0; i < n->argc; i++) {
            char *s = NuStrIStr(n->args[i], "name=");
            if (s != NULL)
              AddLevSfx((WORLDINFO_s *)a, 0, s + 5, -1);
          }
        }
        n = (Unk00470ae0Node *)NuListGetNext(h, (NULISTLNK *)n);
      }
      mid = NuListGetNext((NULISTHDR *)((char *)outer + 0x14), mid);
    }
    outer = NuListGetNext(list, outer);
  }
}

struct GRAPPLE_s {
  u8 pad0[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x1d - 0x1c];
  u8 b1d; // 0x1d
  u8 pad1e[0x54 - 0x1e];
  void *p54; // 0x54
};

struct GRAPPLE_s *DynamicGrapple_FindNearest(i32 unused, nuvec_s *pos);
struct GRAPPLE_s *DynamicGrapple_FindByName(char *name);

// FUNCTION: LEGOBATMAN 0x00470c20
i32 Action_AttachToDynamicGrapple(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL ||
      sys == NULL || *(i32 *)((u8 *)sys + 0x1698) == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (AIActionParseSpeedFn != NULL &&
          AIActionParseSpeedFn(args[i], &packet->goal_speed_mode) != 0)
        continue;
      if (NuStrICmp(args[i], "ignore_radius") == 0) {
        process->action_data_1 |= 2;
      } else if (NuStrICmp(args[i], "nearest") != 0) {
        char *s = NuStrIStr(args[i], "grapple");
        if (s != NULL)
          process->action_data_3 = DynamicGrapple_FindByName(s + 8);
        else if (NuStrICmp(args[i], "up") == 0)
          process->action_data_6 = 1;
        else if (NuStrICmp(args[i], "down") == 0)
          process->action_data_6 = 2;
      }
    }
  }
  GRAPPLE_s *grapple = DynamicGrapple_FindNearest((i32)world, &obj->v80);
  process->action_data_3 = grapple;
  if (grapple != NULL && grapple->p54 != NULL && grapple->b1d == 0 &&
      ((obj->b9db != 0x46 && obj->b9db != 0x6b && obj->b9db != 0x6c) ||
       process->action_data_6 != 0)) {
    FollowAPIObject(packet->owner, grapple->p54, process->action_data_1, 0.1f);
    if (NuVecXZDistSqr((nuvec_s *)((u8 *)packet->owner + 0x80), &grapple->pos,
                       NULL) < 1.0f) {
      GameObjectSetCanUse(obj, grapple, 1, 0, 1.0f);
      obj->p112c->buttons8 |= g_unk0095f730;
      *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    }
    if (process->action_data_6 != 0)
      *((u8 *)obj + 0x15be) = (u8)process->action_data_6;
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00470ee0
i32 Action_SetDeflectBolts(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      else if (NuStrICmp("FALSE", args[0]) == 0)
        on = 0;
    }
    if (obj != 0)
      obj->deflect_bolts = on;
  }
  return 1;
}

struct PLAYERITEMTYPE_s {
  u8 pad0[0x40];
  f32 f40; // 0x40
};
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);

// FUNCTION: LEGOBATMAN 0x00470fd0
static i32 Action_AddItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 set_current = 1;
  i32 set_default = 1;
  i32 set_held = 1;
  GameObject_s *obj = 0;
  PLAYERITEMTYPE_s *type = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0)
          obj = GetNamedGameObjectInl(sys, s + 10);
        else if (NuStrICmp(args[i], "set_as_current_item=FALSE") == 0)
          set_current = 0;
        else if (NuStrICmp(args[i], "set_as_default_item=FALSE") == 0)
          set_default = 0;
        else if (NuStrICmp(args[i], "set_item_as_held=FALSE") == 0)
          set_held = 0;
        else if ((s = NuStrIStr(args[i], "item=")) != 0)
          type =
              PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName(s + 5));
      }
    }
    if (obj != 0 && type != 0) {
      NULISTHDR *items = (NULISTHDR *)((u8 *)obj + 0xb18);
      PLAYERITEM_s *item;
      for (item = (PLAYERITEM_s *)NuListGetHead(items); item != 0;
           item = (PLAYERITEM_s *)NuListGetNext(items, &item->link)) {
        if (item->type == type) {
          if (set_default != 0)
            item->flags25 |= 1;
          return 1;
        }
      }
      item = PlayerItems_AddItem(obj, type, 0, set_held, set_current,
                                 set_default, type->f40);
      if (item != 0)
        item->flags25 |= 2;
    }
  }
  return 1;
}

struct GAMEMESSAGE_s;

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);
float NuFmod(float a, float b);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00936e6c[5];
// GLOBAL: LEGOBATMAN 0x009c5830
extern i32 g_unk009c5830;

// FUNCTION: LEGOBATMAN 0x004711e0
static i32 Action_TagHint(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc,
                          int first_time, f32 time) {
  i32 use_two_player = 0;
  nuvec_s position;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 0;
  {
    GameObject_s *obj = packet->owner->obj;
    if (first_time != 0) {
      process->action_data_4 = 1.0f;
      process->action_data_5 = 0.7f;
    }
    if (obj != 0) {
      if (FreePlay == 0) {
        g_unk009c5830 = 2;
        GameCam_Blend(0, 0.7f, 0.0f, 1);
      }
      if (argc != 0) {
        for (i32 i = 0; i < argc; i++) {
          char *s = NuStrIStr(args[i], "tagto=");
          if (s != 0 && FreePlay == 0) {
            GameObject_s *target = GetNamedGameObject(sys, s + 6);
            if (target != 0)
              ((u8 *)obj)[0x9ef] = target->b24c;
          }
          s = NuStrIStr(args[i], "area=");
          if (s != 0 && FreePlay == 0) {
            AIAREA_s *area = AISysFindArea(sys, s + 5);
            if (area != 0) {
              for (i32 j = 0; j < 8; j++) {
                GameObject_s *p = Player[j];
                if (p != 0 && (p->flags1fc & 0x80) == 0 &&
                    (area->system != 0
                         ? (p->area_mask & ((unsigned __int64)1
                                            << (area - area->system->areas))) !=
                               0
                         : 0)) {
                  ((u8 *)obj)[0x9ef] = p->b24c;
                  break;
                }
              }
            }
          }
          if (NuStrIStr(args[i], "use_in_two_player") != 0)
            use_two_player = 1;
          if (NuStrIStr(args[i], "dont_use_two_player_cam") != 0)
            g_unk009c5830 = 0;
        }
      }
      if (player != 0 && player2 != 0 && use_two_player == 0)
        return 0;
      {
        position = obj->upper_position;
        f32 amplitude = (f32)(obj->radius * (f64)0.05f);
        u8 id = obj->b259 & 7;
        u16 phase_base = (u16)(id << 13);
        position.x =
            NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 *
                                   65536.0) +
                        phase_base) *
                amplitude +
            position.x;
        position.y =
            NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) /
                                   (f64)1.174f * 65536.0) +
                        phase_base) *
                (amplitude * 0.75) +
            position.y;
        position.z =
            NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) /
                                   (f64)1.259f * 65536.0) +
                        phase_base) *
                amplitude +
            position.z;
        char text[0x80];
        NuStrCpy(text, g_unk00936e6c[1]);
        ADDGAMEMSG message = AddGameMsg_Default;
        message.scale = process->action_data_5;
        message.text = text;
        message.position = &position;
        message.alpha =
            (u8)(i32)((NuSinApprox(
                           (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                             0.5f) *
                                      2.0 * 65536.0)) *
                           24.0 +
                       104.0) *
                      process->action_data_4);
        message.flags = 0x1083;
        message.b4f = 4;
        AddGameMsg(&message);
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004717b0
i32 Action_StunOpponent(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  i32 stun_flags = 0;
  f32 stun_time = 5.0f;
  GameObject_s *self = packet->owner->obj;
  GameObject_s *target = packet->opponent->obj;
  char *s;
  i32 i;
  if (argc > 0)
    for (i = 0; i < argc; i++) {
      if ((s = NuStrIStr(args[i], "stun_time")) != NULL) {
        s += NuStrLen("stun_time") + 1;
        stun_time = AIParamToFloatEx(packet, process, s);
      } else if (NuStrIStr(args[i], "stun_player"))
        stun_flags |= 0x80000;
      else if (NuStrIStr(args[i], "nearest"))
        target = packet->nearest_opponent->obj;
    }
  StunGameObject(target, self, stun_time, stun_flags);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004718f0
i32 Action_SetWoozy(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                    AIPACKET_s *packet, char **args, int argc, int flags,
                    f32 time) {
  GameObject_s *obj = 0;
  i32 woozy;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      if (NuStrIStr(args[i], "true") != 0)
        woozy = 1;
      else if (NuStrIStr(args[i], "false") != 0)
        woozy = 0;
    }
  }
  if (obj == 0)
    return 0;
  obj->woozy = woozy;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004719e0
i32 Action_SetCapability(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                         AIPACKET_s *packet, char **args, int argc, int flags,
                         f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  if (argc != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    u32 caps = 0;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else {
        u32 cap = AIPathCnxTypeFromName(args[i]);
        if (cap != 0)
          caps |= cap;
        else if (NuStrICmp(args[i], "FALSE") == 0)
          on = 0;
      }
    }
    if (obj != 0 && caps != 0) {
      if (on != 0)
        obj->capabilities |= caps;
      else
        obj->capabilities &= ~caps;
    }
  }
  return 1;
}

extern i32 g_unk0093b104;
extern i32 g_unk0093b108;

// FUNCTION: LEGOBATMAN 0x00471b00
i32 Action_SetGenericGoon(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  i32 type = -1;
  i32 no_gun = 0;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "type=");
      if (s != 0) {
        s += NuStrLen("type=");
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          type = g_unk00ad68ec(s);
          if (type != 0xff)
            type = g_unk00ad68fc(type);
        }
      } else if (NuStrICmp(args[i], "no_gun") == 0) {
        no_gun = 1;
      }
    }
    if (no_gun != 0)
      g_unk0093b108 = type;
    else
      g_unk0093b104 = type;
  }
  return 1;
}
void SuperCarry_Release(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x00471c00
i32 Action_ForceDropSuperCarryItems(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                    AIPACKET_s *packet, char **args, int argc,
                                    int flags, f32 time) {
  for (i32 i = 0; i < 2; i++) {
    if (Player[i] != 0 && (((u8 *)Player[i])[0x1fc] & 0x80) &&
        SuperCarry_Carrying(Player[i]) != 0)
      SuperCarry_Release(Player[i]);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00471c50
i32 Action_ResetContextAIAnimation(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  if (flags != 0 && packet != 0 && packet->owner != 0 &&
      packet->owner->obj != 0) {
    GameObject_s *object = packet->owner->obj;
    if (object != 0 && object->b9db == 0x73)
      object->b9db = -1;
  }
  return 1;
}

struct GIZMOBLOWUP_s;
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
i32 SuperCarry_BlowUp(i32 key, i32 arg);

// FUNCTION: LEGOBATMAN 0x00471ca0
i32 Action_BlowupSuperCarryItem(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  GIZMOBLOWUP_s *blowup = 0;
  i32 blowup_flags = 0;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "blowup_name=");
      if (s != 0) {
        s += NuStrLen("blowup_name=");
        blowup = GizmoBlowUp_FindByName(WORLD, s);
      } else if (NuStrIStr(args[i], "debris") != 0) {
        blowup_flags |= 1;
      } else if (NuStrIStr(args[i], "parts") != 0) {
        blowup_flags |= 2;
      }
    }
    if (blowup != 0)
      SuperCarry_BlowUp((i32)blowup, blowup_flags);
  }
  return 1;
}

void Unk_00664c20(char *o, i32 a, i32 *p);
extern i16 g_unk00961b0c;

// FUNCTION: LEGOBATMAN 0x00471d90
i32 Unk00471d90(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                char **args, int argc, int flags, f32 time) {
  nuvec_s pos = v000;
  i32 have_pos = 0;
  GIZMOBLOWUP_s *blowup = 0;
  f32 best;
  nuvec_s d;
  i32 i = 0;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  if (flags != 0) {
    GameObject_s *obj = packet->owner->obj;
    if (argc != 0 && argc > 0) {
      do {
        char *s = NuStrIStr(args[i], "blowup_name=");
        if (s != 0) {
          s += NuStrLen("blowup_name=");
          blowup = GizmoBlowUp_FindByName(WORLD, s);
        } else {
          if (NuStrIStr(args[i], "debris") == 0 &&
              NuStrIStr(args[i], "parts") == 0) {
            if ((s = NuStrIStr(args[i], "locator=")) != 0) {
              AILOCATOR_s *loc = AIPathFindLocator(sys, s);
              if (loc != 0) {
                pos = *(nuvec_s *)((u8 *)loc + 0x10);
                have_pos = 1;
              }
            } else if (NuStrIStr(args[i], "nearest_player") != 0) {
              GameObject_s *nearest = 0;
              best = 1e9f;
              GameObject_s **pp = &Player[0];
              do {
                GameObject_s *player = *pp;
                if (player != 0 && (player->flags1fc & 1) &&
                    (player->flags1fc & 0x1000) &&
                    (player->flags1fc & 0x80) != 0 &&
                    (player->b257 == 0 || player->f1544 > 0.0f) &&
                    !player->not_with_party) {
                  f32 dist;
                  dist = NuVecDist(&obj->v80, &player->v80, &d);
                  if (dist < best) {
                    nearest = *pp;
                    best = dist;
                  }
                }
                pp++;
              } while ((i32)pp < (i32)&Player[8]);
              if (nearest != 0) {
                pos = nearest->v80;
                have_pos = 1;
              }
            } else if ((s = NuStrIStr(args[i], "opponent=")) != 0) {
              GameObject_s *opp = GetNamedGameObject(sys, s + 9);
              if (opp != 0) {
                pos = opp->v80;
                have_pos = 1;
              }
            }
          }
        }
        i++;
      } while (i < argc);
    }
    if (obj == 0 || blowup == 0)
      return 1;
    f32 dist = NuVecDistSqr((nuvec_s *)((u8 *)blowup + 0x40), &obj->v80, &d);
    f64 reach = obj->radius + 0.35f;
    f32 r2 = reach * reach;
    if (!(dist < r2))
      return 1;
    process->action_timer =
        AnimDuration(obj->character_id, g_unk00961b0c, 0.0f, 0.0f, 1);
    if (have_pos)
      Unk_00664c20((char *)obj, (i32)blowup, (i32 *)&pos);
    else
      Unk_00664c20((char *)obj, (i32)blowup, 0);
  }
  if (process->action_timer > 0.0f) {
    f32 t = process->action_timer - time;
    process->action_timer = t;
    if (t <= 0.0f) {
      process->action_timer = 0.0f;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00472210
i32 Action_CanUseSupercarry(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                            AIPACKET_s *packet, char **args, int argc,
                            int flags, f32 time) {
  f32 duration = 1000000000.0f;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0 &&
      flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "time=");
      if (s != 0) {
        s += NuStrLen("time=");
        duration = AIParamToFloatEx(packet, process, s);
      } else if (NuStrICmp(args[i], "false") == 0) {
        duration = 0.0f;
      }
    }
    if (packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    if (duration == 0.0f)
      GameObjectSetCanUse(obj, 0, 0, 0, 0.0f);
    else
      GameObjectSetCanUse(obj, 0, 8, 0, duration);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00472370
static i32 Action_IgnorePhobia(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 on = 1;
  i32 type = 0xff;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character=");
      if (s != 0) {
        obj = GetNamedGameObjectInl(sys, s + 10);
      } else if (NuStrICmp(args[i], "FALSE") == 0) {
        on = 0;
      } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
        if (g_unk00ad68ec != 0 && g_unk00ad68fc != 0) {
          type = g_unk00ad68ec(s + 5);
          if (type != 0xff)
            type = g_unk00ad68fc(type);
        }
      }
    }
    if (type != 0xff) {
      GameObject_s *o = Obj;
      for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
        if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
            o->character_id == type)
          o->ignore_phobia = on;
      }
    } else if (obj != 0) {
      obj->ignore_phobia = on;
    }
  }
  return 1;
}

struct sGizFlockAntinode;
struct sGizFlockAntinode *GizFlock_FindAntinodeByName(char *name);
void GizFlock_ActivateAntinode(struct sGizFlockAntinode *antinode, int on);

// FUNCTION: LEGOBATMAN 0x00472580
static i32 Action_SetFlockAntinodeActive(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  if (argc != 0) {
    sGizFlockAntinode *antinode = 0;
    u32 active = 1;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name=");
      if (s != 0) {
        s += NuStrLen("name=");
        antinode = GizFlock_FindAntinodeByName(s);
      } else if (NuStrICmp(args[i], "FALSE") == 0)
        active = 0;
    }
    if (antinode != 0)
      GizFlock_ActivateAntinode(antinode, active);
  }
  return 1;
}

AIPATH_s *AISysFindPath(AISYS_s *sys, char *name);
numtx_s *NuSpecialGetMtx(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x00472640
static i32 Action_AttachNodeToPlatform(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time) {
  char *node_name = 0;
  char *path_name = 0;
  char *platform_name = 0;
  AIPATH_s *path = 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  nuhspecial_s special;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "node");
      if (s != 0) {
        node_name = s + NuStrLen("node") + 1;
      } else if ((s = NuStrIStr(args[i], "path")) != 0) {
        path_name = s + NuStrLen("path") + 1;
      } else if ((s = NuStrIStr(args[i], "platform")) != 0) {
        platform_name = s + NuStrLen("platform") + 1;
      }
    }
    if (path_name != 0)
      path = AISysFindPath(sys, path_name);
    if (node_name != 0) {
      AIPATHNODE_s *node = AIPathFindNode(sys, path, node_name);
      if (node != 0) {
        NuSpecialFind(world->scn140, &special, platform_name, 0);
        if (NuSpecialExistsFn(&special) != 0) {
          node->special_handle = special;
          node->has_special = 1;
          NuVecInvMtxTransform(&node->special_position, &node->position,
                               NuSpecialGetMtx(&special));
        } else {
          memset(&node->special_handle, 0, sizeof(node->special_handle));
          node->has_special = 0;
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00472830
static i32 Action_PlayerItemIgnoreLOS(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                      AIPACKET_s *packet, char **args, int argc,
                                      int flags, f32 time) {
  i32 on = 1;
  if (packet == 0 || packet->owner == 0)
    return on;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "FALSE") != 0)
        on = 0;
    }
  }
  obj->item_ignore_los = on;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00aca8f8
extern i32 g_unk00aca8f8;

// FUNCTION: LEGOBATMAN 0x004728d0
static i32 Action_NoFightingZone(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (flags != 0) {
    g_unk00aca8f8 = 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "FALSE") != 0)
        g_unk00aca8f8 = 0;
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009c61c4
extern i32 g_unk009c61c4;

// FUNCTION: LEGOBATMAN 0x00472940
static i32 Action_AllowFightingInMiniCut(AISYS_s *sys,
                                         AISCRIPTPROCESS_s *process,
                                         AIPACKET_s *packet, char **args,
                                         int argc, int flags, f32 time) {
  if (flags != 0) {
    g_unk009c61c4 = 1;
    for (i32 i = 0; i < argc; i++) {
      if (NuStrIStr(args[i], "FALSE") != 0)
        g_unk009c61c4 = 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004729b0
static i32 Action_SetDontDrawNumFrames(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                       AIPACKET_s *packet, char **args,
                                       int argc, int flags, f32 time) {
  i32 frames = 1;
  if (packet == 0 || packet->owner == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "num_frames");
    if (s != 0) {
      s = s + NuStrLen("num_frames") + 1;
      frames = (i32)AIParamToFloatEx(packet, process, s);
    }
  }
  obj->dont_draw_frames = frames;
  return 1;
}

struct HeadlightCfg {
  u8 pad0[4];
  f32 red;      // 0x04
  f32 green;    // 0x08
  f32 blue;     // 0x0c
  f32 arc;      // 0x10
  f32 flash_on; // 0x14
  u8 pad18[0x24 - 0x18];
  i16 x_ang; // 0x24
  u8 pad26[0x2c - 0x26];
};
// NuSinApprox's header-static copy, folded by the linker onto 0x0044c5d0.
f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00472a70
static i32 Action_SetHeadlights(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  if (flags != 0 && packet != NULL && packet->owner != NULL &&
      packet->owner->obj != NULL) {
    GameObject_s *obj = packet->owner->obj;
    HeadlightCfg *light = NULL;
    if (obj == NULL)
      return 1;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if ((s = NuStrIStr(args[i], "headlight_ix")) != NULL) {
        s += NuStrLen("headlight_ix") + 1;
        i32 i = (i32)AIParamToFloatEx(packet, process, s);
        u32 ix = i;
        if (ix <= 1)
          light = &((HeadlightCfg *)((u8 *)obj + 0x129c))[ix];
      }
      if (light != NULL) {
        if ((s = NuStrIStr(args[i], "red")) != NULL) {
          s += NuStrLen("red") + 1;
          light->red = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "green")) != NULL) {
          s += NuStrLen("green") + 1;
          light->green = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "blue")) != NULL) {
          s += NuStrLen("blue") + 1;
          light->blue = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "arc")) != NULL) {
          s += NuStrLen("arc") + 1;
          light->arc = NuCosApprox(
              ((i32)(u16)AIParamToFloatEx(packet, process, s) * 0x10000) /
              0x168);
        } else if ((s = NuStrIStr(args[i], "x_ang")) != NULL) {
          s += NuStrLen("x_ang") + 1;
          *(u16 *)&light->x_ang = (u16)AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "flash_on_time")) != NULL) {
          s += NuStrLen("flash_on_time") + 1;
          light->flash_on = AIParamToFloatEx(packet, process, s);
        } else if ((s = NuStrIStr(args[i], "flash_off_time")) != NULL) {
          s += NuStrLen("flash_off_time") + 1;
          *(u16 *)&light->x_ang = (u16)AIParamToFloatEx(packet, process, s);
        }
      }
    }
  }
  return 1;
}
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask, i32 e);

// FUNCTION: LEGOBATMAN 0x00472e60
static i32 Action_DisableWhip(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                              AIPACKET_s *packet, char **args, int argc,
                              int flags, f32 time) {
  GameObject_s *obj = 0;
  i32 disabled;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "character");
      if (s != 0)
        obj = GetNamedGameObjectInl(sys, s + 10);
      if (NuStrIStr(args[i], "true") != 0) {
        disabled = 1;
      } else if (NuStrIStr(args[i], "false") != 0) {
        disabled = 0;
        if ((PlayerItems_GetAllCarriedItemFlags(obj) & 0x200000) != 0)
          ((void (*)(GameObject_s *, i32, i32, i32,
                     unsigned __int64))PlayerItems_RemoveItems)(obj, 1, 1, 0,
                                                                0x200000);
        if ((PlayerItems_GetAllCarriedItemFlags(obj) & 0x80) != 0)
          ((void (*)(GameObject_s *, i32, i32, i32,
                     unsigned __int64))PlayerItems_RemoveItems)(obj, 1, 1, 0,
                                                                0x80);
      }
    }
  }
  if (obj == 0)
    return 0;
  obj->whip_disabled = disabled;
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00960594
extern i32 g_unk00960594;

// FUNCTION: LEGOBATMAN 0x00472ff0
static i32 Action_GetOutRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  GameObject_s *object = 0;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    object = packet->owner->obj;
  if (object == 0)
    return 0;
  char context = g_unk00960594;
  *(f32 *)((u8 *)object + 0x98c) = 0.0f;
  object->b9db = context;
  object->b9d9 = 3;
  object->s9d0 = -1;
  return 1;
}

struct RIDEOBJECT_s {
  struct TECHNO_s *techno; // 0x00
  u8 pad4[8 - 4];
  GameObject_s *rider; // 0x08
  u8 padc[0x10 - 0xc];
  f32 radius_sqr;        // 0x10
  nuhspecial_s *special; // 0x14
  u8 pad18[0x2c - 0x18];
  nuvec_s offset; // 0x2c
};

RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj, i32 a);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *special);

// FUNCTION: LEGOBATMAN 0x00473050
static i32 Action_GetInRideObject(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  nuvec_s pos;
  nuvec_s d;
  GameObject_s *obj =
      packet != 0 && packet->owner != 0 && packet->owner->obj != 0
          ? packet->owner->obj
          : 0;
  if (obj == 0)
    return 0;
  RIDEOBJECT_s *ride = RideObject_FindAvailable(obj, 0);
  if (ride != 0) {
    numtx_s *mtx = NuSpecialGetDrawMtx(ride->special);
    pos.x = mtx->m30 + ride->offset.x;
    pos.y = mtx->m31 + ride->offset.y;
    pos.z = mtx->m32 + ride->offset.z;
    f32 dist = NuVecDistSqr(&pos, &obj->v80, &d);
    if (dist < ride->radius_sqr) {
      obj->b9db = g_unk00960594;
      obj->techno = ride->techno;
      obj->f98c = 0.0f;
      obj->b9d9 = 0;
      ride->rider = obj;
    }
  }
  return 1;
}

i16 DefinedLocators_FindIX(char *name);
void NuStrCat(char *dst, const char *src);

// FUNCTION: LEGOBATMAN 0x00473140
static i32 Action_CoupleVehicles(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  GameObject_s *trailer = NULL;
  i32 locator = -1;
  i32 couple_point = -1;
  i32 dont_rotate = 0;
  char buf[16];
  GameObject_s *body = NULL;
  APIOBJECT_s *api;
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
    body = packet->owner->obj;
  if (argc != 0) {
    for (i32 i = 0; i < argc; i++) {
      char *value;
      if ((value = NuStrIStr(args[i], "body")) != NULL) {
        value += NuStrLen("body") + 1;
        if (GetNamedAPIObjectFn == NULL ||
            (api = GetNamedAPIObjectFn(sys, value)) == NULL ||
            ((body = api->obj) != NULL &&
             (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)body + 0x54) + 0x24) + 0x13c) &
              0x40) == 0))
          body = NULL;
      } else if ((value = NuStrIStr(args[i], "trailer")) != NULL) {
        value += NuStrLen("trailer") + 1;
        if (GetNamedAPIObjectFn == NULL ||
            (api = GetNamedAPIObjectFn(sys, value)) == NULL ||
            ((trailer = api->obj) != NULL &&
             (*(u8 *)(*(u8 **)(*(u8 **)((u8 *)trailer + 0x54) + 0x24) + 0x13c) &
              0x40) == 0))
          trailer = NULL;
      } else if ((value = NuStrIStr(args[i], "trailer_frombodyname")) != NULL) {
        value += NuStrLen("trailer") + 1;
        if (body != NULL) {
          NuStrCpy(buf, (char *)(*(u8 **)((u8 *)sys + 0x224) +
                                 *(u8 *)((u8 *)body + 0x3c8) * 0xa8));
          NuStrCat(buf, value);
          if (GetNamedAPIObjectFn == NULL ||
              (api = GetNamedAPIObjectFn(sys, buf)) == NULL)
            trailer = NULL;
          else
            trailer = api->obj;
        }
      } else if ((value = NuStrIStr(args[i], "named_locator")) != NULL) {
        value += NuStrLen("named_locator") + 1;
        locator = DefinedLocators_FindIX(value);
      } else if ((value = NuStrIStr(args[i], "locator")) != NULL) {
        value += NuStrLen("locator") + 1;
        locator = NuAToI(value);
      } else if ((value = NuStrIStr(args[i], "couple_point")) != NULL) {
        value += NuStrLen("couple_point") + 1;
        couple_point = NuAToI(value);
      } else if (NuStrIStr(args[i], "dont_rotate_coupled") != NULL) {
        dont_rotate = 1;
      }
    }
  }
  if (body != NULL && trailer != NULL && locator != -1) {
    if (couple_point > -1)
      FUN_004bd190((struct JumpLinkA *)body, (struct JumpLinkB *)trailer,
                   locator, couple_point);
    else
      FUN_004bd190((struct JumpLinkA *)body, (struct JumpLinkB *)trailer,
                   locator, -1);
    if (dont_rotate != 0)
      *(u32 *)((u8 *)trailer + 0x1310) |= 0x10000000;
  }
  return 1;
}

void Uncouple_Objects(GameObject_s *body, GameObject_s *trailer);

// FUNCTION: LEGOBATMAN 0x00473510
static i32 Action_UncoupleVehicles(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  GameObject_s *body = 0;
  GameObject_s *trailer = 0;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (argc > 0) {
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "body");
      if (s != 0) {
        s = s + NuStrLen("body") + 1;
        body = GetNamedGameObjectInl(sys, s);
      } else {
        s = NuStrIStr(args[i], "trailer");
        if (s != 0) {
          s = s + NuStrLen("trailer") + 1;
          trailer = GetNamedGameObjectInl(sys, s);
        }
      }
    }
  }
  if (obj != 0) {
    body = obj;
    trailer = obj->coupled_trailer;
  }
  if (body != 0 && trailer != 0)
    Uncouple_Objects(body, trailer);
  return 1;
}

void StartBallooning(GameObject_s *obj, i32 a);
void SetBallooningHeight(GameObject_s *obj, f32 height);

// FUNCTION: LEGOBATMAN 0x004736a0
static i32 Action_SetBallooning(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  AILOCATORSET_s *set = 0;
  GameObject_s *obj = 0;
  if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
    obj = packet->owner->obj;
  if (obj == 0)
    return 0;
  if (argc <= 0)
    return 1;
  for (i32 i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "locator_set");
    if (s != 0) {
      s = s + NuStrLen("locator_set") + 1;
      set = AIPathFindLocatorSet(WORLD->aiSys2bf8, s);
    } else if (NuStrIStr(args[i], "FALSE") != 0)
      obj->b9db = -1;
  }
  if (set != 0) {
    AILOCATOR_s *locator = 0;
    if (set->locator_count != 0)
      locator =
          &((AssignLocatorAISys_s *)sys)->locators[set->locator_entries[0]];
    process->locator_set = set;
    if (locator != 0) {
      process->locator = locator;
      obj->position = *(nuvec_s *)((u8 *)locator + 0x10);
      StartBallooning(obj, 0);
      SetBallooningHeight(obj, ((nuvec_s *)((u8 *)locator + 0x10))->y);
    }
  }
  return 1;
}

// View of a TECHNO_s record as used by ChangeTechnoTarget.
struct TechnoTgtView_s {
  u8 pad0[0x82];
  u8 movement;    // 0x82
  u8 target_mode; // 0x83
  u8 pad84[0x8b - 0x84];
  u8 active : 1;  // 0x8b bit 0
  u8 visible : 1; // 0x8b bit 1
  u8 flags8b_b2 : 1;
  u8 complete : 1; // 0x8b bit 3
  u8 flags8b_hi : 4;
  char target_name[16]; // 0x8c
  u8 pad9c[0xb8 - 0x9c];
  void *controlled_object; // 0xb8
};

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void *Technos_FindTgt(struct TechnoTarget_s *techno);
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_,
                        GameObject_s **operator_object);
i32 NuStrNCpy(char *dst, const char *src, i32 n);
i32 NuStrCpy(char *dst, const char *src);

// FUNCTION: LEGOBATMAN 0x00473810
static i32 GizAction_ChangeTechnoTgt(void *unused0, void *unused1,
                                     void *unused2, char **params, i32 count) {
  void *old_controlled;
  i32 old_complete;
  i32 index;
  GIZMO_s *gizmo;
  TechnoTgtView_s *techno;
  char *techno_name = NULL;
  char *target_name = NULL;
  char old_name[16] = {0};
  i32 target_kind = 0;
  GameObject_s *operator_object = NULL;
  u8 movement = 0xff;
  for (index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "techno=");
    if (value != NULL) {
      techno_name = value + NuStrLen("techno=");
    } else if ((value = NuStrIStr(params[index], "target=")) != NULL) {
      target_name = value + NuStrLen("target=");
    } else if (NuStrICmp(value, "Move_Waggle") == 0) {
      movement = 1;
    } else if (NuStrICmp(value, "Move_Spin") == 0) {
      movement = 2;
    } else if (NuStrICmp(value, "Move_Horizontal") == 0) {
      movement = 4;
    } else if (NuStrICmp(value, "Move_Vertical") == 0) {
      movement = 3;
    } else if (NuStrICmp(value, "Move_Hold") == 0) {
      movement = 0;
    } else if (NuStrICmp(params[index], "GIZMO") == 0) {
      target_kind = 3;
    } else if (NuStrICmp(params[index], "HSPECIAL") == 0) {
      target_kind = 2;
    } else if (NuStrICmp(params[index], "CREATURE") == 0) {
      target_kind = 1;
    } else if (NuStrICmp(params[index], "NO_TARGET") == 0) {
      target_kind = -1;
    }
  }
  if (techno_name == NULL || (target_name == NULL && target_kind != -1))
    return 0;
  gizmo = GizmoFindByName(WORLD->gizmoSys2b0c,
                          GizmoGetTypeIDByName(WORLD->gizmoSys2b0c, "Techno"),
                          techno_name);
  techno = (TechnoTgtView_s *)(gizmo != NULL ? gizmo->object : NULL);
  if (techno == NULL)
    return 0;
  if (movement != 0xff)
    techno->movement = movement;
  if (target_kind == -1) {
    Techno_FindOperator(techno->controlled_object, NULL, &operator_object);
    techno->controlled_object = NULL;
    NuStrCpy(techno->target_name, "");
    techno->complete = 0;
    techno->target_mode = 0;
    if (operator_object != NULL)
      operator_object->b9db = -1;
  }
  old_controlled = techno->controlled_object;
  NuStrCpy(old_name, techno->target_name);
  old_complete = techno->complete;
  techno->controlled_object = NULL;
  NuStrNCpy(techno->target_name, target_name, sizeof(techno->target_name));
  techno->target_mode = (u8)target_kind;
  techno->complete = 0;
  GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
  if ((i32)Technos_FindTgt((struct TechnoTarget_s *)techno) == 0) {
    techno->target_mode = 0;
    if ((i32)Technos_FindTgt((struct TechnoTarget_s *)techno) == 0) {
      NuStrCpy(techno->target_name, old_name);
      techno->complete = old_complete;
      techno->target_mode = (u8)target_kind;
      techno->controlled_object = old_controlled;
    }
  }
  return 1;
}

void SetFlicker(GameObject_s *obj, f32 duration);

// FUNCTION: LEGOBATMAN 0x00473c60
static i32 Action_SetFlickerTime(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  f32 duration = 0.0f;
  GameObject_s *obj = 0;
  if (flags != 0) {
    if (packet != 0 && packet->owner != 0 && packet->owner->obj != 0)
      obj = packet->owner->obj;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "character=");
        if (s != 0) {
          s += NuStrLen("character=");
          obj = GetNamedGameObjectInl(sys, s);
        } else {
          s = NuStrIStr(args[i], "time=");
          if (s != 0) {
            s = s + NuStrLen("time") + 1;
            duration = AIParamToFloat(process, s);
          }
        }
      }
    }
    if (obj != 0)
      SetFlicker(obj, duration);
  }
  return 1;
}

struct GAMESAVE_s;
struct SUPERCOUNTER;
struct SUPERCOUNTERSAVE;

struct GIZMOPICKUPSYS_s {
  GIZMOPICKUPTYPE_s *types; // 0x00
};
// GLOBAL: LEGOBATMAN 0x00ab096c
extern SUPERCOUNTER *g_unk00ab096c;
// GLOBAL: LEGOBATMAN 0x009652d4
extern i32 g_unk009652d4; // GizmoPickupSys type index
// GLOBAL: LEGOBATMAN 0x0095fd20
extern nuvec_s v010;

i32 SuperCounter_AreaCheck(nuvec_s *pos, i32 id, char *base, char *mask,
                           i32 count);
void AddPickups(i32 type, i32 a, i32 b, i32 c, nuvec_s *pos, nuvec_s *vel,
                f32 f, i32 d, f32 g, f32 h, GameObject_s *obj, i32 e, i32 k);

struct Unk473da0Inner {
  char pad0[0x14];
  u8 count;
  char pad15[0x88 - 0x15];
  char *entries;
};
struct Unk473da0Mid {
  char pad0[8];
  Unk473da0Inner *inner;
};
struct Unk473da0Obj {
  char pad0[0x21c];
  Unk473da0Mid *mid;
};

// FUNCTION: LEGOBATMAN 0x00473da0
char *Unk_FindEntryByName(Unk473da0Obj *obj, const char *name, i32 *out_index) {
  i32 i;
  for (i = 0; i < obj->mid->inner->count; i++) {
    if (NuStrICmp(*(char **)(obj->mid->inner->entries + i * 0x28), name) == 0) {
      *out_index = i;
      return obj->mid->inner->entries + i * 0x28;
    }
  }
  return NULL;
}

struct SPECIALROUTE_s {
  u8 pad0[0x18];
  unsigned __int64 users;       // 0x18
  unsigned __int64 saved_users; // 0x20
};

// FUNCTION: LEGOBATMAN 0x00473e40
static i32 Action_ChangeSpecialRoute(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **args, int argc,
                                     int flags, f32 time) {
  i32 index = 0;
  i32 clear = 0;
  i32 restore = 0;
  SPECIALROUTE_s *route = 0;
  if (argc > 0)
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "route_name=");
      if (s != 0) {
        s += NuStrLen("route_name=");
        route = (SPECIALROUTE_s *)Unk_FindEntryByName((Unk473da0Obj *)sys, s,
                                                      &index);
      } else if (NuStrIStr(args[i], "clear_users") != 0) {
        clear = 1;
      } else if (NuStrIStr(args[i], "restore_users") != 0) {
        restore = 1;
      }
    }
  if (route == 0)
    return 1;
  if (clear != 0) {
    route->users = 0;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
      GameObject_s *o = &Obj[j];
      if ((o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0) {
        o->p4->route_mask &= ~(1 << index);
        if (o->p4->route != 0xff && o->p4->route == index)
          o->p4->route = 0xff;
      }
    }
  } else if (restore != 0) {
    if ((route->saved_users & 0x8000000000000000) != 0)
      route->users = (unsigned __int64)-1;
    else
      route->users = route->saved_users;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
      if ((Obj[j].flags1fc & 1) != 0 && (Obj[j].flags1fc & 0x1000) != 0)
        Obj[j].p4->route_mask |= 1 << index;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004740b0
static i32 Action_SetSuperCounter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **args, int argc,
                                  int flags, f32 time) {
  if (flags != 0 && packet != 0 && packet->owner != 0 &&
      packet->owner->obj != 0) {
    GameObject_s *obj = packet->owner->obj;
    if (obj != 0) {
      nuvec_s *pos = &obj->v80;
      if (SuperCounter_AreaCheck(pos, WORLD->i124, (char *)g_unk00ab096c,
                                 (char *)((u8 *)Game_ + 0x7e10), 1) == 1 &&
          g_unk009652d4 != -1)
        AddPickups(GizmoPickupSys->types[g_unk009652d4].score, 0, 0, 0, pos,
                   &v010, 0.0f, -1, 2.0f, 2000000.0f, 0, 0, 0);
    }
  }
  return 1;
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);
void SetWeaponOut(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x004741c0
static i32 Action_ZipDown(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                          AIPACKET_s *packet, char **args, int argc, int flags,
                          f32 time) {
  f32 height = 3.0f;
  f32 min_height = 3.0f;
  f32 max_height = 3.0f;
  f32 fall_chance = 0.0f;
  GameObject_s *obj = NULL;
  if (flags != 0) {
    if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL)
      obj = packet->owner->obj;
    for (i32 i = 0; i < argc; i++) {
      char *value;
      if ((value = NuStrIStr(args[i], "maxheight=")) != NULL) {
        value += NuStrLen("maxheight=");
        max_height = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(args[i], "minheight=")) != NULL) {
        value += NuStrLen("minheight=");
        min_height = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(args[i], "height=")) != NULL) {
        value += NuStrLen("height=");
        height = AIParamToFloat(process, value);
      } else if ((value = NuStrIStr(args[i], "fall_chance=")) != NULL) {
        value += NuStrLen("fall_chance=");
        fall_chance = AIParamToFloat(process, value);
      }
    }
    if (obj != NULL) {
      if (max_height > min_height)
        height = NuRandFloat() * (max_height - min_height) + min_height;
      InitSurfaceInfo(obj);
      SetObjOnSurface((GameObject_s *)obj, 0);
      obj->position.y += height;
      obj->v80 = obj->position;
      obj->v98 = obj->v80;
      plr_lastpos = obj->v80;
      obj->v8c = obj->v80;
      obj->respawn_position = obj->position;
      obj->last_safe_position = obj->position;
      *(nuvec_s *)((u8 *)obj + 0x1608) = obj->position;
      obj->velocity = v000;
      if (!(fall_chance > 0.0f) || !(NuRandFloat() < fall_chance)) {
        *(nuvec_s *)((u8 *)obj + 0x94c) = obj->position;
        *(f32 *)((u8 *)obj + 0x950) += 0.5;
        obj->b9db = 0x35;
        obj->s9d0 = 0x2a;
        SetWeaponOut(obj);
        obj->flags9e4 &= 0xfffffdff;
      }
    }
  }
  return 1;
}

GameObject_s *GetNamedGameObject(AISYS_s *aisys, char *name);
i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type);
void SpecialMove_Start(char *a, char *b, i32 idx, i32 flag);

f32 NuRandFloat(void);

// Locator record (AIPathFindLocator): position at +0x10, rotation at +0x1c,
// route info at +0x20.
struct GoToLocatorLoc_s {
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  i32 rotation;     // 0x1c
  u8 path_info[4];  // 0x20
};

// GLOBAL: LEGOBATMAN 0x00ad6920
extern i32 (*AIBigJumpToDestinationFn)(APIOBJECT_s *object, nuvec_s *pos);

// FUNCTION: LEGOBATMAN 0x00474550
static i32 Batman_Action_GoToLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                     AIPACKET_s *packet, char **params,
                                     i32 param_count, i32 first_time,
                                     f32 elapsed) {
  GoToLocatorLoc_s *locator;
  nuvec_s distance_vector;
  f32 distance_squared;
  f32 reach_distance;
  i32 use_personal_name = 0;
  i32 use_indexed_name = 0;
  i32 random_locator_count = 0;
  f32 minimum_time = 0.0f;
  f32 maximum_time = 0.0f;
  char locator_name[64];
  i32 index;
  GoToLocatorLoc_s *locator_2;
  char *value;
  GoToLocatorLoc_s *locator_3;
  GameObject_s *obj;

  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL ||
      packet->path_info.path == NULL || packet->path_info.connection == NULL)
    return 1;

  obj = packet->owner->obj;
  if (first_time != 0) {
    process->action_data_1 = 0;
    process->action_data_3 = process->locator;

    if (param_count != 0) {
      for (index = 0; index < param_count; ++index) {
        if (AIActionParseSpeedFn != NULL &&
            AIActionParseSpeedFn(params[index], &packet->goal_speed_mode) != 0)
          continue;

        if (NuStrIStr(params[index], "name") != NULL ||
            NuStrIStr(params[index], "teleport") != NULL) {
          ++index;
          if (index < param_count) {
            if (use_indexed_name != 0 &&
                packet->owner->locator_name_index != -1) {
              sprintf(locator_name, "%s_%d", params[index],
                      (i32)packet->owner->locator_name_index);
            } else if (use_personal_name != 0 &&
                       packet->owner->character != NULL) {
              sprintf(locator_name, "%s_%s", params[index],
                      packet->owner->character->file);
            } else if (random_locator_count != 0) {
              sprintf(locator_name, "%s_%d", params[index],
                      NuRand(NULL) % random_locator_count);
            } else {
              sprintf(locator_name, params[index]);
            }
            process->action_data_3 = AIPathFindLocator(sys, locator_name);
          }
          if (NuStrIStr(params[index - 1], "teleport") != NULL) {
            locator_2 = (GoToLocatorLoc_s *)process->action_data_3;
            if (locator_2 == NULL)
              return 1;
            packet->owner->position = locator_2->position;
            return 1;
          }
          continue;
        }

        if (NuStrIStr(params[index], "personal") != NULL) {
          use_personal_name = 1;
          continue;
        }
        if (NuStrIStr(params[index], "indexed") != NULL) {
          use_indexed_name = 1;
          continue;
        }

        value = NuStrIStr(params[index], "random");
        if (value != NULL) {
          value += NuStrLen("random") + 1;
          random_locator_count = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "waittime");
        if (value != NULL) {
          value += NuStrLen("waittime") + 1;
          process->action_timer = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "mintime");
        if (value != NULL) {
          value += NuStrLen("mintime") + 1;
          minimum_time = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "maxtime");
        if (value != NULL) {
          value += NuStrLen("maxtime") + 1;
          maximum_time = AIParamToFloatEx(packet, process, value);
          continue;
        }
        value = NuStrIStr(params[index], "goalrange");
        if (value != NULL) {
          value += NuStrLen("goalrange") + 1;
          packet->movement_instruction_parameter =
              AIParamToFloatEx(packet, process, value);
          continue;
        }

        if (NuStrICmp(params[index], "on_ground") == 0) {
          process->action_data_1 |= 1;
        } else if (NuStrICmp(params[index], "xz_rangecheck") == 0) {
          process->action_data_1 |= 2;
        } else if (NuStrICmp(params[index], "face_opponent") == 0) {
          process->action_data_1 |= 4;
        } else if (NuStrICmp(params[index], "ignore_path") == 0) {
          process->action_data_1 |= 8;
        } else if (NuStrICmp(params[index], "must_reach_destination") == 0) {
          process->action_data_1 |= 0x10;
        } else if (NuStrICmp(params[index], "jump") == 0) {
          process->action_data_1 |= 0x20;
        } else {
          packet->movement_instruction_parameter =
              AIParamToFloatEx(packet, process, params[index]);
        }
      }
    }

    if (process->action_timer == 0.0f) {
      if (maximum_time > minimum_time) {
        process->action_timer =
            NuRandFloat() * (maximum_time - minimum_time) + minimum_time;
      } else {
        process->action_timer = 0.01f;
      }
    }

    locator_3 = (GoToLocatorLoc_s *)process->action_data_3;
    if (locator_3 == NULL)
      return 1;

    if ((process->action_data_1 & 8) != 0) {
      AIMoveInstruction(packet, &locator_3->position, 0.0f,
                        (AIPATHINFO *)locator_3->path_info, 7,
                        packet->movement_instruction_parameter);
    } else {
      AIMoveInstruction(packet, &locator_3->position, 0.0f,
                        (AIPATHINFO *)locator_3->path_info, 1,
                        packet->movement_instruction_parameter);
    }

    process->action_pos.x = 0.0f;
    process->action_pos.y = 0.0f;
    process->action_pos.z = 1.0f;
    NuVecRotateY(&process->action_pos, &process->action_pos,
                 locator_3->rotation);
    NuVecAdd(&process->action_pos, &process->action_pos, &locator_3->position);
    return 0;
  }
  locator = (GoToLocatorLoc_s *)process->action_data_3;
  if (locator == NULL)
    return 1;

  if ((process->action_data_1 & 0x20) != 0)
    obj->p112c->buttons8 |= g_unk0095f728;

  if ((process->action_data_1 & 8) != 0) {
    AIMoveInstruction(packet, &locator->position, 0.0f,
                      (AIPATHINFO *)locator->path_info, 7,
                      packet->movement_instruction_parameter);
  } else {
    AIMoveInstruction(packet, &locator->position, 0.0f,
                      (AIPATHINFO *)locator->path_info, 1,
                      packet->movement_instruction_parameter);
  }

  if ((process->action_data_1 & 4) != 0 && packet->opponent != NULL)
    packet->movement_look_target = &packet->opponent->position;
  if ((process->action_data_1 & 1) == 0 ||
      ((GameObject_s *)packet->owner)->b24d != 0) {
    distance_squared =
        (process->action_data_1 & 2) != 0
            ? NuVecXZDistSqr(&packet->terrain_origin, &locator->position,
                             &distance_vector)
            : NuVecDistSqr(&packet->terrain_origin, &locator->position,
                           &distance_vector);
    reach_distance = packet->movement_instruction_parameter + ai_moveradius;
    reach_distance =
        elapsed *
            ((GameObject_s *)packet->owner)->horizontal_velocity_magnitude +
        reach_distance;
    if (distance_squared < reach_distance * reach_distance) {
      if ((process->action_data_1 & 4) == 0 || packet->opponent == NULL)
        packet->movement_look_target = &process->action_pos;
      if (process->action_timer > 0.0f) {
        process->action_timer -= elapsed;
        if (process->action_timer < 0.0f)
          process->action_timer = 0.0f;
      } else {
        return 1;
      }
    } else if ((packet->flags & 0x400000) != 0 &&
               (process->action_data_1 & 0x10) != 0 &&
               AIBigJumpToDestinationFn != NULL &&
               AIBigJumpToDestinationFn((APIOBJECT_s *)packet->owner,
                                        &locator->position) != 0) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00474e00
static i32 Action_EngageBlowup(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                               AIPACKET_s *packet, char **args, int argc,
                               int flags, f32 time) {
  char *name = NULL;
  GameObject_s *obj;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (flags != 0) {
    packet->movement_instruction_parameter = idealgoalrange;
    process->action_data_5 = engagefiretime;
    for (i32 i = 0; i < argc; i++) {
      char *s = NuStrIStr(args[i], "name");
      if (s != NULL)
        name = s + 5;
      else if ((s = NuStrIStr(args[i], "fireinterval")) != NULL)
        process->action_data_5 = AIParamToFloat(process, s + 13);
      else if (NuStrIStr(args[i], "predictive") != NULL)
        process->action_data_1 = 1;
    }
    process->action_timer = NuRandFloat() * process->action_data_5;
    if (name != NULL) {
      GIZMO_s *gizmo =
          GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, name);
      if (gizmo != NULL && gizmo->object != NULL)
        process->action_data_3 = (u8 *)gizmo->object + 0x58;
    }
    if (process->action_data_3 != NULL) {
      obj->flags140c |= 0x100000;
      obj->f1204 = NuRandFloat() * process->action_data_5;
    }
  }
  if (process->action_data_3 != NULL) {
    packet->movement_look_target = (nuvec_s *)process->action_data_3;
    process->action_timer -= time;
    obj->aim_target = *(nuvec_s *)process->action_data_3;
    obj->flags140c |= 0x80200;
    if (process->action_timer <= 0.0f) {
      obj->predictive_aim = process->action_data_1;
      process->action_timer = NuRandFloat() * process->action_data_5 +
                              process->action_data_5 * 0.5f;
      obj->p112c->buttons8 |= g_unk0095f72c;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475050
static i32 Action_EngageLocator(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  char *name = NULL;
  GameObject_s *obj;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (flags != 0) {
    packet->movement_instruction_parameter = idealgoalrange;
    process->action_data_5 = engagefiretime;
    if (packet->process.locator->name != NULL)
      name = packet->process.locator->name;
    if (argc != 0) {
      for (i32 i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name");
        if (s != NULL)
          name = s + 5;
        else if ((s = NuStrIStr(args[i], "fireinterval")) != NULL)
          process->action_data_5 = AIParamToFloat(process, s + 13);
        else if (NuStrIStr(args[i], "predictive") != NULL)
          process->action_data_1 = 1;
      }
      process->action_timer = NuRandFloat() * process->action_data_5;
    }
    if (name != NULL) {
      u8 *locator = (u8 *)AIPathFindLocator(sys, name);
      if (locator != NULL)
        process->action_data_3 = locator + 0x10;
    }
    if (process->action_data_3 != NULL) {
      obj->flags140c |= 0x100000;
      obj->f1204 = NuRandFloat() * process->action_data_5;
    }
  }
  if (process->action_data_3 != NULL) {
    packet->movement_look_target = (nuvec_s *)process->action_data_3;
    process->action_timer -= time;
    obj->aim_target = *(nuvec_s *)process->action_data_3;
    obj->flags140c |= 0x80200;
    if (process->action_timer <= 0.0f) {
      obj->predictive_aim = process->action_data_1;
      process->action_timer = NuRandFloat() * process->action_data_5 +
                              process->action_data_5 * 0.5f;
      obj->p112c->buttons8 |= g_unk0095f72c;
    }
  }
  return 1;
}
void PointAlongSpline(struct nugspline_s *spline, f32 along, nuvec_s *position,
                      u16 *angle, u16 *pitch, i32 looping);
void GameObjectOrigin(GameObject_s *object);

void BotanicGardens_D_FireSeed(GameObject_s *obj, i32 type);

// FUNCTION: LEGOBATMAN 0x004752b0
static i32 Action_FireSeed(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                           AIPACKET_s *packet, char **args, int argc, int flags,
                           f32 time) {
  i32 type = 0;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    if (NuStrICmp(args[i], "type=character") == 0)
      type = 0;
    else if (NuStrICmp(args[i], "type=buildit") == 0)
      type = 1;
  }
  BotanicGardens_D_FireSeed(obj, type);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475350
static i32 Action_StartSpecialMove(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                   AIPACKET_s *packet, char **args, int argc,
                                   int flags, f32 time) {
  i32 move_flags = 0;
  GameObject_s *opponent = 0;
  if (packet == 0 || packet->owner == 0 || packet->owner->obj == 0)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (flags != 0) {
    packet->movement_instruction_parameter = idealgoalrange;
    *(f32 *)((u8 *)process + 0x74) = engagefiretime;
    for (i32 i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp(args[i], "opponent=myopponent") == 0) {
        APIOBJECT_s *opp = *(APIOBJECT_s **)(obj->process290 + 0xe4);
        if (opp != 0)
          opponent = opp->obj;
      } else if ((s = NuStrIStr(args[i], "opponent")) != 0) {
        opponent = GetNamedGameObject(sys, s + 9);
      } else if (NuStrICmp(args[i], "button=ACTION") == 0) {
      } else if (NuStrICmp(args[i], "button=SPECIAL") == 0) {
        move_flags |= 0x200;
      } else if (NuStrICmp(args[i], "AIFORCEOVERRIDE") == 0) {
        move_flags |= 0x100;
      }
    }
    if (opponent != 0 && obj->b9db != g_unk0096052c) {
      i32 move =
          SpecialMove_Check((char *)obj, (char *)opponent, move_flags, -1);
      if (move != -1)
        SpecialMove_Start((char *)obj, (char *)opponent, move, 1);
    }
  }
  return 1;
}
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
Unk00ad1080 *SuperCarry_FindCoopCarryByObj(struct GameObject_s *obj);
struct CableTargetView;

struct DOOR_s {
  u8 pad0[0xfb];
  u8 locked; // 0xfb, Action_ActivateDoor: set from "FALSE"
};

DOOR_s *Door_FindByName(WORLDINFO_s *wi, char *name);
void FUN_006158f0(WORLDINFO_s *wi, DOOR_s *door, GameObject_s *a, i32 b);

void ReleaseTakeOver(GameObject_s *obj, i32 a);

// FUNCTION: LEGOBATMAN 0x00475500
i32 Unk00475500(i32 a, i32 b, AIPACKET_s *packet) {
  GameObject_s *obj;
  f32 radius;
  f32 limit;
  f32 hi;
  f32 lo;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (obj->b9db != 0x3c) {
    if (player->coupled_trailer != NULL) {
      GameObject_s *other = player->coupled_trailer;
      if (other->p1158 == NULL) {
        if (obj->p1158 == NULL || obj->p1158 == other) {
          radius = *(f32 *)((u8 *)other + 0x3b0);
          if (*(f32 *)((u8 *)player + 0x3b0) > radius)
            radius = *(f32 *)((u8 *)player + 0x3b0);
          limit = radius + radius + *(f32 *)((u8 *)obj + 0x3b0) + (f64)0.1f;
          FollowAPIObject((APIOBJECT_s *)obj, other, 0, 0.0f);
          if (NuVecXZDistSqr(&packet->terrain_origin, &other->v80, NULL) <
              limit * limit) {
            if (other->upper_position.y > player->upper_position.y)
              hi = other->upper_position.y;
            else
              hi = player->upper_position.y;
            if (other->lower_position.y < player->lower_position.y)
              lo = other->lower_position.y;
            else
              lo = player->lower_position.y;
            if (obj->v80.y < hi && obj->v80.y > lo) {
              TakeOverGameObject(obj, other, 1, 0);
              return 0;
            }
          }
        } else {
          ReleaseTakeOver(obj, 1);
          return 0;
        }
      }
    }
    return 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00475700
i32 Action_MakeTargetableByTorps(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  if (packet != NULL && packet->owner != NULL && packet->owner->obj != NULL) {
    if (flags) {
      GameObject_s *target = NULL;
      i32 on = 1;
      i32 i;
      for (i = 0; i < argc; i++) {
        char *s = NuStrIStr(args[i], "name=");
        if (s != NULL) {
          s += NuStrLen("name=");
          target = GetNamedGameObjectInl(sys, s);
        } else if (NuStrIStr(args[i], "FALSE") != NULL)
          on = 0;
      }
    }
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004757c0
i32 Action_ActivateDoor(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                        AIPACKET_s *packet, char **args, int argc, int flags,
                        f32 time) {
  i32 i;
  DOOR_s *door = NULL;
  i32 activate = 1;
  for (i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != NULL) {
      s += NuStrLen("name=");
      door = Door_FindByName(WORLD, s);
    }
    if (NuStrIStr(args[i], "FALSE") != NULL)
      activate = 0;
  }
  if (door != NULL)
    door->locked = (activate == 0);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475880
i32 FUN_00475880(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time) {
  i32 i;
  for (i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != NULL)
      s += NuStrLen("name=");
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x004758e0
i32 FUN_004758e0(AISYS_s *sys, AISCRIPTPROCESS_s *process, AIPACKET_s *packet,
                 char **args, int argc, int flags, f32 time) {
  GameObject_s *obj;
  i32 i;

  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  if (flags) {
    process->action_data_4 = 4.0f;
    process->action_data_2 = 2;
    process->action_data_6 = obj->u246;
    process->action_data_7 = 0x2aaa;
    for (i = 0; i < argc; i++) {
      char *s;
      if (NuStrICmp(args[i], "spray") == 0) {
        process->action_data_1 = 1;
      } else if ((s = NuStrIStr(args[i], "time=")) != NULL) {
        process->action_data_4 = AIParamToFloat(process, s + 5);
      } else if ((s = NuStrIStr(args[i], "roty")) != NULL) {
        s += NuStrLen("roty") + 1;
        process->action_data_6 = (u16)AIParamToFloat(process, s);
        process->action_data_6 =
            (u16)(process->action_data_6 * 182.04444885253906);
      }
    }
  }
  if (process->action_data_1 == 0) {
    process->action_timer = FRAMETIME + process->action_timer;
    if (process->action_timer >= process->action_data_4)
      return 1;
    if (packet->opponent == NULL)
      return 0;
    obj->facing_angle =
        NuAtan2D(((GameObject_s *)packet->opponent)->v80.x - obj->v80.x,
                 ((GameObject_s *)packet->opponent)->v80.z - obj->v80.z);
    GameObjectSetCanUse(obj, 0, 9, 2, 0.0f);
    obj->p112c->buttons8 |= g_unk0095f730;
    *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    return 0;
  } else if (process->action_data_1 == 1) {
    process->action_timer = FRAMETIME + process->action_timer;
    if (process->action_timer >= process->action_data_4)
      return 1;
    *(u16 *)&obj->facing_angle =
        (u16)(NuSinApprox((i32)(process->action_timer * 65536.0 *
                                process->action_data_2 /
                                process->action_data_4)) *
              process->action_data_7) +
        process->action_data_6;
    GameObjectSetCanUse(obj, 0, 9, 2, 0.0f);
    obj->p112c->buttons8 |= g_unk0095f730;
    *(u32 *)((u8 *)obj->p112c + 4) |= g_unk0095f730;
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475c50
static i32 Action_GoThroughDoor(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                AIPACKET_s *packet, char **args, int argc,
                                int flags, f32 time) {
  char *name = NULL;
  i32 i;
  for (i = 0; i < argc; i++) {
    char *s = NuStrIStr(args[i], "Name=");
    if (s != NULL)
      name = s + NuStrLen("Name=");
  }
  if (name != NULL) {
    DOOR_s *door = Door_FindByName(WORLD, name);
    if (door != NULL)
      FUN_006158f0(WORLD, door, 0, 1);
  }
  return 1;
}

void GameObjectOrigin(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00475cf0
static i32 Action_UpdatePathInfo(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  i32 reset = 0;
  GameObject_s *obj;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  obj = packet->owner->obj;
  for (i32 i = 0; i < argc; i++) {
    char *value = NuStrIStr(args[i], "character=");
    if (value != NULL)
      obj = GetNamedGameObjectInl(sys, value + 10);
    else if (NuStrICmp("reset_route", args[i]) == 0)
      reset = 1;
  }
  if (obj != NULL) {
    if (reset) {
      obj->b3cc = 0xff;
      obj->b3cd = 0;
    }
    GameObjectOrigin(obj);
    AISysGetCharacterPathPos(WORLD->aiSys2bf8, obj,
                             (AIPACKET_s *)obj->process290, 0xff, 1);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00475e20
static void *Condition_GotCnxCapabilityInit(AISYS_s *sys, char *name,
                                            AISCRIPT_s *script) {
  if (name != NULL)
    return (void *)AIPathCnxTypeFromName(name);
  return NULL;
}

struct Unk6af250Obj;
struct Unk6af250Arg;
struct CC_Obj_s;
struct Slot006a7200;
struct Obj00663ec0;
struct Ent00663ec0;
struct Unk5e0870Obj;
void AILocatorSet_CheckLocatorsStillAssigned(Unk6af250Obj *obj,
                                             Unk6af250Arg *arg);
extern "C" f32 NuFsqrt(f32 f);
i32 Hub_GetRandomCharType();
u16 GetGenericGoon(i32 second, i32 random);
AILOCATOR_s *LocalGetRandomLocator(AILOCATOR_s **locators, i32 count,
                                   f32 clip_radius, nuvec_s *position,
                                   f32 max_distance, i32 outside_camera,
                                   f32 max_delta_y, f32 min_delta_y);
Slot006a7200 *FUN_006a7200(char *obj, i32 type, f32 a, f32 b, f32 c);
void CreateCrateDebrisPart(CC_Obj_s *obj, f32 y_offset, f32 arg3);
void PlayJumpSfx(GameObject_s *object, i32 type);

void Ledge_SetPlayerAttach(Unk5e0870Obj *o, nuvec_s *pos, u16 angle);
Ent00663ec0 *FUN_00663ec0(Obj00663ec0 *obj, void *key);
extern numtx_s numtx_identity;
// GLOBAL: LEGOBATMAN 0x00960684
extern i32 g_unk00960684[2];
// GLOBAL: LEGOBATMAN 0x0096068c
extern i32 g_unk0096068c[2];
// GLOBAL: LEGOBATMAN 0x009618f4
extern i16 g_unk009618f4;
// GLOBAL: LEGOBATMAN 0x009618fc
extern i16 g_unk009618fc;

struct CreateCreaturesLedge_s {
  u8 pad0[8];
  nuvec_s position; // 0x08
  u8 pad14[0x44 - 0x14];
  u16 angle; // 0x44
};

// FUNCTION: LEGOBATMAN 0x00475e40
static i32 Action_CreateCreatures(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                  AIPACKET_s *packet, char **params,
                                  i32 param_count, i32 first_time,
                                  f32 elapsed) {
  nuvec_s position;
  i32 index;
  i32 minimum = -1;
  i32 maximum = -1;
  i32 model_count = 0;
  i32 grouped = 1;
  i32 count = 1;
  i32 offset_applied = 0;
  i32 surface = 1;
  i32 onscreen = 0;
  i32 cheap = 0;
  i32 no_gun = 0;
  i32 ballooning = 0;
  i32 start_locator = 0;
  AILOCATOR_s *after_spawn_locator = NULL;
  AILOCATOR_s *locators[64] = {NULL};
  i32 locator_count = 0;
  i32 creature_set = 0;
  Unk0045c150Item *zipups[32];
  i16 models[10];
  char script[64] = "default";
  f32 xspacing = 0.8f;
  f32 zspacing = 0.8f;
  nuvec_s offset = {0.0f, 0.0f, 0.0f};
  char *state = NULL;
  GameObject_s *rider = NULL;
  i32 across = 2;
  AIPATHINFO *path = NULL;
  i32 yaw = 0;
  f32 crate_height = 0.0f;
  f32 crate_delay = 0.0f;
  i32 zipup_count = 0;
  f32 delay = 0.0f;
  i32 zipdown = 0;
  f32 fall_chance = 0.0f;
  i32 nearest = 0;
  i32 offscreen = 0;
  f32 max_range = 1000000000.0f;
  i32 inherit = 1;
  f32 min_dy = 1000000000.0f;
  AILOCATORSET_s *locator_set = NULL;
  f32 max_dy = 1000000000.0f;
  i64 add_capabilities = 0;
  i64 remove_capabilities = 0;
  CreateCreaturesLedge_s *ledge = NULL;
  GIZOBSTACLE_s *ride_object = NULL;
  PLAYERITEMTYPE_s *items[4] = {NULL};
  f32 scale = -1.0f;
  i32 item_count = 0;
  if (first_time != 0) {
    if (packet != NULL && packet->owner != NULL) {
      path = (AIPATHINFO *)&packet->path_info.path;
      position = packet->owner->position;
      yaw = ((GameObject_s *)packet->owner)->u246;
    }
    for (index = 0; index < param_count; ++index) {
      char *value;
      if ((value = NuStrIStr(params[index], "scale")) != NULL) {
        scale = AIParamToFloat(process, value + 6);
      }
      if ((value = NuStrIStr(params[index], "mingroupsize")) != NULL) {
        minimum = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(params[index], "maxgroupsize")) != NULL) {
        maximum = (i32)AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(params[index], "groupsize")) != NULL) {
        count = (i32)AIParamToFloat(process, value + 10);
      } else if ((value = NuStrIStr(params[index], "start_locator_set=")) !=
                 NULL) {
        value += 18;
        if (NuStrICmp("myset", value) == 0) {
          locator_set = process->locator_set;
        } else {
          locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, value);
        }
        if (locator_set != NULL) {
          start_locator = 1;
        }
      } else if ((value = NuStrIStr(params[index], "set_locatorset=")) !=
                 NULL) {
        locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, value + 15);
      } else if (NuStrICmp("dont_inherit_locator_set", params[index]) == 0) {
        inherit = 0;
      } else if ((value = NuStrIStr(params[index], "locator_set=")) != NULL) {
        value += 12;
        if (NuStrICmp("myset", value) == 0) {
          locator_set = process->locator_set;
        } else {
          locator_set = AIPathFindLocatorSet(WORLD->aiSys2bf8, value);
        }
        if (locator_set != NULL) {
          i32 i;
          AILocatorSet_CheckLocatorsStillAssigned((Unk6af250Obj *)sys,
                                                  (Unk6af250Arg *)locator_set);
          i32 set_count = locator_set->locator_count;
          for (i = 0; i < set_count && locator_count < 64; ++i) {
            if (locator_set->assigned[i] == 0xff) {
              locators[locator_count++] =
                  &((AssignLocatorAISys_s *)sys)
                       ->locators[locator_set->locator_entries[i]];
            }
          }
        }
      } else if ((value = NuStrIStr(params[index], "locator=")) != NULL) {
        if (locator_count < 64) {
          AILOCATOR_s *locator;
          value += 8;
          if (NuStrICmp("mylocator", value) == 0) {
            locator = process->locator;
          } else {
            locator = AIPathFindLocator(sys, value);
          }
          if (locator != NULL) {
            locators[locator_count++] = locator;
          }
        }
      } else if ((value = NuStrIStr(params[index], "setlocator_afterspawn=")) !=
                 NULL) {
        after_spawn_locator = AIPathFindLocator(sys, value + 22);
      } else if ((value = NuStrIStr(params[index], "max_range_to_player=")) !=
                 NULL) {
        max_range = AIParamToFloat(process, value + 20);
      } else if ((value = NuStrIStr(params[index], "mindy=")) != NULL) {
        min_dy = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[index], "maxdy=")) != NULL) {
        max_dy = AIParamToFloat(process, value + 6);
      } else if ((value = NuStrIStr(params[index], "zipup")) != NULL) {
        if (locator_count < 32) {
          Unk0045c150Item *zipup;
          value += 6;
          zipup = FindSpawnZipUp(value);
          if (zipup != NULL) {
            zipups[zipup_count++] = zipup;
          }
        }
      } else if ((value = NuStrIStr(params[index], "ledge=")) != NULL) {
        GIZMO_s *gizmo =
            GizmoFindByName(WORLD->gizmoSys2b0c, ledge_gizmotype_id, value + 6);
        if (gizmo != NULL) {
          ledge = (CreateCreaturesLedge_s *)gizmo->object;
        }
      } else if ((value = NuStrIStr(params[index], "itemtype=")) != NULL) {
        if (item_count < 4) {
          value += 9;
          if (NuStrICmp(value, "NONE") == 0) {
            items[item_count] = (PLAYERITEMTYPE_s *)-1;
          } else {
            items[item_count] =
                PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName(value));
          }
          if (items[item_count] != NULL) {
            item_count++;
          }
        }
      } else if (NuStrIStr(params[index], "type=randommap") != NULL) {
        if (WORLD->current_level->flags & 0x1000000) {
          i16 model = Hub_GetRandomCharType();
          if (model != -1 && model_count < 10) {
            models[model_count++] = model;
          }
        }
      } else if (NuStrIStr(params[index], "type=generic_goon") != NULL) {
        if (model_count < 10) {
          i32 in_hub = (WORLD->current_level->flags >> 24) & 1;
          i16 model = GetGenericGoon(1, in_hub);
          if (model != -1) {
            models[model_count++] = model;
          }
        }
      } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
        value += 5;
        if (g_unk00ad68ec != NULL && g_unk00ad68fc != NULL) {
          if (WORLD->current_level->flags & 0x1000000) {
            i32 model = CharIDFromName(value);
            if (model > -1 && apicharsys->playermodelids[model] != -1 &&
                model_count < 10) {
              models[model_count++] = model;
            }
          } else {
            u16 type = g_unk00ad68ec(value);
            if (type != 0xff) {
              i16 model = ((i32 (*)(u8))g_unk00ad68fc)(type);
              if (model != -1 && model_count < 10) {
                models[model_count++] = model;
              }
            }
          }
        }
      } else if ((value = NuStrIStr(params[index], "state=")) != NULL) {
        state = value + 6;
      } else if ((value = NuStrIStr(params[index], "script")) != NULL) {
        NuStrCpy(script, value + 7);
      } else if ((value = NuStrIStr(params[index], "xspacing")) != NULL) {
        xspacing = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "zspacing")) != NULL) {
        zspacing = AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "xoffset")) != NULL) {
        offset.x = AIParamToFloat(process, value + 8);
      } else if ((value = NuStrIStr(params[index], "yoffset")) != NULL) {
        offset.y = AIParamToFloat(process, value + 8);
      } else if ((value = NuStrIStr(params[index], "zoffset")) != NULL) {
        offset.z = AIParamToFloat(process, value + 8);
      } else if ((value = NuStrIStr(params[index], "nacross")) != NULL) {
        across = (i32)AIParamToFloat(process, value + 8);
      } else if (NuStrIStr(params[index], "addtoset=myset") != NULL) {
        creature_set = process->creature_set;
      } else if ((value = NuStrIStr(params[index], "addtoset=")) != NULL) {
        creature_set = (i32)AIParamToFloat(process, value + 9);
      } else if ((value = NuStrIStr(params[index], "crate_height=")) != NULL) {
        crate_height = AIParamToFloat(process, value + 13);
      } else if ((value = NuStrIStr(params[index], "crate_delay=")) != NULL) {
        crate_delay = AIParamToFloat(process, value + 12);
      } else if (NuStrICmp("not_grouped", params[index]) == 0) {
        grouped = 0;
      } else if (NuStrICmp("dont_set_on_surface", params[index]) == 0) {
        surface = 0;
      } else if (NuStrICmp("zipdown", params[index]) == 0) {
        zipdown = 1;
        surface = 0;
      } else if (NuStrICmp("nearest_player", params[index]) == 0) {
        nearest = 1;
      } else if (NuStrICmp("off_screen", params[index]) == 0 ||
                 NuStrICmp("offscreen", params[index]) == 0) {
        offscreen = 1;
      } else if (NuStrICmp("on_screen", params[index]) == 0) {
        onscreen = 1;
      } else if ((value = NuStrIStr(params[index], "fall_chance=")) != NULL) {
        fall_chance = AIParamToFloat(process, value + 12);
      } else if (NuStrICmp("CheapAsChips", params[index]) == 0) {
        cheap = 1;
      } else if (NuStrIStr(params[index], "ridden_by=myself") != NULL) {
        if (packet != NULL && packet->owner != NULL) {
          rider = packet->owner->obj;
        }
      } else if ((value = NuStrIStr(params[index], "ridden_by=")) != NULL) {
        rider = GetNamedGameObject(sys, value + 10);
      } else if (NuStrICmp("no_gun", params[index]) == 0) {
        no_gun = 1;
      } else if (NuStrICmp("ballooning", params[index]) == 0) {
        ballooning = 1;
        surface = 0;
      } else if ((value = NuStrIStr(params[index], "lose_capability=")) !=
                 NULL) {
        value += NuStrLen("lose_capability=");
        remove_capabilities |= AIPathCnxTypeFromName(value);
      } else if ((value = NuStrIStr(params[index], "capability=")) != NULL) {
        value += NuStrLen("capability=");
        add_capabilities |= AIPathCnxTypeFromName(value);
      }
      if ((value = NuStrIStr(params[index], "rideobject=")) != NULL) {
        ride_object =
            GizObstacle_FindByName(WORLD->giz_obstacle_sys, value + 11);
      }
    }
    if (minimum >= 0) {
      if (maximum >= 0 && maximum > minimum) {
        count = NuRand(NULL) % (maximum + 1 - minimum) + minimum;
      } else if (maximum < 0 || maximum == minimum) {
        count = minimum;
      }
    }
    while (count != 0) {
      i16 model;
      AILOCATOR_s *locator;
      Unk0045c150Item *zipup;
      if (locator_count == 0 && zipup_count == 0 && rider == NULL &&
          start_locator == 0 && ledge == NULL && ride_object == NULL) {
        break;
      }
      if (model_count == 0) {
        break;
      }
      model = models[NuRand(NULL) % model_count];
      if (WORLD->current_level->flags & 0x1000000) {
        if (model == Player[0]->character_id ||
            model == Player[1]->character_id || model == g_unk00960684[0] ||
            model == g_unk00960684[1] || model == g_unk0096068c[0] ||
            model == g_unk0096068c[1]) {
          break;
        }
      }
      locator = NULL;
      zipup = NULL;
      if (locator_count != 0 || start_locator != 0) {
        if (start_locator != 0 && locator_set != NULL) {
          locator = (AILOCATOR_s *)Unk44cf80((Unk44cf80A *)locator_set,
                                             (Unk44cf80B *)sys);
        } else {
          f32 clip_radius;
          if (offscreen != 0) {
            clip_radius = 0.5f + apicharsys->char_data[model].collision_radius;
          } else {
            clip_radius = 0.0f;
          }
          if (nearest != 0) {
            locator = (AILOCATOR_s *)LocalGetNearestLocator(
                (AILOCATOR **)locators, locator_count, clip_radius,
                &player->position, max_range, onscreen, max_dy, min_dy);
          } else if (max_range == 1000000000.0f) {
            locator = LocalGetRandomLocator(locators, locator_count,
                                            clip_radius, NULL, 1000000000.0f,
                                            onscreen, max_dy, min_dy);
          } else {
            locator = LocalGetRandomLocator(
                locators, locator_count, clip_radius, &player->v80, max_range,
                onscreen, max_dy, min_dy);
          }
        }
        if (locator == NULL) {
          break;
        }
        path = &locator->path_info;
        position = locator->position;
        yaw = (u16)locator->rotation;
        offset_applied = 0;
      } else if (zipup_count != 0) {
        zipup = LocalGetRandomSpawnZipUp(zipups, zipup_count);
        if (zipup == NULL) {
          break;
        }
        path = NULL;
        position = zipup->lower_position;
        surface = 0;
      } else if (rider != NULL) {
        path = (AIPATHINFO *)&((AIPACKET_s *)rider->process290)->path_info.path;
        position = ((AIPACKET_s *)rider->process290)->last_path_position;
        yaw = rider->u246;
      }
      if (ledge != NULL) {
        position = ledge->position;
        path = NULL;
        surface = 0;
        yaw = ledge->angle;
      }
      if (offset_applied == 0 &&
          (offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f)) {
        NuVecRotateY(&offset, &offset, (u16)yaw);
        NuVecAdd(&position, &position, &offset);
        offset_applied = 1;
      }
      if (count > 0) {
        Slot006a7200 *group = NULL;
        i32 member;
        i32 members = grouped != 0 ? count : 1;
        count -= members;
        for (member = 0; member < members; ++member) {
          GameObject_s *object;
          PLAYERITEMTYPE_s *item;
          if (member == 0 && members > 1) {
            group =
                FUN_006a7200((char *)sys, across, xspacing, zspacing,
                             apicharsys->char_data[model].character->run_speed);
          }
          item = NULL;
          if (item_count != 0) {
            item = items[qrand() / (0xffff / item_count + 1)];
          }
          object = AddDynamicCreature(
              model, &position, (u16)yaw, script, (AIPATHINFO_s *)path,
              (struct DynGroup *)group, surface, NULL, NULL, 0, creature_set,
              (PLAYERITEMTYPE_s *)item);
          if (object != NULL) {
            if (state != NULL) {
              AIScriptSetBaseScriptStateByName(
                  (AISCRIPTPROCESS_s *)object->process290, state);
            }
            AISCRIPTPROCESS_s *object_process =
                (AISCRIPTPROCESS_s *)object->process290;
            object_process->locator = locator;
            if (inherit != 0) {
              object_process->locator_set = locator_set;
            }
            if (no_gun != 0) {
              object->flags140c &= ~0x40;
            }
            if (crate_height != 0.0f) {
              CreateCrateDebrisPart((CC_Obj_s *)object, crate_height, delay);
            }
            delay += crate_delay;
            if (locator_set != NULL && object_process->locator != NULL) {
              i32 i;
              for (i = 0; i < locator_set->locator_count; ++i) {
                if (locator_set->locator_entries[i] ==
                    object_process->locator -
                        ((AssignLocatorAISys_s *)sys)->locators) {
                  locator_set->assigned[i] = object->b259;
                  break;
                }
              }
            }
            if (after_spawn_locator != NULL) {
              object_process->locator = after_spawn_locator;
            }
            if (scale != -1.0f) {
              object->f152c = scale;
              *(f32 *)((u8 *)object + 0x1560) = scale;
              object->scale = *(f32 *)((u8 *)object->p54 + 0x3c) * scale;
            }
            if (zipup != NULL) {
              Unk0045c150Item *attached_zipup;
              nuvec_s *hook;
              f32 dx;
              f32 dz;
              i32 rotation;
              i32 angle;
              object->techno = (TECHNO_s *)zipup;
              zipup->in_use = 1;
              attached_zipup = (Unk0045c150Item *)object->techno;
              object->flags9e4 |= 0x20;
              object->b9db = 0x47;
              object->s9d0 = 0x2a;
              object->facing_angle =
                  NuAtan2D(attached_zipup->upper_position.x -
                               attached_zipup->lower_position.x,
                           attached_zipup->upper_position.z -
                               attached_zipup->lower_position.z);
              object->flags130c |= 0x80000;
              object->velocity.y = 0.0f;
              if (object->weapon_scale < 1.0f) {
                object->weapon_scale_state = 1;
              } else {
                object->weapon_scale_state = 0;
              }
              object->f98c = 0.0f;
              PlaySfx("ZipUp", &object->v80);
              PlayJumpSfx(object, 0);
              object->b131c = 0;
              hook = &((Unk0045c150Item *)object->techno)->hook_origin;
              dx = hook->x - attached_zipup->lower_position.x;
              dz = hook->z - attached_zipup->lower_position.z;
              angle = NuAtan2D(hook->y - attached_zipup->lower_position.y,
                               NuFsqrt(dx * dx + dz * dz));
              rotation = 0x4000 - abs(angle);
              if (angle < 0) {
                rotation = -rotation;
              }
              *(i16 *)((u8 *)object + 0x9c8) = rotation;
            } else if (zipdown != 0) {
              if (!(fall_chance > 0.0f && NuRandFloat() < fall_chance)) {
                object->b9db = 0x35;
                void **animations = (void **)object->p50->p0c;
                if (animations[0xbd] != NULL) {
                  object->s9d0 = 0xbd;
                } else if (animations[0x2a] != NULL) {
                  object->s9d0 = 0x2a;
                } else {
                  object->s9d0 = animations[0xb2] != NULL ? 0xb2 : 5;
                }
                *(nuvec_s *)((u8 *)object + 0x94c) = object->upper_position;
                SetWeaponOut(object);
              }
            } else if (ledge != NULL) {
              GameObjectSetCanUse(object, ledge, 6, 0, 1.0f);
              ledge = (CreateCreaturesLedge_s *)Ledge_AttachPoint(
                  object, WORLD, (f32 *)&position, NULL, NULL, &yaw, 0, 0, 0);
              if (ledge != NULL) {
                object->b9db = (char)g_unk0096048c;
                object->techno = (TECHNO_s *)ledge;
                if (g_unk009618f4 != -1 &&
                    ((void **)object->p50->p0c)[g_unk009618f4] != NULL) {
                  object->s9d0 = g_unk009618f4;
                  object->f988 = AnimDuration(object->character_id,
                                              object->s9d0, 0.0f, 0.0f, 1);
                } else {
                  object->s9d0 = g_unk009618fc;
                }
                Ledge_SetPlayerAttach((Unk5e0870Obj *)object, &position,
                                      yaw + 0x8000);
                if (object->s9d0 == g_unk009618f4) {
                  ResetAnimPacket((ANIMPACKET_s *)((u8 *)object + 8), -1);
                  object->yaw58 = object->u246 = object->facing_angle;
                }
              }
            }
            if (ride_object != NULL) {
              FUN_00663ec0((Obj00663ec0 *)object, ride_object);
            }
            if (cheap != 0) {
              object->flags1fc |= 0x420;
            }
            if (rider != NULL) {
              TakeOverGameObject(rider, object, 0, 1);
            } else if (ballooning != 0) {
              StartBallooning(object, 0);
              if (locator != NULL) {
                SetBallooningHeight(object, locator->position.y);
              }
            }
            if (add_capabilities != 0) {
              object->capabilities |= (u32)add_capabilities;
            }
            if (remove_capabilities != 0) {
              object->capabilities &= ~(u32)remove_capabilities;
            }
          }
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00477ab0
static i32 Action_CycleCharacter(AISYS_s *sys, AISCRIPTPROCESS_s *process,
                                 AIPACKET_s *packet, char **args, int argc,
                                 int flags, f32 time) {
  i32 single_switch = 0;
  if (packet == NULL || packet->owner == NULL || packet->owner->obj == NULL)
    return 1;
  GameObject_s *obj = packet->owner->obj;
  if (FreePlay == 0 || obj->b24c == -1)
    return 1;
  if (flags != 0) {
    process->action_data_1 = 0xff;
    for (i32 i = 0; i < argc; i++) {
      char *value = NuStrIStr(args[i], "time");
      if (value != NULL) {
        value += NuStrLen("time") + 1;
        process->action_data_4 = AIParamToFloat(process, value);
        continue;
      }
      value = NuStrIStr(args[i], "ability");
      if (value != NULL) {
        value += NuStrLen("Ability") + 1;
        u32 ability = AIPathCnxTypeFromName(value);
        if (ability != 0)
          process->action_data_1 = (u8)ability;
        continue;
      }
      value = NuStrIStr(args[i], "min_speed=");
      if (value != NULL) {
        process->action_data_5 = AIParamToFloat(process, value + 10);
        continue;
      }
      if (NuStrICmp(args[i], "SingleSwitch") == 0)
        single_switch = 1;
    }
  }
  if (obj->b9db == 0xb)
    return 0;
  i32 ability = process->action_data_1;
  if (ability != -1) {
    if (process->action_data_5 == 0.0f ||
        packet->owner->character->p24->run_speed >= process->action_data_5) {
      if (obj->capabilities & ability)
        return 1;
    }
    process->action_timer += time;
    if (process->action_timer > process->action_data_4) {
      process->action_timer = 0.0f;
      obj->p112c->buttons8 |= g_unk0095f73c;
    }
    return 0;
  }
  if (process->action_data_5 != 0.0f) {
    if (packet->owner->character->p24->run_speed >= process->action_data_5)
      return 1;
    process->action_timer += time;
    if (process->action_timer > process->action_data_4) {
      process->action_timer = 0.0f;
      obj->p112c->buttons8 |= g_unk0095f73c;
    }
  } else if (single_switch != 0) {
    obj->p112c->buttons8 |= g_unk0095f73c;
    return 1;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0093af88
extern f32 g_alertConstA;
// GLOBAL: LEGOBATMAN 0x0093af8c
extern f32 g_alertConstB;
// GLOBAL: LEGOBATMAN 0x0093af90
extern i32 GameAiLosDivisor;
// GLOBAL: LEGOBATMAN 0x0093af94
extern f32 DEFENDTIME;
// GLOBAL: LEGOBATMAN 0x0093af98
extern f32 g_unk0093af98;
// GLOBAL: LEGOBATMAN 0x0093af9c
extern f32 g_unk0093af9c;
// GLOBAL: LEGOBATMAN 0x0093afa0
extern f32 jump_stuck_time;
// GLOBAL: LEGOBATMAN 0x0093afa4
extern f32 draw_attention_distance;
// GLOBAL: LEGOBATMAN 0x0093afb8
extern char *g_unk0093afb8[4];
// GLOBAL: LEGOBATMAN 0x0093b0a4
extern f32 g_unk0093b0a4;
// GLOBAL: LEGOBATMAN 0x0093b0a8
extern char AIProcessor_OutputName[84];
// GLOBAL: LEGOBATMAN 0x0093b104
extern i32 g_unk0093b104;
// GLOBAL: LEGOBATMAN 0x0093b108
extern i32 g_unk0093b108;
// GLOBAL: LEGOBATMAN 0x0093b110
extern f32 idealgoalrange;
// GLOBAL: LEGOBATMAN 0x0093b114
extern f32 engagefiretime;
// GLOBAL: LEGOBATMAN 0x0093b118
extern f32 aitol;
// GLOBAL: LEGOBATMAN 0x0093b11c
extern f32 direction_scale;
// GLOBAL: LEGOBATMAN 0x0093b120
extern f32 guided_speed;
// GLOBAL: LEGOBATMAN 0x0093b124
extern f32 guided_life;
// GLOBAL: LEGOBATMAN 0x0093b128
extern f32 guided_start_time;
// GLOBAL: LEGOBATMAN 0x0093b12c
extern i32 guided_rotate_speed;
// GLOBAL: LEGOBATMAN 0x0093b130
extern f32 test_missile_scale;
// GLOBAL: LEGOBATMAN 0x0093b140
extern f32 g_unk0093b140;
// GLOBAL: LEGOBATMAN 0x0093b148
extern AICONDITIONENTRY_s g_unk0093b148[220];
// GLOBAL: LEGOBATMAN 0x0093bb98
extern AIACTIONENTRY_s g_unk0093bb98[273];
// GLOBAL: LEGOBATMAN 0x009c5b48
extern i32 nbaddies_can_see_players;
// GLOBAL: LEGOBATMAN 0x009c5b4c
extern i32 g_unk009c5b4c;
// GLOBAL: LEGOBATMAN 0x009c5b50
extern float g_unk009c5b50[1];
// GLOBAL: LEGOBATMAN 0x009c5b54
extern i32 g_unk009c5b54;
// GLOBAL: LEGOBATMAN 0x009c5b58
extern u8 aicreature_sets_alive[16];
// GLOBAL: LEGOBATMAN 0x009c5fa8
extern f32 party_follow_offsets[8];
// GLOBAL: LEGOBATMAN 0x009c5fc8
extern nuvec_s g_unk009c5fc8;
// GLOBAL: LEGOBATMAN 0x009c5fd4
extern nuvec_s g_alertPosB;
// GLOBAL: LEGOBATMAN 0x009c5fe0
extern float g_unk009c5fe0[1];
// GLOBAL: LEGOBATMAN 0x009c5fe4
extern i32 party_under_cover;
// GLOBAL: LEGOBATMAN 0x009c5fe8
extern i32 party_cant_be_under_cover;
// GLOBAL: LEGOBATMAN 0x009c5fec
extern i32 ai_fighting;
// GLOBAL: LEGOBATMAN 0x009c5ff0
extern i32 (*g_unk009c5ff0)(AiAlertObj *object);
// GLOBAL: LEGOBATMAN 0x009c5ff4
extern i32 WALKSTEALTH;
// GLOBAL: LEGOBATMAN 0x009c5ff8
extern AiAlertObj *g_alertObjA;
// GLOBAL: LEGOBATMAN 0x009c5ffc
extern f32 g_unk009c5ffc;
// GLOBAL: LEGOBATMAN 0x009c6000
extern AiAlertObj *g_alertObjB;
// GLOBAL: LEGOBATMAN 0x009c6004
extern f32 g_alertTimerB;
// GLOBAL: LEGOBATMAN 0x009c6008
extern f32 timetogetlos;
// GLOBAL: LEGOBATMAN 0x009c600c
extern f32 drop_back_in_timer;
// GLOBAL: LEGOBATMAN 0x009c6010
extern i32 active_neutral_count;
// GLOBAL: LEGOBATMAN 0x009c6014
extern i32 test_new_interaction;
// GLOBAL: LEGOBATMAN 0x009c6018
extern i32 debug_ignore_players;
// GLOBAL: LEGOBATMAN 0x009c61c4
extern i32 g_unk009c61c4;
// GLOBAL: LEGOBATMAN 0x009c61c8
extern struct nugspline_s *script_spline_selected;
// GLOBAL: LEGOBATMAN 0x009c61d4
extern u32 g_unk009c61d4;

// GLOBAL: LEGOBATMAN 0x0093af74
f32 g_unk0093af74 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0093af88
f32 g_alertConstA = 10.0f;
// GLOBAL: LEGOBATMAN 0x0093af8c
f32 g_alertConstB = 2.0f;
// GLOBAL: LEGOBATMAN 0x0093af90
i32 GameAiLosDivisor = 2;
// GLOBAL: LEGOBATMAN 0x0093af94
f32 DEFENDTIME = 4.0f;
// GLOBAL: LEGOBATMAN 0x0093af98
f32 g_unk0093af98 = 2.0f;
// GLOBAL: LEGOBATMAN 0x0093af9c
f32 g_unk0093af9c = 1.0f;
// GLOBAL: LEGOBATMAN 0x0093afa0
f32 jump_stuck_time = 0.1f;
// GLOBAL: LEGOBATMAN 0x0093afa4
f32 draw_attention_distance = 2.0f;
// GLOBAL: LEGOBATMAN 0x0093afb8
char *g_unk0093afb8[4] = {"Batman", "Robin", "Glide_Pack"};
// GLOBAL: LEGOBATMAN 0x0093b0a4
f32 g_unk0093b0a4 = 0.5f; // OpponentSelectionHysteresis
// GLOBAL: LEGOBATMAN 0x0093b0a8
char AIProcessor_OutputName[84] = "Processing";
// GLOBAL: LEGOBATMAN 0x0093b104
i32 g_unk0093b104 = -1;
// GLOBAL: LEGOBATMAN 0x0093b108
i32 g_unk0093b108 = -1;
// GLOBAL: LEGOBATMAN 0x0093b110
f32 idealgoalrange = 1.5f;
// GLOBAL: LEGOBATMAN 0x0093b114
f32 engagefiretime = 1.5f;
// GLOBAL: LEGOBATMAN 0x0093b118
f32 aitol = 0.5f;
// GLOBAL: LEGOBATMAN 0x0093b11c
f32 direction_scale = 100.0f;
// GLOBAL: LEGOBATMAN 0x0093b120
f32 guided_speed = 30.0f;
// GLOBAL: LEGOBATMAN 0x0093b124
f32 guided_life = 8.0f;
// GLOBAL: LEGOBATMAN 0x0093b128
f32 guided_start_time = 0.5f;
// GLOBAL: LEGOBATMAN 0x0093b12c
i32 guided_rotate_speed = 240000;
// GLOBAL: LEGOBATMAN 0x0093b130
f32 test_missile_scale = 8.0f;
// GLOBAL: LEGOBATMAN 0x0093b148
AICONDITIONENTRY_s g_unk0093b148[220] = {
    {"GlynTest", (void *)Condition_GlynTest, 0},
    {"Debug", (void *)Condition_Debug, 0},
    {"Active", (void *)Condition_Active, 0},
    {"GotGun", (void *)Condition_GotGun, 0},
    {"PrefersBrawling", (void *)Condition_PrefersBrawling, 0},
    {"LocatorExist", (void *)Condition_LocatorExist, 0},
    {"LocatorSetExist", (void *)Condition_LocatorSetExist, 0},
    {"IsAlive", (void *)Condition_IsAlive, (void *)Condition_IsAliveInit},
    {"IsOnScreen", (void *)Condition_IsOnScreen,
     (void *)Condition_IsOnScreenInit},
    {"OffScreenTimer", (void *)Condition_OffScreenTimer,
     (void *)Condition_OffScreenTimerInit},
    {"OnObject", (void *)Condition_OnObject, (void *)Condition_OnObjectInit},
    {"OnSameObjectAsPlayer", (void *)Condition_OnSameObjectAsPlayer, 0},
    {"PlayerOnObject", (void *)Condition_PlayerOnObject,
     (void *)Condition_OnObjectInit},
    {"EitherPlayerOnObject", (void *)Condition_EitherPlayerOnObject,
     (void *)Condition_OnObjectInit},
    {"EitherPlayerLocatorRangeXZ", (void *)Condition_EitherPlayerLocatorRangeXZ,
     (void *)Batman_Condition_LocatorRangeInit},
    {"OnGround", (void *)Condition_OnGround, 0},
    {"InMud", (void *)Condition_InMud, 0},
    {"RidingElephantInWater", (void *)Condition_PlayerOnElephantInWater,
     (void *)Condition_RidingElephantInWaterInit},
    {"BeenAlerted", (void *)Condition_BeenAlerted, 0},
    {"PlayerOnGround", (void *)Condition_PlayerOnGround, 0},
    {"SpawnCount", (void *)Condition_SpawnCount, 0},
    {"BehindCamera", (void *)Condition_BehindCamera, 0},
    {"LocatorOnScreen", (void *)Condition_LocatorOnScreen,
     (void *)Condition_LocatorOnScreenInit},
    {"Blocking", (void *)Condition_Blocking, 0},
    {"BeenHit", (void *)Condition_BeenHit, (void *)Condition_BeenHitInit},
    {"BeenHitByBatarang", (void *)Condition_BeenHitByBatarang,
     (void *)Condition_BeenHitByBatarangInit},
    {"BeenHitByWhip", (void *)Condition_BeenHitByWhip,
     (void *)Condition_BeenHitByWhipInit},
    {"HoverPhase", (void *)Condition_HoverPhase, 0},
    {"HitPoints", (void *)Condition_HitPoints, (void *)Condition_HitPointsInit},
    {"OnDynamicGrapple", (void *)Condition_OnDynamicGrapple,
     (void *)Condition_OnDynamicGrappleInit},
    {"OnGrapple", (void *)Condition_OnGrapple, (void *)Condition_OnGrappleInit},
    {"EitherPlayerOnLedge", (void *)Condition_EitherPlayerOnLedge,
     (void *)Condition_EitherPlayerOnLedgeInit},
    {"XPos", (void *)Condition_XPos, (void *)Condition_XYZPosInit},
    {"YPos", (void *)Condition_YPos, (void *)Condition_XYZPosInit},
    {"ZPos", (void *)Condition_ZPos, (void *)Condition_XYZPosInit},
    {"PlayerXPos", (void *)Condition_PlayerXPos, 0},
    {"PlayerYPos", (void *)Condition_PlayerYPos, 0},
    {"PlayerZPos", (void *)Condition_PlayerZPos, 0},
    {"CollidingWithOpponent", (void *)Condition_CollidingWithOpponent, 0},
    {"CollidingWithObject", (void *)Condition_CollidingWithObject, 0},
    {"Colliding", (void *)Condition_Colliding, 0},
    {"ObstacleAtStart", (void *)Condition_ObstacleAtStart,
     (void *)Condition_ObstacleInit},
    {"ObstacleAtEnd", (void *)Condition_ObstacleAtEnd,
     (void *)Condition_ObstacleInit},
    {"ObstaclePlaying", (void *)Condition_ObstaclePlaying,
     (void *)Condition_ObstaclePlayingInit},
    {"SpecialAtStart", (void *)Condition_ObstacleAtStart,
     (void *)Condition_GizSpecialInit},
    {"SpecialAtEnd", (void *)Condition_ObstacleAtEnd,
     (void *)Condition_GizSpecialInit},
    {"ObstacleLockedOpen", (void *)Condition_ObstacleLockedOpen,
     (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ObstacleLockedShut", (void *)Condition_ObstacleLockedShut,
     (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ForceAtStart", (void *)Condition_ForceAtStart,
     (void *)Condition_ForceInit},
    {"ForceAtEnd", (void *)Condition_ForceAtEnd, (void *)Condition_ForceInit},
    {"ObstacleOpenedByPlayer", (void *)Condition_ObstacleOpenedByPlayer,
     (void *)Condition_ObstacleOpenedByPlayerInit},
    {"ObstacleOpenedByEitherPlayer",
     (void *)Condition_ObstacleOpenedByEitherPlayer,
     (void *)Condition_ObstacleOpenedByPlayerInit},
    {"NearestPartyRangeToOrigin", (void *)Condition_NearestPartyRangeToOrigin,
     0},
    {"AnimationFinished", (void *)Condition_AnimationFinished,
     (void *)Condition_AnimationFinishedInit},
    {"LeverActive", (void *)Condition_LeverActive,
     (void *)Condition_LeverActiveInit},
    {"EitherPlayerPullingLever", (void *)Condition_EitherPlayerPullingLever, 0},
    {"EitherPlayerUsingPanel", (void *)Condition_EitherPlayerUsingPanel, 0},
    {"EitherPlayerUsingTechno", (void *)Condition_EitherPlayerUsingTechno, 0},
    {"EitherPlayerWearingHelmet", (void *)Condition_EitherPlayerWearingHelmet,
     0},
    {"PartyUnderCover", (void *)Condition_PartyUnderCover, 0},
    {"NumBaddiesThatCanSeePlayers",
     (void *)Condition_NumBaddiesThatCanSeePlayers, 0},
    {"PlayerUsingForce", (void *)Condition_PlayerUsingForce,
     (void *)Condition_UsingForceInit},
    {"EitherPlayerUsingForce", (void *)Condition_EitherPlayerUsingForce,
     (void *)Condition_UsingForceInit},
    {"UsingForce", (void *)Condition_UsingForce,
     (void *)Condition_UsingForceInit},
    {"OnForcePlatform", (void *)Condition_OnForcePlatform,
     (void *)Condition_OnForcePlatformInit},
    {"PlayerOnForcePlatform", (void *)Condition_PlayerOnForcePlatform,
     (void *)Condition_OnForcePlatformInit},
    {"EitherPlayerOnForcePlatform",
     (void *)Condition_EitherPlayerOnForcePlatform,
     (void *)Condition_OnForcePlatformInit},
    {"ForceBeingUsed", (void *)Condition_ForceBeingUsed,
     (void *)Condition_UsingForceInit},
    {"ForcePushing", (void *)Condition_ForcePushing,
     (void *)Condition_ForcePushingInit},
    {"TurretAlive", (void *)Condition_TurretAlive,
     (void *)Condition_TurretAliveInit},
    {"PlayerDeflectingPart", (void *)Condition_PlayerDeflectingPart, 0},
    {"ForceComplete", (void *)Condition_ForceComplete,
     (void *)Condition_ForceCompleteInit},
    {"ForceFinished", (void *)Condition_ForceFinished,
     (void *)Condition_ForceCompleteInit},
    {"BuildItComplete", (void *)Condition_BuildItComplete,
     (void *)Condition_BuildItCompleteInit},
    {"DigComplete", (void *)Condition_DigComplete,
     (void *)Condition_DigCompleteInit},
    {"BlowupBlownup", (void *)Condition_BlowupBlownup,
     (void *)Condition_BlowupInit},
    {"BlowupBeenPickedUp", (void *)Condition_BlowupBeenPickedUp,
     (void *)Condition_BlowupBeenPickedUpInit},
    {"IAmA", (void *)Condition_IAmA, (void *)Condition_IAmAInit},
    {"OpponentIsA", (void *)Condition_OpponentIsA,
     (void *)Condition_OpponentIsAInit},
    {"OpponentIsAThreat", (void *)Condition_OpponentIsAThreat, 0},
    {"OpponentJustPickedUpWeapon", (void *)Condition_OpponentJustPickedUpWeapon,
     0},
    {"BeenHitBy", (void *)Condition_BeenHitBy, (void *)Condition_BeenHitByInit},
    {"BeenHitByNamedObj", (void *)Condition_BeenHitByNamedObj,
     (void *)Condition_BeenHitByNamedObjInit},
    {"IAmAGoody", (void *)Condition_IAmAGoody, 0},
    {"IAmABaddy", (void *)Condition_IAmABaddy, 0},
    {"IAmANeutral", (void *)Condition_IAmANeutral, 0},
    {"IAmAGoodyBaddy", (void *)Condition_IAmAGoodieBaddie, 0},
    {"IAmAPartyCharacter", (void *)Condition_IAmAPartyCharacter, 0},
    {"EitherPlayerIs", (void *)Condition_EitherPlayerIs,
     (void *)Condition_EitherPlayerIsInit},
    {"Player1Is", (void *)Condition_Player1Is,
     (void *)Condition_EitherPlayerIsInit},
    {"Player2Is", (void *)Condition_Player2Is,
     (void *)Condition_EitherPlayerIsInit},
    {"IsSetAlive", (void *)Condition_IsSetAlive,
     (void *)Condition_IsSetAliveInit},
    {"NumInSetAlive", (void *)Condition_NumInSetAlive,
     (void *)Condition_IsSetAliveInit},
    {"Context", (void *)Condition_Context, 0},
    {"InContext", (void *)Condition_InContext, (void *)Condition_InContextInit},
    {"EitherPlayerInContext", (void *)Condition_EitherPlayerInContext,
     (void *)Condition_InContextInit},
    {"OpponentContext", (void *)Condition_OpponentContext,
     (void *)Condition_InContextInit},
    {"InLayer", (void *)Condition_InLayer, (void *)Condition_InLayerInit},
    {"OpponentInLayer", (void *)Condition_OpponentInLayer,
     (void *)Condition_InLayerInit},
    {"Player2Active", (void *)Condition_Player2Active, 0},
    {"NumBaddies", (void *)Condition_NumBaddies,
     (void *)Condition_NumBaddiesInit},
    {"NumForceObjects", (void *)Condition_NumForceObjects,
     (void *)Condition_NumForceObjectsInit},
    {"BeenToLevel", (void *)Condition_BeenToLevel,
     (void *)Condition_BeenToLevelInit},
    {"LastLevel", (void *)Condition_LastLevel, (void *)Condition_LastLevelInit},
    {"Message", (void *)Condition_Message, (void *)Condition_MessageInit},
    {"ScriptParam", (void *)Condition_ScriptParam,
     (void *)Condition_ScriptParamInit},
    {"CutSceneStarted", (void *)Condition_CutSceneStarted,
     (void *)Condition_CutSceneStartedInit},
    {"CutSceneFinished", (void *)Condition_CutSceneFinished,
     (void *)Condition_CutSceneFinishedInit},
    {"CutSceneExists", (void *)Condition_CutSceneExists,
     (void *)Condition_CutSceneExistsInit},
    {"PlayerInSock", (void *)Condition_PlayerInSock,
     (void *)Condition_PlayerInSockInit},
    {"CutScenePlaying", (void *)Condition_CutScenePlaying,
     (void *)Condition_CutScenePlayingInit},
    {"RigidAnimFrame", (void *)Condition_RigidAnimFrame,
     (void *)Condition_RigidAnimFrameInit},
    {"SockDistanceToPlayer", (void *)Condition_SockDistanceToPlayer, 0},
    {"SockDistanceToOpponent", (void *)Condition_SockDistanceToOpponent, 0},
    {"SockXDistanceToPlayer", (void *)Condition_SockXDistanceToPlayer, 0},
    {"PlayerDistanceAlongSock", (void *)Condition_PlayerDistanceAlongSock, 0},
    {"FurthestPlayerDistanceAlongSock",
     (void *)Condition_FurthestPlayerDistanceAlongSock, 0},
    {"FinishedSpline", (void *)Condition_FinishedSpline, 0},
    {"CurrentHintId", (void *)Condition_CurrentHintId, 0},
    {"HintAvailable", (void *)Condition_HintAvailable,
     (void *)Condition_HintAvailableInit},
    {"HintComplete", (void *)Condition_HintComplete,
     (void *)Condition_HintAvailableInit},
    {"Freeplay", (void *)Condition_Freeplay, 0},
    {"MissionMode", (void *)Condition_MissionMode, 0},
    {"MissionWon", (void *)Condition_MissionWon, 0},
    {"ChallengeMode", (void *)Condition_ChallengeMode, 0},
    {"PSP", (void *)Condition_PSP, 0},
    {"PS2", (void *)Condition_PS2, 0},
    {"AIOverrideControl", (void *)Condition_AIOverrideControl,
     (void *)Condition_AIOverrideControlInit},
    {"BoltsDontGetDeflectedBack", (void *)Condition_BoltsDontGetDeflectedBack,
     0},
    {"CheatProgress", (void *)Condition_CheatProgress, 0},
    {"BigJumpComplete", (void *)Condition_BigJumpComplete, 0},
    {"RespawnLocatorIs", (void *)Condition_RespawnLocatorIs,
     (void *)Condition_RespawnLocatorIsInit},
    {"InMiniCut", (void *)Condition_InMiniCut, 0},
    {"MaulShouldRunAway", (void *)Condition_MaulShouldRunAway, 0},
    {"DropBackInTimer", (void *)Condition_DropBackInTimer, 0},
    {"HelpWithTriggers", (void *)Condition_HelpWithTriggers, 0},
    {"HelpWithCarry", (void *)Condition_HelpWithCarry, 0},
    {"EitherPlayerPushingSpinner", (void *)Condition_EitherPlayerPushingSpinner,
     (void *)Condition_EitherPlayerPushingSpinnerInit},
    {"CharacterRange", (void *)Condition_CharacterRange,
     (void *)Condition_CharacterRangeInit},
    {"BeenSpawned", (void *)Condition_BeenSpawned, 0},
    {"LastAttackerRange", (void *)Condition_LastAttackerRange, 0},
    {"LastAttackerIsActivePlayer", (void *)Condition_LastAttackerIsActivePlayer,
     0},
    {"PartyContainsDroids", (void *)Condition_PartyContainsDroids, 0},
    {"CannotReachDestination", (void *)Condition_CannotReachDestination, 0},
    {"TakenOver", (void *)Condition_TakenOver, (void *)Condition_TakenOverInit},
    {"PlayerTakenOver", (void *)Condition_PlayerTakenOver, 0},
    {"HelpWithCoupledTakeOver", (void *)Condition_HelpWithCoupledTakeOver, 0},
    {"Player2TakenOver", (void *)Condition_Player2TakenOver, 0},
    {"EitherPlayerTakenOver", (void *)Condition_EitherPlayerTakenOver, 0},
    {"BeenTakenOver", (void *)Condition_BeenTakenOver,
     (void *)Condition_BeenTakenOverInit},
    {"OnSpeederBike", (void *)Condition_OnSpeederBike,
     (void *)Condition_OnSpeederBikeInit},
    {"UnderPlayerControl", (void *)Condition_UnderPlayerControl,
     (void *)Condition_UnderPlayerControlInit},
    {"CharacterExists", (void *)Condition_CharacterExists,
     (void *)Condition_CharacterExistsInit},
    {"CharacterTypeExists", (void *)Condition_CharacterTypeExists,
     (void *)Condition_CharacterTypeExistsInit},
    {"GotLocatorInSet", (void *)Condition_GotLocatorInSet,
     (void *)Condition_GotLocatorInSetInit},
    {"LocatorIsFirstInSet", (void *)Condition_LocatorIsFirstInSet, 0},
    {"GotOpponentLOS", (void *)Condition_GotOpponentLOS, 0},
    {"EmptyTakeOver", (void *)Condition_EmptyTakeOver, 0},
    {"HasTakeOverTarget", (void *)Condition_HasTakeOverTarget, 0},
    {"TakeOverRange", (void *)Condition_TakeOverRange, 0},
    {"TakeOverTargetInTriggerArea",
     (void *)Condition_TakeOverTargetInTriggerArea,
     (void *)Condition_TakeOverTargetInTriggerAreaInit},
    {"EitherPlayerInMyTriggerArea",
     (void *)Condition_EitherPlayerInMyTriggerArea, 0},
    {"GotVictim", (void *)Condition_GotVictim, 0},
    {"IsVisible", (void *)Condition_IsVisible, (void *)Condition_IsVisibleInit},
    {"MySet", (void *)Condition_MySet, 0},
    {"ScreenWipe", (void *)Condition_ScreenWipe, 0},
    {"IAmPlayer2", (void *)Condition_IAmPlayer2, 0},
    {"HeadTurnRestricted", (void *)Condition_HeadTurnRestricted, 0},
    {"ShopActive", (void *)Condition_ShopActive, 0},
    {"Side", (void *)Condition_Side, (void *)Condition_SideInit},
    {"NearestPartyRange", (void *)Condition_NearestPartyRange, 0},
    {"NearestPartyXZRange", (void *)Condition_NearestPartyXZRange, 0},
    {"OpponentToPlayerRange", (void *)Condition_OpponentToPlayerRange, 0},
    {"OpponentPathPosRange", (void *)Condition_OpponentPathPosRange, 0},
    {"OpponentRangeY", (void *)Condition_OpponentRangeY, 0},
    {"GizmoOutput0", (void *)Condition_GizmoOutput0,
     (void *)Condition_GizmoOutputInit},
    {"GizmoOutput1", (void *)Condition_GizmoOutput1,
     (void *)Condition_GizmoOutputInit},
    {"GizmoOutput2", (void *)Condition_GizmoOutput2,
     (void *)Condition_GizmoOutputInit},
    {"GizmoOutput3", (void *)Condition_GizmoOutput3,
     (void *)Condition_GizmoOutputInit},
    {"GizmoVisibility", (void *)Condition_GizmoVisibility,
     (void *)Condition_GizmoVisibilityInit},
    {"AngleAboutMyLocatorToPlayer",
     (void *)Condition_AngleAboutMyLocatorToPlayer,
     (void *)Condition_AngleAboutMyLocatorToPlayerInit},
    {"AnimSpeedMul", (void *)Condition_AnimSpeedMul, 0},
    {"PickupBeenTurnedOn", (void *)Condition_PickupBeenTurnedOn,
     (void *)Condition_PickupBeenTurnedOnInit},
    {"FlowBoxComplete", (void *)Condition_FlowBoxComplete,
     (void *)Condition_FlowBoxCompleteInit},
    {"CanHearRadio", (void *)Condition_CanHearRadio, 0},
    {"BeingTowed", (void *)Condition_BeingTowed, 0},
    {"MusicOn", (void *)Condition_MusicOn, 0},
    {"CharacterLoaded", (void *)Condition_CharacterLoaded,
     (void *)Condition_CharacterLoadedInit},
    {"AreaComplete", (void *)Condition_AreaComplete,
     (void *)Condition_AreaCompleteInit},
    {"ShouldAttackOpponent", (void *)Condition_ShouldAttackOpponent, 0},
    {"InSwamp", (void *)Condition_InSwamp, 0},
    {"InSameTriggerAreaAsNearestPlayer",
     (void *)Condition_InSameTriggerAreaAsNearestPlayer, 0},
    {"NetworkGameOnGoing", (void *)Condition_NetworkGameOnGoing, 0},
    {"EitherPlayerSuperCarrying", (void *)Condition_EitherPlayerSuperCarrying,
     (void *)Condition_EitherPlayerSuperCarryingInit},
    {"IsContextAnimationFinished", (void *)Condition_IsContextAnimationFinished,
     0},
    {"ContextAnimationFrame", (void *)Condition_ContextAnimationFrame, 0},
    {"OnRideObject", (void *)Condition_OnRideObject, 0},
    {"AnyPartyOnRideObject", (void *)Condition_AnyPartyOnRideObject, 0},
    {"NumberOfActiveSwords", (void *)Condition_NumberOfActiveSwords, 0},
    {"IsCarryingPlayerItem", (void *)Condition_IsCarryingPlayerItem,
     (void *)Condition_IsCarryingPlayerItemInit},
    {"AnyPartyInTriggerArea", (void *)Condition_AnyPartyInTriggerArea,
     (void *)Condition_AnyPartyInTriggerAreaInit},
    {"AllPartyInTriggerArea", (void *)Condition_AllPartyInTriggerArea,
     (void *)Condition_AllPartyInTriggerAreaInit},
    {"IAmWoozy", (void *)Condition_IAmWoozy, 0},
    {"ImAGirl", (void *)Condition_ImAGirl, 0},
    {"CanGetToNode", (void *)Condition_CanGetToNode,
     (void *)Condition_CanGetToNodeInit},
    {"PlayerCanGetToNode", (void *)Condition_PlayerCanGetToNode,
     (void *)Condition_CanGetToNodeInit},
    {"GotCnxCapability", (void *)Condition_GotCnxCapability,
     (void *)Condition_GotCnxCapabilityInit},
    {"CheckCoupled", (void *)Condition_CheckCoupled, 0},
    {"HasAbility", (void *)Condition_HasAbility, 0},
    {"AlertRange", (void *)Condition_AlertRange, 0},
    {"LocatorSetIs", (void *)Condition_LocatorSetIs,
     (void *)Condition_LocatorSetIsInit},
    {"MindControlled", (void *)Condition_MindControlled, 0},
    {"GoopVehicle", (void *)Condition_GoopVehicle, 0},
    {"NotTaggableSet", (void *)Condition_NotTaggableSet,
     (void *)Condition_NotTaggableSetInit},
    {"OpponentInSpecialMove", (void *)Condition_OpponentInSpecialMove, 0},
    {"IAmInSpecialMove", (void *)Condition_IAmInSpecialMove, 0},
    {"OpponentAngle", (void *)Condition_OpponentAngle, 0},
    {"OpponentIsAVehicle", (void *)Condition_OpponentIsAVehicle, 0},
    {"NeutralInTriggerArea", (void *)Condition_NeutralInTriggerArea,
     (void *)Condition_NeutralInTriggerAreaInit},
    {0, 0, 0},
};
// GLOBAL: LEGOBATMAN 0x0093bb98
AIACTIONENTRY_s g_unk0093bb98[273] = {
    {"Activate", (void *)Action_Activate, 1},
    {"DeActivate", (void *)Action_DeActivate, 1},
    {"GoToLevelPath", (void *)Action_GoToLevelPath, 0},
    {"SetPath", (void *)Action_SetPath, 0},
    {"GoToOriginalPath", (void *)Action_GoToOriginalPath, 0},
    {"SnapToLocator", (void *)Action_SnapToLocator, 1},
    {"SetLocator", (void *)Batman_Action_SetLocator, 1},
    {"SetLocatorSet", (void *)Action_SetLocatorSet, 0},
    {"SnapToOrigin", (void *)Action_SnapToOrigin, 1},
    {"BigJumpToLocator", (void *)Action_BigJumpToLocator, 0},
    {"BigJump", (void *)Action_BigJump, 0},
    {"SetDoomedEscapeLocator", (void *)Action_SetDoomedEscapeLocator, 0},
    {"SnapToPosition", (void *)Action_SnapToPosition, 1},
    {"SnapToSockPosition", (void *)Action_SnapToSockPosition, 1},
    {"ContextSetAnimation", (void *)Action_ContextSetAnimation, 0},
    {"AnimTimeRandom", (void *)Action_AnimTimeRandom, 0},
    {"CanOpenDoors", (void *)Action_CanOpenDoors, 0},
    {"CanShootOffScreen", (void *)Action_CanShootOffScreen, 0},
    {"OnlyActiveWhenTakenOver", (void *)Action_OnlyActiveWhenTakenOver, 0},
    {"KeepWeaponOut", (void *)Action_KeepWeaponOut, 0},
    {"SnapWeaponOut", (void *)Action_SnapWeaponOut, 1},
    {"ResetContext", (void *)Action_ResetContext, 0},
    {"PrefersPlayers", (void *)Action_PrefersPlayers, 0},
    {"SetBoltsDontGetDeflectedBack",
     (void *)Action_SetBoltsDontGetDeflectedBack, 0},
    {"CanShootObstructions", (void *)Action_CanShootObstructions, 0},
    {"UseBigJumpToJump", (void *)Action_UseBigJumpToJump, 0},
    {"SetTaggable", (void *)Action_SetTaggable, 1},
    {"CatchUpForbidden", (void *)Action_CatchUpForbidden, 0},
    {"CannotDropIn", (void *)Action_CannotDropIn, 1},
    {"CanAttack", (void *)Action_CanAttack, 0},
    {"NotWithParty", (void *)Action_NotWithParty, 1},
    {"TakeDamage", (void *)Action_TakeDamage, 0},
    {"TagCharacter", (void *)Action_TagCharacter, 1},
    {"CanHitForceObjects", (void *)Action_CanHitForceObjects, 0},
    {"AlwaysBackFlip", (void *)Action_AlwaysBackFlip, 0},
    {"PlayerSpeederHack", (void *)Action_PlayerSpeederHack, 0},
    {"SetAnimSpeedMul", (void *)Action_SetAnimSpeedMul, 0},
    {"SetSide", (void *)Action_SetSide, 1},
    {"SetStateArea", (void *)Action_SetStateArea, 0},
    {"SetOpponent", (void *)Action_SetOpponent, 0},
    {"AttackOpponent", (void *)Action_AttackOpponent, 0},
    {"EngageOpponent", (void *)Action_EngageOpponent, 0},
    {"ShootAtOpponent", (void *)Action_ShootAtOpponent, 0},
    {"EngageObject", (void *)Action_EngageObject, 0},
    {"GrabVictim", (void *)Action_GrabVictim, 0},
    {"EatVictim", (void *)Action_EatVictim, 0},
    {"ReleaseVictim", (void *)Action_ReleaseVictim, 0},
    {"CanDefend", (void *)Action_CanDefend, 0},
    {"DontAimAt", (void *)Action_DontAimAt, 0},
    {"CanUseWeapon", (void *)Action_CanUseWeapon, 0},
    {"SetBoss", (void *)Action_SetBoss, 0},
    {"UpdateSockPos", (void *)Action_UpdateSockPos, 0},
    {"UseForce", (void *)Action_UseForce, 0},
    {"TriggerBlowUp", (void *)Action_TriggerBlowUp, 0},
    {"ForcePush", (void *)Action_ForcePush, 0},
    {"ZapOpponent", (void *)Action_ZapOpponent, 0},
    {"DeflectPlayersPart", (void *)Action_DeflectPlayersPart, 0},
    {"Kill", (void *)Action_Kill, 1},
    {"Explode", (void *)Action_Explode, 0},
    {"SetScriptState", (void *)Action_SetScriptState, 0},
    {"SetAIOverrideControl", (void *)Action_SetAIOverrideControl, 0},
    {"SetLastSafePathPos", (void *)Action_SetLastSafePathPos, 0},
    {"SetDontMove", (void *)Action_SetDontMove, 0},
    {"DontSetStoppedFlag", (void *)Action_DontSetStoppedFlag, 0},
    {"PressSpecialButton", (void *)Action_PressSpecialButton, 0},
    {"PressTagButton", (void *)Action_PressTagButton, 0},
    {"PressActionButton", (void *)Action_PressActionButton, 0},
    {"UseWeapon", (void *)Action_UseWeapon, 0},
    {"SetIgnorePlayerItemsTargetting",
     (void *)Action_SetIgnorePlayerItemsTargetting, 0},
    {"SetInvulnerable", (void *)Action_SetInvulnerable, 0},
    {"DontPush", (void *)Batman_Action_DontPush, 0},
    {"DontAvoidCharacter", (void *)Action_DontAvoidCharacter, 0},
    {"PressJumpButton", (void *)Action_PressJumpButton, 0},
    {"AddToSet", (void *)Action_AddToSet, 0},
    {"SetSpline", (void *)Action_SetSpline, 0},
    {"SetControlSystem", (void *)Action_SetControlSystem, 0},
    {"SetZeroAcceleration", (void *)Action_SetZeroAcceleration, 0},
    {"FollowDirection", (void *)Action_FollowDirection, 0},
    {"BreakFormation", (void *)Action_BreakFormation, 0},
    {"FormationMove", (void *)Action_FormationMove, 0},
    {"CreateCreatures", (void *)Action_CreateCreatures, 0},
    {"SelectRandomSpline", (void *)Action_SelectRandomSpline, 0},
    {"CreateSplineCreatures", (void *)Action_CreateSplineCreatures, 0},
    {"Launch", (void *)Action_Launch, 0},
    {"SetCurrentSpeed", (void *)Action_SetCurrentSpeed, 0},
    {"SetRunSpeed", (void *)Action_SetRunSpeed, 0},
    {"SetWalkSpeed", (void *)Action_SetWalkSpeed, 0},
    {"SetMaxYRotSeek", (void *)Action_SetMaxYRotSeek, 0},
    {"SetHitPoints", (void *)Action_SetHitPoints, 1},
    {"SetShieldHitPoints", (void *)Action_SetShieldHitPoints, 1},
    {"SetMessage", (void *)Action_SetMessage, 1},
    {"CopyMessage", (void *)Action_CopyMessage, 0},
    {"SetScriptParam", (void *)Action_SetScriptParam, 0},
    {"AddPart", (void *)Action_AddPart, 0},
    {"AddPartDebris", (void *)Action_AddPartDebris, 0},
    {"AddExplosion", (void *)Action_AddExplosion, 0},
    {"LaunchGuidedMissile", (void *)Action_LaunchGuidedMissile, 0},
    {"SetHoverPhase", (void *)Action_SetHoverPhase, 0},
    {"UseCurrentSpeed", (void *)Action_UseCurrentSpeed, 0},
    {"SetMaxMovementRange", (void *)Action_SetMaxMovementRange, 0},
    {"SetDefaultMovementRange", (void *)Action_SetDefaultMovementRange, 0},
    {"SetGravityHeight", (void *)Action_SetGravityHeight, 0},
    {"ApplyGravity", (void *)Action_ApplyGravity, 0},
    {"ConveyorOverride", (void *)Action_ConveyorOverride, 0},
    {"IgnoreShoveSystem", (void *)Action_IgnoreShoveSystem, 0},
    {"CannotBeSeen", (void *)Action_CannotBeSeen, 0},
    {"CannotBeForcedBack", (void *)Action_CannotBeForcedBack, 0},
    {"CanTurn", (void *)Action_CanTurn, 0},
    {"NoIdleSpeed", (void *)Action_NoIdleSpeed, 0},
    {"SetVisibility", (void *)Action_SetVisibility, 1},
    {"SpecialObjSetPos", (void *)Action_SpecialObjSetPos, 1},
    {"EnableSock", (void *)Action_EnableSock, 1},
    {"AddDebris", (void *)Action_AddDebris, 0},
    {"JudderGameCamera", (void *)Action_JudderGameCamera, 0},
    {"CameraShake", (void *)Action_CameraShake, 0},
    {"ResetGameCamera", (void *)Action_ResetGameCamera, 1},
    {"PlayCutScene", (void *)Action_PlayCutScene, 1},
    {"SetLevelPath", (void *)Action_SetLevelPath, 0},
    {"ImmuneToKillTerrain", (void *)Action_ImmuneToKillTerrain, 0},
    {"ImmuneToBolts", (void *)Action_ImmuneToBolts, 0},
    {"Respawnable", (void *)Action_Respawnable, 0},
    {"SetPathCnxFlag", (void *)Action_SetPathCnxFlag, 1},
    {"SetHint", (void *)Action_SetHint, 0},
    {"SetHintComplete", (void *)Action_SetHintComplete, 0},
    {"CancelHint", (void *)Action_CancelHint, 0},
    {"CycleCharacter", (void *)Action_CycleCharacter, 0},
    {"CnxController", (void *)Action_CnxController, 0},
    {"CnxHelper", (void *)Action_CnxHelper, 0},
    {"SetLoopingSfx", (void *)Action_SetLoopingSfx, 0},
    {"PlaySfx", (void *)Action_PlaySfx, 0},
    {"CameraCut", (void *)Action_CameraCut, 1},
    {"DynamicCameraCut", (void *)Action_DynamicCameraCut, 1},
    {"DynamicCameraCut_AddSubtitle",
     (void *)Action_DynamicCameraCut_AddSubtitle, 0},
    {"EndCameraCut", (void *)Action_EndCameraCut, 1},
    {"DontRaycastLOS", (void *)Action_DontRaycastLOS, 0},
    {"SetForceBack", (void *)Action_SetForceBack, 1},
    {"FaceCamera", (void *)Action_FaceCamera, 0},
    {"FaceCharacter", (void *)Action_FaceCharacter, 0},
    {"SpinOnSpot", (void *)Action_SpinOnSpot, 0},
    {"FaceLocator", (void *)Batman_Action_FaceLocator, 0},
    {"FollowCharacter", (void *)Action_FollowCharacter, 0},
    {"FollowPlayer", (void *)Action_GameFollowPlayer, 0},
    {"MoveForward", (void *)Action_MoveForward, 0},
    {"SetFormationCommander", (void *)Action_SetFormationCommander, 0},
    {"RemoveThrownForceObjects", (void *)Action_RemoveThrownForceObjects, 0},
    {"AlwaysTriggerObstacle", (void *)Action_AlwaysTriggerObstacle, 0},
    {"CanTriggerObstacle", (void *)Action_CanTriggerObstacle, 0},
    {"StopObstacleLooping", (void *)Action_StopObstacleLooping, 0},
    {"PlayGizObstacle", (void *)Action_PlayGizObstacle, 1},
    {"PlayObstacle", (void *)Action_PlayGizObstacle, 1},
    {"PlayGizSpecial", (void *)Action_PlayGizSpecial, 1},
    {"SetObstacleToEnd", (void *)Action_SetObstacleToEnd, 1},
    {"HelpWithTriggers", (void *)Action_HelpWithTriggers, 0},
    {"HelpWithCarry", (void *)FUN_00469d80, 0},
    {"UseTriggerSet", (void *)Action_UseTriggerSet, 0},
    {"PullLever", (void *)Action_PullLever, 0},
    {"UsePanel", (void *)Action_UsePanel, 0},
    {"UseTechno", (void *)Action_UseTechno, 0},
    {"UseGrapple", (void *)Action_UseGrapple, 0},
    {"UseLedge", (void *)Action_UseLedge, 0},
    {"PickUpItem", (void *)Action_PickUpItem, 0},
    {"ReleaseLocator", (void *)Action_ReleaseLocator, 0},
    {"AssignLocator", (void *)Action_AssignLocatorInSet, 0},
    {"GetLocatorFromSet", (void *)Action_GetLocatorFromSet, 0},
    {"MoveAwayFromLastAttacker", (void *)Action_MoveAwayFromLastAttacker, 0},
    {"ProbeDroid", (void *)Action_ProbeDroid, 0},
    {"AlertCreatures", (void *)Action_AlertCreatures, 0},
    {"SetLastAttacker", (void *)Action_SetLastAttacker, 0},
    {"LinkTurretToController", (void *)Action_LinkTurretToController, 0},
    {"TakeOver", (void *)Action_TakeOver, 1},
    {"ReleaseTakeOver", (void *)Action_ReleaseTakeOver, 1},
    {"RegisterTakeOverObject", (void *)Action_RegisterTakeOverObject, 0},
    {"SetTakeOverTarget", (void *)Action_SetTakeOverTarget, 0},
    {"ClearTakeOverTarget", (void *)Action_ClearTakeOverTarget, 0},
    {"AddGameMsgCount", (void *)Action_AddGameMsgCount, 1},
    {"AddMiscPickups", (void *)Action_AddMiscPickups, 0},
    {"CanBeCarried", (void *)Action_CanBeCarried, 1},
    {"CanBeTargettedByCable", (void *)Action_CanBeTargettedByCable, 1},
    {"IgnoreLastSafePathPos", (void *)Action_IgnoreLastSafePathPos, 0},
    {"AwkwardShapeOverride", (void *)Action_AwkwardShapeOverride, 0},
    {"IgnoreSlideTerrain", (void *)Action_IgnoreSlideTerrain, 0},
    {"SplineFollowTerrain", (void *)Action_SplineFollowTerrain, 0},
    {"SetLayer", (void *)Action_SetLayer, 0},
    {"CreateRider", (void *)Action_CreateRider, 0},
    {"CreateCoupled", (void *)Action_CreateCoupled, 0},
    {"AddTorpedoPacket", (void *)Action_AddTorpedoPacket, 1},
    {"RestockTorpedos", (void *)Action_RestockTorpedos, 0},
    {"ThrowDetonator", (void *)Action_ThrowDetonator, 0},
    {"SetScaleOverride", (void *)Action_SetScaleOverride, 0},
    {"DisableNarrowSocks", (void *)Action_DisableNarrowSocks, 1},
    {"UseTimeBasedUpdate", (void *)Action_UseTimeBasedUpdate, 0},
    {"ForceLightning", (void *)Action_ForceLightning, 0},
    {"WalkBackwards", (void *)Action_WalkBackwards, 0},
    {"AddScriptProcessor", (void *)Action_AddScriptProcessor, 0},
    {"SetUseOneAtOnce", (void *)Action_SetUseOneAtOnce, 0},
    {"SetAO_MaxAttackers", (void *)Action_SetAO_MaxAttackers, 0},
    {"SetAO_AttackersPerRow", (void *)Action_SetAO_AttackersPerRow, 0},
    {"SetAO_RowDist", (void *)Action_SetAO_RowDist, 0},
    {"SetAO_InitRowDist", (void *)Action_SetAO_InitRowDist, 0},
    {"SetTechnoComplete", (void *)Action_SetTechnoComplete, 0},
    {"LetGoOfBalloon", (void *)Action_LetGoOfBalloon, 0},
    {"DrawBossHitPoints", (void *)Action_DrawBossHitPoints, 1},
    {"CompleteLevel", (void *)Action_CompleteLevel, 1},
    {"GoToNewLevel", (void *)Action_GoToNewLevel, 0},
    {"CircleLocator", (void *)Action_CircleLocator, 0},
    {"GizmoActivate", (void *)Action_GizmoActivate, 0},
    {"GizmoSetVisibility", (void *)Action_GizmoSetVisibility, 0},
    {"TurnOnPickup", (void *)Action_TurnOnPickup, 0},
    {"CanHelpWithTriggers", (void *)Action_CanHelpWithTriggers, 0},
    {"IgnoreTriggerSet", (void *)Action_IgnoreTriggerSet, 0},
    {"CanCollideWithObjects", (void *)Action_CanCollideWithObjects, 0},
    {"SetShootOpponents", (void *)Action_SetShootOpponents, 0},
    {"PartyCanBeUnderCover", (void *)Action_PartyCanBeUnderCover, 0},
    {"IgnoreTurnAroundSpline", (void *)Action_IgnoreTurnAroundSpline, 0},
    {"CanMoveWhenDeactivated", (void *)Action_CanMoveWhenDeactivated, 0},
    {"ProcessScriptWhenDeactivated",
     (void *)Action_ProcessScriptWhenDeactivated, 0},
    {"DontAttack", (void *)Action_DontAttack, 0},
    {"CanPullLevers", (void *)Action_CanPullLevers, 0},
    {"DontTargetOthersOpponent", (void *)Action_DontTargetOthersOpponent, 0},
    {"AttachToDynamicGrapple", (void *)Action_AttachToDynamicGrapple, 0},
    {"SetDeflectBolts", (void *)Action_SetDeflectBolts, 0},
    {"AddItem", (void *)Action_AddItem, 0},
    {"TagHint", (void *)Action_TagHint, 0},
    {"StunOpponent", (void *)Action_StunOpponent, 0},
    {"MoveNode", (void *)Action_MoveNode, 0},
    {"SetCanBeMindControlled", (void *)Action_SetCanBeMindControlled, 0},
    {"ThrowItem", (void *)Action_ThrowItem, 0},
    {"SetGenericGoon", (void *)Action_SetGenericGoon, 0},
    {"DropCurrentItem", (void *)Action_DropCurrentItem, 0},
    {"SetWoozy", (void *)Action_SetWoozy, 0},
    {"ForceDropSuperCarryItems", (void *)Action_ForceDropSuperCarryItems, 0},
    {"AIScriptAnimContextReset", (void *)Action_AIScriptAnimContextReset, 0},
    {"CreateRailCreature", (void *)Action_CreateRailCreature, 0},
    {"ResetContextAIAnimation", (void *)Action_ResetContextAIAnimation, 0},
    {"BlowupSuperCarryItem", (void *)Action_BlowupSuperCarryItem, 0},
    {"SetCapability", (void *)Action_SetCapability, 0},
    {"CanUseSupercarry", (void *)Action_CanUseSupercarry, 0},
    {"IgnorePhobia", (void *)Action_IgnorePhobia, 0},
    {"SetFlockAntinodeActive", (void *)Action_SetFlockAntinodeActive, 0},
    {"AttachNodeToPlatform", (void *)Action_AttachNodeToPlatform, 0},
    {"PlayerItemIgnoreLOS", (void *)Action_PlayerItemIgnoreLOS, 0},
    {"NoFightingZone", (void *)Action_NoFightingZone, 0},
    {"SetHeadlights", (void *)Action_SetHeadlights, 0},
    {"AllowFightingInMiniCut", (void *)Action_AllowFightingInMiniCut, 0},
    {"SetDontDrawNumFrames", (void *)Action_SetDontDrawNumFrames, 0},
    {"DisableWhip", (void *)Action_DisableWhip, 0},
    {"TurnToFaceOpponent", (void *)Action_TurnToFaceOpponent, 0},
    {"PlayOverlay", (void *)Action_PlayOverlay, 0},
    {"GetOutRideObject", (void *)Action_GetOutRideObject, 0},
    {"GetInRideObject", (void *)Action_GetInRideObject, 0},
    {"CoupleVehicles", (void *)Action_CoupleVehicles, 0},
    {"UncoupleVehicles", (void *)Action_UncoupleVehicles, 0},
    {"JokerCopter_CathC", (void *)Action_JokerCopter_CathC, 0},
    {"SetBallooning", (void *)Action_SetBallooning, 0},
    {"ChangeTechnoTgt", (void *)GizAction_ChangeTechnoTgt, 0},
    {"SetFlickerTime", (void *)Action_SetFlickerTime, 0},
    {"GoToLocator", (void *)Batman_Action_GoToLocator, 0},
    {"ChangeSpecialRoute", (void *)Action_ChangeSpecialRoute, 0},
    {"SetSuperCounter", (void *)Action_SetSuperCounter, 0},
    {"ZipDown", (void *)Action_ZipDown, 0},
    {"EngageBlowup", (void *)Action_EngageBlowup, 0},
    {"EngageLocator", (void *)Action_EngageLocator, 0},
    {"FireSeed", (void *)Action_FireSeed, 0},
    {"StartSpecialMove", (void *)Action_StartSpecialMove, 0},
    {"HelpWithCoupledTakeOver", (void *)Unk00475500, 0},
    {"AlwaysDrawBossHitPoints", (void *)Action_AlwaysDrawBossHitPoints, 0},
    {"MakeTargetableByTorps", (void *)Action_MakeTargetableByTorps, 0},
    {"ThrowBlowUp", (void *)Unk00471d90, 0},
    {"ActivateDoor", (void *)Action_ActivateDoor, 0},
    {"UseFreezeGun", (void *)FUN_004758e0, 0},
    {"GoThroughDoor", (void *)Action_GoThroughDoor, 0},
    {"UpdatePathInfo", (void *)Action_UpdatePathInfo, 0},
    {0, 0, 0},
};
// GLOBAL: LEGOBATMAN 0x009c5b48
i32 nbaddies_can_see_players = 0;
// GLOBAL: LEGOBATMAN 0x009c5b4c
i32 g_unk009c5b4c = 0;
// GLOBAL: LEGOBATMAN 0x009c5b50
float g_unk009c5b50[1] = {0};
// GLOBAL: LEGOBATMAN 0x009c5b54
i32 g_unk009c5b54 = 0;
// GLOBAL: LEGOBATMAN 0x009c5b58
u8 aicreature_sets_alive[16] = {0};
// GLOBAL: LEGOBATMAN 0x009c5fa8
f32 party_follow_offsets[8] = {0};
// GLOBAL: LEGOBATMAN 0x009c5fc8
nuvec_s g_unk009c5fc8 = {0};
// GLOBAL: LEGOBATMAN 0x009c5fd4
nuvec_s g_alertPosB = {0};
// GLOBAL: LEGOBATMAN 0x009c5fe0
float g_unk009c5fe0[1] = {0};
// GLOBAL: LEGOBATMAN 0x009c5fe4
i32 party_under_cover = 0;
// GLOBAL: LEGOBATMAN 0x009c5fe8
i32 party_cant_be_under_cover = 0;
// GLOBAL: LEGOBATMAN 0x009c5fec
i32 ai_fighting = 0;
// GLOBAL: LEGOBATMAN 0x009c5ff0
i32 (*g_unk009c5ff0)(AiAlertObj *object) = 0;
// GLOBAL: LEGOBATMAN 0x009c5ff4
i32 WALKSTEALTH = 0;
// GLOBAL: LEGOBATMAN 0x009c5ff8
AiAlertObj *g_alertObjA = 0;
// GLOBAL: LEGOBATMAN 0x009c5ffc
f32 g_unk009c5ffc = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c6000
AiAlertObj *g_alertObjB = 0;
// GLOBAL: LEGOBATMAN 0x009c6004
f32 g_alertTimerB = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c6008
f32 timetogetlos = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c600c
f32 drop_back_in_timer = 0.0f;
// GLOBAL: LEGOBATMAN 0x009c6010
i32 active_neutral_count = 0;
// GLOBAL: LEGOBATMAN 0x009c6014
i32 test_new_interaction = 0;
// GLOBAL: LEGOBATMAN 0x009c6018
i32 debug_ignore_players = 0;
// GLOBAL: LEGOBATMAN 0x009c61c4
i32 g_unk009c61c4 = 0;
// GLOBAL: LEGOBATMAN 0x009c61c8
struct nugspline_s *script_spline_selected = 0;
// GLOBAL: LEGOBATMAN 0x009c61d4
u32 g_unk009c61d4 = 0;
