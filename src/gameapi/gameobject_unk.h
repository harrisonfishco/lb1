#pragma once
// GameObject_s: only fields with evidence; size 0x1648 from the stride of the
// object array walked in Condition_CharacterTypeExists.

#include "../nu2api/gamelib/sock_unk.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "ai/aipathinfo_unk.h"
#include "charshadows_unk.h"
#include "jointanim_unk.h"
#include "playeritem_unk.h"
#include "splinepos_unk.h"

struct CABLE_s;
struct GAMEPAD_s;
struct nupad_s;

struct GameObject_s;
// What a character model has per animation.
struct Unk_CharAnimConfig {
  u8 pad0[4];
  union {
    u32 flags4; // 0x04
    u8 b4;      // 0x04 low byte
  };
  u8 pad8[0xa - 8];
  u8 locator; // 0x0a
  u8 padb[0x24 - 0xb];
  u8 event[4]; // 0x24
};

struct Unk_GameObject50_0c {
  u8 pad0[0x104];
  void *p104; // 0x104
  u8 pad1[0x204 - 0x108];
  void *p204; // 0x204
  u8 pad2[0x2c8 - 0x208];
  i32 i2c8; // 0x2c8
};

struct Unk_GameObject50 {
  u8 pad0[4];
  struct NUHGOBJ *hierarchy;              // 0x04
  Unk_CharAnimConfig **animation_configs; // 0x08, indexed by animation
  union {
    Unk_GameObject50_0c *p0c; // 0x0c
    i32 *animations;          // 0x0c, indexed by animation, 0 = none
  };
  u8 pad10[4];
  void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
  void *make_layer_list; // 0x00
  u8 pad4[0x14 - 0x4];
  u32 special14[3]; // 0x14
  f32 min_x;        // 0x20
  f32 min_z;        // 0x24
  f32 max_x;        // 0x28
  f32 max_z;        // 0x2c
  u8 pad30[0xa0 - 0x30];
  f32 stop_speed;        // 0xa0
  f32 idle_speed;        // 0xa4
  f32 tiptoe_speed;      // 0xa8
  f32 walk_speed;        // 0xac
  f32 run_speed;         // 0xb0
  f32 backwards_factor;  // 0xb4
  f32 gravity;           // 0xb8
  f32 fbc;               // 0xbc, GameShadow: 0 = ignore hover layer
  f32 jump_speed;        // 0xc0
  f32 jump_duration;     // 0xc4
  f32 jump_height;       // 0xc8
  f32 second_jump_speed; // 0xcc
  u8 pad0d0[0xd4 - 0xd0];
  f32 second_jump_height;    // 0xd4
  f32 velocity_seek_rate;    // 0xd8
  f32 jump_hold_duration;    // 0xdc
  f32 collision_radius;      // 0xe0, GameObjectDimensions (times f152c)
  f32 head_yaw_limit;        // 0xe4
  f32 head_pitch_limit;      // 0xe8
  f32 head_turn_rate;        // 0xec
  f32 lean_max;              // 0xf0
  f32 lean_min;              // 0xf4
  f32 view_distance;         // 0xf8, for the AI
  f32 hear_distance;         // 0xfc
  f32 max_view_height;       // 0x100
  f32 min_view_height;       // 0x104
  f32 turn_rate;             // 0x108
  f32 high_speed_turn_rate;  // 0x10c
  f32 acceleration_time;     // 0x110
  f32 deceleration_time;     // 0x114
  f32 jump_move_speed_scale; // 0x118
  f32 f11c;                  // 0x11c
  f32 shadow_radius;         // 0x120
  u8 pad124[0x128 - 0x124];
  f32 f128; // 0x128
  u8 pad12c[0x130 - 0x12c];
  f32 lean_factor;        // 0x130
  f32 second_lean_factor; // 0x134
  u8 pad138[0x13c - 0x138];
  union {
    u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
    u8 b13c;      // 0x13c low byte
    struct {
      u32 : 3;
      u32 no_tiptoe : 1; // 0x13c bit 3
      u32 : 3;
      u32 dont_move_character : 1; // 0x13c bit 7
      u32 : 4;
      u32 b13c_12 : 1; // 0x13c bit 12
      u32 : 8;
      u32 four_point_suspension : 1; // 0x13c bit 21
      u32 : 9;
      u32 b13c_31 : 1; // 0x13c bit 31
    };
  };
  u8 pad140[0x144 - 0x140];
  union {
    u32 flags144; // 0x144
    u8 b144;      // 0x144 low byte
    struct {
      u8 pad144[2];
      u8 b146; // 0x146
    };
    struct {
      u32 : 3;
      u32 b144_3 : 1; // 0x144 bit 3
    };
  };
  union {
    u32 flags148; // 0x148
    u8 b148;      // 0x148 low byte
    struct {
      u32 : 29;
      u32 on_rails : 1; // 0x148 bit 29
    };
  };
  union {
    u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
    u8 b14c;      // 0x14c low byte
    struct {
      u32 : 21;
      u32 b14c_21 : 1; // 0x14c bit 21
      u32 : 3;
      u32 b14c_25 : 1; // 0x14c bit 25
    };
  };
  u8 b150; // 0x150, bit 1: Player_HasFastBuild
  u8 pad151[0x158 - 0x151];
  u32 layer_mask;        // 0x158
  i32 layer_mask_medium; // 0x15c
  i32 layer_mask_low;    // 0x160
  i32 layer_mask_dead;   // 0x164
  u32 mask168;           // 0x168
  u8 pad16c[0x174 - 0x16c];
  i32 shadow_locators; // 0x174
  u8 pad178[0x180 - 0x178];
  f32 update_distance[4]; // 0x180
  u8 update_interval[4];  // 0x190
  u8 pad194[0x1a0 - 0x194];
  i16 sfx_die;    // 0x1a0
  i16 sfx_hurt;   // 0x1a2
  i16 sfx_doomed; // 0x1a4
  i16 sfx_grunt;  // 0x1a6
  i16 s1a8;       // 0x1a8
  i16 sfx_shoot;  // 0x1aa
  u16 sfx1ac;     // 0x1ac
  u8 pad1ae[0x1b4 - 0x1ae];
  u16 sfx1b4; // 0x1b4
  u8 pad1b6[0x1ba - 0x1b6];
  i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
  i16 s1bc; // 0x1bc
  i16 s1be; // 0x1be
  i16 s1c0; // 0x1c0
  i16 s1c2; // 0x1c2
  u8 pad1c4[0x1ca - 0x1c4];
  i16 s1ca;         // 0x1ca
  i16 default_item; // 0x1cc, PLAYERITEMTYPE_s index
  u8 pad1ce[0x1d6 - 0x1ce];
  i16 s1d6;             // 0x1d6
  u16 coin_value;       // 0x1d8
  u8 blob_shadow_alpha; // 0x1da
  u8 pad1db[0x1dc - 0x1db];
  i8 defined_locators[0x10]; // 0x1dc, by index of DefinedLocators, -1 = none
  i8 weapon_joints[4];       // 0x1ec
  i8 weapon_shoot_joints[4]; // 0x1f0
  u8 pad1f4[0x1f8 - 0x1f4];
  i8 streak_joints[4][2]; // 0x1f8, start and end point of each, -1 = none
  u8 streak_times[4];     // 0x200
  u8 pad204[0x208 - 0x204];
  i8 b208; // 0x208
  u8 pad209[0x212 - 0x209];
  i8 rocket_locator;       // 0x212
  i8 collision_locator;    // 0x213, GameObjectDimensions: -1 = none
  i8 head_locator;         // 0x214
  i8 model_origin_locator; // 0x215, GameObjectOrigin: -1 = none (saga
                           // model_origin_joint)
  u8 pad216[0x217 - 0x216];
  i8 hat_locator2; // 0x217, LoseHat fallback locator
  i8 hat_locator;  // 0x218
  u8 pad219[0x21a - 0x219];
  i8 ride_locator; // 0x21a
  i8 poo_locator;  // 0x21b
  u8 pad21c[0x21d - 0x21c];
  i8 head_joint;    // 0x21d
  i8 cloak_joint;   // 0x21e
  i8 cloak_joint_2; // 0x21f
  u8 pad220[0x222 - 0x220];
  i8 platform_locator; // 0x222
  u8 pad223[0x226 - 0x223];
  u8 b226;             // 0x226, Action_SetHitPoints default hit points
  u8 shield_hitpoints; // 0x227
  i8 b228;             // 0x228
  i8 b229;             // 0x229
  i8 b22a;             // 0x22a
  union {
    u8 hover_fall_mode; // 0x22b
    i8 b22b;
  };
  i8 b22c; // 0x22c
  i8 b22d; // 0x22d
  i8 b22e; // 0x22e
  i8 b22f; // 0x22f
  u8 pad230[0x236 - 0x230];
  i8 b236; // 0x236
  u8 b237; // 0x237
};

