// batman/unk_00409200.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/ai/aitriggerset_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/techno_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_type_unk.h"

// FUNCTION: LEGOBATMAN 0x00409200
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

static AITRIGGERSET_s *FUN_004092a0(AITRIGGERSETSYS_s *system, i32 index,
                                    FLOWBOX *owner);

// FUNCTION: LEGOBATMAN 0x00409230
void FUN_00409230(char *p) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    FUN_004092a0(0, 0, 0);
  }
  AITRIGGERSETSYS_s *system = (AITRIGGERSETSYS_s *)p;
  i32 index;
  if (system == 0) {
    return;
  }
  memset(system, 0, sizeof(*system));
  for (index = 0; index < 64; ++index) {
    system->assigned_set[index] = -1;
    system->assigned_trigger[index] = -1;
  }
  for (index = 0; index < 32; ++index) {
    memset(system->sets[index].trigger_indices, 0xff,
           sizeof(system->sets[index].trigger_indices));
  }
}

// FUNCTION: LEGOBATMAN 0x004092a0
static AITRIGGERSET_s *FUN_004092a0(AITRIGGERSETSYS_s *system, i32 index,
                                    FLOWBOX *owner) {
  if (system != 0 && (u32)index <= 31) {
    AITRIGGERSET_s *set = &system->sets[index];
    if (!(set->flags & 1)) {
      set->flags |= 1;
      set->flowbox = owner;
    }
    return set;
  }
  return 0;
}

extern i32 lever_gizmotype_id, obstacle_gizmotype_id, spinner_gizmotype_id,
    force_gizmotype_id, grapple_gizmotype_id, techno_gizmotype_id;
char *FindGameObjectByOwner(i32 a, char *skip, i32 c);
i32 Unk5a7b30(struct Unk5a7b30Obj *obj);

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
struct GameObject_s;
struct GIZMO_s;
struct AISYS_s;
struct AILOCATOR_s;
struct AIPATHINFO_s;
struct AIPATH_s;

char *GizmoGetName(GIZMO_s *gizmo);
AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);
void AISysGetPathPos2(AISYS_s *sys, nuvec_s *pos, AIPATHINFO_s *info,
                      nuvec_s *out, AIPATH_s *path, i32 a);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
extern f32 g_unk009ca98c;

struct Lever004092e0 {
  u8 pad0[0x40];
  nuvec_s floor_position; // 0x40
  u8 pad4c[0x68 - 0x4c];
  nuvec_s position; // 0x68
};
struct Obstacle004092e0 {
  u8 pad0[0x1c];
  nuvec_s secondary_position; // 0x1c
  u8 pad28[0xc5 - 0x28];
  u8 mode; // 0xc5
};
struct Spinner004092e0 {
  u8 pad0[0x5c];
  nuvec_s position; // 0x5c
};
struct Force004092e0 {
  u8 pad0[0x10];
  nuvec_s file_position; // 0x10
};
struct Grapple004092e0 {
  u8 pad0[0x24];
  nuvec_s ground_position; // 0x24
};

#define SET_LOCATOR (set->targets[set->trigger_count])
#define GET_PATH_POS                                                           \
  AISysGetPathPos2(system, &SET_LOCATOR.position, &SET_LOCATOR.path_info,      \
                   &SET_LOCATOR.position, 0, 0xff)
#define ADD_TRIGGER                                                            \
  if (SET_LOCATOR.path_info.connection == 0)                                   \
    return 0;                                                                  \
  ++set->trigger_count;                                                        \
  return 1;
#define SHADOW_SNAP                                                            \
  f32 height = GameShadow(0, &SET_LOCATOR.position, g_unk009ca98c, -1);        \
  if (height != 2000000.0 && height > SET_LOCATOR.position.y)                  \
    SET_LOCATOR.position.y = height;

