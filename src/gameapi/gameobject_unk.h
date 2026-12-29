#pragma once
// GameObject_s: only fields with evidence; size 0x1648 from the stride of the
// object array walked in Condition_CharacterTypeExists.

#include "../nu2api/gamelib/sock_unk.h"
#include "../nu2api/numath/nuvec.h"

struct CABLE_s;
struct GAMEPAD_s;
struct nupad_s;

struct Unk_GameObject50_08_204 {
  u8 pad0[4];
  u32 flags4; // 0x04
};

struct Unk_GameObject50_08 {
  u8 pad0[0x204];
  Unk_GameObject50_08_204 *p204; // 0x204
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
  u8 pad0[8];
  Unk_GameObject50_08 *p08; // 0x08
  union {
    Unk_GameObject50_0c *p0c; // 0x0c
    i32 *animations;          // 0x0c, indexed by animation, 0 = none
  };
  u8 pad10[4];
  void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
  u8 pad0[0xa8];
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  f32 run_speed;    // 0xb0
  u8 padb4[0xbc - 0xb4];
  f32 fbc;        // 0xbc, GameShadow: 0 = ignore hover layer
  f32 jump_speed; // 0xc0
  u8 pad0c4[0xc8 - 0xc4];
  f32 jump_height;       // 0xc8
  f32 second_jump_speed; // 0xcc
  u8 pad0d0[0xd4 - 0xd0];
  f32 second_jump_height; // 0xd4
  u8 pad0d8[0xdc - 0xd8];
  f32 jump_hold_duration; // 0xdc
  f32 collision_radius;   // 0xe0, GameObjectDimensions (times f152c)
  u8 pad0e4[0x13c - 0xe4];
  u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
  u8 pad140[0x144 - 0x140];
  u32 flags144; // 0x144
  u32 flags148; // 0x148
  u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
  u8 b150;      // 0x150, bit 1: Player_HasFastBuild
  u8 pad1[0x1a0 - 0x151];
  i16 sfx_die;    // 0x1a0
  i16 sfx_hurt;   // 0x1a2
  i16 sfx_doomed; // 0x1a4
  i16 sfx_grunt;  // 0x1a6
  u8 pad1a8[0x1ba - 0x1a8];
  i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
  i16 s1bc; // 0x1bc
  i16 s1be; // 0x1be
  i16 s1c0; // 0x1c0
  u8 pad1c2[0x1d6 - 0x1c2];
  i16 s1d6; // 0x1d6
  u8 pad2[4];
  u8 b1dc[1]; // 0x1dc
  u8 pad1dd[0x1f8 - 0x1dd];
  i8 locators1f8[2]; // 0x1f8, FUN_005cfc30: start and end point, -1 = none
  u8 pad1fa[0x213 - 0x1fa];
  i8 collision_locator; // 0x213, GameObjectDimensions: -1 = none
  u8 pad214[0x215 - 0x214];
  i8 model_origin_locator; // 0x215, GameObjectOrigin: -1 = none (saga
                           // model_origin_joint)
  u8 pad216[0x217 - 0x216];
  i8 hat_locator2; // 0x217, LoseHat fallback locator
  i8 hat_locator;  // 0x218
  u8 pad219[0x226 - 0x219];
  u8 b226;             // 0x226, Action_SetHitPoints default hit points
  u8 shield_hitpoints; // 0x227
  u8 pad228[0x22b - 0x228];
  u8 hover_fall_mode; // 0x22b
  u8 pad22c[0x236 - 0x22c];
  i8 b236; // 0x236
};

struct Unk_GameObject54 {
  i32 name_id;     // 0x00, GameObj_GetName (saga character_data->name_id)
  u32 model_flags; // 0x04
  u8 pad8[0xc - 8];
  char *file; // 0x0c
  u8 pad10[0x24 - 0x10];
  Unk_GameObject54_24 *p24; // 0x24
  u8 pad28[0x2c - 0x28];
  f32 radius2c;         // 0x2c, ScaleGameObject: radius before scaling
  f32 collision_radius; // 0x30
  f32 bottom34;         // 0x34, GetTopBot
  f32 top38;            // 0x38, GetTopBot
  f32 model_scale;      // 0x3c
};

// FaceOpponent: aim point at +0x58.
struct BlowupTarget_s {
  u8 pad0[0x58];
  nuvec_s mid_position; // 0x58
};

