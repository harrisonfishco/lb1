// batman/unk_0048a7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/bolt_unk.h"
#include "../gameapi/bolttype_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizflock_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "worldinfo_type_unk.h"
#include <stddef.h>

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);

extern GIZMOTYPES *gizmotypes;

void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end,
                        REGISTERGIZMOTYPEFN *register_gizmo_type_fns,
                        i32 unknown);

ADDGIZMOTYPE *GizObstacles_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBuildIts_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *NewBlowup_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizmoPickups_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Shards_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Ledges_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Spinner_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *SecurityDoors_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Attractos_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizMiniCut_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Tubes_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *ZipUps_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTurrets_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *AIProcessor_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTimer_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizRandom_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizSpecial_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Door_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *PushBlocks_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Portal_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *Plugs_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizBombGen_RegisterGizmo(i32 type_id);
ADDGIZMOTYPE *GizTorpMachine_RegisterGizmo(i32 type_id);

void RegisterLswGizmoTypes(variptr_u *buffer, variptr_u *buffer_end) {
  REGISTERGIZMOTYPEFN functions[33];
  functions[0] = GizObstacles_RegisterGizmo;
  functions[1] = GizBuildIts_RegisterGizmo;
  functions[2] = NewBlowup_RegisterGizmo;
  functions[3] = GizmoPickups_RegisterGizmo;
  functions[4] = Shards_RegisterGizmo;
  functions[5] = Signals_RegisterGizmo;
  functions[6] = Grapples_RegisterGizmo;
  functions[7] = TightRopes_RegisterGizmo;
  functions[8] = Ledges_RegisterGizmo;
  functions[9] = Levers_RegisterGizmo;
  functions[10] = Spinner_RegisterGizmo;
  functions[11] = Technos_RegisterGizmo;
  functions[12] = SecurityDoors_RegisterGizmo;
  functions[13] = Attractos_RegisterGizmo;
  functions[14] = GizMiniCut_RegisterGizmo;
  functions[15] = Tubes_RegisterGizmo;
  functions[16] = ZipUps_RegisterGizmo;
  functions[17] = GizTurrets_RegisterGizmo;
  functions[18] = AIProcessor_RegisterGizmo;
  functions[19] = GizTimer_RegisterGizmo;
  functions[20] = GizRandom_RegisterGizmo;
  functions[21] = GizSpecial_RegisterGizmo;
  functions[22] = Door_RegisterGizmo;
  functions[23] = GizAIMessage_RegisterGizmo;
  functions[24] = PushBlocks_RegisterGizmo;
  functions[25] = EdGizShadowMachine_RegisterGizmo;
  functions[26] = Portal_RegisterGizmo;
  functions[27] = GizFlock_RegisterGizmo;
  functions[28] = Plugs_RegisterGizmo;
  functions[29] = GizPanel_RegisterGizmo;
  functions[30] = GizBombGen_RegisterGizmo;
  functions[31] = GizTorpMachine_RegisterGizmo;
  functions[32] = NULL;
  RegisterGizmoTypes(buffer, buffer_end, functions, 12);
}

struct GameObject_s;
struct nupad_s;

// The fields of a bolt that the gizmo hit test reads.

extern i32 VehicleArea;

i32 ObjHitObj_Flags(GameObject_s *object);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
struct bolt_s;
void Bolt_End(bolt_s *bolt, i32 run_callback);
void Bolt_PlayHitSfx(bolt_s *bolt);

typedef void *(*UnkGizmoBestBoltTargetFn)(GIZMOSET *set, f32 *distance,
                                          nuvec_s *target_position,
                                          nuvec_s *target_velocity,
                                          char *object, nuvec_s *position,
                                          nuvec_s *direction, f32 radius,
                                          f32 range_squared, i32 directional,
                                          i32 planar, i32 bolt_id);
typedef i32 (*UnkGizmoBoltHitFn)(void *world, void *data, void *owner,
                                 nuvec_s *points, i32 mode, f32 radius,
                                 nuvec_s *minimum, nuvec_s *maximum,
                                 bolt_s *bolt, i32 a, u8 *hit_flags);