struct Unk_GameObject54 {
  i32 name_id; // 0x00, GameObj_GetName (saga character_data->name_id)
  union {
    u32 model_flags; // 0x04
    u8 b4;           // 0x04 low byte
    struct {
      u32 : 5;
      u32 protocol : 1; // 0x04 bit 5
      u32 : 7;
      u32 vehicle : 1; // 0x04 bit 13
      u32 : 5;
      u32 untargetable : 1; // 0x04 bit 19
    };
  };
  u8 pad8[0xc - 8];
  char *file; // 0x0c
  u8 pad10[0x18 - 0x10];
  void (*move_fn)(GameObject_s *object); // 0x18
  u8 pad1c[0x24 - 0x1c];
  Unk_GameObject54_24 *p24; // 0x24
  u8 pad28[0x2c - 0x28];
  f32 radius2c;             // 0x2c, ScaleGameObject: radius before scaling
  f32 collision_radius;     // 0x30
  f32 bottom34;             // 0x34, GetTopBot
  f32 top38;                // 0x38, GetTopBot
  f32 model_scale;          // 0x3c
  u32 ai_path_capabilities; // 0x40
};

// FaceOpponent: aim point at +0x58.
struct GIZMOBLOWUP_s;

struct NuDynamicLight;

// FreeGameObjectLights: two 0x2c-byte entries at +0x129c, light first.
struct GameObjectLight_s {
  NuDynamicLight *light;
  u8 pad4[0x2c - 4];
};

// The spring of one corner of a vehicle.
struct PLAYERSUSPENSION {
  f32 height;   // 0x0
  f32 velocity; // 0x4
};

