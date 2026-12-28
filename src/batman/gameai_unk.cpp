// The game side of the AI (saga legogame/gameai.cpp): the one-at-once attack
// limiter and dynamic creature spawning. Its own file: with these bodies
// visible, cl inlines the setters and changes the callers in the AI actions,
// unlike the original.

#include "../gameapi/ai/ai_types.h"
#include "../gameapi/ai/aisys_alloc.h"
#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/timer_unk.h"
#include "../gameapi/unk_006410f0.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "aiactions_unk.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "unk_00431950.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x0093af78
static i32 AtOnce_maxAttackers = 1;
// GLOBAL: LEGOBATMAN 0x0093af7c
static i32 AtOnce_attackersPerRow = 32;
// GLOBAL: LEGOBATMAN 0x0093af80
f32 g_unk0093af80 = 0.75f;
// GLOBAL: LEGOBATMAN 0x0093af84
f32 g_unk0093af84 = 0.75f;

extern GameObject_s *Player[8];

struct UnkPlayerSlotView {
  u8 pad0[0x1416];
  u8 flags1416; // 0x1416
  u8 pad1417[0x15c8 - 0x1417];
  u8 player_index; // 0x15c8
};
struct UnkTargetView {
  u8 pad0[0x24c];
  u8 b24c; // 0x24c
};

struct Unk448a10Obj;
struct Unk448a10Api {
  Unk448a10Obj *owner; // 0x0
};
struct Unk448a10Obj {
  char pad0[0x80];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags_1fc; // 0x1fc
  char pad200[0x374 - 0x200];
  Unk448a10Api *opponent; // 0x374
  char pad378[0x1414 - 0x378];
  u8 pad1414[2];
  u8 flags_1416; // 0x1416 bit 0 = use one-at-once
  char pad1417[0x15c8 - 0x1417];
  u8 slot;
  char pad15c9[0x1648 - 0x15c9];
};
struct Unk448a10Inner {
  char pad0[0x24c];
  i8 group;
};
struct Unk448a10Owner {
  char pad0[0x374];
  Unk448a10Inner *inner;
};
extern Unk448a10Row g_unk009c5b68[8];

struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
void ResetPlayerMoves(GameObject_s *object_);
extern nuvec_s v000;