struct WORLDINFO_s;
i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *system, WORLDINFO_s *world,
                               GameObject_s *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, i32 directional, i32 planar,
                               i32 bolt_id) {
  GIZMOTYPE *type;
  GIZMOSET *set;
  void *best = NULL;
  void *previous = NULL;
  void *target;
  f32 best_distance = 1e9f;
  f32 distance;
  nuvec_s best_position;
  nuvec_s best_velocity;
  nuvec_s previous_position;
  nuvec_s previous_velocity;
  nuvec_s target_position;
  nuvec_s target_velocity;
  i32 i;
  if (gizmotypes != NULL && system != NULL && object != NULL &&
      (ObjHitObj_Flags(object) & 0x800) != 0) {
    type = gizmotypes->types;
    set = system->sets;
    for (i = 0; i < gizmotypes->count; ++i, ++type, ++set) {
      if (type->fns.get_best_bolt_target_fn == NULL) {
        continue;
      }
      target = ((UnkGizmoBestBoltTargetFn)type->fns.get_best_bolt_target_fn)(
          set, &distance, &target_position, &target_velocity, (char *)object,
          position, direction, radius, range_squared, directional, planar,
          bolt_id);
      if (target == NULL) {
        continue;
      }
      if (target == (void *)object->target1150) {
        previous = target;
        previous_position = target_position;
        previous_velocity = target_velocity;
      } else if (distance < best_distance) {
        best = target;
        best_position = target_position;
        best_velocity = target_velocity;
        best_distance = distance;
      }
    }
    if (best != NULL) {
      object->attack_target_position = best_position;
      object->attack_target_velocity = best_velocity;
      object->flags130c |= 0x800;
      object->target1150 = (GameObject_s *)(VehicleArea != 0 ? NULL : best);
      return 1;
    }
    if (previous != NULL) {
      object->attack_target_position = previous_position;
      object->attack_target_velocity = previous_velocity;
      object->flags130c |= 0x800;
      object->target1150 = (GameObject_s *)(VehicleArea != 0 ? NULL : previous);
      return 1;
    }
  }
  return 0;
}

i32 GizmoSys_BoltHit(GIZMOSYS_s *system, void *world, bolt_s *bolt,
                     nuvec_s *points, nuvec_s *minimum, nuvec_s *maximum,
                     f32 radius, u8 *hit_flags) {
  nuvec_s *hit_points;
  i32 mode;
  i32 i;
  GIZMOTYPE *type;
  GIZMOSET *set;
  if (bolt->flags & 0x200) {
    hit_points = points + 1;
    mode = 1;
  } else {
    hit_points = points;
    mode = 3;
  }
  if (gizmotypes != NULL && system != NULL && (bolt->hit_flags & 0x800) != 0) {
    type = gizmotypes->types;
    set = system->sets;
    for (i = 0; i < gizmotypes->count; ++i, ++set, ++type) {
      if (type->fns.bolt_hit_fn != NULL &&
          ((UnkGizmoBoltHitFn)type->fns.bolt_hit_fn)(
              world, set->data, bolt->owner, hit_points, mode, radius, minimum,
              maximum, bolt, 1, hit_flags) != 0) {
        BoltSys->debris(bolt, points, -1, NULL, 0);
        if (bolt->owner != NULL) {
          NewRumble((nupad_s *)bolt->owner->p112c->bound_pad, 0.6f, 0);
        }
        Bolt_End(bolt, 1);
        Bolt_PlayHitSfx(bolt);
        return 1;
      }
    }
  }
  return 0;
}

void Move_BEAST(GameObject_s *go);

i32 FUN_0048ae10(GIZOBSTACLE_s *obstacle, GameObject_s *object) {
  i32 flags = *(i32 *)((char *)obstacle + 0x94);
  if ((flags & 1) && object->p54->game_character->hover_fall_mode != 5) {
    return 1;
  }
  if ((flags & 2) && (void (*)(void *))object->p54->move_fn !=
                         ((void (*)(void *))Move_BEAST)) {
    return 1;
  }
  return 0;
}

void Unk_0048ae60(GIZOBSTACLE_s *obstacle, i32 on) {
  if (on == 1) {
    if (*(u8 *)((char *)obstacle + 0x94) & 1) {
      *(u32 *)((char *)obstacle + 0x90) |= 0x800;
    } else {
      *(u32 *)((char *)obstacle + 0x90) &= ~0x800u;
    }
  }
}

void Unk0048af80(void *unused, GIZOBSTACLE_s *obj);

struct GIZOBSTACLE_s;
extern i32 (*g_unk00ab06d8)(struct GIZOBSTACLE_s *, char *, i32);
extern void (*g_unk00ab06e4)(void *world, void *obstacle);

void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, float scale,
                                     nuvec_s *target_position,
                                     float target_scale, unsigned char red,
                                     unsigned char green, unsigned char blue,
                                     u32 flags, float duration);
f32 NuPowCached(f32 base, f32 exponent);
void FUN_005d4480(struct GAMEMESSAGE_s *v, struct nuvec_s *pos, f32 scale);
extern WORLDINFO_s *WORLD;
extern f32 AreaPickupScale;
extern f32 g_unk00960c94;
extern i8 g_unk009ce749;

extern u16 id_PENGUIN_UBOAT;
extern u16 id_BATWING;
extern u16 id_SCARECROWPLANE;
extern u16 id_RIDDLERJET;
struct GIZOBSTACLE_s;
extern GIZOBSTACLE_s *g_fa0[8];
extern i32 g_unk009ca854;
struct GameObject_s;
extern GameObject_s *g_unk009cf40c;