struct GameObject_s {
  GameObject_s *objptr;       // 0x00, AddGameObject: itself
  struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290
  union {
    char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s
    struct {
      f32 anim_time;         // 0x08
      f32 anim_time_b;       // 0x0c
      f32 blend_elapsed;     // 0x10
      f32 blend_duration;    // 0x14
      f32 blend_source_time; // 0x18
      f32 blend_target_time; // 0x1c
      u8 pad20[0x28 - 0x20];
      f32 anim_time_secondary; // 0x28
      u8 pad2c[0x38 - 0x2c];
      u8 anim_flags;              // 0x38
      u8 anim_blending;           // 0x39
      i16 blend_source_animation; // 0x3a
    };
  };
  i16 blend_target_animation; // 0x3c
  i16 animation_index;        // 0x3e
  i16 previous_animation;     // 0x40
  i16 requested_anim;         // 0x42, anim packet: animation to play
  u8 blend_source_reversed;   // 0x44
  u8 blend_target_reversed;   // 0x45
  u8 current_reversed;        // 0x46
  u8 pad47[0x48 - 0x47];
  u8 b48; // 0x48
  u8 pad49[0x4a - 0x49];
  i16 overlay_animation; // 0x4a, -1 = none
  f32 f4c;               // 0x4c
  Unk_GameObject50 *p50; // 0x50
  Unk_GameObject54 *p54; // 0x54
  u16 facing_angle;      // 0x58, Action_SetCurrentSpeed rotates velocity by it
  u16 movement_facing_angle;  // 0x5a
  nuvec_s position;           // 0x5c
  nuvec_s velocity;           // 0x68
  nuvec_s previous_velocity;  // 0x74, GameObjectOrigin: times FRAMETIME
  nuvec_s collision_position; // 0x80
  nuvec_s start_position;     // 0x8c, SnapToOrigin: copy of collision_position
  nuvec_s v98;                // 0x98, SnapToOrigin: copy of position
  f32 scaled_radius;          // 0xa4, ScaleGameObject
  f32 scale;                  // 0xa8
  f32 collision_radius;       // 0xac, ScaleGameObject
  f32 collision_height;       // 0xb0, ScaleGameObject
  f32 scaled_height;          // 0xb4, ScaleGameObject
  numtx_s world;              // 0xb8, how it is drawn
  u8 padf8[0x178 - 0xf8];
  // GameObjectOrigin: collision_position -/+ radius and height, then the three
  // points below (saga names).
  nuvec_s collision_min;      // 0x178
  nuvec_s collision_max;      // 0x184
  nuvec_s upper_position;     // 0x190
  nuvec_s lower_position;     // 0x19c
  nuvec_s collision_origin;   // 0x1a8
  nuvec_s last_safe_position; // 0x1b4, SetToLastSafePos
  nuvec_s v1c0;               // 0x1c0, UpdateLastSafePosition: copy of position
  nuvec_s respawn_position;   // 0x1cc, SnapCreaturePos (saga respawn_position)
  f32 respawn_timer;          // 0x1d8
  f32 radius;                 // 0x1dc, PartyMemberInWay: sphere radius - 0.125
  f32 height;                 // 0x1e0, GameObjectDimensions
  u8 pad1e4[0x1e8 - 0x1e4];
  unsigned __int64 collide_mask; // 0x1e8, CollidingWithObject: what I am
  unsigned __int64 collide_with; // 0x1f0, CollidingWithObject: what I touch
  union {
    u32 flags1f8; // 0x1f8
    u8 b1f8;      // 0x1f8 low byte
    struct {
      u32 b1f8_0 : 1; // 0x1f8 bit 0
      u32 : 9;
      u32 creature : 1; // 0x1f8 bit 10
      u32 b1f8_11 : 1;  // 0x1f8 bit 11
      u32 : 6;
      u32 network_controlled : 1; // 0x1f8 bit 18
    };
  };
  union {
    u32 flags1fc; // 0x1fc
    struct {
      u8 : 7;
      u8 player_controlled : 1; // 0x1fc bit 7, tested as a byte
    };
    // low byte; bit 7 = active player (PlayerIdToGameObj)
    u8 b1fc;
    struct {
      u32 b1fc_0 : 1;    // 0x1fc bit 0
      u32 dont_push : 1; // 0x1fc bit 1
      u32 b1fc_2 : 1;    // 0x1fc bit 2
      u32 b1fc_3 : 1;    // 0x1fc bit 3
      u32 b1fc_4 : 1;    // 0x1fc bit 4
      u32 : 1;
      u32 b1fc_6 : 1;              // 0x1fc bit 6
      u32 player_active : 1;       // 0x1fc bit 7
      u32 ai_override_control : 1; // 0x1fc bit 8
      u32 b1fc_9 : 1;              // 0x1fc bit 9
      u32 : 2;
      u32 is_character : 1; // 0x1fc bit 12
      u32 b1fc_13 : 1;      // 0x1fc bit 13
      u32 jumping : 1;      // 0x1fc bit 14
      u32 : 1;
      u32 b1fc_16 : 1; // 0x1fc bit 16
      u32 b1fc_17 : 1; // 0x1fc bit 17
    };
  };
  nuvec_s v200; // 0x200, Doors_Check: movement
  u8 pad20c[0x218 - 0x20c];
  f32 previous_floor_height;         // 0x218
  f32 f21c;                          // 0x21c, AddGameObject: 2000000
  f32 water_height;                  // 0x220, AddGameObject: 2000000
  f32 f224;                          // 0x224, AddGameObject: 2000000
  f32 velocity_magnitude;            // 0x228, APIObjectVelocities
  f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
  f32 view_distance;                 // 0x230
  f32 hear_distance;                 // 0x234
  f32 max_view_height;               // 0x238
  f32 min_view_height;               // 0x23c
  f32 ai_visibility_extension;       // 0x240
  u16 pitch_angle;                   // 0x244
  u16 movement_angle; // 0x246, MovingBackwards: facing compared with pad input
  u16 roll_angle;     // 0x248
  i16 supporting_platform_id; // 0x24a, UpdateLastSafePosition (saga name)
  char b24c;                  // 0x24c
  i8 ground_flags;            // 0x24d, AISysGetCharacterPathPos last argument
  u8 previous_ground_flags;   // 0x24e
  i8 ground_layer;            // 0x24f, 9 = in swamp (Condition_InSwamp)
  i8 b250;                    // 0x250, AddGameObject: -1
  i8 surface;                 // 0x251, SurfaceTypes index (Hub_CanStartMenu)
  u8 is_underwater;           // 0x252
  u8 intersects_water;        // 0x253
  u8 b254;         // 0x254, Action_FollowDirection: drawn (fire only if set)
  u8 effect_flags; // 0x255
  u8 pad256[0x257 - 0x256];
  char b257;    // 0x257
  u8 b258;      // 0x258, GameObjectDimensions
  u8 object_id; // 0x259, object index (bit in collide_mask)
  u8 pad25a[0x25e - 0x25a];
  u16 collision_priority;          // 0x25e
  u16 resolved_collision_priority; // 0x260
  u8 pad262[0x268 - 0x262];
  unsigned __int64 collision_exclusion_bits; // 0x268
  union {
    unsigned __int64 awareness; // 0x270, bit per object (RemoveGameObject)
    struct {
      i32 awareness_lo; // 0x270
      i32 awareness_hi; // 0x274
    };
  };
  unsigned __int64 area_mask; // 0x278, bit per AI trigger area
  u8 pad280[0x290 - 0x280];
  union {
    u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s
    struct {
      u32 u290;          // 0x290
      u8 *script294;     // 0x294
      void *ai_state;    // 0x298
      void *action_node; // 0x29c
      void *next_state;  // 0x2a0
      f32 f2a4;          // 0x2a4
      u8 pad2a8[0x2b4 - 0x2a8];
      f32 script_timer; // 0x2b4
      u8 pad2b8[0x2e4 - 0x2b8];
      u32 active_refs[4];                      // 0x2e4
      u32 u2f4;                                // 0x2f4
      u8 action_data_1;                        // 0x2f8
      u8 action_data_2;                        // 0x2f9
      u16 action_data_6;                       // 0x2fa
      void *action_data_3;                     // 0x2fc
      f32 action_data_4;                       // 0x300
      f32 action_data_5;                       // 0x304
      nuvec_s script_action_position;          // 0x308
      AIPATHINFO script_destination_path_info; // 0x314
      f32 action_timer;                        // 0x330
      i32 ai_area;                             // 0x334
      void *ai_locator;                        // 0x338
      void *locator_set;                       // 0x33c
      u8 pad340[0x344 - 0x340];
      u8 creature_set; // 0x344
      u8 pad345[0x358 - 0x345];
      void *takeover_script_link; // 0x358
      void *alternate_processor;  // 0x35c
      GameObject_s *ai_owner;     // 0x360 (process290 + 0xd0), AddGameObject
      GameObject_s *nearest_opponent;         // 0x364
      f32 nearest_opponent_metric;            // 0x368
      GameObject_s *pending_nearest_opponent; // 0x36c
      f32 pending_nearest_metric;             // 0x370
      GameObject_s *ai_opponent;              // 0x374
      f32 ai_opponent_metric;                 // 0x378
      GameObject_s *pending_opponent;         // 0x37c
      f32 pending_opponent_metric;            // 0x380
      GameObject_s *dont_avoid_character;     // 0x384
      nuvec_s creature_origin;                // 0x388
      nuvec_s movement_destination;           // 0x394
      f32 movement_stopping_distance;         // 0x3a0
      nuvec_s movement_position;              // 0x3a4
      f32 mover_height;                       // 0x3b0
      i16 s3b4;                               // 0x3b4, ResetPlayerAI: -1
      i16 s3b6;                               // 0x3b6, ResetPlayerAI: -1
      i16 s3b8;                               // 0x3b8, ResetPlayerAI: -1
      u8 pad3ba[0x3c0 - 0x3ba];
      unsigned __int64 route_mask; // 0x3c0
    };
  };
  u8 b3c8;             // 0x3c8
  u8 path_update_flag; // 0x3c9
  u8 pad6[0x3cc - 0x3ca];
  u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
  u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
  u8 b3ce;               // 0x3ce
  u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
  u8 control_rotational; // 0x3d0, Action_SetControlSystem
  u8 pad3d1[0x3d4 - 0x3d1];
  struct AIGROUP_s *group; // 0x3d4
  u8 group_member_index;   // 0x3d8
  u8 group_column;         // 0x3d9
  u8 group_row;            // 0x3da
  u8 pad3db[0x3dc - 0x3db];
  nuvec_s v3dc; // 0x3dc
  union {
    struct {
      struct AIPATH_s *path;               // 0x3e8
      struct AIPATHCNX_s *path_connection; // 0x3ec
      u8 path_direction;                   // 0x3f0
      u8 pad3f1[0x3f6 - 0x3f1];
      u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
    };
    AIPATHINFO path_info; // 0x3e8
  };
  nuvec_s last_path_position;         // 0x404
  void *current_path_node;            // 0x410
  f32 movement_instruction_parameter; // 0x414
  u32 path_target;                    // 0x418, ResetPlayerAI: 0
  void *movement_target;              // 0x41c
  f32 antinode_timer;                 // 0x420
  void *p424;                         // 0x424, ResetPlayerAI: NULL
  void *p428;                         // 0x428, ResetPlayerAI: NULL
  nuvec_s right_diversion;            // 0x42c
  nuvec_s left_diversion;             // 0x438
  void *respawn_locator;              // 0x444
  nuvec_s fallback_destination;       // 0x448
  f32 fallback_stopping_distance;     // 0x454
  f32 movement_parameter;             // 0x458
  u8 pad45c[0x460 - 0x45c];
  AIPATHINFO fallback_path_info; // 0x460
  nuvec_s *look_target;          // 0x47c, AI look target (process290 + 0x1ec)
  union {
    u32 flags480; // 0x480
    struct {
      u32 b480_0 : 1; // 0x480 bit 0
      u32 : 2;
      u32 ai_following_formation : 1; // 0x480 bit 3
      u32 b480_4 : 1;                 // 0x480 bit 4
      u32 b480_5 : 1;                 // 0x480 bit 5
      u32 b480_6 : 1;                 // 0x480 bit 6
      u32 : 2;
      u32 b480_9 : 1; // 0x480 bit 9
      u32 : 1;
      u32 b480_11 : 1; // 0x480 bit 11
      u32 : 6;
      u32 zero_acceleration : 1;      // 0x480 bit 18
      u32 ai_intermediate_target : 1; // 0x480 bit 19
      u32 b480_20 : 1;                // 0x480 bit 20
      u32 : 5;
      u32 move_range_type : 2; // 0x480 bit 26-27
    };
  };
  u32 navigation_flags; // 0x484
  f32 move_range;       // 0x488
  u32 capabilities;     // 0x48c, Action_SetCapability
  u32 u490;             // 0x490, ResetPlayerAI: 0
  i32 respawn_count;    // 0x494
  f32 spawn_delay;      // 0x498
  u8 pad49c[0x4a0 - 0x49c];
  f32 time_off_path; // 0x4a0
  f32 turn_x;        // 0x4a4
  f32 turn_z;        // 0x4a8
  i32 route_count;   // 0x4ac
  u8 pad4b0[0x530 - 0x4b0];
  u8 lighting_packet; // 0x530
  u8 pad531[0x5e0 - 0x531];
  nuvec_s light_intensity[3]; // 0x5e0
  nuvec_s light_direction[3]; // 0x604
  nuvec_s light_ambient;      // 0x628
  u8 pad634[0x81c - 0x634];
  nuvec_s old_light_ambient;       // 0x81c
  nuvec_s old_light_intensity[3];  // 0x828
  nuvec_s old_light_direction[3];  // 0x84c
  SOCKPOSITION_s sock_position;    // 0x870, ComplexSockPosition out
  nuvec_s contact_position;        // 0x8a8
  nuvec_s contact_normal;          // 0x8b4
  i8 contact_material[4];          // 0x8c0
  i32 contact_platform;            // 0x8c4, TerrainPlatId
  CHARACTER_SHADOW_PACKET shadows; // 0x8c8
  PLAYERSUSPENSION suspension[4];  // 0x92c
  union {
    struct {
      // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
      nuvec_s external_force;
      // 0x958; the terrain origin in GameObjectOrigin, for one context
      nuvec_s launch_origin;
      nuvec_s v964; // 0x964
    };
    nuvec_s carry_basis[3]; // 0x94c, the held character's axes
  };
  union {
    nuvec_s attach_offset; // 0x970, on a ledge or a zip line
    struct {
      u8 pad970[8];
      f32 jump_press_timer; // 0x978
    };
  };
  u8 pad97c[0x988 - 0x97c];
  f32 f988;                     // 0x988
  f32 context_timer;            // 0x98c
  f32 f990;                     // 0x990
  f32 f994;                     // 0x994
  f32 context_duration;         // 0x998
  f32 ice_scale;                // 0x99c, of the ice around a frozen character
  f32 airborne_action_timer;    // 0x9a0
  f32 jump_start_height;        // 0x9a4
  GameObject_s *force_target;   // 0x9a8
  GIZMOBLOWUP_s *blowup_target; // 0x9ac
  void *p9b0;                   // 0x9b0, Action_ThrowDetonator clears
  void *p9b4;                   // 0x9b4
  void *p9b8;                   // 0x9b8
  union {
    void *context_object;           // 0x9bc, what the context is about
    struct ATTRACTO_s *attracto;    // 0x9bc
    struct DETONATOR_s *detonator;  // 0x9bc
    struct GIZMOBLOWUP_s *blowup;   // 0x9bc
    struct GIZPANEL_s *gizpanel;    // 0x9bc
    struct GIZDIG_s *context_dig;   // 0x9bc
    struct GIZOBSTACLE_s *obstacle; // 0x9bc
    PLAYERITEM_s *item;             // 0x9bc
    struct PART_s *part;            // 0x9bc
    struct SPINNER_s *spinner;      // 0x9bc
    struct GRAPPLE_s *grapple;      // 0x9bc
    struct LEDGE_s *ledge;          // 0x9bc
    struct LEVER_s *lever;          // 0x9bc
    struct SIGNAL_s *signal;        // 0x9bc
    struct TECHNO_s *techno;        // 0x9bc
    struct TIGHTROPE_s *tightrope;  // 0x9bc
    struct TUBE_s *tube;            // 0x9bc
    struct ZIPUP_s *zipup;          // 0x9bc
    nuvec_s *big_jump_destination;  // 0x9bc, StartBigJump
  };
  i32 i9c0;        // 0x9c0
  void *p9c4;      // 0x9c4
  u16 saved_pitch; // 0x9c8
  u16 start_angle; // 0x9ca
  u16 saved_roll;  // 0x9cc
  u8 pad9ce[0x9d0 - 0x9ce];
  i16 context_animation;  // 0x9d0
  i16 s9d2;               // 0x9d2
  u8 b9d4;                // 0x9d4
  u8 turn_direction;      // 0x9d5
  u8 input_latched;       // 0x9d6
  u8 landing_followup;    // 0x9d7
  u8 b9d8;                // 0x9d8
  u8 context_phase;       // 0x9d9
  u8 big_jump_animation;  // 0x9da
  char character_context; // 0x9db
  u8 b9dc;                // 0x9dc
  u8 b9dd;           // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use
                     // launch_origin
  char special_move; // 0x9de, -1 = none
  u8 action_movement_state; // 0x9df
  u8 jump_sequence;         // 0x9e0
  u8 b9e1;                  // 0x9e1
  i8 hit_variant;           // 0x9e2
  u8 b9e3;                  // 0x9e3
  union {
    u32 context_variant_flags; // 0x9e4
    u8 b9e4;                   // 0x9e4 low byte
    struct {
      u8 pad9e4[2];
      u8 b9e6; // 0x9e6
    };
    struct {
      u32 b9e4_0 : 1; // 0x9e4 bit 0
      u32 : 2;
      u32 smashed : 1;         // 0x9e4 bit 3
      u32 b9e4_4 : 1;          // 0x9e4 bit 4
      u32 on_zipup : 1;        // 0x9e4 bit 5
      u32 hit_done : 1;        // 0x9e4 bit 6
      u32 facing_reversed : 1; // 0x9e4 bit 7
      u32 b9e4_8 : 1;          // 0x9e4 bit 8
      u32 grabbing : 1;        // 0x9e4 bit 9
      u32 b9e4_10 : 1;         // 0x9e4 bit 10
      u32 : 9;
      u32 placed : 1;  // 0x9e4 bit 20
      u32 b9e4_21 : 1; // 0x9e4 bit 21
      u32 : 1;
      u32 end_right : 1; // 0x9e4 bit 23
      u32 end_left : 1;  // 0x9e4 bit 24
      u32 b9e4_25 : 1;   // 0x9e4 bit 25
      u32 : 4;
      u32 b9e4_30 : 1; // 0x9e4 bit 30
    };
    struct {
      u32 : 23;
      u32 swing_forward : 1; // 0x9e4 bit 23, on a grapple
    };
  };
  f32 f9e8;  // 0x9e8
  char b9ec; // 0x9ec
  union {
    u8 tag_flags; // 0x9ed
    struct {
      u8 b9ed_lo : 1;
      u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
      u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
      u8 b9ed_3 : 1;       // 0x9ed bit 3
    };
  };
  u8 pad9ee[0x9ef - 0x9ee];
  u8 b9ef;                              // 0x9ef
  GameObject_s *pending_tag_target;     // 0x9f0
  SOCKROT_s sock_angles;                // 0x9f4, ComplexSockAngles out
  char mini_anim_packet[0xb10 - 0x9f8]; // 0x9f8
  nulisthdr_s free_items;               // 0xb10
  nulisthdr_s items;                    // 0xb18
  PLAYERITEM_s *current_item;           // 0xb20
  void *item_aim_target;                // 0xb24
  u8 item_aim_type;                     // 0xb28
  u8 padb29[0xb2c - 0xb29];
  nuvec_s hand_position; // 0xb2c
  unsigned __int64
      carried_item_flags; // 0xb38, PlayerItems_GetAllCarriedItemFlags
  u8 pad12b[0xb48 - 0xb40];
  union {
    unsigned __int64 ub48; // 0xb48, Condition_GotGun
    struct {
      u32 ub48_lo; // 0xb48
      u32 ub48_hi; // 0xb4c
    };
  };
  u16 plug_flags;                   // 0xb50, of the items carried
  u16 sb52;                         // 0xb52
  i16 sb54;                         // 0xb54
  u8 bb56;                          // 0xb56
  u8 bb57;                          // 0xb57
  nuvec_s glow_position;            // 0xb58, what the force glow is on
  void *glow_object;                // 0xb64
  void *glow_pending;               // 0xb68
  f32 glow_alpha;                   // 0xb6c
  f32 glow_target;                  // 0xb70
  f32 glow_recovery;                // 0xb74
  f32 glow_radius;                  // 0xb78
  f32 glow_hold;                    // 0xb7c
  i16 glow_model;                   // 0xb80
  u8 glow_kind;                     // 0xb82
  u8 glow_pending_kind;             // 0xb83
  f32 fb84;                         // 0xb84
  struct COINPACKET_s *coin_packet; // 0xb88
  void *los_info;                   // 0xb8c
  u8 padb90[0xb94 - 0xb90];
  void *pb94;                   // 0xb94
  numtx_s locator_matrices[20]; // 0xb98
  numtx_s vehicle_orientation;  // 0x1098
  f32 f10d8;                    // 0x10d8
  f32 f10dc;                    // 0x10dc
  f32 f10e0;                    // 0x10e0
  u8 pad10e4[0x10f0 - 0x10e4];
  nuvec_s camera_screen_position;    // 0x10f0
  nuvec_s last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
  nuvec_s attack_target_position;    // 0x1108
  nuvec_s attack_target_velocity;    // 0x1114
  nuvec_s suspension_normal;         // 0x1120
  GAMEPAD_s *p112c;                  // 0x112c
  SOCKPOSITION_s *previous_sock;     // 0x1130
  u8 pad1134[0x1138 - 0x1134];
  struct PART_s *incoming_part;    // 0x1138
  struct PART_s *blocked_part;     // 0x113c
  struct PART_s *force_throw_part; // 0x1140
  struct Unk_GameObject1144
      *p1144;  // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
  void *p1148; // 0x1148
  struct TORPEDOPACKET_s *torpedo; // 0x114c
  GameObject_s *target1150; // 0x1150, TargetGameObject: kept only as fallback
  u8 pad1154[0x1158 - 0x1154];
  GameObject_s *p1158;           // 0x1158
  GameObject_s *last_takeover;   // 0x115c, Action_TakeOver "last"
  GameObject_s *coupled_trailer; // 0x1160, Action_UncoupleVehicles
  i32 i1164;        // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
  i32 link_locator; // 0x1168, on what the object is coupled to, -1 = none
  i32 own_link_locator; // 0x116c
  u8 pad1170[0x117c - 0x1170];
  struct Unk5d7ee0Node *streaks[4][2];     // 0x117c, a sabre's start and end
  GameObject_s *block_attacker;            // 0x119c
  GameObject_s *incoming_melee;            // 0x11a0
  GameObject_s *incoming_special;          // 0x11a4
  struct bolt_s *incoming_bolt;            // 0x11a8
  struct bolt_s *blocked_bolt;             // 0x11ac
  i32 i11b0;                               // 0x11b0
  GameObject_s *force_throw_target;        // 0x11b4
  GameObject_s *airborne_collision_target; // 0x11b8
  GameObject_s *force_action_target;       // 0x11bc
  f32 ground_contact_grace_timer;          // 0x11c0
  f32 jump_reentry_timer;                  // 0x11c4
  f32 airborne_input_timer;                // 0x11c8
  f32 f11cc;                               // 0x11cc
  f32 f11d0;                               // 0x11d0
  f32 communicate_blend;                   // 0x11d4
  f32 weapon_scale;                        // 0x11d8
  f32 weapon_scale_rate;                   // 0x11dc
  f32 sabre_collision_radius;              // 0x11e0
  f32 delayed_turn_timer;                  // 0x11e4
  f32 combo_input_timer;                   // 0x11e8
  u8 pad11ec[0x11f0 - 0x11ec];
  f32 f11f0; // 0x11f0
  union {
    f32 hit_cooldown[5]; // 0x11f4
    struct {
      f32 f11f4;             // 0x11f4
      f32 f11f8;             // 0x11f8
      f32 f11fc;             // 0x11fc
      f32 f1200;             // 0x1200
      f32 quick_shoot_timer; // 0x1204
    };
  };
  f32 f1208;              // 0x1208
  f32 f120c;              // 0x120c, PauseGame clears
  f32 jump_variant_timer; // 0x1210
  f32 jump_chain_timer;   // 0x1214
  u8 pad1218[0x1220 - 0x1218];
  f32 directional_seek_multiplier; // 0x1220
  f32 terrain_origin_floor_offset; // 0x1224, GameObjectOrigin (saga name)
  f32 f1228;                       // 0x1228
  f32 fall_recovery_timer;         // 0x122c, UpdateLastSafePosition (saga name)
  f32 nearby_floor_distance;       // 0x1230
  f32 f1234; // 0x1234, PauseGame sets the toggle hold time
  f32 f1238; // 0x1238, UpdateLastSafePosition: camera copy needs <= 0
  f32 fall_animation_timer; // 0x123c
  f32 panel_delay;          // 0x1240
  f32 fall_hover_height;    // 0x1244, UpdateLastSafePosition (saga name)
  u8 pad1248[0x1250 - 0x1248];
  f32 f1250;                   // 0x1250
  f32 f1254;                   // 0x1254, Action_SetCurrentSpeed sets 1 for RUN
  f32 thrust_effect_scale;     // 0x1258
  f32 takeover_timer;          // 0x125c
  f32 f1260;                   // 0x1260
  f32 f1264;                   // 0x1264
  f32 boundary_turn_timer;     // 0x1268
  f32 f126c;                   // 0x126c
  f32 f1270;                   // 0x1270
  f32 f1274;                   // 0x1274
  f32 powerup_time;            // 0x1278, > 0 grants every Player_Has* power
  f32 f127c;                   // 0x127c
  f32 f1280;                   // 0x1280
  f32 f1284;                   // 0x1284
  f32 f1288;                   // 0x1288
  nuvec_s reset_velocity;      // 0x128c, SnapCreaturePos: v000, then velocity
  i32 dynamic_light_id;        // 0x1298
  GameObjectLight_s lights[2]; // 0x129c
  u16 delayed_turn_target_angle; // 0x12f4
  u16 force_heading;             // 0x12f6
  u16 current_input_angle;       // 0x12f8
  u16 previous_boundary_angle;   // 0x12fa
  i16 s12fc;                     // 0x12fc
  i16 alternate_animation;       // 0x12fe
  i16 s1300;                     // 0x1300
  i16 s1302;                     // 0x1302
  u16 movement_lean_angle;       // 0x1304
  i16 secondary_lean_angle;      // 0x1306
  u16 tertiary_lean_angle;       // 0x1308
  u16 looping_sfx;               // 0x130a
  union {
    u32 flags130c; // 0x130c
    u8 b130c;      // 0x130c low byte
    struct {
      u32 : 5;
      u32 update_skipped : 1; // 0x130c bit 5
      u32 : 1;
      u32 force_choke : 1;     // 0x130c bit 7
      u32 force_lightning : 1; // 0x130c bit 8
      u32 force_take_over : 1; // 0x130c bit 9
      u32 force_highlight : 1; // 0x130c bit 10
      u32 : 8;
      u32 weapon_animation : 1; // 0x130c bit 19
      u32 force_glowing : 1;    // 0x130c bit 20
    };
  };
  union {
    u32 flags1310; // 0x1310
    u8 b1310;      // 0x1310 low byte
    struct {
      u32 b1310_0 : 1; // 0x1310 bit 0
      u32 b1310_1 : 1; // 0x1310 bit 1
      u32 : 17;
      u32 hit_side : 3; // 0x1310 bit 19-21
      u32 : 1;
      u32 b1310_23 : 1; // 0x1310 bit 23
    };
  };
  u8 pad1314[0x1318 - 0x1314];
  u8 blocked_attack_stage; // 0x1318
  u8 block_latch;          // 0x1319
  u8 b131a;                // 0x131a
  u8 shot_flags;           // 0x131b
  u8 jump_variant_state;   // 0x131c
  u8 weapon_scale_state;   // 0x131d
  u8 sabre_flags;          // 0x131e
  u8 sabre_damage;         // 0x131f
  u8 pad1320[0x1321 - 0x1320];
  u8 shield_hitpoints; // 0x1321
  u8 shield_state;     // 0x1322, ResetAIOverrideCharacter: 4
  u8 pad1323;
  u8 action_suppressed; // 0x1324
  u8 in_narrow_socket;  // 0x1325
  u8 pad1326[0x1327 - 0x1326];
  u8 attack_locator; // 0x1327
  u8 b1328;          // 0x1328
  u8 b1329;          // 0x1329
  u8 slam_effect;    // 0x132a
  i8 combo_style;    // 0x132b
  u8 pad132c[0x132e - 0x132c];
  u16 lean_angle_132e; // 0x132e
  i8 blade_states[4];  // 0x1330
  i8 blade;            // 0x1334
  u8 pad1335[0x133c - 0x1335];
  f32 seek_scale133c; // 0x133c
  f32 turn_seek;      // 0x1340
  u8 pad1344[0x134c - 0x1344];
  char *p134c; // 0x134c
  void *p1350; // 0x1350
  u8 pad1354[0x135c - 0x1354];
  f32 f135c; // 0x135c
  u8 pad1360[0x1364 - 0x1360];
  nuvec_s aim_target;                      // 0x1364, EngageBlowup
  nuvec_s previous_script_target_position; // 0x1370
  union {
    struct {
      void *movement_spline; // 0x137c
      u8 pad1380[0x1383 - 0x1380];
      u8 movement_spline_finished; // 0x1383
    };
    SPLINEPOS_s movement_spline_position; // 0x137c
  };
  nuvec_s movement_spline_offset;             // 0x139c
  f32 movement_spline_lateral_speed;          // 0x13a8
  nuvec_s render_offset;                      // 0x13ac
  GameObject_s *fire_target13b8;              // 0x13b8, Action_FollowDirection
  GameObject_s *takeover_target;              // 0x13bc
  void (*tag_callback)(GameObject_s *object); // 0x13c0
  nuvec_s *context_target_position;           // 0x13c4
  union {
    unsigned __int64
        seen_opponents; // 0x13c8, bit per object (RemoveGameObject)
    struct {
      u32 seen_opponents_lo; // 0x13c8
      u32 seen_opponents_hi; // 0x13cc
    };
  };
  union {
    unsigned __int64
        excluded_opponents; // 0x13d0, bit per object (RemoveGameObject)
    struct {
      u32 excluded_opponents_lo; // 0x13d0
      u32 excluded_opponents_hi; // 0x13d4
    };
  };
  GameObject_s *alert_target; // 0x13d8, Action_SetSide clears
  f32 alert_target_timer;     // 0x13dc
  f32 current_speed_mul;      // 0x13e0
  f32 f13e4;                  // 0x13e4
  u8 pad13e8[0x13ec - 0x13e8];
  f32 run_speed_override;  // 0x13ec, Action_SetRunSpeed (1e9 = none)
  f32 walk_speed_override; // 0x13f0
  u8 pad13f4[0x13fc - 0x13f4];
  f32 f13fc;               // 0x13fc
  f32 f1400;               // 0x1400, PauseGame clears
  f32 max_y_rot_seek;      // 0x1404
  u32 ignore_trigger_sets; // 0x1408, bit per trigger set 1..31
  union {
    u32 flags140c; // 0x140c
    struct {
      u32 b140c_0 : 1; // 0x140c bit 0
      u32 : 7;
      u32 keep_weapon_out : 1; // 0x140c bit 8
      u32 : 4;
      u32 can_attack : 1; // 0x140c bit 13
      u32 : 1;
      u32 made_noise : 1; // 0x140c bit 15
      u32 : 2;
      u32 b140c_18 : 1; // 0x140c bit 18
      u32 : 2;
      u32 predictive_aim : 1; // 0x140c bit 21
      u32 : 2;
      u32 respawnable : 1;        // 0x140c bit 24
      u32 respawn_at_origin : 1;  // 0x140c bit 25
      u32 portal_enabled : 1;     // 0x140c bit 26
      u32 portal_update_room : 1; // 0x140c bit 27
      u32 players_only : 1;       // 0x140c bit 28
      u32 catch_up_forbidden : 1; // 0x140c bit 29
      u32 cannot_drop_in : 1;     // 0x140c bit 30
      u32 sees_hidden : 1;        // 0x140c bit 31
    };
  };
  union {
    u32 flags1410; // 0x1410
    u8 b1410;      // 0x1410 low byte
    struct {
      u32 b1410_0 : 1; // 0x1410 bit 0
      u32 : 1;
      u32 prefers_players : 1; // 0x1410 bit 2
      u32 : 2;
      u32 cannot_be_seen : 1; // 0x1410 bit 5
      u32 : 2;
      u32 dont_move : 1;        // 0x1410 bit 8
      u32 dont_set_stopped : 1; // 0x1410 bit 9
      u32 : 4;
      u32 catch_up : 1;               // 0x1410 bit 14
      u32 doomed_take_damage : 1;     // 0x1410 bit 15
      u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
      u32 : 6;
      u32 out_of_view : 1;         // 0x1410 bit 23, the camera can't see it
      u32 out_of_view_settled : 1; // 0x1410 bit 24
      u32 b1410_25 : 1;            // 0x1410 bit 25
      u32 invulnerable : 1;        // 0x1410 bit 26
      u32 : 1;
      u32 not_with_party : 1; // 0x1410 bit 28
    };
    struct {
      u32 flags1410_lo : 15;
    };
  };
  union {
    u32 flags1414; // 0x1414
    u8 b1414;      // 0x1414 low byte
    struct {
      u8 pad1414[2];
      u8 b1416; // 0x1416
    };
    struct {
      u32 b1414_0 : 1; // 0x1414 bit 0
      u32 : 3;
      u32 can_be_carried : 1;       // 0x1414 bit 4
      u32 b1414_5 : 1;              // 0x1414 bit 5
      u32 b1414_6 : 1;              // 0x1414 bit 6
      u32 b1414_7 : 1;              // 0x1414 bit 7
      u32 no_time_based_update : 1; // 0x1414 bit 8
      u32 : 1;
      u32 awkward_shape_override : 1; // 0x1414 bit 10
      u32 b1414_11 : 1;               // 0x1414 bit 11
      u32 : 1;
      u32 ignore_slide_terrain : 1; // 0x1414 bit 13
      u32 : 1;
      u32 spline_follow_terrain : 1; // 0x1414 bit 15
      u32 use_one_at_once : 1;       // 0x1414 bit 16
      u32 : 7;
      u32 b1414_24 : 1;                  // 0x1414 bit 24
      u32 item_ignore_los : 1;           // 0x1414 bit 25
      u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
      u32 no_idle_speed : 1;             // 0x1414 bit 27
      u32 b1414_28 : 1;                  // 0x1414 bit 28
      u32 b1414_29 : 1;                  // 0x1414 bit 29
      u32 b1414_30 : 1;                  // 0x1414 bit 30
    };
  };
  union {
    u32 flags1418; // 0x1418
    struct {
      u32 b1418_0 : 1; // 0x1418 bit 0
      u32 : 1;
      u32 can_move_when_deactivated : 1; // 0x1418 bit 2
      u32 process_when_deactivated : 1;  // 0x1418 bit 3
      u32 : 3;
      u32 dont_target_others_opponent : 1; // 0x1418 bit 7
      u32 ignore_phobia : 1;               // 0x1418 bit 8
      u32 can_be_targetted_by_cable : 1;   // 0x1418 bit 9
      u32 deflect_bolts : 1;               // 0x1418 bit 10
      u32 : 2;
      u32 can_be_mind_controlled : 1; // 0x1418 bit 13
      u32 b1418_14 : 1;               // 0x1418 bit 14
      u32 : 1;
      u32 b1418_16 : 1; // 0x1418 bit 16
      u32 woozy : 1;    // 0x1418 bit 17
      u32 : 3;
      u32 near_techno : 1;         // 0x1418 bit 21
      u32 whip_disabled : 1;       // 0x1418 bit 22
      u32 b1418_23 : 1;            // 0x1418 bit 23
      u32 no_object_collision : 1; // 0x1418 bit 24
      u32 : 3;
      u32 b1418_28 : 1; // 0x1418 bit 28
    };
  };
  union {
    u32 u141c;            // 0x141c, ResetPlayerAI: 0
    void *can_use_object; // 0x141c, GameObjectSetCanUse
  };
  union {
    u32 u1420; // 0x1420, ResetPlayerAI: 0
    struct {
      u8 use_action;  // 0x1420, GameObjectSetCanUse
      u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
    };
  };
  union {
    u32 u1424;                // 0x1424, ResetPlayerAI: 0
    f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
  };
  u32 u1428;               // 0x1428
  u32 invulnerable_except; // 0x142c, Action_SetInvulnerable hit-type mask
  u32 flags1430;           // 0x1430
  f32 big_jump_height;     // 0x1434
  f32 offscreen_time;      // 0x1438
  struct AILOCATOR_s *doomed_escape_locator; // 0x143c
  nuvec_s target_velocity;                   // 0x1440
  nuvec_s surface_normal;                    // 0x144c
  u8 pad1458[0x1464 - 0x1458];
  nuvec_s facing_direction;         // 0x1464
  NUJOINTANIM_s joint_overrides[3]; // 0x1470
  nuvec_s *p150c;                   // 0x150c
  nuvec_s v1510;                    // 0x1510
  f32 f151c;                        // 0x151c
  f32 f1520;                        // 0x1520
  f32 bottom1524;                   // 0x1524, GetTopBot
  f32 top1528;                      // 0x1528, GetTopBot
  f32 f152c;                        // 0x152c, AddGameObject: 1
  f32 f1530;                        // 0x1530
  f32 f1534;                        // 0x1534
  f32 collision_y_scale;            // 0x1538, GetTopBot
  f32 f153c;                        // 0x153c, ResetAIOverrideCharacter: 0
  f32 death_delay;                  // 0x1540
  f32 f1544;                        // 0x1544, ResetAIOverrideCharacter: 0
  f32 f1548;                        // 0x1548, AddGameObject: 2000000
  f32 flicker_time;                 // 0x154c
  f32 camera_distance;              // 0x1550, GameObjectToCameraDistances
  f32 shadow_opacity;               // 0x1554
  f32 shadow_radius;                // 0x1558
  f32 hover_height_override;        // 0x155c
  f32 scale_override;               // 0x1560
  f32 terrain_impact_speed;         // 0x1564
  f32 anim_speed_mul;               // 0x1568
  f32 f156c;                        // 0x156c
  f32 fall_acceleration_timer;      // 0x1570
  Unk_GameObject54 *hat;            // 0x1574, LoseHat clears it
  void *p1578;                      // 0x1578
  CABLE_s *cable157c;               // 0x157c
  union {
    u32 flags1580; // 0x1580, 4 = can shoot off screen
    u8 b1580;      // 0x1580 low byte
  };
  u32 u1584;             // 0x1584, AddGameObject: 1
  u32 u1588;             // 0x1588
  u32 u158c;             // 0x158c
  u8 b1590;              // 0x1590
  u8 b1591;              // 0x1591
  u8 route_start_index;  // 0x1592
  u8 b1593;              // 0x1593, counts up to g_unk0093ae6c
  i32 shadow_joint_mask; // 0x1594
  u32 u1598;             // 0x1598
  union {
    i16 terrain_contact_mask; // 0x159c
    u8 terrain_contact[2];    // 0x159c, NewTerrainScaleYMask's hit flags
  };
  u16 shadow_pitch;            // 0x159e
  u16 shadow_roll;             // 0x15a0
  u16 surface_pitch;           // 0x15a2
  u16 surface_roll;            // 0x15a4
  u16 tilt_target_pitch;       // 0x15a6
  u16 tilt_target_roll;        // 0x15a8
  u16 previous_movement_angle; // 0x15aa
  u16 s15ac;                   // 0x15ac, Attracto shards carried
  u8 b15ae;                    // 0x15ae
  u8 b15af;                    // 0x15af
  i16 character_id;            // 0x15b0
  i16 route_character_id;      // 0x15b2
  i16 route_item_index;        // 0x15b4
  i16 room;                    // 0x15b6, PortalGameObject
  i16 s15b8;                // 0x15b8, platform id compared with LevSafePlatID
  i16 excluded_platform_id; // 0x15ba
  i16 platform_id;          // 0x15bc, -1 = none (PlatOnOff index)
  union {
    u8 ai_frame_event; // 0x15be
    struct {
      u8 b15be_0 : 1; // 0x15be bit 0
      u8 b15be_1 : 1; // 0x15be bit 1
    };
  };
  u8 dont_draw_frames;   // 0x15bf
  u8 contact_count;      // 0x15c0
  u8 b15c1;              // 0x15c1, GameObjectDimensions
  u8 b15c2;              // 0x15c2, AddGameObject: 2
  u8 reflection_enabled; // 0x15c3
  u8 reflection_active;  // 0x15c4
  u8 b15c5;              // 0x15c5
  u8 hitpoints;          // 0x15c6, max
  i8 current_hp;         // 0x15c7
  u8 b15c8;              // 0x15c8
  u8 attack_override;    // 0x15c9, Action_AttackOpponent
  u8 b15ca;              // 0x15ca, ResetPlayerAI: 0
  u8 b15cb;              // 0x15cb
  u8 b15cc;              // 0x15cc
  u8 route_search_index; // 0x15cd
  i16 safe_platform_id;  // 0x15ce, SetToLastSafePos: -1 = none
  u32 u15d0;             // 0x15d0
  f32 f15d4;             // 0x15d4
  u8 pad15d8[0x15e8 - 0x15d8];
  GameObject_s *opponent;                      // 0x15e8, Action_SetOpponent
  GameObject_s *last_attacker;                 // 0x15ec, Condition_BeenHitBy
  u32 u15f0;                                   // 0x15f0
  void (*move_callback)(GameObject_s *object); // 0x15f4
  u32 u15f8;                                   // 0x15f8
  void *p15fc;                                 // 0x15fc
  i16 bolt_type;                               // 0x1600
  u8 pad1602[0x1604 - 0x1602];
  f32 ai_elapsed_time;                // 0x1604
  nuvec_s saved_position;             // 0x1608
  f32 f1614;                          // 0x1614
  struct GIZFORCE_s *gizforce_target; // 0x1618
  struct GIZDIG_s *dig;               // 0x161c
  u8 pad1620[0x1624 - 0x1620];
  void *gizforce_target_object;              // 0x1624
  struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
  i16 idle_anim;      // 0x162c, the animations FUN_00423780 sets
  i16 s162e;          // 0x162e
  i16 walk_anim;      // 0x1630
  i16 run_anim;       // 0x1632
  i16 weapon_anim;    // 0x1634
  i16 s1636;          // 0x1636
  i16 shoot_anim;     // 0x1638
  i16 s163a;          // 0x163a, ShootCode
  i16 s163c;          // 0x163c
  i16 s163e;          // 0x163e
  i16 jump_animation; // 0x1640
  i16 land_animation; // 0x1642
  u16 s1644;          // 0x1644, an angle
  u8 pad1646[0x1648 - 0x1646];
};