// from saga-pc legogame/aitrigger.cpp (AITriggerSetAddTrigger)
// FUNCTION: LEGOBATMAN 0x004092e0
i32 FUN_004092e0(AISYS_s *system, AITRIGGERSET_s *set, GIZMO_s *gizmo) {
  AILOCATOR_s *locator = 0;
  if (system == 0 || set == 0 || (set->flags & 1) == 0 ||
      set->trigger_count >= 8 || gizmo == 0)
    return 0;

  char *name = GizmoGetName(gizmo);
  if (name != 0)
    locator = AIPathFindLocator(system, name);

  if (gizmo->type_id == lever_gizmotype_id) {
    Lever004092e0 *lever = (Lever004092e0 *)gizmo->object;
    set->triggers[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *locator;
    } else {
      SET_LOCATOR.position = lever->floor_position;
      GET_PATH_POS;
      SET_LOCATOR.rotation =
          NuAtan2D(lever->position.x - lever->floor_position.x,
                   lever->position.z - lever->floor_position.z);
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == obstacle_gizmotype_id) {
    Obstacle004092e0 *obstacle = (Obstacle004092e0 *)gizmo->object;
    if (obstacle->mode != 1 && obstacle->mode != 2 && obstacle->mode != 5 &&
        obstacle->mode != 6 && obstacle->mode != 7)
      return 0;
    set->triggers[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *locator;
    } else {
      SET_LOCATOR.position = obstacle->secondary_position;
      GET_PATH_POS;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == spinner_gizmotype_id) {
    Spinner004092e0 *spinner = (Spinner004092e0 *)gizmo->object;
    set->triggers[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *locator;
    } else {
      SET_LOCATOR.position = spinner->position;
      GET_PATH_POS;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == force_gizmotype_id) {
    Force004092e0 *force = (Force004092e0 *)gizmo->object;
    set->triggers[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *locator;
    } else {
      SET_LOCATOR.position = force->file_position;
      SHADOW_SNAP
      GET_PATH_POS;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == grapple_gizmotype_id) {
    Grapple004092e0 *grapple = (Grapple004092e0 *)gizmo->object;
    set->triggers[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *locator;
    } else {
      SET_LOCATOR.position = grapple->ground_position;
      SHADOW_SNAP
      GET_PATH_POS;
      set->triggers[set->trigger_count] = gizmo;
    }
    ADD_TRIGGER
  } else if (gizmo->type_id == techno_gizmotype_id) {
    Spinner004092e0 *object = (Spinner004092e0 *)gizmo->object;
    set->triggers[set->trigger_count] = gizmo;
    if (locator != 0) {
      SET_LOCATOR = *locator;
    } else {
      SET_LOCATOR.position = object->position;
      SHADOW_SNAP
      GET_PATH_POS;
      set->triggers[set->trigger_count] = gizmo;
    }
    ADD_TRIGGER
  }
  return 0;
}
#undef SET_LOCATOR
#undef GET_PATH_POS
#undef ADD_TRIGGER
#undef SHADOW_SNAP

struct LeverFlags004098e0 {
  u8 pad0[0x94];
  u16 flags; // 0x94
};
struct AnimSet004098e0 {
  u8 pad0[0x18];
  i32 state; // 0x18
};
struct ObstacleFlags004098e0 {
  u8 pad0[0x34];
  AnimSet004098e0 *anim_set; // 0x34
  u8 pad38[0xc8 - 0x38];
  u8 progress_flags; // 0xc8
};
struct SpinnerRoom004098e0 {
  u8 pad0[0x89];
  i8 room_index; // 0x89
};
struct ForceFlags004098e0 {
  u8 pad0[0x38];
  void *using_object; // 0x38
  i32 reset_word;     // 0x3c
  u8 pad40[0xa0 - 0x40];
  u8 runtime_flags; // 0xa0
};

// FUNCTION: LEGOBATMAN 0x004098e0
static i32 FUN_004098e0(GIZMO_s *gizmo) {
  if (gizmo->type_id == lever_gizmotype_id) {
    LeverFlags004098e0 *lever = (LeverFlags004098e0 *)gizmo->object;
    if ((lever->flags & 0x80) && !(lever->flags & 2)) {
      return 1;
    }
  } else if (gizmo->type_id == obstacle_gizmotype_id) {
    ObstacleFlags004098e0 *obstacle = (ObstacleFlags004098e0 *)gizmo->object;
    if ((obstacle->progress_flags & 1) && obstacle->anim_set->state != 2) {
      return 1;
    }
  } else if (gizmo->type_id == spinner_gizmotype_id) {
    if (((SpinnerRoom004098e0 *)gizmo->object)->room_index == -1) {
      return 1;
    }
  } else if (gizmo->type_id == force_gizmotype_id) {
    ForceFlags004098e0 *force = (ForceFlags004098e0 *)gizmo->object;
    if ((force->runtime_flags & 1) && force->using_object == 0 &&
        force->reset_word == 0) {
      return 1;
    }
  } else if (gizmo->type_id == grapple_gizmotype_id) {
    void *grapple = gizmo->object;
    if (FindGameObjectByOwner((i32)((char *)grapple), 0, 0) == 0) {
      return 1;
    }
  } else if (gizmo->type_id == techno_gizmotype_id) {
    if (Unk5a7b30((struct Unk5a7b30Obj *)gizmo->object)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004099f0
i32 Obj004099f0Check(GameObject_s *o, i32 v) {
  if ((u8)o->character_context == 0x4a && (i32)o->context_object == v) {
    return 1;
  }
  return 0;
}

struct LEVER_s;
struct TechnoViewWorld;
struct TechnoViewTech;
i32 Lever_BeingPulled(LEVER_s *lever);
i32 GizTechno_CanUseTechno(GameObject_s *obj, struct TECHNO_s *techno_);
i32 GizForce_GameObjUsingForce(GameObject_s *o_, struct GIZFORCE_s *p_);
i32 GizForce_Complete(struct GIZFORCE_s *force);

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab083c
extern u32 LEGO_AIPATHCNX_UNK8;
// GLOBAL: LEGOBATMAN 0x009604e0
extern i32 g_unk009604e0;
// GLOBAL: LEGOBATMAN 0x009604e4
extern i32 g_unk009604e4;
// GLOBAL: LEGOBATMAN 0x009604e8
extern i32 g_unk009604e8;
// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;

struct Obstacle00409a20 {
  u8 pad0[0x34];
  AnimSet004098e0 *anim_set;       // 0x34
  GameObject_s *triggering_object; // 0x38
  u8 pad3c[0xc8 - 0x3c];
  u32 progress_flags; // 0xc8
};
struct Spinner00409a20 {
  u8 pad0[0x70];
  f32 progress; // 0x70
  u8 pad74[0x84 - 0x74];
  u8 state_flags; // 0x84
  u8 pad85[0x89 - 0x85];
  i8 room_index; // 0x89
  u8 pad8a[0xaa - 0x8a];
  u16 b0 : 1; // 0xaa
  u16 b1 : 1;
  u16 b2 : 1;
};

// Per frame update of the AI trigger sets (32 sets of up to 8 trigger
// gizmos): tracks which gizmos the players occupy, drops stale AI
// assignments, and sends the nearest free AI character to each free gizmo.
// Twin: saga-pc AITriggerSetSysProcess.
// FUNCTION: LEGOBATMAN 0x00409a20
void FUN_00409a20(char *sys) {
  AITRIGGERSETSYS_s *system = (AITRIGGERSETSYS_s *)sys;
  u64 character_mask = 0;
  AITRIGGERSET_s *set;
  i32 set_index;
  i32 complete;
  i32 has_assignments;
  i32 index;
  i32 player_count;
  i32 count;
  i8 assigned;
  GameObject_s *object;
  if (system == 0 || player == 0) {
    return;
  }
  set = system->sets;
  for (set_index = 0; set_index < 32; ++set_index, ++set) {
    if ((set->flags & 1) == 0) {
      continue;
    }
    complete = has_assignments = 0;
    if (set->flowbox != 0 && set->flowbox->finished) {
      complete = 1;
    }
    for (index = 0; index < set->trigger_count; ++index) {
      assigned = set->trigger_indices[index];
      if (assigned != -1) {
        has_assignments = 1;
      }
      if (set->triggers[index] != 0) {
        if (set->triggers[index]->type_id == lever_gizmotype_id) {
          LEVER_s *lever = (LEVER_s *)set->triggers[index]->object;
          if (player->character_context == 0x4a &&
              player->context_object == lever) {
            set->occupied |= 1 << index;
          } else if (player2 != 0 && (player2->character_context == 0x4a &&
                                      player2->context_object == lever)) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0 &&
                     !Lever_BeingPulled(lever)) {
            set->occupied &= ~(1 << index);
          }
          if (Lever_BeingPulled(lever) && set->trigger_indices[index] != -1) {
            object = &Obj[set->trigger_indices[index]];
            if ((object->flags1fc & 1) == 0 ||
                (object->flags1fc & 0x1000) == 0 ||
                !Obj004099f0Check(object, (i32)lever)) {
              if (set->trigger_indices[index] != -1) {
                system->assigned_set[set->trigger_indices[index]] = -1;
                system->assigned_trigger[set->trigger_indices[index]] = -1;
                set->trigger_indices[index] = -1;
              }
            }
          }
        } else if (set->triggers[index]->type_id == obstacle_gizmotype_id) {
          if (player == ((Obstacle00409a20 *)set->triggers[index]->object)
                            ->triggering_object) {
            set->occupied |= 1 << index;
          } else if (player2 != 0 &&
                     player2 ==
                         ((Obstacle00409a20 *)set->triggers[index]->object)
                             ->triggering_object) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            if (((Obstacle00409a20 *)set->triggers[index]->object)->anim_set !=
                    0 &&
                (((Obstacle00409a20 *)set->triggers[index]->object)
                         ->anim_set->state == 0 ||
                 ((Obstacle00409a20 *)set->triggers[index]->object)
                         ->anim_set->state == 3 ||
                 ((Obstacle00409a20 *)set->triggers[index]->object)
                         ->anim_set->state == 4 ||
                 (((Obstacle00409a20 *)set->triggers[index]->object)
                      ->progress_flags &
                  0x2000))) {
              set->occupied &= ~(1 << index);
            }
          } else if ((((Obstacle00409a20 *)set->triggers[index]->object)
                          ->progress_flags &
                      2) == 0 ||
                     (((Obstacle00409a20 *)set->triggers[index]->object)
                          ->progress_flags &
                      1) == 0) {
            if (set->trigger_indices[index] != -1) {
              system->assigned_set[set->trigger_indices[index]] = -1;
              system->assigned_trigger[set->trigger_indices[index]] = -1;
              set->trigger_indices[index] = -1;
            }
          }
        } else if (set->triggers[index]->type_id == spinner_gizmotype_id) {
          Spinner00409a20 *spinner =
              (Spinner00409a20 *)set->triggers[index]->object;
          if (spinner->b1 || spinner->b2 || spinner->progress == 1.0f ||
              (spinner->state_flags & 0x20) != 0) {
            set->occupied &= ~(1 << index);
          } else if (player->character_context == 0x28 &&
                     player->context_object == spinner) {
            set->occupied |= 1 << index;
          } else if (player2 != 0 && player2->character_context == 0x28 &&
                     player2->context_object == spinner) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0 &&
                     spinner->room_index == -1) {
            set->occupied &= ~(1 << index);
          }
        } else if (set->triggers[index]->type_id == force_gizmotype_id) {
          char *force = (char *)set->triggers[index]->object;
          if (GizForce_GameObjUsingForce(player, (struct GIZFORCE_s *)force)) {
            set->occupied |= 1 << index;
          } else if (GizForce_GameObjUsingForce(
                         (GameObject_s *)((char *)player2),
                         (struct GIZFORCE_s *)force)) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            set->occupied &= ~(1 << index);
          } else if (GizForce_Complete((struct GIZFORCE_s *)force)) {
            if (set->trigger_indices[index] != -1) {
              system->assigned_set[set->trigger_indices[index]] = -1;
              system->assigned_trigger[set->trigger_indices[index]] = -1;
              set->trigger_indices[index] = -1;
            }
          }
        } else if (set->triggers[index]->type_id == grapple_gizmotype_id) {
          void *grapple = set->triggers[index]->object;
          object = assigned != -1 ? &Obj[assigned] : 0;
          if (player->character_context != -1 &&
              (player->character_context == g_unk009604e0 ||
               player->character_context == g_unk009604e4 ||
               player->character_context == g_unk009604e8) &&
              player->context_object == grapple) {
            set->occupied |= 1 << index;
          } else if (player2 != 0 && player2->character_context != -1 &&
                     (player2->character_context == g_unk009604e0 ||
                      player2->character_context == g_unk009604e4 ||
                      player2->character_context == g_unk009604e8) &&
                     player2->context_object == grapple) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            set->occupied &= ~(1 << index);
          } else if (FindGameObjectByOwner((i32)((char *)grapple),
                                           (char *)object, 0) != 0) {
            if (set->trigger_indices[index] != -1) {
              system->assigned_set[set->trigger_indices[index]] = -1;
              system->assigned_trigger[set->trigger_indices[index]] = -1;
              set->trigger_indices[index] = -1;
            }
          }
        } else if (set->triggers[index]->type_id == techno_gizmotype_id) {
          TECHNO_s *techno = (TECHNO_s *)set->triggers[index]->object;
          object = assigned != -1 ? &Obj[assigned] : 0;
          if (LEGOCONTEXT_TECHNO != -1 &&
              player->character_context == LEGOCONTEXT_TECHNO &&
              player->context_object == techno) {
            set->occupied |= 1 << index;
          } else if (player2 != 0 && LEGOCONTEXT_TECHNO != -1 &&
                     player2->character_context == LEGOCONTEXT_TECHNO &&
                     player2->context_object == techno) {
            set->occupied |= 1 << index;
          } else if ((set->occupied & (1 << index)) != 0) {
            set->occupied &= ~(1 << index);
          } else if (techno->user != 0 && techno->user != object &&
                     assigned != -1) {
            system->assigned_set[assigned] = -1;
            system->assigned_trigger[set->trigger_indices[index]] = -1;
            set->trigger_indices[index] = -1;
          }
        } else {
          set->occupied &= ~(1 << index);
        }
      } else {
        set->occupied &= ~(1 << index);
        if (set->trigger_indices[index] != -1) {
          system->assigned_set[set->trigger_indices[index]] = -1;
          system->assigned_trigger[set->trigger_indices[index]] = -1;
          set->trigger_indices[index] = -1;
        }
      }
    }
    player_count = (player2 != 0) + 1;
    if ((set->occupied != 0 || (set->flags & 2) != 0) && complete == 0) {
      if (has_assignments != 0 && set->occupied == 0) {
        for (index = 0; index < set->trigger_count; ++index) {
          if (set->trigger_indices[index] != -1 &&
              Obj[set->trigger_indices[index]].active_trigger_set != set) {
            system->assigned_set[set->trigger_indices[index]] = -1;
            system->assigned_trigger[set->trigger_indices[index]] = -1;
            set->trigger_indices[index] = -1;
          }
        }
      }
      count = 0;
      for (index = 0; index < set->trigger_count &&
                      set->trigger_count > count + player_count;
           ++index) {
        if ((set->occupied & (1 << index)) == 0 &&
            set->trigger_indices[index] == -1 &&
            FUN_004098e0(set->triggers[index])) {
          u16 routes = set->targets[index].path_info.connection->route_mask;
          AILOCATOR_s *locator = &set->targets[index];
          f32 best_distance = 1e9f;
          i32 best = -1;
          i32 object_index;
          if (routes != 0) {
            AIPATH_s *path = locator->path_info.path;
            i32 route;
            for (route = 0; route < path->route_count; ++route) {
              if (((i64)routes & ((i64)1 << route)) != 0) {
                character_mask |= *(u64 *)path->routes[route].character_mask;
              }
            }
          }
          object = Obj;
          for (object_index = 0; object_index < HIGHGAMEOBJECT;
               ++object_index, ++object) {
            nuvec_s difference;
            f32 distance;
            if (system->assigned_trigger[object_index] != -1) {
              continue;
            }
            if ((object->flags1fc & 1) == 0 ||
                (object->flags1fc & 0x1000) == 0 || object->b257 != 0 ||
                (object->flags1fc & 0x80) != 0 ||
                (object->flags1410 & 0x10000000) != 0) {
              continue;
            }
            if (character_mask != 0 &&
                (object->route_mask & character_mask) == 0) {
              continue;
            }
            if ((object->flags1414 & 0x100000) == 0) {
              continue;
            }
            if ((object->ignore_trigger_sets & (1 << set_index)) != 0) {
              continue;
            }
            if (set->occupied == 0 && object->active_trigger_set != set) {
              continue;
            }
            if (FreePlay == 0) {
              if (set->triggers[index]->type_id == lever_gizmotype_id &&
                  (Obj[object_index].flags1410 & 0x8000000) == 0) {
                continue;
              }
              if (set->triggers[index]->type_id != force_gizmotype_id &&
                  set->triggers[index]->type_id != obstacle_gizmotype_id) {
                if (set->triggers[index]->type_id == grapple_gizmotype_id) {
                  if ((object->capabilities & LEGO_AIPATHCNX_UNK8) == 0) {
                    continue;
                  }
                } else if (set->triggers[index]->type_id ==
                           techno_gizmotype_id) {
                  if (!GizTechno_CanUseTechno(
                          object, (TECHNO_s *)set->triggers[index]->object)) {
                    continue;
                  }
                }
              }
            }
            distance =
                NuVecDistSqr(&locator->position, &object->v3dc, &difference);
            if (distance < best_distance) {
              best_distance = distance;
              best = object_index;
            }
          }
          if (best != -1) {
            set->trigger_indices[index] = (i8)best;
            system->assigned_set[best] = (i8)set_index;
            system->assigned_trigger[best] = (i8)index;
          }
        }
        if (set->trigger_indices[index] != -1) {
          ++count;
        }
      }
    } else if (has_assignments != 0) {
      for (index = 0; index < set->trigger_count; ++index) {
        if (set->trigger_indices[index] != -1) {
          system->assigned_set[set->trigger_indices[index]] = -1;
          system->assigned_trigger[set->trigger_indices[index]] = -1;
          set->trigger_indices[index] = -1;
        }
      }
    }
    set->flags &= ~2;
  }
}

void FUN_00409230(char *p);

struct FlowBoxData0040a6b0 {
  i32 gizmo_count;
  u8 pad4[4];
  GIZMO_s ***gizmos; // 0x8, each points to a {gizmo, ...} record
};

#define TSCREATE0040A6B0(system, i)                                            \
  ((system) != 0 ? (!((system)[i].flags & 1)                                   \
                        ? ((system)[i].flags |= 1, (system)[i].flowbox = 0)    \
                        : 0,                                                   \
                    &(system)[i])                                              \
                 : 0)

// FUNCTION: LEGOBATMAN 0x0040a6b0
void FUN_0040a6b0(char *a, char *objs) {
  WORLDINFO_s *world = (WORLDINFO_s *)a;
  AITRIGGERSET_s *system = (AITRIGGERSET_s *)objs;
  AITRIGGERSET_s *groups[32] = {0};
  GIZFLOW_s *flow;
  FLOWBOX *box;
  FlowBoxData0040a6b0 *data;
  AITRIGGERSET_s *set;
  i32 index;
  i32 group_index;
  i32 gizmo_index;
  if (world != 0 && world->giz_flow != 0) {
    flow = world->giz_flow;
    box = flow->flowboxes;
    for (index = 0; index < flow->flowbox_count; ++index, ++box) {
      if (box->type == 0 && box->ai_trigger_group != 0 &&
          box->ai_trigger_group <= 32) {
        group_index = box->ai_trigger_group - 1;
        data = (FlowBoxData0040a6b0 *)box->data;
        if (group_index >= 0 && group_index < 32) {
          if (groups[group_index] == 0) {
            groups[group_index] = TSCREATE0040A6B0(system, group_index);
          }
          set = groups[group_index];
          if (set != 0) {
            for (gizmo_index = 0; gizmo_index < data->gizmo_count;
                 ++gizmo_index) {
              FUN_004092e0(world->aisys, set, *data->gizmos[gizmo_index]);
            }
          }
        }
      }
    }
  }
}

static void Unk_0040a850(void);

// FUNCTION: LEGOBATMAN 0x0040a820
void *FUN_0040a820(void *a, void *b) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_0040a850();
  }
  void *p = AISysBufferAlloc((VARIPTR *)a, (VARIPTR *)b, 0x4b04);
  FUN_00409230((char *)p);
  return p;
}

// FUNCTION: LEGOBATMAN 0x0040a850
static void Unk_0040a850(void) {}
