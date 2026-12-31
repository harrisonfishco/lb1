// batman/unk_004117f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/ai/aipathcnxhelper_unk.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/climb_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/vtxtc1_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "worldinfo_type_unk.h"
struct Ai445Obj;
struct AIPATHNODE_s;
struct WORLDINFO_s;

struct AISYS_s;
i32 FUN_004121f0(void *self, void *p2, void *p3);
typedef i32 (*PrepareSpecialMoveFn00414670)(AIPACKET_s *, GameObject_s *, i32);
struct PrepareSpecialMove00414670 {
  u32 capabilities;
  PrepareSpecialMoveFn00414670 prepare;
};
typedef i32 (*MidSpecialMoveFn00414850)(void *, void *, GameObject_s *);
static i32 FUN_00411d90(void *system, AIPACKET_s *packet, void **object);
static i32 FUN_00412da0(AISYS_s *system, AIPACKET_s *packet,
                        GameObject_s *object);
static i32 FUN_00412f80(void *system, void *packet, GameObject_s *object);
static i32 FUN_00413080(void *system, void *packet, GameObject_s *object);
static i32 FUN_00413330(void *system, AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00413910(void *system, AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00413a30(void *system, AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00413cf0(void *self, void *unused, void *p3);
static i32 FUN_004140a0(void *system, void *packet, GameObject_s *object);
static i32 Unk_00413b70(void);
static i32 FUN_00412be0(AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00412e60(AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00412fe0(AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00413160(AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00413830(AIPACKET_s *packet, void *p2, void *p3);
static i32 FUN_00413b80(AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_00414140(AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_004143a0(AIPACKET_s *packet, GameObject_s *object);
static i32 FUN_004145c0(AIPACKET_s *packet, GameObject_s *object);

f32 BatmanJumpDistance[3] = {0.8f, 1.2f, 10000.0f};
f32 g_unk00935980 = 0.25f;
f32 g_unk00935984 = 1.25f;
f32 g_unk00935988 = 0.5f;
i32 g_unk0093598c = 1;
f32 g_unk00935990 = 0.5f;
i32 g_unk00935994 = 1;
MidSpecialMoveFn00414850 g_unk00935998[] = {
    (MidSpecialMoveFn00414850)FUN_00411d90,
    (MidSpecialMoveFn00414850)FUN_004140a0,
    (MidSpecialMoveFn00414850)FUN_00412da0,
    (MidSpecialMoveFn00414850)FUN_00412f80,
    (MidSpecialMoveFn00414850)FUN_00413080,
    (MidSpecialMoveFn00414850)FUN_00413910,
    (MidSpecialMoveFn00414850)FUN_00413a30,
    (MidSpecialMoveFn00414850)Unk_00413b70,
    (MidSpecialMoveFn00414850)FUN_00413cf0,
    (MidSpecialMoveFn00414850)FUN_00413330,
};
PrepareSpecialMove00414670 g_unk009359c0[12] = {
    {0x1000000, (PrepareSpecialMoveFn00414670)FUN_00413830},
    {0x4, (PrepareSpecialMoveFn00414670)FUN_004121f0},
    {0x23, (PrepareSpecialMoveFn00414670)FUN_004121f0},
    {0x8, (PrepareSpecialMoveFn00414670)FUN_00413b80},
    {0x20000000, (PrepareSpecialMoveFn00414670)FUN_00414140},
    {0x10, (PrepareSpecialMoveFn00414670)FUN_00412be0},
    {0x40, (PrepareSpecialMoveFn00414670)FUN_004143a0},
    {0x1000, (PrepareSpecialMoveFn00414670)FUN_00412e60},
    {0x8000, (PrepareSpecialMoveFn00414670)FUN_004145c0},
    {0xc0000, (PrepareSpecialMoveFn00414670)FUN_00412fe0},
    {0x300000, (PrepareSpecialMoveFn00414670)FUN_00413160}};

struct AIPACKET_s;

static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i16 g_unk009618fc;

struct GameObject_s;

struct AIPATHCNX_s;
i32 Ledge_AttachPoint(GameObject_s *a, WORLDINFO_s *b, f32 *pos, f32 *dir,
                      f32 *c, i32 *out, i32 *d, i32 *e, i32 f);
i32 Ledge_AttachTo(struct Unk5e1230Obj *obj, u32 a, nuvec_s *pos, u16 angle);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *object,
                              AIPACKET_s *packet, i32 checks, i32 ground);
struct nuhspecial_s;
struct UnkAIResetView;
struct TechnoView_005adb00;
struct BugPitCyl;
struct Unk5e22c0;
typedef i32 (*Unk5e2220Cb)(AIPATHCNXHELPER_s *, Unk5e22c0 *, i32, u8, u8);
static i32 FUN_00411890(GameObject_s *o);
i32 FUN_0044c150(GameObject_s *object, AIPATHNODE_s *node, i32 tightrope,
                 i32 (*callback)(GameObject_s *));
struct AIPATHCNXHELPER_s *FUN_005e2220(
    AIPATHCNXHELPERSYS_s *t, struct Ai445Obj *p_, i32 id, u8 a, u8 b,
    i32 (*)(struct AIPATHCNXHELPER_s *, struct Unk5e22c0 *, i32, u8, u8));
i32 FUN_005e22c0(struct Ai445Obj *p_, u8 v);
i32 BugPitPosInCylinder(nuvec_s *pos, BugPitCyl *cyl);
i32 StartBigJump(GameObject_s *, nuvec_s *, i32, f32, f32, i32, i32);
void UnkAISet(UnkAIResetView *o, u32 a, u32 b, u8 c);
void UnkAIReset(UnkAIResetView *o);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action, u8 b,
                         f32 time);
i32 FUN_005adb00(TechnoView_005adb00 *t);
i32 NuSpecialExistsFn(nuhspecial_s *special);
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i32 g_unk0096048c;
extern u32 g_unk0095f728;
extern u32 g_unk0095f730;
extern nuvec_s plr_lastpos;
extern nuvec_s v000;

static i32 FUN_00411890(GameObject_s *go) {
  GameObject_s *o = go;
  char *e = (*(char **)&o->path_target);
  u32 *tp;
  i32 hit, out;
  u32 loc[3];
  if (e != 0) {
    if (o->b15ca == 9) {
      tp = (u32 *)(e + 4);
      {
        o->ai_owner->position = *(nuvec_s *)(tp);
        GameObject_s *t = o->ai_owner;
        o->v98 = t->position;
        o->collision_position = t->position;
        plr_lastpos = o->collision_position;
        o->start_position = o->collision_position;
        o->velocity = v000;
        if (o->u15d0 != 0) {
          if (FUN_005e22c0((struct Ai445Obj *)o, 2) == 0)
            o->u15d0 = 0;
        }
        if (o->u15d0 == 0)
          (*(void **)&o->u15d0) = FUN_005e2220(
              ((AIPATHCNXHELPERSYS_s *)WORLD->ai_path_cnx_helper_sys),
              (struct Ai445Obj *)o, (*(i32 *)&o->path_info.connection),
              o->path_direction, 2, 0);
        if (o->u15d0 != 0)
          GameObjectSetCanUse(go,
                              (*(void **)((char *)(*(char **)&o->u15d0) +
                                          (4 + (o->path_direction == 0) * 4))),
                              6, 0, 1.0f);
        loc[0] = (*(u32 *)&o->collision_position.x);
        loc[1] = (*(u32 *)&o->collision_position.y);
        loc[2] = (*(u32 *)&o->collision_position.z);
        hit = Ledge_AttachPoint(go, WORLD, (f32 *)loc, 0, 0, &out, 0, 0, 0);
        if (hit != 0)
          Ledge_AttachTo((struct Unk5e1230Obj *)o, hit, (nuvec_s *)loc, out);
        AISysGetCharacterPathPos(WORLD->aisys, o, (AIPACKET_s *)&o->u290, 0xff,
                                 1);
        return 1;
      }
    }
  } else {
    char *s = ((char *)o->p4);
    if ((*(u32 *)((char *)((*(char **)((char *)(s) + (0x15c)))) +
                  ((*(u8 *)((char *)(s) + (0x160))) * 4))) &
        (*(u32 *)((char *)(s) + (0x1fc))) & 0x1000000) {
      char *g = ((char *)go->p4);
      tp = (u32 *)((*(u8 *)((char *)((*(char **)((char *)(g) + (0x15c)))) +
                            (((*(u8 *)((char *)(g) + (0x160))) == 0) + 0x10))) *
                       0x5c +
                   4 +
                   (*(char **)((char *)((*(char **)((char *)(g) + (0x158)))) +
                               (0x7c))));
      {
        o->ai_owner->position = *(nuvec_s *)(tp);
        GameObject_s *t = o->ai_owner;
        o->v98 = t->position;
        o->collision_position = t->position;
        plr_lastpos = o->collision_position;
        o->start_position = o->collision_position;
        o->velocity = v000;
        if (o->u15d0 != 0) {
          if (FUN_005e22c0((struct Ai445Obj *)o, 2) == 0)
            o->u15d0 = 0;
        }
        if (o->u15d0 == 0)
          (*(void **)&o->u15d0) = FUN_005e2220(
              ((AIPATHCNXHELPERSYS_s *)WORLD->ai_path_cnx_helper_sys),
              (struct Ai445Obj *)o, (*(i32 *)&o->path_info.connection),
              o->path_direction, 2, 0);
        if (o->u15d0 != 0)
          GameObjectSetCanUse(go,
                              (*(void **)((char *)(*(char **)&o->u15d0) +
                                          (4 + (o->path_direction == 0) * 4))),
                              6, 0, 1.0f);
        loc[0] = (*(u32 *)&o->collision_position.x);
        loc[1] = (*(u32 *)&o->collision_position.y);
        loc[2] = (*(u32 *)&o->collision_position.z);
        hit = Ledge_AttachPoint(go, WORLD, (f32 *)loc, 0, 0, &out, 0, 0, 0);
        if (hit != 0)
          Ledge_AttachTo((struct Unk5e1230Obj *)o, hit, (nuvec_s *)loc, out);
        AISysGetCharacterPathPos(WORLD->aisys, o, (AIPACKET_s *)&o->u290, 0xff,
                                 1);
        return 1;
      }
    }
  }
  return 0;
}

struct AIPATH_s;
struct AIPATHNODE_s;
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
void AIPathNodeUpdatePos(AISYS_s *context, AIPATH_s *path, AIPATHNODE_s *node);
extern "C" struct TERRAIN_SET *CurTerr;
struct Flags00411d90 { // GameObject +0x140c
  u32 low : 16;
  u32 jump_pending : 1;
  u32 high : 15;
};

// from saga-pc legogame/batman_gameai.cpp (Batman_MidSpecialMove_Default)
static i32 FUN_00411d90(void *system, AIPACKET_s *packet, void **object) {
  GameObject_s *go = (GameObject_s *)*object;
  u32 capabilities = packet->path_info.connection
                         ->traversal_flags[packet->path_info.direction] &
                     packet->capabilities;
  AIPATHNODE_s *destination =
      &packet->path_info.path
           ->nodes[packet->path_info.connection
                       ->node_indices[packet->path_info.direction == 0]];
  AIPATHNODE_s *source =
      &packet->path_info.path
           ->nodes[packet->path_info.connection
                       ->node_indices[packet->path_info.direction]];
  nuvec_s *look = (nuvec_s *)((char *)go + 0x15dc);
  NuVecSub(look, &destination->position, &source->position);
  NuVecNorm(look, look);
  NuVecAdd(look, look, &destination->position);
  packet->movement_look_target = look;
  if (capabilities & 0x1000000) {
    if (go->u15d0 != 0) {
      if (FUN_005e22c0((struct Ai445Obj *)go, 2) == 0)
        go->u15d0 = 0;
    }
    if (go->u15d0 == 0)
      (*(void **)&go->u15d0) = FUN_005e2220(
          ((AIPATHCNXHELPERSYS_s *)WORLD->ai_path_cnx_helper_sys),
          (struct Ai445Obj *)go, (*(i32 *)&go->path_info.connection),
          go->path_direction, 2, 0);
    if ((*(char **)&go->u15d0) != 0)
      GameObjectSetCanUse(
          go,
          (*(void **)((char *)(*(char **)&go->u15d0) +
                      (4 + (packet->path_info.direction == 0) * 4))),
          6, 0, 1.0f);
    else
      GameObjectSetCanUse(go, 0, 6, 0, 1.0f);
    if (go->character_context == g_unk0096048c) {
      UnkAIReset((UnkAIResetView *)go);
      return 0;
    }
  } else {
    i8 context = go->character_context;
    if (context != 0x5b && context != 0x55)
      GameObjectSetCanUse(go, 0, 6, 0, 1.0f);
    else
      (*(u32 *)((char *)((char *)go->p112c) + (8))) |= g_unk0095f728;
  }
  AIPATHNODE_s *node = (*(AIPATHNODE_s **)&go->path_target);
  i32 skip_inside;
  if (node->has_special != 0 && (node->runtime_flags & 2) != 0) {
    AIPATH_s *path = go->path;
    skip_inside = 1;
    if (path != 0) {
      i32 index = node - path->nodes;
      if ((path->updated_node_bits[index / 8] & (1 << (index % 8))) == 0)
        AIPathNodeUpdatePos((AISYS_s *)system, path, node);
    }
    if (go->ground_flags != 0 && go->supporting_platform_id != -1 &&
        CurTerr != 0 &&
        NuSpecialGetInstanceix(
            &(*(AIPATHNODE_s **)&go->path_target)->special_handle) ==
            (*(i16 *)((char *)((*(char **)((char *)(CurTerr) + (0x68)))) +
                      (go->supporting_platform_id * 0x6c + 0x4a))))
      skip_inside = 0;
  } else {
    skip_inside = 0;
  }
  if ((*(f32 *)((char *)(object) + (0x1d8))) > 2.0f ||
      (skip_inside == 0 &&
       go->s3b4 == (*(AIPATHNODE_s **)&go->path_target) - go->path->nodes &&
       (capabilities & 0x1000000) == 0 &&
       (go->ground_flags != 0 || go->velocity.y < 0.0f))) {
    UnkAIReset((UnkAIResetView *)go);
  } else if (go->character_context != 0 &&
             (go->position.y <
                  (*(AIPATHNODE_s **)&go->path_target)->min_height ||
              (packet->path_info.connection
                   ->traversal_flags[packet->path_info.direction] &
               0x80000000) != 0)) {
    UnkAIReset((UnkAIResetView *)go);
  }
  if ((*(char **)&go->path_target) == 0)
    return 0;
  if ((capabilities & 0x40) == 0) {
    if ((*(Flags00411d90 *)&go->flags140c).jump_pending &&
        go->velocity.y < 0.0f) {
      (*(u32 *)((char *)((char *)go->p112c) + (8))) |= g_unk0095f728;
      (*(Flags00411d90 *)&go->flags140c).jump_pending = 0;
    }
    if ((capabilities & 4) != 0)
      (*(u32 *)((char *)((char *)go->p112c) + (4))) |= g_unk0095f728;
  }
  go->movement_destination = (*(AIPATHNODE_s **)&go->path_target)->position;
  go->movement_stopping_distance = 0.0f;
  (*(u16 *)((char *)(object) + (0x25e))) |= 0x4000;
  return 1;
}
int FUN_005e5a20(GameObject_s *o);
int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
extern f32 ai_moveradius;
extern f32 jump_stuck_time;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern GameObject_s *player;

enum {
  AIJUMP_NONE,
  AIJUMP_APPROACH,
  AIJUMP_BACK_UP,
  AIJUMP_RUN_UP,
  AIJUMP_TAKE_OFF,
  AIJUMP_JUMP
};

// from saga-pc legogame/batman_gameai.cpp (Batman_PrepareJump)
i32 FUN_004121f0(void *self, void *p2, void *p3) {
  AIPACKET_s *packet = (AIPACKET_s *)self;
  i32 index;
  GameObject_s *owner;
  u32 flags;
  i32 destination_index = 0;
  AIPATHNODE_s *source = 0;
  AIPATHNODE_s *destination = 0;
  nuvec_s offset;
  AIPATHCNX_s *connection;
  f32 distance;
  f32 radius;
  i32 ready = 0;
  f32 jump_distance;
  GameObject_s *other;

  owner = (GameObject_s *)(*(char **)((char *)(p2) + (0)));
  flags = packet->path_info.connection
              ->traversal_flags[packet->path_info.direction] &
          packet->capabilities;
  if (packet->path_info.flags & 1) {
    source = &packet->path_info.path
                  ->nodes[packet->path_info.connection
                              ->node_indices[packet->path_info.direction]];
    destination_index = packet->path_info.connection
                            ->node_indices[packet->path_info.direction == 0];
    destination = &packet->path_info.path->nodes[destination_index];
    if ((flags & 0x1000000) == 0 && owner->character_context != g_unk0096048c) {
      distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x5c),
                                &destination->position, &offset);
      if (!(distance < destination->radius_squared)) {
        if ((packet->path_info.connection
                 ->traversal_flags[packet->path_info.direction] &
             0x200) == 0 &&
            packet->inside_path_node != destination_index &&
            (packet->path_info.path
                 ->previous_inside_node_bits[destination_index / 8] &
             (1 << (destination_index % 8))) != 0) {
          if (FUN_0044c150(owner, destination, 0, 0) != 0)
            return 1;
          packet->path_update_flag = AIJUMP_APPROACH;
        } else if (packet->path_update_flag == AIJUMP_NONE) {
          distance = packet->path_info.distance *
                     packet->path_info.connection->horizontal_distance;
          packet->path_update_flag = AIJUMP_APPROACH;
          if (packet->path_info.direction != 0) {
            if (distance < source->radius)
              packet->path_update_flag = AIJUMP_NONE;
          } else if (distance >
                     packet->path_info.connection->horizontal_distance -
                         destination->radius) {
            packet->path_update_flag = AIJUMP_NONE;
          }
        }
      } else {
        packet->path_update_flag = AIJUMP_NONE;
      }
    } else {
      if (owner->character_context == g_unk0096048c) {
        nuvec_s pos;
        pos.x = owner->position.x;
        pos.y = owner->external_force.y;
        pos.z = owner->position.z;
        if (BugPitPosInCylinder(&pos, (BugPitCyl *)destination) != 0)
          return 0;
      }
      if (packet->path_update_flag == AIJUMP_NONE)
        packet->path_update_flag = AIJUMP_APPROACH;
    }
  } else {
    packet->path_update_flag = AIJUMP_NONE;
  }
  if (packet->path_update_flag != AIJUMP_NONE) {
    offset.x = destination->position.x - source->position.x;
    offset.y = 0.0f;
    offset.z = destination->position.z - source->position.z;
    radius = source->radius;
    if (radius < 0.0f)
      radius = 0.0f;
    NuVecScale(&offset, &offset,
               radius / packet->path_info.connection->horizontal_distance);
    NuVecAdd(&packet->movement_destination, &source->position, &offset);
    distance = NuVecXZDistSqr((nuvec_s *)((char *)p2 + 0x5c),
                              &packet->movement_destination, &offset);
    if (p3 != 0 &&
        (distance < ai_moveradius * ai_moveradius ||
         owner->respawn_timer > jump_stuck_time || (flags & 0x1000000) != 0 ||
         owner->character_context == g_unk0096048c ||
         owner->character_context == 0x44)) {
      ready = 1;
      packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
    }
    packet->movement_stopping_distance = 0.0f;
    if (flags & 4)
      jump_distance = BatmanJumpDistance[2];
    else if (flags & 2)
      jump_distance = BatmanJumpDistance[1];
    else if (flags & 0x20)
      jump_distance = BatmanJumpDistance[1];
    else
      jump_distance = BatmanJumpDistance[0];
    if (packet->path_info.connection
            ->traversal_flags[packet->path_info.direction] &
        0x800) {
      packet->flags |= 0x800000;
      packet->path_update_flag = AIJUMP_APPROACH;
    }
    switch (packet->path_update_flag) {
    case AIJUMP_APPROACH:
      if (ready != 0) {
        u32 traversal = packet->path_info.connection
                            ->traversal_flags[packet->path_info.direction];
        if ((traversal & 0x200) == 0 &&
            packet->inside_path_node != destination_index &&
            (packet->path_info.path
                 ->previous_inside_node_bits[destination_index / 8] &
             (1 << (destination_index % 8))) != 0) {
          if (FUN_0044c150(owner, destination, 0, 0) != 0)
            return 1;
        } else if ((traversal & 0x800) == 0) {
          if ((traversal & 0x400) != 0 ||
              ((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
              NuSpecialCompare(&source->special_handle,
                               &destination->special_handle) != 0)
            packet->path_update_flag = AIJUMP_TAKE_OFF;
          else
            packet->path_update_flag = AIJUMP_BACK_UP;
        }
      }
      break;
    case AIJUMP_BACK_UP:
      if (packet->path_info.connection
              ->traversal_flags[packet->path_info.direction] &
          0x400) {
        packet->path_update_flag = AIJUMP_TAKE_OFF;
      } else {
        distance = NuVecDist((nuvec_s *)((char *)p2 + 0x5c),
                             &destination->position, &offset);
        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
            distance - destination->radius > jump_distance) {
          packet->path_update_flag = AIJUMP_RUN_UP;
          if ((destination->runtime_flags & 2) == 0)
            (*(f32 *)((char *)((char *)owner) + (0x13e8))) = distance;
          else
            (*(f32 *)((char *)((char *)owner) + (0x13e8))) = 0.0f;
        }
      }
      break;
    case AIJUMP_RUN_UP:
      if (packet->path_info.connection
              ->traversal_flags[packet->path_info.direction] &
          0x400) {
        packet->path_update_flag = AIJUMP_TAKE_OFF;
      } else {
        distance = NuVecDist((nuvec_s *)((char *)p2 + 0x5c),
                             &destination->position, &offset);
        if (((destination->runtime_flags | source->runtime_flags) & 2) == 0 ||
            distance - destination->radius < jump_distance) {
          if (((destination->runtime_flags | source->runtime_flags) & 2) == 0)
            (*(f32 *)((char *)((char *)owner) + (0x13e8))) = 0.0f;
          if (distance > (*(f32 *)((char *)((char *)owner) + (0x13e8)))) {
            packet->path_update_flag = AIJUMP_TAKE_OFF;
            (*(f32 *)((char *)((char *)owner) + (0x13e8))) = 0.0f;
          } else {
            (*(f32 *)((char *)((char *)owner) + (0x13e8))) = distance;
          }
        }
      }
      break;
    case AIJUMP_TAKE_OFF:
      if (packet->path_info.connection
              ->traversal_flags[packet->path_info.direction] &
          0x26) {
        if (owner->jump_reentry_timer <= 0.0f) {
          packet->path_update_flag = AIJUMP_JUMP;
          (*(Flags00411d90 *)&owner->flags140c).jump_pending = 1;
        }
        break;
      }
      packet->path_update_flag = AIJUMP_JUMP;
      (*(Flags00411d90 *)&owner->flags140c).jump_pending = 0;
    case AIJUMP_JUMP:
      if (FUN_0044c150(owner, destination, 0, 0) != 0)
        return 1;
      connection = packet->path_info.connection;
      if ((connection->traversal_flags[packet->path_info.direction] & 0x200) ==
          0) {
        other = Obj;
        for (index = 0; index < HIGHGAMEOBJECT; ++index, other++) {
          if ((other->flags1fc & 1) == 0 || other == owner ||
              (other->flags1fc & 0x1000) == 0 || other->b257 != 0)
            continue;
          if (other != player && other->path_connection == connection &&
              (*(void **)&other->path_target) == 0 &&
              other->path_update_flag < packet->path_update_flag)
            continue;
          if (owner->collision_min.y >
              destination->position.y + 0.5 * ai_moveradius) {
            if (other->collision_min.y >
                destination->position.y + 0.5 * ai_moveradius)
              continue;
          } else if (destination->position.y - 0.5 * ai_moveradius >
                         owner->collision_min.y &&
                     destination->position.y - 0.5 * ai_moveradius >
                         other->collision_min.y) {
            continue;
          }
          radius =
              other->mover_height + other->mover_height + packet->mover_height;
          offset.x = other->position.x - destination->position.x;
          if (!(offset.x < radius && offset.x > -radius))
            continue;
          offset.z = other->position.z - destination->position.z;
          if (!(offset.z < radius && offset.x > -radius) ||
              !(other->collision_max.y >= destination->position.y) ||
              !(other->collision_min.y <=
                destination->position.y + owner->scaled_height))
            continue;
          distance = offset.x * offset.x + offset.z * offset.z;
          if (!(distance < radius * radius))
            continue;
          packet->path_update_flag = AIJUMP_APPROACH;
          (*(u16 *)((char *)(p2) + (0x25e))) |= 0x2000;
          return 1;
        }
      }
      UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 1);
      (*(u32 *)((char *)((char *)owner->p112c) + (8))) |= g_unk0095f728;
      break;
    }
    (*(u16 *)((char *)(p2) + (0x25e))) |= 0x2000;
    return 1;
  }
  return 0;
}

// from saga-pc legogame/hub.cpp (Indy_PrepareWhipSwing)
static i32 FUN_00412be0(AIPACKET_s *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  if (owner->f15d4 <= 0.0f) {
    AIPATHNODE_s *destination =
        &packet->path_info.path
             ->nodes[packet->path_info.connection
                         ->node_indices[packet->path_info.direction == 0]];
    if (((u8)owner->character_context) == 0xf) {
      packet->movement_destination = destination->position;
      packet->movement_stopping_distance = 0.0f;
      UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 2);
      object->collision_priority |= 0x2000;
      return 1;
    }
    if (FUN_0044c150(owner, destination, 0, 0) != 0)
      return 1;
    packet->movement_destination =
        packet->path_info.path
            ->nodes[packet->path_info.connection
                        ->node_indices[packet->path_info.direction]]
            .position;
    packet->movement_stopping_distance = 0.0f;
    (*(u32 *)((char *)((char *)owner->p112c) + (4))) |= g_unk0095f730;
    (*(u32 *)((char *)((char *)owner->p112c) + (8))) |= g_unk0095f730;
    GameObjectSetCanUse(owner, 0, 3, 1, 0.0f);
    object->collision_priority |= 0x2000;
    return 1;
  } else {
    packet->movement_destination = object->position;
    packet->movement_stopping_distance = 0.0f;
    object->collision_priority |= 0x2000;
    return 1;
  }
}

static i32 FUN_00412da0(AISYS_s *system, AIPACKET_s *packet,
                        GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  if (((u8)owner->character_context) == 0xf) {
    char *node = (*(char **)&owner->path_target);
    owner->movement_destination = *(nuvec_s *)(node + 4);
    owner->movement_stopping_distance = 0.0f;
    object->collision_priority |= 0x4000;
    return 1;
  }
  owner->f15d4 = 1.0f;
  u32 flags = owner->capabilities;
  owner->b15cb = 1;
  owner->capabilities = flags & ~0x10;
  AISysGetCharacterPathPos(system, owner, (AIPACKET_s *)&owner->u290, 0xff, 1);
  owner->capabilities = flags;
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

// from saga-pc legogame/hub.cpp (Indy_PrepareBigJump)
static i32 FUN_00412e60(AIPACKET_s *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  AIPATHNODE_s *destination =
      &packet->path_info.path
           ->nodes[packet->path_info.connection
                       ->node_indices[packet->path_info.direction == 0]];
  if ((packet->path_info.connection
           ->traversal_flags[packet->path_info.direction] &
       0x800) != 0) {
    packet->movement_destination =
        packet->path_info.path
            ->nodes[packet->path_info.connection
                        ->node_indices[packet->path_info.direction]]
            .position;
    packet->flags |= 0x800000;
    packet->movement_stopping_distance = 0.0f;
    object->collision_priority |= 0x2000;
    return 1;
  }
  if (FUN_0044c150(owner, destination, 0, 0) != 0)
    return 1;
  StartBigJump(owner, &destination->position, 0, 0.5f, 1.0f, 0, 0);
  UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 3);
  return 0;
}

// from saga-pc legogame/starwars_gameai.cpp (StarWars_MidSpecialMove_BigJump)
static i32 FUN_00412f80(void *system, void *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  if (owner->character_context == 0x1f) {
    owner->launch_origin = ((AIPATHNODE_s *)owner->path_target)->position;
    object->collision_priority |= 0x4000;
    return 1;
  }
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

// from saga-pc legogame/batman_gameai.cpp (Batman_PrepareGlide)
static i32 FUN_00412fe0(AIPACKET_s *packet, GameObject_s *object) {
  AIPATHNODE_s *destination =
      &packet->path_info.path
           ->nodes[packet->path_info.connection
                       ->node_indices[packet->path_info.direction == 0]];
  GameObject_s *owner = object->objptr;
  if (FUN_0044c150(owner, destination, 1, 0) != 0)
    return 1;
  if (owner->character_context != 0x44 && owner->f15d4 <= 0.0f) {
    UnkAISet((UnkAIResetView *)owner, (u32)destination, 0, 4);
    object->collision_priority |= 0x2000;
    return 1;
  }
  return 0;
}

// from saga-pc legogame/batman_gameai.cpp (Batman_MidSpecialMove_Glide)
static i32 FUN_00413080(void *system, void *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  owner->movement_destination =
      (*(nuvec_s *)((char *)(*(char **)&owner->path_target) + (4)));
  owner->movement_stopping_distance = 0.0f;
  object->collision_priority |= 0x4000;
  owner->flags1414 |= 0x20000;
  if (owner->b15cb == 0) {
    if (owner->character_context == 0) {
      owner->b15cb = 1;
    } else {
      (*(u32 *)((char *)((char *)owner->p112c) + (8))) |= g_unk0095f728;
      return 1;
    }
  }
  if (((u8)owner->character_context) == 0x44 ||
      (owner->character_context != 0 &&
       (owner->ground_flags != 0 ||
        owner->position.y <
            (*(f32 *)((char *)(*(char **)&owner->path_target) + (0x18)))))) {
    UnkAIReset((UnkAIResetView *)owner);
    return 0;
  }
  return 1;
}
typedef struct climb_system_s CLIMB_SYSTEM;
CLIMB_SLOT *FindClimbObject(CLIMB_SYSTEM *system, AIPATHCNX_s *connection);

// from saga-pc legogame/hub.cpp (Indy_PrepareClimb)
static i32 FUN_00413160(AIPACKET_s *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  CLIMB_SLOT *slot = (*(CLIMB_SLOT **)&owner->u15f8);
  if (slot == 0 || slot->connection != packet->path_info.connection) {
    (*(CLIMB_SLOT **)&owner->u15f8) =
        FindClimbObject((*(CLIMB_SYSTEM **)((char *)(WORLD) + (0x478c))),
                        packet->path_info.connection);
  }
  if ((*(CLIMB_SLOT **)&owner->u15f8) != 0) {
    AIPATHNODE_s *destination =
        &packet->path_info.path
             ->nodes[packet->path_info.connection
                         ->node_indices[packet->path_info.direction == 0]];
    AIPATHNODE_s *source =
        &packet->path_info.path
             ->nodes[packet->path_info.connection
                         ->node_indices[packet->path_info.direction]];
    if ((packet->path_info.connection
             ->traversal_flags[packet->path_info.direction] &
         0x200000) == 0) {
      if (FUN_0044c150(owner, destination, 0, 0) != 0)
        return 1;
    }
    if ((packet->path_info.connection
             ->traversal_flags[packet->path_info.direction] &
         0x200000) != 0) {
      GameObjectSetCanUse(owner, 0, 0xb, 0, 5.0f);
      if (((u8)owner->character_context) != 0x43) {
        packet->movement_destination.x =
            (*(CLIMB_SLOT **)&owner->u15f8)->impact_x -
            (*(CLIMB_SLOT **)&owner->u15f8)->normal.x;
        packet->movement_destination.y = owner->position.y;
        packet->movement_destination.z =
            (*(CLIMB_SLOT **)&owner->u15f8)->impact_z -
            (*(CLIMB_SLOT **)&owner->u15f8)->normal.z;
        owner->movement_stopping_distance = 0.0f;
        return 1;
      }
    } else {
      if (destination->position.y > source->position.y) {
        UnkAISet((UnkAIResetView *)owner, (u32)destination, (u32)source, 5);
      } else {
        if (owner->ground_flags != 0 && owner->position.y < source->min_height)
          return 0;
        UnkAISet((UnkAIResetView *)owner, (u32)destination, (u32)source, 6);
      }
    }
  }
  return 1;
}

#define STOP00413470(packet, p2)                                               \
  {                                                                            \
    (packet)->movement_stopping_distance = 0.0f;                               \
    (*(u16 *)((char *)(p2) + (0x25e))) |= 0x2000;                              \
    return 1;                                                                  \
  }

static i32 FUN_00413330(void *system, AIPACKET_s *packet,
                        GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  if (owner->character_context == 0x1f && owner->context_phase == 1) {
    owner->launch_origin = ((AIPATHNODE_s *)owner->path_target)->position;
    owner->launch_origin.y =
        owner->launch_origin.y - (owner->upper_position.y - owner->position.y);
    object->collision_priority |= 0x4000;
    return 1;
  }
  GameObjectSetCanUse(
      owner,
      (*(void **)((char *)(*(char **)&owner->u15d0) +
                  (4 + (packet->path_info.direction == 0) * 4))),
      6, 0, 1.0f);
  UnkAIReset((UnkAIResetView *)owner);
  nuvec_s pos = owner->collision_position;
  i32 angle;
  i32 hit = Ledge_AttachPoint(owner, WORLD, &pos.x, 0, 0, &angle, 0, 0, 0);
  if (hit != 0)
    Ledge_AttachTo((struct Unk5e1230Obj *)owner, hit, &pos, angle);
  return 0;
}

static i32 FUN_00413470(AIPACKET_s *packet, void *p2, void *p3) {
  GameObject_s *go = (GameObject_s *)(*(char **)((char *)(p2) + (0)));
  nuvec_s pos;
  if (go->f15d4 <= g_unk00935990) {
    AIPATHCNX_s *connection = packet->path_info.connection;
    u8 dir = packet->path_info.direction;
    AIPATHNODE_s *source =
        &packet->path_info.path->nodes[connection->node_indices[dir]];
    AIPATHNODE_s *destination =
        &packet->path_info.path->nodes[connection->node_indices[dir == 0]];
    if (connection->traversal_flags[dir] & 0x800) {
      packet->movement_destination = source->position;
      packet->flags |= 0x800000;
      STOP00413470(packet, p2);
    }
    if (FUN_0044c150(go, destination, 0, FUN_00411890))
      return 1;
    if (go->u15d0 != 0) {
      if (FUN_005e22c0((struct Ai445Obj *)go, 2) == 0)
        go->u15d0 = 0;
    }
    if (go->u15d0 == 0)
      (*(void **)&go->u15d0) = FUN_005e2220(
          ((AIPATHCNXHELPERSYS_s *)WORLD->ai_path_cnx_helper_sys),
          (struct Ai445Obj *)go, (*(i32 *)&go->path_info.connection),
          go->path_direction, 2, 0);
    if (go->u15d0 != 0) {
      void *other = (*(void **)((char *)(*(char **)&go->u15d0) +
                                (4 + (packet->path_info.direction == 0) * 4)));
      if (go->character_context == g_unk0096048c &&
          (other == go->context_object || other == 0)) {
        pos.x = go->position.x;
        pos.y = go->external_force.y;
        pos.z = go->position.z;
        if (BugPitPosInCylinder(&pos, (BugPitCyl *)destination) != 0)
          return 0;
      }
      pos = destination->position;
      pos.y = pos.y - (go->upper_position.y - go->position.y);
      StartBigJump(go, &pos, 0, g_unk00935980, 1.0f, 0, 0);
      if (go->character_context == 0x1f) {
        if (other != 0) {
          go->movement_angle = go->facing_angle = go->movement_facing_angle =
              (*(i16 *)((char *)(other) + (0x44))) + (i16)0x8000;
        }
        UnkAISet((UnkAIResetView *)go, (u32)destination, 0, 9);
        f32 d = g_unk0093598c != 0
                    ? NuVecDist(&source->position, &pos, 0)
                    : NuVecDist(&go->collision_position, &pos, 0);
        if (g_unk00935984 > 0.0f) {
          d = NuFdiv(d, g_unk00935984 * go->p54->game_character->run_speed);
          go->context_duration = d;
          if (go->context_duration < g_unk00935988)
            go->context_duration = g_unk00935988;
        }
      }
    } else {
      return FUN_004121f0(packet, p2, p3);
    }
  }
  packet->movement_destination = *(nuvec_s *)((char *)p2 + 0x5c);
  STOP00413470(packet, p2);
}

static i32 FUN_00413830(AIPACKET_s *packet, void *p2, void *p3) {
  GameObject_s *go = (GameObject_s *)(*(char **)((char *)(p2) + (0)));
  u32 flags = packet->path_info.connection
                  ->traversal_flags[packet->path_info.direction];
  if (flags & 0x27) {
    if (packet->capabilities & flags & 0x27) {
      if (g_unk00935994 != 0)
        return FUN_00413470(packet, p2, p3);
      return FUN_004121f0(packet, p2, p3);
    }
    return 1;
  }
  GameObjectSetCanUse(go, 0, 6, 0, 1.0f);
  AIPATHNODE_s *destination =
      &packet->path_info.path
           ->nodes[packet->path_info.connection
                       ->node_indices[packet->path_info.direction == 0]];
  return FUN_0044c150(go, destination, 0, FUN_00411890) != 0;
}

static i32 FUN_00413910(void *system, AIPACKET_s *packet,
                        GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  char *zip = (*(char **)&owner->u15f8);
  if (zip != 0 && (*(AIPATHCNX_s **)((char *)(zip) + (0x14))) ==
                      packet->path_info.connection) {
    char *node = (*(char **)&owner->path_target);
    if (owner->upper_position.y > (*(f32 *)((char *)(node) + (0x20)))) {
      (*(u32 *)((char *)((char *)owner->p112c) + (8))) |= g_unk0095f728;
      UnkAISet((UnkAIResetView *)owner, owner->path_target, 0, 0);
      return 1;
    }
    if (((u8)owner->character_context) == 0x43) {
      packet->movement_destination.x =
          (*(f32 *)((char *)(zip) + (0xc))) - (*(f32 *)((char *)(zip) + (0)));
      packet->movement_destination.y = owner->position.y;
      char *zip2 = (*(char **)&owner->u15f8);
      packet->movement_destination.z = (*(f32 *)((char *)(zip2) + (0x10))) -
                                       (*(f32 *)((char *)(zip2) + (8)));
      owner->movement_stopping_distance = 0.0f;
      return 1;
    }
    owner->movement_destination.x = (*(f32 *)((char *)(zip) + (0xc)));
    owner->movement_destination.y = (*(f32 *)((char *)(node) + (8)));
    owner->movement_destination.z = (*(f32 *)((char *)(zip) + (0x10)));
    owner->movement_stopping_distance = 0.0f;
    return 1;
  }
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

static i32 FUN_00413a30(void *system, AIPACKET_s *packet,
                        GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  char *zip = (*(char **)&owner->u15f8);
  if (zip != 0 && (*(AIPATHCNX_s **)((char *)(zip) + (0x14))) ==
                      packet->path_info.connection) {
    if (((u8)owner->character_context) == 0x43) {
      packet->movement_destination.x =
          (*(f32 *)((char *)(zip) + (0xc))) + (*(f32 *)((char *)(zip) + (0)));
      packet->movement_destination.y = owner->position.y;
      char *zip2 = (*(char **)&owner->u15f8);
      packet->movement_destination.z = (*(f32 *)((char *)(zip2) + (0x10))) +
                                       (*(f32 *)((char *)(zip2) + (8)));
      packet->movement_stopping_distance = 0.0f;
      return 1;
    }
    u8 b = ((u8)owner->ground_flags);
    if (b != 0 &&
        owner->position.y <
            (*(f32 *)((char *)((*(char **)((char *)(owner) + (0x15d8)))) +
                      (0x18))))
      goto reset;
    if (owner->ground_flags != 0) {
      owner->movement_destination =
          *(nuvec_s *)((*(char **)&owner->path_target) + 4);
      owner->movement_stopping_distance = 0.0f;
      return 1;
    }
    char *node = (*(char **)&owner->path_target);
    owner->movement_destination.x = (*(f32 *)((char *)(zip) + (0xc)));
    owner->movement_destination.y = (*(f32 *)((char *)(node) + (8)));
    owner->movement_destination.z = (*(f32 *)((char *)(zip) + (0x10)));
    owner->movement_stopping_distance = 0.0f;
    return 1;
  }
reset:
  UnkAIReset((UnkAIResetView *)owner);
  return 0;
}

static i32 Unk_00413b70(void) { return 0; }

// from saga-pc legogame/batman_gameai.cpp (Batman_PrepareGrapple)
static i32 FUN_00413b80(AIPACKET_s *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  AIPATHNODE_s *source =
      &packet->path_info.path
           ->nodes[packet->path_info.connection
                       ->node_indices[packet->path_info.direction]];
  AIPATHNODE_s *destination =
      &packet->path_info.path
           ->nodes[packet->path_info.connection
                       ->node_indices[packet->path_info.direction == 0]];
  if (FUN_0044c150(owner, destination, 0, 0) == 0) {
    object->collision_priority |= 0x2000;
    if (((u8)owner->character_context) != 0x46 &&
        ((u8)owner->character_context) != 0x6b &&
        ((u8)owner->character_context) != 0x6c) {
      packet->movement_destination = source->position;
      packet->movement_stopping_distance = 0.0f;
      if (owner->f15d4 <= 0.0f) {
        GameObjectSetCanUse(owner, 0, 1, 0x32, 0.0f);
        (*(u32 *)((char *)((char *)owner->p112c) + (4))) |= g_unk0095f730;
        (*(u32 *)((char *)((char *)owner->p112c) + (8))) |= g_unk0095f730;
      }
      return 0;
    }
    GameObjectSetCanUse(owner, owner->context_object, 1, 0x32, 0.0f);
    UnkAISet((UnkAIResetView *)owner, (u32)destination, (u32)source, 8);
    owner->f15d4 = 1.0f;
    return 1;
  } else {
    return 1;
  }
}

static i32 FUN_00413cf0(void *self, void *unused, void *p3) {
  GameObject_s *go = (GameObject_s *)(*(char **)((char *)(p3) + (0)));
  AIPATHNODE_s *n =
      &go->path
           ->nodes[go->path_connection->node_indices[go->path_direction == 0]];
  i8 t = go->character_context;
  char *tg;
  char *p;
  char *c;
  f32 d1, d2;
  if (t == 0x46 || t == 0x6b || t == 0x6c) {
    GameObjectSetCanUse(go, go->context_object, 1, 0x32, 0.0f);
    if (NuSpecialExistsFn(
            (nuhspecial_s *)(((char *)go->context_object) + 0x17c)) != 0) {
      p = (*(char **)((char *)((char *)go) + (0x15d8)));
      c = (char *)go + 0x80;
      if (NuFabs((*(f32 *)((char *)(p) + (8))) - n->position.y) >
          (*(f32 *)((char *)(p) + (0x14))) + n->radius_squared) {
        d1 = NuVecDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
        d2 = NuVecDistSqr((nuvec_s *)c, &n->position, 0);
      } else {
        d1 = NuVecXZDistSqr((nuvec_s *)c, (nuvec_s *)(p + 4), 0);
        d2 = NuVecXZDistSqr((nuvec_s *)c, &n->position, 0);
      }
      if (d1 > (*(f32 *)((char *)(*(char **)((char *)((char *)go) + (0x15d8))) +
                         (0x14))) +
                   0.5 &&
          d2 > n->radius_squared + 0.5) {
        go->b15cb = 1;
        (*(u32 *)((char *)((char *)go->p112c) + (4))) |= g_unk0095f730;
        go->movement_destination = go->position;
        go->movement_stopping_distance = 0.0f;
        return 1;
      }
      if (go->b15cb == 0) {
        if (go->f15d4 < 0.0f) {
          UnkAIReset((UnkAIResetView *)go);
          return 0;
        }
        (*(u32 *)((char *)((char *)go->p112c) + (4))) |= g_unk0095f730;
        go->movement_destination = go->position;
        go->movement_stopping_distance = 0.0f;
        return 1;
      } else {
        go->movement_destination =
            (*(nuvec_s *)((char *)(*(char **)&go->path_target) + (4)));
        go->movement_stopping_distance = 0.0f;
        (*(u32 *)((char *)((char *)go->p112c) + (8))) |= g_unk0095f728;
        UnkAISet((UnkAIResetView *)go, go->path_target, 0, 0);
        go->b15cb = 0;
        return 1;
      }
    } else {
      tg = (*(char **)&go->path_target);
      if ((*(f32 *)((char *)(tg) + (8))) >
          (*(f32 *)((char *)(*(char **)((char *)((char *)go) + (0x15d8))) +
                    (8)))) {
        if (FUN_005adb00((TechnoView_005adb00 *)go) != 0) {
          go->movement_destination =
              (*(nuvec_s *)((char *)(*(char **)&go->path_target) + (4)));
          go->movement_stopping_distance = 0.0f;
          (*(u32 *)((char *)((char *)go->p112c) + (8))) |= g_unk0095f728;
          UnkAISet((UnkAIResetView *)go, go->path_target, 0, 0);
          return 1;
        } else {
          go->ai_frame_event = 1;
          go->movement_destination = go->position;
          go->movement_stopping_distance = 0.0f;
          return 1;
        }
      } else if ((go->flags1310 & 0x400) != 0) {
        go->movement_destination =
            (*(nuvec_s *)((char *)(*(char **)&go->path_target) + (4)));
        go->movement_stopping_distance = 0.0f;
        (*(u32 *)((char *)((char *)go->p112c) + (8))) |= g_unk0095f728;
        UnkAISet((UnkAIResetView *)go, go->path_target, 0, 0);
        return 1;
      } else {
        go->ai_frame_event = 2;
        go->movement_destination = go->position;
        go->movement_stopping_distance = 0.0f;
        return 1;
      }
    }
  }
  UnkAIReset((UnkAIResetView *)go);
  return 0;
}

// from saga-pc legogame/starwars_gameai.cpp
// (StarWars_MidSpecialMove_StartJump)
static i32 FUN_004140a0(void *system, void *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  if (owner->character_context == 0) {
    UnkAISet((UnkAIResetView *)owner, owner->path_target, 0, 0);
    owner->movement_destination =
        (*(nuvec_s *)((char *)(*(char **)&owner->path_target) + (4)));
    owner->movement_stopping_distance = 0.0f;
  } else {
    (*(u32 *)((char *)((char *)owner->p112c) + (8))) |= g_unk0095f728;
    object->collision_priority |= 0x4000;
  }
  return 1;
}

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareObstacle)
static i32 FUN_00414140(AIPACKET_s *packet, GameObject_s *object) {
  i32 far_index;
  if (packet->path_info.distance > 0.5f) {
    far_index = 0;
  } else {
    far_index = 1;
  }
  AIPATHNODE_s *near_node =
      &packet->path_info.path
           ->nodes[packet->path_info.connection->node_indices[far_index == 0]];
  AIPATHNODE_s *far_node =
      &packet->path_info.path
           ->nodes[packet->path_info.connection->node_indices[far_index]];
  nuvec_s offset;
  offset.x = far_node->position.x - near_node->position.x;
  offset.y = 0.0f;
  offset.z = far_node->position.z - near_node->position.z;
  f32 radius = near_node->radius - packet->mover_height;
  if (radius < 0.0f) {
    radius = 0.0f;
  }
  NuVecScale(&offset, &offset,
             radius / packet->path_info.connection->horizontal_distance);
  NuVecAdd(&packet->movement_destination, &near_node->position, &offset);
  offset.x = packet->path_info.width;
  offset.y = 0.0f;
  offset.z = 0.0f;
  NuVecRotateY(&offset, &offset, packet->path_info.connection->rotation);
  NuVecAdd(&packet->movement_destination, &packet->movement_destination,
           &offset);
  packet->movement_stopping_distance = 0.0f;
  f32 distance =
      NuVecXZDistSqr(&object->position, &packet->movement_destination, &offset);
  if (distance < ai_moveradius * ai_moveradius) {
    AIPATHCNX_s *current = packet->path_info.connection;
    i32 reset = 0;
    if (packet->fallback_path_info.connection == current) {
      f32 edge = far_node->radius / current->horizontal_distance;
      if (far_index != 0) {
        if (packet->fallback_path_info.distance < 1.0f - edge) {
          reset = 1;
        }
      } else if (packet->fallback_path_info.distance > edge) {
        reset = 1;
      }
    }
    if (reset) {
      packet->path_update_flag = 0;
    } else {
      if (packet->path_info.direction == far_index) {
        return 0;
      }
      switch (packet->path_update_flag) {
      case 0:
        if (current->open == 0) {
          packet->path_update_flag = 1;
        }
        break;
      case 1:
        if (current->open != 0) {
          UnkAISet((UnkAIResetView *)object->objptr, (u32)far_node, 0, 0);
        }
        break;
      }
    }
  } else {
    packet->path_update_flag = 0;
  }
  object->collision_priority |= 0x2000;
  return 1;
}

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareHoverTube)
static i32 FUN_004143a0(AIPACKET_s *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  AIPATHCNX_s *connection = packet->path_info.connection;
  i32 from = connection->node_indices[packet->path_info.direction];
  i32 to = connection->node_indices[packet->path_info.direction == 0];
  AIPATHNODE_s *target = &packet->path_info.path->nodes[to];
  packet->movement_destination = packet->path_info.path->nodes[from].position;
  packet->movement_stopping_distance = 0.0f;
  if ((connection->traversal_flags[packet->path_info.direction] & 0x200) == 0 &&
      (packet->path_info.path->previous_inside_node_bits[to / 8] &
       (1 << (to % 8))) != 0) {
    if (FUN_0044c150(owner, target, 0, 0) != 0)
      return 1;
    packet->path_update_flag = 0;
  } else {
    if (packet->path_update_flag != 0 && FUN_0044c150(owner, target, 0, 0) != 0)
      return 1;
    switch (packet->path_update_flag) {
    case 0:
      if (FUN_005e5a20(owner) == 0)
        break;
      packet->path_update_flag = 1;
    case 1:
      if (FUN_005e5a20(owner) != 0 &&
          !(owner->collision_min.y >
                (*(f32 *)((char *)((char *)owner->context_object) + (0x38))) &&
            owner->velocity.y > 0.0f))
        break;
      packet->path_update_flag = 2;
    case 2:
      packet->path_update_flag = 0;
      UnkAISet((UnkAIResetView *)owner, (u32)target, 0, 0);
      packet->movement_destination = target->position;
      packet->movement_stopping_distance = 0.0f;
      break;
    }
  }
  object->collision_priority |= 0x2000;
  return 1;
}

void ReleaseTakeOver(GameObject_s *obj, i32 a);

// from saga-pc legogame/starwars_gameai.cpp (StarWars_PrepareTakeOverJump)
static i32 FUN_004145c0(AIPACKET_s *packet, GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  if (owner->p54->game_character->b13c & 0x40) {
    GameObject_s *participant = owner->p1158;
    if (participant != 0) {
      AIPATHNODE_s *destination =
          &packet->path_info.path
               ->nodes[packet->path_info.connection
                           ->node_indices[packet->path_info.direction == 0]];
      ReleaseTakeOver(participant, 1);
      StartBigJump(participant, &destination->position, 0, 0.5f, 1.0f, 0, 0);
      UnkAISet((UnkAIResetView *)participant, (u32)destination, 0, 3);
    }
    return 1;
  }
  return 0;
}

struct Unk006be0e0Proc;
struct AISCRIPTPROCESS_s;
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
extern f32 drop_back_in_timer;

// from saga-pc legogame/starwars_gameai.cpp
// (StarWars_PreparingForSpecialMove)
static i32 Batman_PreparingForSpecialMove(AIPACKET_s *packet,
                                          GameObject_s *object, i32 checks) {
  GameObject_s *owner = object->objptr;
  u32 capabilities;
  PrepareSpecialMove00414670 *entry;

  if (packet->path_info.connection
              ->traversal_flags[packet->path_info.direction] != 0 &&
      (packet->path_info.connection
           ->traversal_flags[packet->path_info.direction] &
       0x40000000) == 0) {
    capabilities = packet->path_info.connection
                       ->traversal_flags[packet->path_info.direction] &
                   packet->capabilities;
    if ((packet->path_info.connection
             ->traversal_flags[packet->path_info.direction] &
         0x8000) != 0 &&
        (owner->p54->game_character->b13c & 0x40) == 0 &&
        owner->takeover_target == 0 && ((u8)owner->character_context) != 0x3c &&
        (capabilities & 0xffff7fff) == 0) {
      AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)object->p4,
                                       "TakeOverJump");
      return 1;
    }
    if (capabilities != 0 &&
        (packet->path_info.connection
             ->traversal_flags[packet->path_info.direction] &
         0x98000000) == 0) {
      for (entry = g_unk009359c0; entry->prepare != 0; ++entry) {
        if ((entry->capabilities & capabilities) != 0) {
          if (entry->prepare(packet, object, checks) != 0)
            return 1;
          break;
        }
      }
    } else {
      packet->movement_destination = object->position;
      packet->movement_stopping_distance = 0.0f;
      object->collision_priority |= 0x2000;
      return 1;
    }
  }
  if ((packet->flags & 0x20000000) != 0 && (owner->tag_flags & 2) == 0 &&
      drop_back_in_timer > 0.0f &&
      (packet->path_info.connection
           ->traversal_flags[packet->path_info.direction] &
       0xd8000000) == 0) {
    FUN_0044c150(
        owner,
        &packet->path_info.path
             ->nodes[packet->path_info.connection
                         ->node_indices[packet->path_info.direction == 0]],
        0, 0);
  }
  return 0;
}

extern f32 FRAMETIME;

// from saga-pc legogame/batman_gameai.cpp (Batman_MidSpecialMove)
static i32 Batman_MidSpecialMove(void *system, void *packet,
                                 GameObject_s *object) {
  GameObject_s *owner = object->objptr;
  owner->f15d4 -= FRAMETIME;
  if ((*(char **)&owner->path_target) != 0) {
    if (owner->b15ca != 4 &&
        FUN_0044c150(owner, (*(AIPATHNODE_s **)&owner->path_target), 0,
                     FUN_00411890) != 0) {
      UnkAIReset((UnkAIResetView *)owner);
    } else {
      MidSpecialMoveFn00414850 function = g_unk00935998[((i8)owner->b15ca)];
      if (function != 0)
        return function(system, packet, object);
    }
  }
  return 0;
}

i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);

struct LineVertex004148f0 {
  nuvec_s position;
  nuvec_s normal;
  u32 colour;
  f32 u;
  f32 v;
};

// from saga-pc gameapi/aisysall.c (pathEditorDrawConnectionInfo, arrow part)
static void Batman_PathCnxCallback(nuvec_s *start, f32 size, nuvec_s *end,
                                   u32 flags, u32 colour) {
  nuvec_s direction;
  f32 length;
  LineVertex004148f0 vertices[2];

  if (flags == 0)
    return;
  length = NuVecXZDist(end, start, &direction);
  if (length > 0.0f) {
    direction.x /= length;
    direction.z /= length;
  }
  vertices[0].position = *start;
  vertices[0].colour = colour;
  vertices[1].position = *end;
  vertices[1].colour = colour;
  NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  NuVecScale(&vertices[0].position, &direction, size * 0.5);
  vertices[0].position.y = 0.0f;
  NuVecAdd(&vertices[0].position, &vertices[0].position, start);
  vertices[1].position = *start;
  vertices[1].position.x += size * direction.z * 0.5;
  vertices[1].position.z -= size * direction.x * 0.5;
  NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  vertices[1].position = *start;
  vertices[1].position.x -= size * direction.z * 0.5;
  vertices[1].position.z += size * direction.x * 0.5;
  NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  if (flags & 2) {
    nuvec_s centre = vertices[0].position;
    NuVecScale(&vertices[0].position, &direction, size);
    vertices[0].position.y = 0.0f;
    NuVecAdd(&vertices[0].position, &vertices[0].position, start);
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.5;
    vertices[1].position.z -= size * direction.x * 0.5;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.5;
    vertices[1].position.z += size * direction.x * 0.5;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  } else if (flags & 4) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * 0.25;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * 0.25;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  } else if (flags & 8) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * 0.25;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * 0.25;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  } else if (flags & 0x10) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * 0.25;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * 0.25;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  } else if (flags & 0x40) {
    nuvec_s centre = vertices[0].position;
    vertices[1].position = centre;
    vertices[1].position.x += size * direction.z * 0.25;
    vertices[1].position.z -= size * direction.x * (f64)0.15f;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
    vertices[1].position = centre;
    vertices[1].position.x -= size * direction.z * 0.25;
    vertices[1].position.z += size * direction.x * (f64)0.15f;
    NuRndrLine3d((struct RndrVtx3d_s *)vertices, 0, 0);
  }
}