// PART_s: +0x30 position, +0x80 vector passed to NuVecMag, +0xd4 owner.
struct PART_s {
  union {
    numtx_s transform; // 0x00
    struct {
      u8 pad0[0x30];
      nuvec_s position; // 0x30
    };
  };
  numtx_s previous_transform; // 0x40
  nuvec_s velocity;           // 0x80
  nuvec_s collision_min;      // 0x8c
  nuvec_s collision_max;      // 0x98
  nuvec_s impact_position;    // 0xa4
  nuvec_s impact_normal;      // 0xb0
  nuvec_s guided_target;      // 0xbc
  nuvec_s previous_position;  // 0xc8
  GameObject_s *owner;        // 0xd4
  GameObject_s *recipient;    // 0xd8
  f32 radius;                 // 0xdc
  f32 glow_radius;            // 0xe0
  f32 collision_radius;       // 0xe4
  f32 gravity;                // 0xe8
  f32 bounce;                 // 0xec
  f32 cutoff_height;          // 0xf0
  f32 time_of_impact;         // 0xf4
  f32 time_step;              // 0xf8
  f32 scale_time;             // 0xfc
  f32 time_remaining;         // 0x100, ThermalDetonator: beep while in (0, 1)
  f32 initial_time;           // 0x104
  u8 pad108[0x10c - 0x108];
  u32 flags10c;     // 0x10c, KillPart: 0x20000 = owns debris
  i32 pickup_data;  // 0x110
  i32 pickup_flags; // 0x114
  u8 pad118[0x13e - 0x118];
  u16 rotation_y; // 0x13e
  u16 heading;    // 0x140
  i16 type;       // 0x142
  u8 pad144[0x148 - 0x144];
  union {
    u32 flags148; // 0x148
    u8 b148;      // 0x148 low byte
  };
  struct nuhspecial_s *source_special; // 0x14c
  struct {
    void *scene; // 0x150
    u32 pad[2];
  } special; // 0x150
  u8 pad15c[0x1b4 - 0x15c];
  void *move_callback;                                    // 0x1b4
  void (*deflect_callback)(struct PART_s *part);          // 0x1b8
  void *impact_callback;                                  // 0x1bc
  i32 i1c0;                                               // 0x1c0
  void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
  u8 pad1c8[0x1d0 - 0x1c8];
  void (*stop_callback)(struct PART_s *part); // 0x1d0
  u8 pad1d4[0x1e0 - 0x1d4];
  void *debris_key;       // 0x1e0
  i32 *lighting_template; // 0x1e4
  u8 pad1e8[0x1fc - 0x1e8];
  i32 kill_effect; // 0x1fc
  u8 pad200[0x20c - 0x200];
  f32 kill_effect_scale; // 0x20c
  u8 pad210[0x214 - 0x210];
  u16 damage;           // 0x214
  i8 force_player_mask; // 0x216
  i8 hostility;         // 0x217
  u8 pad218[0x219 - 0x218];
  u8 surface219; // 0x219, terrain surface hit (0x1c = kill)
  u8 b21a;       // 0x21a, PartDraw_Flickerer: bits 0 and 1
  u8 pad21b;
  f32 item_lifetime; // 0x21c
  u8 pad220[0x228 - 0x220];
  i32 force_flags; // 0x228
  union {
    f32 reflection_height; // 0x22c
    f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
  };
  BLOWUPREF_s blowup; // 0x230, of a dropped item
  void *target;       // 0x238
  u8 target_kind;     // 0x23c, 1 character, 2 blow-up, 3 plug
  u8 b23d;            // 0x23d
  u8 pad23e[0x244 - 0x23e];
  PLAYERITEMTYPE_s *item_type; // 0x244
  f32 item_timer;              // 0x248
  u8 pad24c[0x250 - 0x24c];
};

// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