static i32 Unk_0048aea0(GIZOBSTACLE_s *obstacle, GameObject_s *object,
                        u8 *state) {
  u32 flags = *(u32 *)((char *)obstacle + 0x94);
  if (flags & 0x20) {
    if (state != 0 && !(*state & 0x20))
      return 1;
    return 0;
  }
  if (flags & 0x40)
    return (u16)object->character_id != id_BATWING;
  if (flags & 0x80) {
    u16 id = (u16)object->character_id;
    if (id != id_SCARECROWPLANE && id != id_RIDDLERJET)
      return 1;
    return 0;
  }
  if (*(i32 *)&WORLD->current_level == g_unk009ca854 &&
      (i32)(char *)obstacle == ((i32 *)&g_fa0[0])[0] && g_unk009cf40c == 0)
    return 0;
  if (flags & 0x100)
    return (u16)object->character_id != id_PENGUIN_UBOAT;
  return 0;
}

void Unk0048af80(void *unused, GIZOBSTACLE_s *obj) {
  if ((*(u8 *)((char *)obj + 0x94) & 2) && (*(u8 *)((char *)obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)((char *)obj + 0x34) + 0x18) != 2 &&
      !(*(u8 *)((char *)obj + 0x98) & 1)) {
    Transform_DrawTarget(g_unk009ce749, 0, (nuvec_s *)((char *)obj + 0x28),
                         (f32)(*(f32 *)((char *)obj + 0x6c) * (f64)1.4f), 0.4f);
  }
  if ((*(u8 *)((char *)obj + 0x94) & 0x10) &&
      (*(u8 *)((char *)obj + 0xc8) & 1) &&
      *(i32 *)(*(char **)((char *)obj + 0x34) + 0x18) != 2) {
    u32 pos[3];
    pos[0] = *(u32 *)((char *)obj + 0x28);
    pos[1] = *(u32 *)((char *)obj + 0x2c);
    pos[2] = *(u32 *)((char *)obj + 0x30);
    f64 scale = WORLD->area != 0 ? *(f32 *)((char *)WORLD->area + 0xb8)
                                 : AreaPickupScale;
    GAMEMESSAGE_s *m =
        AddGameMessage(g_unk00936e6c[1], (nuvec_s *)pos, scale * g_unk00960c94,
                       0, 0.0f, 0, 0x7f, 0xff, 0x10c7, 0.0f);
    if (m != 0) {
      m->draw_fn = (void (*)(GAMEMESSAGE_s *, nuvec_s *, float))FUN_005d4480;
      m->red = 0;
      m->green = 0x7f;
      m->blue = 0xff;
      m->alpha = (u8)(NuPowCached(0.75f, 1.0f) *
                      ((g_unk00a96078 * (f64)0.2f + (f64)0.8f) * 128.0));
    }
  }
  *(u32 *)((char *)obj + 0x98) = 0;
}

void InitObstacleCallbacks(void) {
  (*(void **)&g_unk00ab06d8) = (void *)Unk_0048aea0;
  g_unk00ab06e4 = ((void (*)(void *, void *))Unk0048af80);
}

struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileWrite(void *data, i32 len);
extern "C" i32 EdFileClose(void);

i32 GizmoSysWriteWastage(GIZMOSYS_s *sys, char *path) {
  char line[0x40];
  char text[0x200];
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (gizmotypes != 0) {
    EdFileSetMedia(1);
    if (EdFileOpen(path, 1) != 0) {
      NuStrCpy(text, "Current actual usage:\n\n");
      NuSPrintf(line, "maxgizmoblowups %d\n", world->gizmo_blowup_count);
      NuStrCat(text, line);
      NuSPrintf(line, "maxgizmoblowuptypes %d\n",
                world->gizmo_blowup_type_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_pickups %d\n",
                (char *)world->p5220 ? world->p5220->count : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_obstacles %d\n",
                (char *)world->giz_obstacle_sys
                    ? *(u16 *)((char *)world->giz_obstacle_sys + 8)
                    : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_levers %d\n", world->lever_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_technos %d\n", world->techno_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_zipups %d\n", world->zipup_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_grapples %d\n", world->grapple_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_ledges %d\n", world->ledge_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_securitydoors %d\n",
                (char *)world->securitydoor_sys
                    ? *(i32 *)((char *)world->securitydoor_sys + 4)
                    : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_tubes %d\n", world->tube_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_teleports %d\n", world->teleport_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_plugs %d\n",
                (char *)world->plug_sys ? *(i32 *)((char *)world->plug_sys + 4)
                                        : 0);
      NuStrCat(text, line);
      NuSPrintf(line, "max_whippers %d\n", world->whipper_count);
      NuStrCat(text, line);
      NuSPrintf(line, "max_gizpanels %d\n",
                (char *)world->gizpanel_sys ? *(i32 *)world->gizpanel_sys : 0);
      NuStrCat(text, line);
      sGizFlockSys *flocks = world->gizflock_sys;
      if (flocks != 0) {
        NuSPrintf(line, "max_flocks %d\n", flocks->count);
        NuStrCat(text, line);
        NuStrCat(text, line);
        NuStrCat(text, line);
      } else {
        NuStrCat(text, "max_flocks 0\n");
        NuStrCat(text, "max_flock_antinodes 0\n");
        NuStrCat(text, "max_flock_creatures 0\n");
      }
      EdFileWrite(text, NuStrLen(text));
      EdFileClose();
      return 1;
    }
  }
  return 0;
}