struct NuDynamicLight;

// FreeGameObjectLights: two 0x2c-byte entries at +0x129c, light first.
struct GameObjectLight_s {
  NuDynamicLight *light;
  u8 pad4[0x2c - 4];
};

struct GameObject_s {
  GameObject_s *objptr;       // 0x00, AddGameObject: itself
  struct Unk_GameObject4 *p4; // 0x04, AddGameObject: &process290
  char anim_packet[0x39 - 8]; // 0x08, ANIMPACKET_s
  u8 anim_blending;           // 0x39
  i16 blend_source_animation; // 0x3a
  i16 blend_target_animation; // 0x3c
  i16 animation_index;        // 0x3e
  u8 pad40[2];
  i16 requested_anim; // 0x42, anim packet: animation to play
  u8 pad44[0x50 - 0x44];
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
  u8 pad2[0x178 - 0xb8];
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
  u32 flags1f8;                  // 0x1f8
  union {
    u32 flags1fc; // 0x1fc
    struct {
      u32 : 1;
      u32 dont_push : 1; // 0x1fc bit 1
    };
    struct {
      u32 b1fc_0 : 1;
      u32 : 6;
      u32 player_active : 1;       // 0x1fc bit 7
      u32 ai_override_control : 1; // 0x1fc bit 8
    };
    u8 b1fc; // 0x1fc low byte; bit 7 = active player (PlayerIdToGameObj)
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
  char b257; // 0x257
  u8 b258;   // 0x258, GameObjectDimensions
  u8 b259;   // 0x259, object index (bit in collide_mask)
  u8 pad25a[0x25e - 0x25a];
  i16 collision_priority;          // 0x25e
  i16 resolved_collision_priority; // 0x260
  u8 pad262[0x270 - 0x262];
  unsigned __int64 mask270;   // 0x270, bit per object (RemoveGameObject)
  unsigned __int64 area_mask; // 0x278, bit per AI trigger area
  u8 pad280[0x290 - 0x280];
  union {
    u8 process290[0x3c8 - 0x290]; // 0x290  AISCRIPTPROCESS_s
    struct {
      u8 pad290[4];
      u8 *script294; // 0x294
      u8 pad298[0x338 - 0x298];
      void *ai_locator; // 0x338
      u8 pad33c[0x344 - 0x33c];
      u8 creature_set; // 0x344
      u8 pad345[0x360 - 0x345];
      GameObject_s *ai_owner;      // 0x360 (process290 + 0xd0), AddGameObject
      void *nearest_opponent;      // 0x364
      f32 nearest_opponent_metric; // 0x368
      void *pending_nearest_opponent; // 0x36c
      f32 pending_nearest_metric;     // 0x370
      void *ai_opponent;              // 0x374
      u8 pad378[0x37c - 0x378];
      void *pending_opponent;      // 0x37c
      f32 pending_opponent_metric; // 0x380
      u8 pad384[0x3a4 - 0x384];
      nuvec_s movement_position; // 0x3a4
      u8 pad3b0[0x3b4 - 0x3b0];
      i16 s3b4; // 0x3b4, ResetPlayerAI: -1
      i16 s3b6; // 0x3b6, ResetPlayerAI: -1
      i16 s3b8; // 0x3b8, ResetPlayerAI: -1
    };
  };
  u8 b3c8; // 0x3c8
  u8 pad6[0x3cc - 0x3c9];
  u8 b3cc;               // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
  u8 b3cd;               // 0x3cd, Action_UpdatePathInfo reset_route: 0
  u8 b3ce;               // 0x3ce
  u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
  u8 control_rotational; // 0x3d0, Action_SetControlSystem
  u8 pad3d1[0x3d4 - 0x3d1];
  void *group;           // 0x3d4
  u8 group_member_index; // 0x3d8
  u8 group_column;       // 0x3d9
  u8 group_row;          // 0x3da
  u8 pad3db[0x3dc - 0x3db];
  nuvec_s v3dc;          // 0x3dc
  void *path;            // 0x3e8
  void *path_connection; // 0x3ec
  u8 path_direction;     // 0x3f0
  u8 pad3f1[0x3f6 - 0x3f1];
  u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
  u8 pad3f8[0x418 - 0x3f8];
  u32 path_target; // 0x418, ResetPlayerAI: 0
  u8 pad41c[0x420 - 0x41c];
  f32 antinode_timer; // 0x420
  void *p424;         // 0x424, ResetPlayerAI: NULL
  void *p428;         // 0x428, ResetPlayerAI: NULL
  u8 pad42c[0x444 - 0x42c];
  void *respawn_locator; // 0x444
  u8 pad448[0x47c - 0x448];
  nuvec_s *look_target; // 0x47c, AI look target (process290 + 0x1ec)
  union {
    u32 flags480; // 0x480
    struct {
      u32 flags480_lo : 26;
      u32 move_range_type : 2; // 0x480 bits 26-27
    };
    struct {
      u32 : 18;
      u32 zero_acceleration : 1; // 0x480 bit 18
    };
    struct {
      u32 : 5;
      u32 b480_5 : 1; // 0x480 bits 5, 6, 9: ResetPlayerAI clears them
      u32 b480_6 : 1;
      u32 : 2;
      u32 b480_9 : 1;
      u32 : 1;
      u32 b480_11 : 1; // Action_SetSide clears it on a side change
    };
  };
  u8 pad7a[0x488 - 0x484];
  f32 move_range;    // 0x488
  u32 capabilities;  // 0x48c, Action_SetCapability
  u32 u490;          // 0x490, ResetPlayerAI: 0
  i32 respawn_count; // 0x494
  f32 spawn_delay;   // 0x498
  u8 pad49c[0x870 - 0x49c];
  SOCKPOSITION_s sock_position; // 0x870, ComplexSockPosition out
  nuvec_s contact_position;     // 0x8a8
  nuvec_s contact_normal;       // 0x8b4
  i8 contact_material[4];       // 0x8c0
  i32 contact_platform;         // 0x8c4, TerrainPlatId
  u8 pad8c8[0x94c - 0x8c8];
  // 0x94c; y is the terrain origin's in GameObjectOrigin, for one context
  nuvec_s external_force;
  // 0x958; the terrain origin in GameObjectOrigin, for one context
  nuvec_s launch_origin;
  nuvec_s v964; // 0x964
  u8 pad970[0x978 - 0x970];
  f32 jump_press_timer; // 0x978
  u8 pad97c[0x988 - 0x97c];
  f32 f988;             // 0x988
  f32 context_timer;    // 0x98c
  f32 f990;             // 0x990
  f32 f994;             // 0x994
  f32 context_duration; // 0x998
  u8 pad99c[0x9a0 - 0x99c];
  f32 airborne_action_timer;     // 0x9a0
  f32 jump_start_height;         // 0x9a4
  GameObject_s *force_target;    // 0x9a8
  BlowupTarget_s *blowup_target; // 0x9ac
  void *p9b0;                    // 0x9b0, Action_ThrowDetonator clears
  void *p9b4;                    // 0x9b4
  void *p9b8;                    // 0x9b8
  union {
    struct TECHNO_s *techno;       // 0x9bc
    nuvec_s *big_jump_destination; // 0x9bc, StartBigJump
  };
  i32 i9c0;        // 0x9c0
  i32 i9c4;        // 0x9c4
  u16 saved_pitch; // 0x9c8
  u16 start_angle; // 0x9ca
  u16 saved_roll;  // 0x9cc
  u8 pad9ce[0x9d0 - 0x9ce];
  i16 context_animation; // 0x9d0
  i16 s9d2;              // 0x9d2
  u8 b9d4;               // 0x9d4
  u8 turn_direction;     // 0x9d5
  u8 pad9d6[0x9d7 - 0x9d6];
  u8 landing_followup;    // 0x9d7
  u8 b9d8;                // 0x9d8
  u8 context_phase;       // 0x9d9
  u8 big_jump_animation;  // 0x9da
  char character_context; // 0x9db
  u8 pad11[0x9dd - 0x9dc];
  u8 b9dd;           // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use
                     // launch_origin
  char special_move; // 0x9de, -1 = none
  u8 action_movement_state; // 0x9df
  u8 jump_sequence;         // 0x9e0
  u8 b9e1;                  // 0x9e1
  u8 hit_variant;           // 0x9e2
  u8 pad9e3[0x9e4 - 0x9e3];
  union {
    u32 context_variant_flags; // 0x9e4
    struct {
      u32 : 7;
      u32 facing_reversed : 1; // 0x9e4 bit 7, ObjOpponentStillThere
    };
  };
  f32 f9e8;  // 0x9e8
  char b9ec; // 0x9ec
  u8 b9ed_lo : 1;
  u8 tag_disabled : 1; // 0x9ed bit 1, Action_SetTaggable
  u8 b9ed_2 : 1;       // 0x9ed bit 2, TagCode: a tag has started
  u8 b9ed_3 : 1;       // 0x9ed bit 3
  u8 : 4;
  u8 pad9ee[0x9ef - 0x9ee];
  u8 b9ef;                              // 0x9ef
  GameObject_s *pending_tag_target;     // 0x9f0
  SOCKROT_s sock_angles;                // 0x9f4, ComplexSockAngles out
  char mini_anim_packet[0xb38 - 0x9f8]; // 0x9f8
  unsigned __int64
      carried_item_flags; // 0xb38, PlayerItems_GetAllCarriedItemFlags
  u8 pad12b[0xb48 - 0xb40];
  unsigned __int64 ub48; // 0xb48, Condition_GotGun
  u8 padb50[0xb54 - 0xb50];
  i16 sb54; // 0xb54
  u8 padb56[0xb57 - 0xb56];
  u8 bb57; // 0xb57
  u8 padb58[0xb64 - 0xb58];
  void *queued_glow; // 0xb64
  i32 ib68;          // 0xb68
  f32 target_timer;  // 0xb6c
  u8 padb70[0xb78 - 0xb70];
  f32 fb78; // 0xb78
  u8 padb7c[0xb82 - 0xb7c];
  u8 queued_type;                             // 0xb82
  u8 glow_pending_kind;                       // 0xb83
  f32 fb84;                                   // 0xb84
  struct SCOREMULTIPLIER_s *score_multiplier; // 0xb88
  u8 padb8c[0xb94 - 0xb8c];
  void *pb94; // 0xb94
  struct {
    f32 m[16];
  } locator_mtx[21]; // 0xb98
  f32 f10d8;         // 0x10d8
  f32 f10dc;         // 0x10dc
  f32 f10e0;         // 0x10e0
  u8 pad10e4[0x10f0 - 0x10e4];
  nuvec_s camera_screen_position;    // 0x10f0
  nuvec_s last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
  nuvec_s attack_target_position;    // 0x1108
  nuvec_s attack_target_velocity;    // 0x1114
  nuvec_s suspension_normal;         // 0x1120
  GAMEPAD_s *p112c;                  // 0x112c
  void *p1130;                       // 0x1130
  u8 pad1134[0x1138 - 0x1134];
  void *incoming_part; // 0x1138
  void *blocked_part;  // 0x113c
  void *p1140;         // 0x1140
  struct Unk_GameObject1144
      *p1144; // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
  i32 i1148;  // 0x1148
  struct TORPEDOPACKET_s *torpedo; // 0x114c
  GameObject_s *target1150; // 0x1150, TargetGameObject: kept only as fallback
  u8 pad1154[0x1158 - 0x1154];
  GameObject_s *p1158;           // 0x1158
  GameObject_s *last_takeover;   // 0x115c, Action_TakeOver "last"
  GameObject_s *coupled_trailer; // 0x1160, Action_UncoupleVehicles
  i32 i1164; // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
  u8 pad1168[0x119c - 0x1168];
  GameObject_s *block_attacker;     // 0x119c
  GameObject_s *incoming_melee;     // 0x11a0
  GameObject_s *incoming_special;   // 0x11a4
  void *incoming_bolt;              // 0x11a8
  void *blocked_bolt;               // 0x11ac
  i32 i11b0;                        // 0x11b0
  GameObject_s *force_throw_target; // 0x11b4
  void *airborne_collision_target;  // 0x11b8
  i32 i11bc;                        // 0x11bc
  f32 ground_contact_grace_timer;   // 0x11c0
  f32 jump_reentry_timer;           // 0x11c4
  f32 airborne_input_timer;         // 0x11c8
  f32 f11cc;                        // 0x11cc
  f32 f11d0;                        // 0x11d0
  f32 communicate_blend;            // 0x11d4
  f32 weapon_scale;                 // 0x11d8
  f32 weapon_scale_rate;            // 0x11dc
  f32 sabre_collision_radius;       // 0x11e0
  f32 delayed_turn_timer;           // 0x11e4
  f32 combo_input_timer;            // 0x11e8
  u8 pad11ec[0x11f0 - 0x11ec];
  f32 f11f0;              // 0x11f0
  f32 f11f4;              // 0x11f4
  f32 f11f8;              // 0x11f8
  f32 f11fc;              // 0x11fc
  f32 f1200;              // 0x1200
  f32 quick_shoot_timer;  // 0x1204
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
  u16 secondary_lean_angle;      // 0x1306
  u16 tertiary_lean_angle;       // 0x1308
  u16 looping_sfx;               // 0x130a
  u32 flags130c;                 // 0x130c
  u32 flags1310;                 // 0x1310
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
  u8 b132b;          // 0x132b
  u8 pad132c[0x132e - 0x132c];
  u16 lean_angle_132e; // 0x132e
  u8 pad1330[0x133c - 0x1330];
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
  void *movement_spline;                   // 0x137c
  u8 pad1380[0x1383 - 0x1380];
  u8 movement_spline_finished; // 0x1383
  u8 pad1384[0x139c - 0x1384];
  nuvec_s movement_spline_offset;    // 0x139c
  f32 movement_spline_lateral_speed; // 0x13a8
  u8 pad13ac[0x13b8 - 0x13ac];
  GameObject_s *fire_target13b8;    // 0x13b8, Action_FollowDirection
  GameObject_s *takeover_target;    // 0x13bc
  void *tag_callback;               // 0x13c0
  nuvec_s *context_target_position; // 0x13c4
  unsigned __int64 mask13c8;        // 0x13c8, bit per object (RemoveGameObject)
  unsigned __int64 mask13d0;        // 0x13d0, bit per object (RemoveGameObject)
  GameObject_s *alert_target;       // 0x13d8, Action_SetSide clears
  f32 alert_target_timer;           // 0x13dc
  f32 current_speed_mul;            // 0x13e0
  f32 f13e4;                        // 0x13e4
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
      u32 : 26;
      u32 portal_enabled : 1;     // 0x140c bit 26, PortalGameObject
      u32 portal_update_room : 1; // 0x140c bit 27, PortalGameObject
    };
    struct {
      u32 flags140c_lo : 24;
      u32 respawnable : 1;       // 0x140c bit 24
      u32 respawn_at_origin : 1; // 0x140c bit 25
    };
    struct {
      u32 : 21;
      u32 predictive_aim : 1; // 0x140c bit 21, EngageBlowup "predictive"
    };
    struct {
      u32 : 29;
      u32 catch_up_forbidden : 1; // 0x140c bit 29
    };
    struct {
      u32 : 30;
      u32 cannot_drop_in : 1; // 0x140c bit 30
    };
    struct {
      u32 : 8;
      u32 keep_weapon_out : 1; // 0x140c bit 8
    };
    struct {
      u32 : 13;
      u32 can_attack : 1; // 0x140c bit 13
    };
  };
  union {
    u32 flags1410; // 0x1410
    struct {
      u32 flags1410_lo : 15;
      u32 doomed_take_damage : 1; // 0x1410 bit 15
    };
    struct {
      u32 : 9;
      u32 dont_set_stopped : 1; // 0x1410 bit 9
    };
    struct {
      u32 : 28;
      u32 not_with_party : 1; // 0x1410 bit 28
    };
    struct {
      u32 : 25;
      u32 b1410_25 : 1; // 0x1410 bit 25, ResetPlayerAI clears it
    };
    struct {
      u32 : 8;
      u32 dont_move : 1; // 0x1410 bit 8
    };
    struct {
      u32 : 16;
      u32 still_do_take_hit_anim : 1; // 0x1410 bit 16
      u32 : 9;
      u32 invulnerable : 1; // 0x1410 bit 26
    };
  };
  union {
    u32 flags1414; // 0x1414
    struct {
      u32 flags1414_lo : 25;
      u32 item_ignore_los : 1; // 0x1414 bit 25
    };
    struct {
      u32 : 15;
      u32 spline_follow_terrain : 1; // 0x1414 bit 15
    };
    struct {
      u32 : 13;
      u32 ignore_slide_terrain : 1; // 0x1414 bit 13
    };
    struct {
      u32 : 10;
      u32 awkward_shape_override : 1; // 0x1414 bit 10
    };
    struct {
      u32 : 27;
      u32 no_idle_speed : 1; // 0x1414 bit 27
    };
    struct {
      u32 : 8;
      u32 no_time_based_update : 1; // 0x1414 bit 8
    };
    struct {
      u32 : 4;
      u32 can_be_carried : 1; // 0x1414 bit 4
    };
    struct {
      u32 : 26;
      u32 ignore_last_safe_path_pos : 1; // 0x1414 bit 26
    };
    struct {
      u32 : 16;
      u32 use_one_at_once : 1; // 0x1414 bit 16
    };
  };
  union {
    u32 flags1418; // 0x1418
    struct {
      u32 flags1418_lo : 13;
      u32 can_be_mind_controlled : 1; // 0x1418 bit 13
    };
    struct {
      u32 : 22;
      u32 whip_disabled : 1; // 0x1418 bit 22
    };
    struct {
      u32 : 8;
      u32 ignore_phobia : 1; // 0x1418 bit 8
    };
    struct {
      u32 : 7;
      u32 dont_target_others_opponent : 1; // 0x1418 bit 7
    };
    struct {
      u32 : 10;
      u32 deflect_bolts : 1; // 0x1418 bit 10
    };
    struct {
      u32 : 3;
      u32 process_when_deactivated : 1; // 0x1418 bit 3
    };
    struct {
      u32 : 17;
      u32 woozy : 1; // 0x1418 bit 17
    };
    struct {
      u32 : 9;
      u32 can_be_targetted_by_cable : 1; // 0x1418 bit 9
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
  nuvec_s facing_direction; // 0x1464
  u8 pad1470[0x150c - 0x1470];
  nuvec_s *p150c;            // 0x150c
  nuvec_s v1510;             // 0x1510
  f32 f151c;                 // 0x151c
  f32 f1520;                 // 0x1520
  f32 bottom1524;            // 0x1524, GetTopBot
  f32 top1528;               // 0x1528, GetTopBot
  f32 f152c;                 // 0x152c, AddGameObject: 1
  f32 f1530;                 // 0x1530
  f32 f1534;                 // 0x1534
  f32 collision_y_scale;     // 0x1538, GetTopBot
  f32 f153c;                 // 0x153c, ResetAIOverrideCharacter: 0
  f32 death_delay;           // 0x1540
  f32 f1544;                 // 0x1544, ResetAIOverrideCharacter: 0
  f32 f1548;                 // 0x1548, AddGameObject: 2000000
  f32 flicker_time;          // 0x154c
  f32 camera_distance;       // 0x1550, GameObjectToCameraDistances
  f32 shadow_opacity;        // 0x1554
  f32 shadow_radius;         // 0x1558
  f32 hover_height_override; // 0x155c
  f32 scale_override;        // 0x1560
  f32 terrain_impact_speed;  // 0x1564
  f32 anim_speed_mul;        // 0x1568
  u8 pad156c[0x1570 - 0x156c];
  f32 fall_acceleration_timer; // 0x1570
  void *hat;                   // 0x1574, LoseHat clears it
  void *p1578;                 // 0x1578
  CABLE_s *cable157c;          // 0x157c
  u32 flags1580;               // 0x1580, 4 = can shoot off screen
  u32 u1584;                   // 0x1584, AddGameObject: 1
  u8 pad1588[0x1590 - 0x1588];
  u8 b1590;              // 0x1590
  u8 b1591;              // 0x1591
  u8 route_start_index;  // 0x1592
  u8 b1593;              // 0x1593, counts up to g_unk0093ae6c
  u32 shadow_joint_mask; // 0x1594
  u8 pad1598[0x159c - 0x1598];
  i16 terrain_contact_mask;    // 0x159c
  u16 shadow_pitch;            // 0x159e
  u16 shadow_roll;             // 0x15a0
  u16 surface_pitch;           // 0x15a2
  u16 surface_roll;            // 0x15a4
  u16 tilt_target_pitch;       // 0x15a6
  u16 tilt_target_roll;        // 0x15a8
  u16 previous_movement_angle; // 0x15aa
  i16 s15ac;                   // 0x15ac
  u8 b15ae;                    // 0x15ae
  u8 pad15af[0x15b0 - 0x15af];
  i16 character_id;         // 0x15b0
  i16 route_character_id;   // 0x15b2
  i16 route_item_index;     // 0x15b4
  i16 room;                 // 0x15b6, PortalGameObject
  i16 s15b8;                // 0x15b8, platform id compared with LevSafePlatID
  i16 excluded_platform_id; // 0x15ba
  i16 platform_id;          // 0x15bc, -1 = none (PlatOnOff index)
  u8 ai_frame_event;        // 0x15be
  u8 dont_draw_frames;      // 0x15bf
  u8 contact_count;         // 0x15c0
  u8 b15c1;                 // 0x15c1, GameObjectDimensions
  u8 b15c2;                 // 0x15c2, AddGameObject: 2
  u8 reflection_enabled;    // 0x15c3
  u8 reflection_active;     // 0x15c4
  u8 b15c5;                 // 0x15c5
  u8 hitpoints;             // 0x15c6, max
  i8 current_hp;            // 0x15c7
  u8 b15c8;                 // 0x15c8
  u8 attack_override;       // 0x15c9, Action_AttackOpponent
  u8 b15ca;                 // 0x15ca, ResetPlayerAI: 0
  u8 b15cb;                 // 0x15cb
  u8 b15cc;                 // 0x15cc
  u8 route_search_index;    // 0x15cd
  i16 safe_platform_id;     // 0x15ce, SetToLastSafePos: -1 = none
  u32 u15d0;                // 0x15d0
  f32 f15d4;                // 0x15d4
  u8 pad15d8[0x15e8 - 0x15d8];
  GameObject_s *opponent;      // 0x15e8, Action_SetOpponent
  GameObject_s *last_attacker; // 0x15ec, Condition_BeenHitBy
  u8 pad15f0[0x15f4 - 0x15f0];
  void *p15f4; // 0x15f4
  u8 pad15f8[0x15fc - 0x15f8];
  void *p15fc;   // 0x15fc
  i16 bolt_type; // 0x1600
  u8 pad1602[0x1604 - 0x1602];
  f32 ai_elapsed_time;                // 0x1604
  nuvec_s saved_position;             // 0x1608
  f32 f1614;                          // 0x1614
  struct GIZFORCE_s *gizforce_target; // 0x1618
  struct GIZDIG_s *dig;               // 0x161c
  u8 pad1620[0x1624 - 0x1620];
  void *gizforce_target_object;              // 0x1624
  struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
  i16 s162c;                                 // 0x162c
  u8 pad162e[0x1634 - 0x162e];
  i16 weapon_anim; // 0x1634
  u8 pad1636[0x1638 - 0x1636];
  i16 shoot_anim; // 0x1638
  u8 pad163a[0x1640 - 0x163a];
  i16 jump_animation; // 0x1640
  i16 land_animation; // 0x1642
  u8 pad1644[0x1648 - 0x1644];
};

// PART_s: +0x30 position, +0x80 vector passed to NuVecMag, +0xd4 owner.
struct PART_s {
  u8 pad0[0x30];
  nuvec_s pos; // 0x30
  u8 pad1[0x80 - 0x3c];
  nuvec_s v80; // 0x80
  u8 pad2[0xa4 - 0x8c];
  nuvec_s impact_position; // 0xa4
  nuvec_s impact_normal;   // 0xb0
  u8 pad2b[0xd4 - 0xbc];
  GameObject_s *objd4; // 0xd4
  u8 padd8[0xe0 - 0xd8];
  f32 radius; // 0xe0
  u8 pade4[0x100 - 0xe4];
  f32 f100; // 0x100, ThermalDetonator: beep while in (0, 1)
  u8 pad104[0x10c - 0x104];
  u32 flags10c; // 0x10c, KillPart: 0x20000 = owns debris
  u8 pad110[0x148 - 0x110];
  u32 flags148;         // 0x148
  void *source_special; // 0x14c
  struct {
    void *scene; // 0x150
    u32 pad[2];
  } special; // 0x150
  u8 pad15c[0x1c4 - 0x15c];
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
  u8 pad210[0x216 - 0x210];
  i8 force_player_mask; // 0x216
  u8 pad217[0x219 - 0x217];
  u8 surface219; // 0x219, terrain surface hit (0x1c = kill)
  u8 b21a;       // 0x21a, PartDraw_Flickerer: bits 0 and 1
  u8 pad21b[0x22c - 0x21b];
  union {
    f32 reflection_height; // 0x22c
    f32 f22c;              // 0x22c, PartImpact_Brick counts up to a limit
  };
  u8 pad230[0x250 - 0x230];
};

// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