void BuildObjectStateFlags(GameObject_s *obj) {
  CHARACTERDATA *s = obj->p54;
  CHARACTERMODEL_s *d = obj->p50;
  obj->capabilities = s->ai_path_capabilities | 0x22000040;
  if ((*(i32 *)((char *)((void *)d->animations) + (0x220))) != 0 &&
      (*(i32 *)((char *)((void *)d->animations) + (0x224))) != 0) {
    if (s->game_character->flags13c & 0x80000)
      obj->capabilities |= 0x40000;
    else
      obj->capabilities |= 0x80000;
  }
  void *c = ((void *)d->animations);
  if ((*(i32 *)((char *)(c) + (0x228))) != 0 &&
      (*(i32 *)((char *)(c) + (0x22c))) != 0 &&
      (*(i32 *)((char *)(c) + (0x230))) != 0)
    obj->capabilities |= 0x400000;
  if ((*(i32 *)((char *)((void *)d->animations) + (0x338))) != 0)
    obj->capabilities |= 0x100000;
  if ((*(i32 *)((char *)((void *)d->animations) + (0x18))) != 0)
    obj->capabilities |= 1;
  if (s->game_character->flags13c & 0x400000)
    obj->capabilities |= 0x20;
  if (s->game_character->flags13c & 0x40000000)
    obj->capabilities |= 2;
  void *p = ((void *)obj->p1144);
  if (p != 0)
    obj->capabilities |= (*(u32 *)((char *)(p) + (0x44)));
  if (s->game_character->flags144 & 0x40000)
    obj->capabilities |= 4;
  u32 f = obj->flags1f8;
  if (f & 1)
    obj->capabilities |= 0x100;
  else if (!(f & 4))
    obj->capabilities |= 0x80;
  obj->capabilities |= 0x1000;
  if (s->model_flags & 0x40000) {
    u32 g = obj->capabilities;
    g |= 0x10;
    obj->capabilities = g;
  }
  if (s->model_flags & 0x100000)
    obj->capabilities |= 8;
  if (s->model_flags & 0x2000)
    obj->capabilities |= 0x10000;
  if ((s->b4 & 0x88) != 0 || (s->game_character->b13c & 0x40) != 0)
    obj->capabilities |= 0x8000;
  if (((u8)obj->b24c) != 0xff)
    obj->capabilities |= 0x20000;
  if (s->game_character->flags13c & 0x4000000)
    obj->capabilities |= 0x800000;
  u16 idx = g_unk009618fc;
  if ((short)idx != -1 &&
      (*(i32 *)((char *)((void *)d->animations) + ((short)idx * 4))) != 0)
    obj->capabilities |= 0x1000000;
}