// ---- AddDynamicCreature (0x448f80): local views, offsets from the disassembly
// ----
struct DynPathInfo {
  void *path;       // 0x00
  void *connection; // 0x04
  u8 direction;     // 0x08
  u8 pad9[0x1c - 9];
};
struct DynRow {
  DynPathInfo path_info; // 0x00
  NUVEC position;        // 0x1c
  i32 rotation;          // 0x28
  void *next_connection; // 0x2c
  u8 pad30;              // 0x30
  u8 is_alive;           // 0x31
  u8 pad32[2];
  u32 flags; // 0x34
};
struct DynGroup {
  u8 pad0[8];
  u8 count_across; // 0x08
  u8 pad9[0x4c - 9];
  u32 member_is_alive; // 0x4c
  u8 pad50[4];
  DynRow rows[1]; // 0x54, stride 0x38
};
struct DynSplinePos {
  void *spline; // 0x00
  u8 pad4[2];
  i8 looping; // 0x06
  u8 pad7[0x1c - 7];
  f32 along;    // 0x1c
  NUVEC offset; // 0x20
  u8 pad2c[0x4c - 0x2c];
};
struct DynCharGame {
  u8 pad0[0xf8];
  f32 view_distance;   // 0xf8
  f32 hear_distance;   // 0xfc
  f32 max_view_height; // 0x100
  f32 min_view_height; // 0x104
};
struct DynCharData {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  DynCharGame *game_character; // 0x24
  u8 pad28[0x48 - 0x28];
};
struct DynCharSys {
  u8 pad0[0x1c];
  i16 *playermodelids;    // 0x1c
  DynCharData *char_data; // 0x20
};
struct DynW130 {
  u8 pad0[0x7c];
  u32 flags7c; // 0x7c
};
struct DynWorld {
  u8 pad0[0x130];
  DynW130 *p130; // 0x130
  u8 pad134[0x140 - 0x134];
  struct nugscn_s *current_gscn; // 0x140
  u8 pad144[0x29cc - 0x144];
  SOCKSYS_s *sock_sys; // 0x29cc
  u8 pad29d0[0x2af4 - 0x29d0];
  void *rtl_set; // 0x2af4
  u8 pad2af8[0x2bf8 - 0x2af8];
  void *ai_sys; // 0x2bf8
};
struct DynP54Game {
  u8 pad0[0x226];
  u8 hitpoints;        // 0x226
  u8 shield_hitpoints; // 0x227
};
struct DynP54 {
  u8 pad0[0x24];
  DynP54Game *game_character; // 0x24
};
struct DynCreature {
  u8 pad0[0x54];
  DynP54 *p54;               // 0x54
  u16 facing_angle;          // 0x58
  u16 movement_facing_angle; // 0x5a
  NUVEC position;            // 0x5c
  NUVEC velocity;            // 0x68
  u8 pad74[0xc];
  NUVEC collision_position; // 0x80
  NUVEC start_position;     // 0x8c
  NUVEC initial_position;   // 0x98
  u8 pada4[0x110];
  NUVEC ai_update_position; // 0x1b4
  u8 pad1c0[0x38];
  u32 flags_1f8; // 0x1f8
  u32 flags_1fc; // 0x1fc
  u8 pad200[0x18];
  f32 previous_floor_height; // 0x218
  u8 pad21c[0x14];
  f32 view_distance;   // 0x230
  f32 hear_distance;   // 0x234
  f32 max_view_height; // 0x238
  f32 min_view_height; // 0x23c
  u8 pad240[0x4];
  u16 pitch_angle;    // 0x244
  u16 movement_angle; // 0x246
  u8 pad248[0x5];
  i8 ground_flags; // 0x24d
  u8 pad24e[0x6];
  u8 model_draw_result; // 0x254
  u8 effect_flags;      // 0x255
  u8 pad256[0x1];
  u8 dead;               // 0x257
  u8 origin_joint_ready; // 0x258
  u8 pad259[0x17];
  u64 awareness; // 0x270
  u8 pad278[0x18];
  u8 ai_packet; // 0x290
  u8 pad291[0xb3];
  u8 creature_set; // 0x344
  u8 pad345[0x1f];
  void *nearest_opponent; // 0x364
  u8 pad368[0x4];
  void *pending_nearest_opponent; // 0x36c
  f32 pending_nearest_metric;     // 0x370
  void *opponent;                 // 0x374
  u8 pad378[0x4];
  void *pending_opponent;      // 0x37c
  f32 pending_opponent_metric; // 0x380
  u8 pad384[0x30];
  i16 inside_path_node; // 0x3b4
  u8 pad3b6[0x16];
  u8 current_route; // 0x3cc
  u8 next_route;    // 0x3cd
  u8 pad3ce[0x6];
  DynGroup *group;       // 0x3d4
  u8 group_member_index; // 0x3d8
  u8 group_column;       // 0x3d9
  u8 group_row;          // 0x3da
  u8 pad3db[0xd];
  DynPathInfo path_info; // 0x3e8
  u8 pad404[0x1c];
  f32 antinode_timer; // 0x420
  u8 pad424[0x5c];
  u32 ai_flags; // 0x480
  u8 pad484[0xac];
  u8 lighting_packet; // 0x530
  u8 pad531[0x33f];
  SOCKPOSITION_s sock_position; // 0x870
  u8 pad8a8[0x133];
  u8 character_context; // 0x9db
  u8 pad9dc[0x18];
  SOCKROT_s sock_angles; // 0x9f4
  u8 pad9f8[0x734];
  u8 *pad112c; // 0x112c
  u8 pad1130[0x168];
  i32 dynamic_light_id; // 0x1298
  u8 pad129c[0x85];
  u8 shield_hitpoints;     // 0x1321
  u8 vehicle_secondary_hp; // 0x1322
  u8 pad1323[0x59];
  DynSplinePos spline_pos; // 0x137c
  u64 seen_opponents;      // 0x13c8
  u8 pad13d0[0x8];
  void *alert_target; // 0x13d8
  f32 alert_timer;    // 0x13dc
  u8 pad13e0[0x4];
  f32 timer_ecc; // 0x13e4
  u8 pad13e8[0x24];
  u32 portal_flags; // 0x140c
  u32 flags_ef0;    // 0x1410
  u8 pad1414[0x50];
  NUVEC facing_direction; // 0x1464
  u8 pad1470[0xbc];
  f32 collision_scale; // 0x152c
  u8 pad1530[0x50];
  u32 flags_1044; // 0x1580
  u8 pad1584[0x3d];
  u8 use_model_origin; // 0x15c1
  u8 pad15c2[0x4];
  u8 max_hitpoints; // 0x15c6
  u8 current_hp;    // 0x15c7
  u8 pad15c8[0x40];
  NUVEC last_safe_position; // 0x1608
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
extern u8 aicreature_sets_alive[16];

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
// GLOBAL: LEGOBATMAN 0x009c5b68
Unk448a10Row g_unk009c5b68[8];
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
      if (disguise != NULL && ((WORLD->area != NULL &&
                                !(*(u32 *)((u8 *)WORLD->area + 0x7c) & 0x4000))
                                   ? (~(disguise->f4 >> 2) & 1)
                                   : (disguise->f4 & 0x204)) != 0) {
        continue;
      }
      if ((FreePlay != 0 ||
           (*(u32 *)((u8 *)WORLD->current_level + 0x64) & 0x1000000)) &&
          ((WORLD->area != NULL &&
            !(*(u32 *)((u8 *)WORLD->area + 0x7c) & 0x4000))
               ? (~(player->data->f4 >> 2) & 1)
               : (player->data->f4 & 0x204)) != 0 &&
          player->takeover_source == NULL) {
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
  if ((o->p15d0 != NULL) ? o->p15d0->b0e : 0) {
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

struct GetNamedAICreature_s {
  char name[0xa8];
};

struct GetNamedAISys_s {
  u8 pad0[0x224];
  GetNamedAICreature_s *creatures; // 0x224
};

extern "C" int sprintf(char *buf, const char *fmt, ...);

// from saga gameapi/ai/aisys/aisys.cpp
// FUNCTION: LEGOBATMAN 0x00447560
static GameObject_s *GetNamedAPIObject(AISYS_s *sys, char *name) {
  GetNamedAISys_s *system = (GetNamedAISys_s *)sys;
  GameObject_s *obj = NULL;
  if (system != NULL) {
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index) {
      if ((Obj[index].flags1fc & 1) == 0)
        continue;

      if ((Obj[index].flags1f8 & 0x400) != 0 && Obj[index].b3c8 != 0xff) {
        GetNamedAICreature_s *creature = &system->creatures[Obj[index].b3c8];
        if (creature != NULL && NuStrICmp(creature->name, name) == 0) {
          obj = &Obj[index];
          break;
        }
      }
      if (NuStrICmp(Obj[index].p54->file, name) == 0) {
        obj = &Obj[index];
        break;
      }
    }
  }
  if (obj != NULL)
    return obj;
  if (NuStrICmp(name, "player") == 0) {
    obj = player;
  } else if (NuStrICmp(name, "player_2") == 0) {
    obj = player == Player[0] ? Player[1] : Player[0];
  } else {
    for (i32 index = 0; index < 8; ++index) {
      if (Player[index] == NULL)
        continue;
      char player_name[64];
      sprintf(player_name, "Player%d", index);
      if (NuStrICmp(player_name, name) == 0) {
        obj = Player[index];
        break;
      }
    }
  }
  if (obj != NULL)
    return obj;
  return NULL;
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
struct Unk433910Obj;
struct Unk433b50Obj;
u32 Unk_00433910(void *context, Unk433910Obj *obj, u32 flags);
void FUN_00433970(Unk433b50Obj *obj, NUVEC *position);
void FUN_00433b50(Unk433b50Obj *obj, NUVEC *position);
extern SECURITYDOORTYPE_s g_unk00937be0[3];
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

// FUNCTION: LEGOBATMAN 0x004489b0
i32 oneAtOnce_CanAttack(GameObject_s *obj_, GameObject_s *target_) {
  UnkPlayerSlotView *obj = (UnkPlayerSlotView *)obj_;
  UnkTargetView *target = (UnkTargetView *)target_;
  if (obj == NULL) {
    return 0;
  }
  if ((obj->flags1416 & 1) == 0) {
    return 1;
  }
  if (target != NULL && target->b24c == 0xff) {
    return 1;
  }
  if (obj->player_index == 0xff) {
    return 0;
  }
  return (void *)Player[obj->player_index] == (void *)target;
}

// FUNCTION: LEGOBATMAN 0x00448a10
f32 oneAtOnce_GetHoldRange(GameObject_s *owner_) {
  Unk448a10Owner *owner = (Unk448a10Owner *)owner_;
  i32 n = 0;
  i32 row = 0;
  i32 group = owner->inner->group;
  if ((u32)group <= 8) {
    i32 j = 0;
    Unk448a10Obj *o = g_unk009c5b68[group].ents[0].obj;
    while (o != 0 && j < 17) {
      if ((void *)o == (void *)owner) {
        return (f32)row * g_unk0093af80 + g_unk0093af84;
      }
      if (o->slot == 0xff) {
        n++;
      }
      if (n >= AtOnce_attackersPerRow) {
        row++;
        n = 0;
      }
      j++;
      o = g_unk009c5b68[group].ents[j].obj;
    }
    return g_unk0093af84;
  }
  return 0.75f;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448af0
void oneAtOnce_SetNumAttackers(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  if (attackers > 4) {
    attackers = 4;
  }
  AtOnce_maxAttackers = attackers;
}

// from saga-pc legogame/gameai.cpp
// FUNCTION: LEGOBATMAN 0x00448b20
void oneAtOnce_SetAttackersPerRow(i32 attackers) {
  if (attackers < 0) {
    attackers = 0;
  }
  AtOnce_attackersPerRow = attackers;
}

// FUNCTION: LEGOBATMAN 0x00448b40
void UnkSetClampedF32(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af80 = x;
}

// FUNCTION: LEGOBATMAN 0x00448b80
void UnkSetClampedF32B(f32 x) {
  if (x < 0.0f) {
    x = 0.0f;
  }
  g_unk0093af84 = x;
}

// FUNCTION: LEGOBATMAN 0x00448bc0
void oneAtOnce_MaintainArray(void) {
  Unk448a10Obj *previous_attackers[8][4];
  i32 attacker_count[8] = {0, 0, 0, 0};
  i32 previous_count[8] = {0, 0, 0, 0};
  Unk448a10Obj *object;
  i32 index;
  i32 player_index;
  i32 slot;
  i32 previous;
  i32 sort_slot;
  u8 old_player;
  f32 distance;

  for (index = 0; index < HIGHGAMEOBJECT; ++index) {
    object = &((Unk448a10Obj *)Obj)[index];
    if (object == NULL || (object->flags_1fc & 1) == 0 ||
        (object->flags_1fc & 0x1000) == 0 || object->opponent == NULL ||
        (object->flags_1416 & 1) == 0) {
      continue;
    }
    old_player = object->slot;
    if (old_player != 0xff) {
      previous_attackers[old_player][previous_count[old_player]++] = object;
    }
    object->slot = 0xff;
    for (player_index = 0; player_index < 8; ++player_index) {
      if (Player[player_index] != NULL &&
          object->opponent->owner == (Unk448a10Obj *)Player[player_index]) {
        slot = attacker_count[player_index];
        g_unk009c5b68[player_index].ents[slot].obj = object;
        g_unk009c5b68[player_index].ents[slot].distance = NuVecDistSqr(
            &((Unk448a10Obj *)Player[player_index])->collision_position,
            &object->collision_position, NULL);
        ++attacker_count[player_index];
        break;
      }
    }
  }
  for (player_index = 0; player_index < 8; ++player_index) {
    g_unk009c5b68[player_index].ents[attacker_count[player_index]].obj = NULL;
    g_unk009c5b68[player_index].ents[attacker_count[player_index]].distance =
        1e9f;
  }
  for (player_index = 0; player_index < 8; ++player_index) {
    if (Player[player_index] == NULL) {
      continue;
    }
    for (slot = 0; g_unk009c5b68[player_index].ents[slot].obj != NULL; ++slot) {
      for (previous = 0; previous < 4; ++previous) {
        if (previous_attackers[player_index][previous] ==
            g_unk009c5b68[player_index].ents[slot].obj) {
          g_unk009c5b68[player_index].ents[slot].distance =
              (f32)((f64)g_unk009c5b68[player_index].ents[slot].distance *
                    0.75);
        }
      }
      for (sort_slot = 0; sort_slot < attacker_count[player_index] - slot;
           ++sort_slot) {
        if (g_unk009c5b68[player_index].ents[sort_slot].distance >
            g_unk009c5b68[player_index].ents[sort_slot + 1].distance) {
          distance = g_unk009c5b68[player_index].ents[sort_slot].distance;
          object = g_unk009c5b68[player_index].ents[sort_slot].obj;
          g_unk009c5b68[player_index].ents[sort_slot].obj =
              g_unk009c5b68[player_index].ents[sort_slot + 1].obj;
          g_unk009c5b68[player_index].ents[sort_slot].distance =
              g_unk009c5b68[player_index].ents[sort_slot + 1].distance;
          g_unk009c5b68[player_index].ents[sort_slot + 1].obj = object;
          g_unk009c5b68[player_index].ents[sort_slot + 1].distance = distance;
        }
      }
    }
    for (slot = 0; slot < AtOnce_maxAttackers &&
                   g_unk009c5b68[player_index].ents[slot].obj != NULL;
         ++slot) {
      g_unk009c5b68[player_index].ents[slot].obj->slot = (u8)player_index;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00448f80
GameObject_s *AddDynamicCreature(i32 model, NUVEC *position, i32 angle,
                                 char *script_name, AIPATHINFO_s *path_info_,
                                 DynGroup *group, i32 set_on_surface,
                                 struct nugspline_s *spline,
                                 NUVEC *spline_offset, i32 spline_mode,
                                 i32 creature_set,
                                 struct PLAYERITEMTYPE_s *item) {
  DynPathInfo *path_info = (DynPathInfo *)path_info_;
  GameObject_s *obj;
  DynCreature *object;
  NUVEC point;
  NUVEC offset;
  u16 yaw;
  i32 pitch;
  DynRow *row;
  u32 column;
  if (position == NULL && spline == NULL) {
    return NULL;
  }
  if (g_unk009cac1c != 0 &&
      (model != id_DRAGBOMBGROUND || model != id_DRAGBOMBAIR ||
       model != id_DRAGBOMBWATER || model != id_DRAGBOMBBONUS ||
       model != id_DRAGBOMBBONUS2)) {
    return NULL;
  }
  if (Arcade_GetMode(NULL) == 0 || (u32)model > 0x147 ||
      ((DynCharSys *)apicharsys)->playermodelids[model] == -1) {
    return NULL;
  }
  obj = FUN_0042d1c0(model, NULL);
  object = (DynCreature *)obj;
  if (object != NULL) {
    object->flags_1f8 |= 0x400;
    if (((DynWorld *)WORLD)->p130 != NULL &&
        (((DynWorld *)WORLD)->p130->flags7c & 0x8000) != 0) {
      if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x200) !=
          0) {
        object->flags_1f8 |= 4;
      } else if ((((DynCharSys *)apicharsys)->char_data[model].model_flags &
                  4) == 0) {
        object->flags_1f8 |= 1;
      }
    } else {
      if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x200) !=
          0) {
        object->flags_1f8 |= 4;
      } else if ((((DynCharSys *)apicharsys)->char_data[model].model_flags &
                  4) != 0) {
        object->flags_1f8 |= 1;
      }
    }
    object->flags_1044 |= 1;
    if ((((DynCharSys *)apicharsys)->char_data[model].model_flags & 0x1000) !=
        0) {
      object->flags_1044 |= 4;
    }
    object->view_distance = ((DynCharSys *)apicharsys)
                                ->char_data[model]
                                .game_character->view_distance;
    object->hear_distance = ((DynCharSys *)apicharsys)
                                ->char_data[model]
                                .game_character->hear_distance;
    object->max_view_height = ((DynCharSys *)apicharsys)
                                  ->char_data[model]
                                  .game_character->max_view_height;
    object->min_view_height = ((DynCharSys *)apicharsys)
                                  ->char_data[model]
                                  .game_character->min_view_height;
    object->ai_flags &= ~0x5000;
    object->portal_flags &= ~0x801f;
    object->nearest_opponent = NULL;
    object->antinode_timer = 0.0f;
    object->pending_nearest_opponent = NULL;
    object->pending_nearest_metric = 1000000000.0f;
    object->opponent = NULL;
    object->pending_opponent = NULL;
    object->pending_opponent_metric = 1000000000.0f;
    object->awareness = 0;
    object->seen_opponents = 0;
    object->alert_timer = 0.0f;
    object->timer_ecc = 0.0f;
    object->alert_target = NULL;
    InitPlayerAI((GameObject_s *)obj);
    if (item != NULL) {
      if (item != (struct PLAYERITEMTYPE_s *)-1) {
        PlayerItems_AddItem(obj, item, NULL, 1, 1, 1,
                            *(f32 *)((char *)item + 0x40));
      }
    } else {
      FUN_005f52c0(obj, 1);
    }
    if (spline != NULL) {
      InitSplinePosition((struct SPLINEPOS_s *)&object->spline_pos, spline,
                         0.0f, spline_mode);
      PointAlongSpline((struct nugspline_s *)object->spline_pos.spline,
                       object->spline_pos.along, &point, &yaw, (u16 *)&pitch,
                       object->spline_pos.looping);
      object->movement_angle = object->facing_angle =
          object->movement_facing_angle = yaw;
      object->pitch_angle = (u16)-pitch;
      if (spline_offset != NULL) {
        object->spline_pos.offset = *spline_offset;
        if (object->spline_pos.offset.x != 0.0f ||
            object->spline_pos.offset.y != 0.0f ||
            object->spline_pos.offset.z != 0.0f) {
          NuVecRotateX(&offset, &object->spline_pos.offset,
                       object->pitch_angle);
          NuVecRotateY(&offset, &offset, object->movement_angle);
          NuVecAdd(&point, &point, &offset);
        }
      }
      object->position = point;
    } else {
      object->position = *position;
      object->movement_facing_angle = object->facing_angle =
          object->movement_angle = (u16)angle;
      if (group != NULL) {
        AddToAIGroup((AIGROUP_s *)group, (APIOBJECT_s *)object);
        offset.x =
            ((object->group_column + 1) / 2) * *(f32 *)((char *)group + 0x138);
        if ((object->group_column & 1) != 0) {
          offset.x = -offset.x;
        }
        offset.y = 0.0f;
        offset.z = -*(f32 *)((char *)group + 0x13c) * object->group_row;
        NuVecRotateY(&offset, &offset, angle);
        NuVecAdd(&object->position, &object->position, &offset);
      }
    }
    ResetPlayerMoves((GameObject_s *)object);
    object->collision_position = object->position;
    object->initial_position = object->collision_position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->velocity = v000;
    GetTopBot(obj);
    GameObjectDimensions(obj);
    ResetRumble((struct RUMBLE_PACKET_RESOURCE *)(object->pad112c + 0x40));
    FUN_0063e260(&object->position, &object->lighting_packet,
                 ((DynWorld *)WORLD)->rtl_set);
    object->sock_position.sock_index = -1;
    object->sock_position.segment = -1;
    if (((DynWorld *)WORLD)->sock_sys != NULL) {
      if (Door_NextSock != -1 &&
          ((DynWorld *)WORLD)->sock_sys->socks[Door_NextSock].valid != 0) {
        complexsockposition_forcesock = Door_NextSock;
      }
      ComplexSockPosition(((DynWorld *)WORLD)->sock_sys, &object->position,
                          object->sock_position.sock_index,
                          object->sock_position.segment,
                          &object->sock_position);
      ComplexSockAngles(&object->sock_angles);
    }
    NuVecSinCosScale(&object->facing_direction.x, 1.0f, object->movement_angle);
    object->flags_ef0 &= ~0x400000;
    object->model_draw_result = 1;
    object->use_model_origin = 0;
    object->origin_joint_ready = 0;
    if (spline == NULL) {
      InitSurfaceInfo(obj);
      if (set_on_surface != 0) {
        SetObjOnSurface((GameObject_s *)obj, 0);
      }
    }
    PortalGameObject(obj, 1, 1, -1, ((DynWorld *)WORLD)->current_gscn);
    if (g_unk009c5a58 != 0) {
      object->current_hp = object->max_hitpoints =
          object->p54->game_character->hitpoints;
      object->shield_hitpoints = object->p54->game_character->shield_hitpoints;
      object->vehicle_secondary_hp = 4;
    }
    object->flags_1fc &= ~4;
    object->collision_scale = 1.0f;
    object->dead = 0;
    object->character_context = 0xff;
    object->effect_flags = 0;
    object->flags_1f8 |= 0x100;
    object->flags_1f8 ^= 0x100;
    memset(&object->path_info, 0, sizeof(object->path_info));
    object->inside_path_node = -1;
    object->current_route = 0xff;
    object->next_route = 0;
    if (spline == NULL) {
      if (path_info != NULL) {
        AISysCharacterSetPath((AIPACKET_s *)&object->ai_packet,
                              (AIPATH_s *)path_info->path);
        AISysCharacterSetPathCnx(
            (AIPACKET_s *)&object->ai_packet, &object->position,
            (AIPATHCNX_s *)path_info->connection, path_info->direction);
      }
      if (object->path_info.connection == NULL) {
        AISysGetCharacterPathPos(
            (AISYS_s *)((DynWorld *)WORLD)->ai_sys, (GameObject_s *)object,
            (AIPACKET_s *)&object->ai_packet, 0xff, object->ground_flags);
      }
    }
    AIScriptProcessorInit((AISYS_s *)(((DynWorld *)WORLD)->ai_sys),
                          (AIPACKET_s *)&object->ai_packet,
                          (AISCRIPTPROCESS_s *)&object->ai_packet, 0,
                          (char *)((int)script_name), 0, 1, NULL, NULL);
    object->previous_floor_height = 2000000.0f;
    if (object->group != NULL) {
      object->group->member_is_alive |=
          (u32)((u64)1 << object->group_member_index);
      row = &object->group->rows[object->group_row];
      column = object->group_member_index -
               object->group_row * object->group->count_across;
      row->is_alive |= (u8)((u64)1 << column);
      if (object->group_column == 0) {
        row->position = object->position;
        row->path_info = object->path_info;
        row->rotation = object->movement_angle;
        row->next_connection = NULL;
        row->flags &= ~2;
      }
    }
    FUN_004b8eb0(obj);
    FUN_004d9290((GameObject_s *)obj);
    GameObjectOrigin(obj);
    object->last_safe_position = object->ai_update_position = object->position;
    if ((u32)(creature_set - 1) <= 15) {
      object->creature_set = (u8)creature_set;
      ++aicreature_sets_alive[creature_set - 1];
    }
    object->dynamic_light_id = rtlDynamicAlloc();
    if (object->dynamic_light_id != -1) {
      rtlDynamicSetType(object->dynamic_light_id, 2);
      rtlDynamicEnable(object->dynamic_light_id, 0);
    }
  }
  return obj;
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

// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;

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
#define GAME_AI_BADDIE_FLAGS(data)                                             \
  (g_unk00936e34 != 0 && WORLD->area != NULL &&                                \
           !(*(u32 *)((u8 *)WORLD->area + 0x7c) & 0x4000)                      \
       ? ~((data)->f4 >> 2) & 1                                                \
       : (data)->f4 & 0x204)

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
      if ((disguise != NULL && GAME_AI_BADDIE_FLAGS(disguise) != 0) ||
          ((FreePlay != 0 ||
            (GAME_AI_WORLD->current_level->flags_64 & 0x1000000) != 0) &&
           GAME_AI_BADDIE_FLAGS(*(Ai445230Data **)&object->character_data) !=
               0 &&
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
