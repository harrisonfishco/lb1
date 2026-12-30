// gameapi/gamecharacterdata_unk.h: what the config of a character sets
// (charconfig_unk.cpp), one record of GCDataList per character.

#pragma once

#include "../nu2api/nucore/common.h"

struct CHARACTERMODEL_s;

struct HEADLIGHT_s {
  u8 pad0[8];
  f32 colour[3];      // 0x08
  f32 angle;          // 0x14
  f32 flash_on_time;  // 0x18
  f32 flash_off_time; // 0x1c
  u8 pad20[4];
  i32 yrot_speed; // 0x24
  u16 xang;       // 0x28
  i8 locator;     // 0x2a
  u8 pad2b[1];
};

struct CHARLAYER_s {
  char name[0x18];           // 0x00
  i16 mask_bit;              // 0x18
  i16 hierarchy_layer_index; // 0x1a
};

struct GAMECHARACTERDATA_s {
  i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                         u32 mask); // 0x00
  CHARLAYER_s *layers;              // 0x04
  char *layer_lookup;               // 0x08
  char *names;                      // 0x0c, one string after the other
  i32 name_count;                   // 0x10
  u32 icon_special[3];              // 0x14, nuhspecial_s of the icon scene
  f32 wheel_front_x;                // 0x20
  f32 wheel_front_z;                // 0x24
  f32 wheel_back_x;                 // 0x28
  f32 wheel_back_z;                 // 0x2c
  i8 awkward_locator[4];            // 0x30
  u8 awkward_type[4];               // 0x34
  f32 awkward_radius[3];            // 0x38, slot 3 overlaps headlights[0]
  HEADLIGHT_s headlights[2];        // 0x44
  u8 pad9c[0xa0 - 0x9c];
  f32 stop_speed;            // 0xa0
  f32 idle_speed;            // 0xa4
  f32 tiptoe_speed;          // 0xa8
  f32 walk_speed;            // 0xac
  f32 run_speed;             // 0xb0
  f32 backwards_factor;      // 0xb4
  f32 air_gravity;           // 0xb8
  f32 hover_height;          // 0xbc
  f32 jump_speed;            // 0xc0
  f32 jump_duration;         // 0xc4
  f32 jump_height;           // 0xc8
  f32 jump_2_speed;          // 0xcc
  f32 jump_2_duration;       // 0xd0
  f32 jump_2_height;         // 0xd4
  f32 acceleration;          // 0xd8
  f32 hover_time;            // 0xdc
  f32 collision_radius;      // 0xe0, GameObjectDimensions
  f32 maxheadturn;           // 0xe4
  f32 maxheadtilt;           // 0xe8
  f32 headrotrate;           // 0xec
  f32 cloak_up_angle;        // 0xf0
  f32 cloak_down_angle;      // 0xf4
  f32 viewrange;             // 0xf8
  f32 heardistance;          // 0xfc
  f32 max_viewheight;        // 0x100
  f32 min_viewheight;        // 0x104
  f32 turn_rate;             // 0x108
  f32 high_speed_turn_rate;  // 0x10c
  f32 speed_up_time;         // 0x110
  f32 slow_down_time;        // 0x114
  f32 jump_move_speed_scale; // 0x118
  f32 loop_height;           // 0x11c
  f32 blobshadow_size;       // 0x120
  f32 weight;                // 0x124
  f32 stun_die_chance;       // 0x128
  f32 die_air_punch_chance;  // 0x12c
  f32 banking;               // 0x130
  f32 banking2;              // 0x134
  f32 thrust_draw_scale;     // 0x138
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
  u32 abilities; // 0x140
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
      u32 : 13;
      u32 floating : 1; // 0x14c bit 13
      u32 flying : 1;   // 0x14c bit 14
      u32 : 1;
      u32 b14c_16 : 1; // 0x14c bit 16
      u32 : 4;
      u32 b14c_21 : 1; // 0x14c bit 21
      u32 : 3;
      u32 b14c_25 : 1; // 0x14c bit 25
    };
  };
  union {
    u32 flags150; // 0x150
    u8 b150;      // 0x150 low byte, bit 1: Player_HasFastBuild
  };
  u32 layer_mask_special;     // 0x154
  u32 layer_mask;             // 0x158
  u32 layer_mask_medium;      // 0x15c
  u32 layer_mask_low;         // 0x160
  u32 layer_mask_dead;        // 0x164
  u32 ride_layers_off;        // 0x168
  f32 mediumres_swapdist;     // 0x16c
  f32 lowres_swapdist;        // 0x170
  u32 shadow_locators;        // 0x174, bit per locator
  u32 thrust_locators;        // 0x178
  u32 splat_locators;         // 0x17c
  f32 ai_update_distance[4];  // 0x180
  u8 ai_update_interval[4];   // 0x190
  i16 sfx_misc[6];            // 0x194
  i16 sfx_die;                // 0x1a0
  i16 sfx_hurt;               // 0x1a2
  i16 sfx_doomed;             // 0x1a4
  i16 sfx_grunt;              // 0x1a6
  i16 sfx_engine;             // 0x1a8
  i16 sfx_shoot;              // 0x1aa
  u16 sfx_footstep;           // 0x1ac
  i16 sfx_chatter;            // 0x1ae
  i16 sfx_sabre;              // 0x1b0
  i16 sfx_punch;              // 0x1b2
  i16 sfx_punch_hit;          // 0x1b4
  i16 sfx_beepbeep;           // 0x1b6
  i16 sfx_phobia;             // 0x1b8
  i16 sfx_land_normal;        // 0x1ba
  i16 sfx_land_lunge;         // 0x1bc
  i16 sfx_land_slam;          // 0x1be
  i16 sfx_land_combatroll;    // 0x1c0
  i16 sfx_siren;              // 0x1c2
  i16 bolt_type;              // 0x1c4
  i16 bolt_type_2;            // 0x1c6
  i16 s1c8;                   // 0x1c8
  i16 weapon_model;           // 0x1ca
  i16 default_items[5];       // 0x1cc
  i16 rider_action;           // 0x1d6
  u16 coin_value;             // 0x1d8
  u8 blobshadow_alpha;        // 0x1da
  i8 grapple_gun_locator;     // 0x1db
  i8 defined_locators[0x10];  // 0x1dc
  i8 weapon_locator[4];       // 0x1ec
  i8 weapon_shoot_locator[4]; // 0x1f0
  i8 streak_col[4];           // 0x1f4
  i8 streak_joints[4][2];     // 0x1f8
  u8 streak_time[4];          // 0x200
  i8 hose_locators[4];        // 0x204
  i8 hand_locators[2];        // 0x208
  i8 grapple_locator[2];      // 0x20a
  i8 pivot_locator_1;         // 0x20c
  i8 pivot_locator_2;         // 0x20d
  i8 backpack_locators[2];    // 0x20e
  i8 debris_locators[2];      // 0x210
  i8 rocket_locator;          // 0x212
  i8 shield_locator;          // 0x213
  i8 head_locator;            // 0x214
  i8 collision_locator;       // 0x215
  i8 thingy_locator;          // 0x216
  i8 helmet_locator;          // 0x217
  i8 hat_locator;             // 0x218
  i8 throw_locator;           // 0x219
  i8 ride_locator;            // 0x21a
  i8 poo_locator;             // 0x21b
  i8 boost_locator;           // 0x21c
  i8 head_joint;              // 0x21d
  i8 cloak_joint;             // 0x21e
  i8 cloak_joint_2;           // 0x21f
  i8 place_locator;           // 0x220
  i8 extra_character_locator; // 0x221
  i8 charplatform_locator;    // 0x222
  i8 cable_locator;           // 0x223
  i8 attracto_count_locator;  // 0x224
  i8 attracto_suck_locator;   // 0x225
  u8 hit_points;              // 0x226
  u8 shield_hit_points;       // 0x227
  i8 hair_layer;              // 0x228
  i8 hat_layer;               // 0x229
  i8 cape_layer;              // 0x22a
  union {
    i8 movement_type; // 0x22b
    u8 hover_fall_mode;
  };
  i8 backpack_layers[4]; // 0x22c
  u8 wheel_pivot;        // 0x230
  u8 pad231;
  u8 phobias;             // 0x232
  u8 chatter_delay;       // 0x233
  i8 security_guard;      // 0x234
  i8 security_access;     // 0x235
  i8 detonator_type;      // 0x236
  u8 transformatron_type; // 0x237, 1-based index into 0x00ac73b8
  i16 dance_action;       // 0x238
  u8 pad23a[0x23c - 0x23a];
  u8 layer_count; // 0x23c
  u8 pad23d[0x240 - 0x23d];
};

// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;