i32 RotDiff(u16 current, u16 target);
struct AIPATHCNXHELPER_s *AIPathCnxHelperSys_AddHelper(AIPATHCNXHELPERSYS_s *t,
                                                       i32 id, u8 b, i32 c,
                                                       u8 d);
extern const f32 g_unk008515ec;
extern const f32 g_unk00851344;

void FUN_004151c0(void *ent) {
  AIPATHSYS_s *grp;
  if (ent != 0 && ((WORLDINFO_s *)ent)->aisys != 0 &&
      (grp = ((WORLDINFO_s *)ent)->aisys->path_sys) != 0) {
    for (i32 gi = 0; gi < ((WORLDINFO_s *)ent)->aisys->path_sys->path_count;
         gi++) {
      void *o = (*(void **)((char *)((void *)((WORLDINFO_s *)ent)
                                         ->aisys->path_sys->paths) +
                            (gi * 4)));
      if (o != 0) {
        u8 *e = (*(u8 **)((char *)(o) + (0x80)));
        for (i32 k = 0; k < (*(u16 *)((char *)(o) + (0x12))); k++, e += 0x28) {
          for (u16 j = 0; j < 2; j++) {
            if (((*(u32 *)((char *)(e) + (j * 4))) & 0x1000000) != 0) {
              j = 0xff;
              i32 flag = 0;
              char *b = (*(char **)((char *)(o) + (0x7c))) + e[0x10] * 0x5c;
              char *a = (*(char **)((char *)(o) + (0x7c))) + e[0x11] * 0x5c;
              nuvec_s pos;
              nuvec_s mx;
              nuvec_s mn;
              i32 out;
              pos.x = ((*(f32 *)((char *)(a) + (4))) +
                       (*(f32 *)((char *)(b) + (4)))) *
                      0.5;
              pos.y = ((*(f32 *)((char *)(a) + (8))) +
                       (*(f32 *)((char *)(b) + (8)))) *
                      0.5;
              pos.z = ((*(f32 *)((char *)(a) + (0xc))) +
                       (*(f32 *)((char *)(b) + (0xc)))) *
                      0.5;
              mn.x = -1000000000.0f;
              mn.y = ((*(f32 *)((char *)(a) + (0x18))) +
                      (*(f32 *)((char *)(b) + (0x18)))) *
                     0.5;
              mn.z = -1000000000.0f;
              mx.x = 1000000000.0f;
              mx.y = ((*(f32 *)((char *)(a) + (0x20))) +
                      (*(f32 *)((char *)(b) + (0x20)))) *
                     0.5;
              mx.z = 1000000000.0f;
              if (Ledge_AttachPoint(0, (WORLDINFO_s *)ent, &pos.x, &mn.x, &mx.x,
                                    &out, 0, 0, 0) != 0 &&
                  RotDiff((*(u16 *)((char *)(e) + (0x12))), out) < 0)
                flag = 1;
              pos = (*(nuvec_s *)((char *)(b) + (4)));
              mn.y = (*(f32 *)((char *)(b) + (0x18)));
              mx.y = (*(f32 *)((char *)(b) + (0x20)));
              i32 r1 = Ledge_AttachPoint(0, (WORLDINFO_s *)ent, &pos.x, &mn.x,
                                         &mx.x, &out, 0, 0, 0);
              pos = (*(nuvec_s *)((char *)(a) + (4)));
              mn.y = (*(f32 *)((char *)(a) + (0x18)));
              mx.y = (*(f32 *)((char *)(a) + (0x20)));
              i32 r2 = Ledge_AttachPoint(0, (WORLDINFO_s *)ent, &pos.x, &mn.x,
                                         &mx.x, &out, 0, 0, 0);
              AIPATHCNXHELPER_s *n = AIPathCnxHelperSys_AddHelper(
                  (AIPATHCNXHELPERSYS_s *)((WORLDINFO_s *)ent)
                      ->ai_path_cnx_helper_sys,
                  (i32)e, 0xff, r1, 2);
              if (n != 0) {
                n->mode = flag;
                n->f8 = r2;
              }
            }
          }
        }
      }
    }
  }
}

extern u32 LEGO_AIPATHCNX_VARIANT_FLAG0;
extern u32 LEGO_AIPATHCNX_VARIANT_FLAG1;
extern u32 LEGO_AIPATHCNX_BLOCKAGE;
extern u32 LEGO_AIPATHCNX_WALLSHUFFLE;
extern u32 LEGO_AIPATHCNX_FORBADDIES;
extern u32 LEGO_AIPATHCNX_FORGOODIES;
extern u32 LEGO_AIPATHCNX_JUMP;
extern u32 LEGO_AIPATHCNX_BIGJUMP;
extern u32 LEGO_AIPATHCNX_REQUIRESPERMISSION;
extern u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK;
extern u32 LEGO_AIPATHCNX_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_DONT_JUMP_NOW;
extern u32 LEGO_AIPATHCNX_UNK1000000;
extern u32 LEGO_AIPATHCNX_UNK8;
extern u32 LEGO_AIPATHCNX_UNK2000000;
extern i32 g_unkac74ec;
void AISysClearAllPathCnxTypes(void);
void AISysRegisterDefaultPathCnxTypes(void);
void AISysRegisterPathCnxType(char *name, char *short_name, u32 connection_flag,
                              void *context, u32 flags);
void SetUnk00ad6954(i32 v);
void SetUnk00ad6958(i32 v);

void Batman_GameAISysInit(void) {
  AISysClearAllPathCnxTypes();
  AISysRegisterDefaultPathCnxTypes();
  AISysRegisterPathCnxType("Link With Jump", "Jump", 0x1,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link With Combat Roll", "CombatRoll", 0x2,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link With Super Jump", "SuperJump", 0x20,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Bat Glide", "BatGlide", 0x4,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Grapple", "Grapple", 0x8,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Use Hatch", "UseHatch", 0x10,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link HoverTube", "HoverTube", 0x40,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link BigJump", "BigJump", 0x1000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("NoDestinationCheck", "NoDestCheck", 0x200,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("JumpNow", "JumpNow", 0x400,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("DontJumpNow", "DontJumpNow", 0x800,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("For Goodies", "ForGoodies", 0x80,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("For Baddies", "ForBaddies", 0x100,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Requires Permission", "ReqPermission", 0x2000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link Blockage", "Blockage", 0x4000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("TakeOver Jump Link", "TakeOver", 0x8000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Vehicle Only", "Vehicle", 0x10000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Party Only", "Party", 0x20000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Tightrope (Robin)", "TightropeRobin", 0x40000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("Tightrope (Batman)", "TightropeBatman", 0x80000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("Link with Climb", "Climb", 0x100000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("Link with Magnet", "MagnetClimb", 0x200000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("WallShuffle", "WallShuffle", 0x400000,
                           (void *)Batman_PathCnxCallback, 1);
  AISysRegisterPathCnxType("HazardProtection", "HazardProtection", 0x800000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("LedgeMove", "LedgeMove", 0x1000000,
                           (void *)Batman_PathCnxCallback, 0);
  AISysRegisterPathCnxType("DontToggle", "DontToggle", 0x2000000,
                           (void *)Batman_PathCnxCallback, 0);
  LEGO_AIPATHCNX_BLOCKAGE = 0x4000;
  LEGO_AIPATHCNX_WALLSHUFFLE = 0x400000;
  LEGO_AIPATHCNX_VARIANT_FLAG0 = 0x100000;
  LEGO_AIPATHCNX_VARIANT_FLAG1 = 0x200000;
  LEGO_AIPATHCNX_JUMP = 1;
  LEGO_AIPATHCNX_FORGOODIES = 0x80;
  LEGO_AIPATHCNX_FORBADDIES = 0x100;
  LEGO_AIPATHCNX_BIGJUMP = 0x1000;
  LEGO_AIPATHCNX_REQUIRESPERMISSION = 0x2000;
  LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0x200;
  LEGO_AIPATHCNX_JUMP_NOW = 0x400;
  LEGO_AIPATHCNX_DONT_JUMP_NOW = 0x800;
  LEGO_AIPATHCNX_UNK1000000 = 0x1000000;
  LEGO_AIPATHCNX_UNK8 = 8;
  LEGO_AIPATHCNX_UNK2000000 = 0x2000000;
  SetUnk00ad6954((i32)Batman_PreparingForSpecialMove);
  SetUnk00ad6958((i32)Batman_MidSpecialMove);
  g_unkac74ec = (u32)FUN_004151c0;
}
