#pragma once
// AI script system types; only fields with evidence.

#include "../../nu2api/nu3d/nuspecial.h"
#include "../../nu2api/nucore/nulist.h"
#include "../gameobject_unk.h"
#include "aipathinfo_unk.h"

struct AISYS_s;
struct AISCRIPT_s;
struct AIPATH_s;
struct AIPATHCNX_s;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AISCRIPTPROCESS_s;
struct AIAREA_s;
struct AILOCATOR_s;
struct AILOCATORSET_s;
struct AILOCALMESSAGE_s;

struct AICREATURE_s;
struct AIPATHSYS_s;
struct nugscn_s;

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {  // size 0x4
  u8 node_index;           // 0x0
  u8 unknown_1;            // 0x1
  i16 special_route_index; // 0x2
};

struct AIPATHROUTE_s {   // size 0x28
  char *name;            // 0x00
  u8 *node_routes;       // 0x04
  u8 *node_directions;   // 0x08
  u8 *exit_nodes;        // 0x0c
  u8 route_count;        // 0x10
  u8 exit_node_count;    // 0x11
  u8 pad_12[2];          // 0x12
  u8 **route_nodes;      // 0x14
  u32 character_mask[4]; // 0x18
};

struct AIPATHCNX_s {               // size 0x28
  u32 traversal_flags[2];          // 0x00
  u32 original_traversal_flags[2]; // 0x08
  u8 node_indices[2];              // 0x10
  i16 rotation;                    // 0x12
  u16 route_mask;                  // 0x14
  u8 open;                         // 0x16
  u8 last_search_checksum;         // 0x17
  f32 distance;                    // 0x18
  f32 horizontal_distance;         // 0x1c
  f32 max_horizontal_distance;     // 0x20
  f32 extra_cost;                  // 0x24, for route searches
};

struct AIPATHNODE_s {          // size 0x5c
  char *name;                  // 0x00
  NUVEC position;              // 0x04
  f32 radius;                  // 0x10
  f32 radius_squared;          // 0x14
  f32 min_height;              // 0x18
  f32 min_height_offset;       // 0x1c
  f32 max_height;              // 0x20
  f32 max_height_offset;       // 0x24
  u8 connection_count;         // 0x28
  u8 flags;                    // 0x29
  u8 has_special;              // 0x2a
  u8 runtime_flags;            // 0x2b
  i16 path_flags;              // 0x2c
  u8 distance_cache_nodes[2];  // 0x2e
  u8 special_route_index;      // 0x30
  u8 pad_31[3];                // 0x31
  AIPATHCNX_s **connections;   // 0x34
  f32 distance_cache[2];       // 0x38
  nuhspecial_s special_handle; // 0x40
  NUVEC special_position;      // 0x4c
  u16 route_membership_mask;   // 0x58
  u16 route_boundary_mask;     // 0x5a
};

struct AIPATH_s {                   // size 0xa8
  char name[0x10];                  // 0x00
  u8 node_count;                    // 0x10
  u8 flags;                         // 0x11
  u16 connection_count;             // 0x12
  u8 route_count;                   // 0x14
  u8 index;                         // 0x15
  u8 unknown_16[2];                 // 0x16
  u8 updated_node_bits[0x20];       // 0x18
  u8 previous_inside_node_bits[32]; // 0x38
  u8 inside_node_bits[0x20];        // 0x58
  u8 search_checksum;               // 0x78
  u8 search_reset_node;             // 0x79
  u8 special_route_count;           // 0x7a
  u8 unknown_7b;                    // 0x7b
  AIPATHNODE_s *nodes;              // 0x7c
  AIPATHCNX_s *connections;         // 0x80
  u8 **route_matrix;                // 0x84
  AIPATHROUTE_s *routes;            // 0x88
  AIPATHNODELINK_s *special_routes; // 0x8c
  NUVEC bounds_min;                 // 0x90
  NUVEC bounds_max;                 // 0x9c
};

struct AIPATHSPECIALROUTE_s { // size 0x8
  u8 path_count;              // 0x0
  u8 pad01[3];
  AIPATH_s **paths; // 0x4
};

struct AIPATHSYS_s {                    // size 0x10
  u8 path_count;                        // 0x00
  u8 pad01;                             // 0x01
  u16 special_route_count;              // 0x02
  AIPATH_s **paths;                     // 0x04
  AIPATH_s *active_path;                // 0x08
  AIPATHSPECIALROUTE_s *special_routes; // 0x0c
};

struct AIAREA_s {        // size 0x40
  char name[0x10];       // 0x00
  nuvec_s position;      // 0x10
  f32 half_width;        // 0x1c
  f32 height;            // 0x20
  f32 half_depth;        // 0x24
  i16 rotation;          // 0x28
  u8 unknown_2a;         // 0x2a
  u8 game_flags;         // 0x2b
  u8 pad2c[0x38 - 0x2c]; // 0x2c
  AISYS_s *system;       // 0x38
  u8 pad3c[4];           // 0x3c
};

struct AILOCATOR_s {    // size 0x44
  char name[0x10];      // 0x00
  nuvec_s position;     // 0x10
  i32 rotation;         // 0x1c
  AIPATHINFO path_info; // 0x20
  i32 rotation_offset;  // 0x3c
  u8 pad40[4];          // 0x40
};

struct AILOCATORSET_s { // size 0x1c
  char name[0x10];      // 0x00
  i8 locator_count;     // 0x10
  u8 pad11[3];          // 0x11
  u8 *locator_entries;  // 0x14
  u8 *assigned;         // 0x18
};

struct AICREATURE_s {           // size 0xa8
  char name[0x10];              // 0x00
  char script_name[0x10];       // 0x10
  nuvec_s position;             // 0x20
  i32 y_rotation;               // 0x2c
  AIPATHINFO path_info;         // 0x30
  i32 flags;                    // 0x4c
  i16 type;                     // 0x50
  i16 variant;                  // 0x52
  u8 count;                     // 0x54
  u8 count_across;              // 0x55
  u8 set;                       // 0x56
  u8 pad57;                     // 0x57
  i32 active_mask;              // 0x58
  f32 x_spacing;                // 0x5c
  f32 z_spacing;                // 0x60
  f32 script_params[4];         // 0x64
  AIAREA_s *activate_area;      // 0x74
  AIAREA_s *area;               // 0x78
  AILOCATOR_s *locator;         // 0x7c
  AILOCATOR_s *respawn_locator; // 0x80
  u8 activation_difficulty;     // 0x84
  i8 min_respawn_count;         // 0x85
  i8 max_respawn_count;         // 0x86
  u8 activation_type;           // 0x87
  f32 min_respawn_time;         // 0x88
  f32 max_respawn_time;         // 0x8c
  f32 start_stagger;            // 0x90
  f32 view_distance;            // 0x94
  f32 hear_distance;            // 0x98
  f32 max_view_height;          // 0x9c
  f32 min_view_height;          // 0xa0
  u8 pada4[4];                  // 0xa4
};

// APIOBJECT_s in ref/saga/src/legoapi/items/base/apiobject.h: a GameObject_s*
// first, position at +0x5c.
struct AISCRIPTPROCESS_s;

struct AIPACKET_s;

// What GameObject_s starts with (saga-pc APIOBJECT).
// Tag kept as tools/unchecked.tsv knows it.
struct Unk_AIPacketObj { // size 0x270
  GameObject_s *obj;     // 0x00
  struct AIPACKET_s *ai; // 0x04
  u8 pad08[0x50 - 0x08];
  struct AICHARMODEL_s *character_model; // 0x50, model id (i16) first
  struct CHARACTERDATA *character;       // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0xac - 0x8c];
  f32 collision_radius; // 0xac
  u8 padb0[0x178 - 0xb0];
  nuvec_s collision_min; // 0x178
  nuvec_s collision_max; // 0x184
  u8 pad190[0x1b4 - 0x190];
  nuvec_s last_safe_position; // 0x1b4
  u8 pad1c0[0x1cc - 0x1c0];
  nuvec_s respawn_position; // 0x1cc
  f32 respawn_timer;        // 0x1d8
  f32 bounds_radius;        // 0x1dc
  f32 bounds_half_height;   // 0x1e0
  u8 pad1e4[0x1e8 - 0x1e4];
  unsigned __int64 collision_identity_mask; // 0x1e8
  unsigned __int64 collision_contact_mask;  // 0x1f0
  u32 motion_flags;                         // 0x1f8, Condition_Side
  union {
    u32 flags; // 0x1fc, bit 0: in use
    struct {
      u32 : 7;
      u32 player_controlled : 1; // 0x80
      u32 : 9;
      u32 ignore_antinodes : 1; // bit 17
    };
  };
  u8 pad200[0x20c - 0x200];
  nuhspecial_s collision_special; // 0x20c
  u8 pad218[0x22c - 0x218];
  f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
  f32 view_distance;                 // 0x230
  f32 hear_distance;                 // 0x234
  f32 max_view_height;               // 0x238
  f32 min_view_height;               // 0x23c
  f32 ai_visibility_extension;       // 0x240
  u8 pad244[0x246 - 0x244];
  u16 movement_angle; // 0x246
  u8 pad248[0x24a - 0x248];
  i16 supporting_platform_id; // 0x24a
  i8 locator_name_index; // 0x24c, Action_SetLocator "indexed" suffix (-1: none)
  i8 ground_flags;       // 0x24d
  u8 pad24e[0x257 - 0x24e];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259, line-of-sight index
  u8 pad25a[0x25e - 0x25a];
  u16 collision_priority;          // 0x25e
  u16 resolved_collision_priority; // 0x260
  u8 pad262[0x264 - 0x262];
  APIOBJECT_s *collision_link;               // 0x264
  unsigned __int64 collision_exclusion_mask; // 0x268
};

struct AIROW_s {                // size 0x38
  AIPATHINFO path_info;         // 0x00
  nuvec_s position;             // 0x1c
  i32 rotation;                 // 0x28
  AIPATHCNX_s *next_connection; // 0x2c
  u8 next_direction;            // 0x30
  u8 is_alive;                  // 0x31
  u8 pad32[2];
  union {
    u32 flags; // 0x34
    struct {
      u32 is_clockwise : 1;
      u32 is_turning : 1;
    };
  };
};

struct AIGROUP_s {     // size 0x144
  APIOBJECT_s *leader; // 0x000
  i16 rotation_speed;  // 0x004
  u8 row_count;        // 0x006
  u8 member_count;     // 0x007
  u8 count_across;     // 0x008
  u8 pad09[3];
  APIOBJECT_s *members[16]; // 0x00c
  i32 member_is_alive;      // 0x04c
  union {
    u32 flags; // 0x050
    struct {
      u32 flags_bits_0_1 : 2;
      u32 is_reversed : 1;
      u32 is_in_formation : 1;
      u32 is_row_turning : 1;
    };
  };
  AIROW_s rows[4]; // 0x054
  f32 radius;      // 0x134
  f32 x_spacing;   // 0x138
  f32 z_spacing;   // 0x13c
  f32 max_speed;   // 0x140
};

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
struct AIANTINODE {            // size 0x58
  NUVEC position;              // 0x00
  f32 radius;                  // 0x0c
  f32 min_y;                   // 0x10
  f32 min_y_offset;            // 0x14
  f32 max_y;                   // 0x18
  f32 max_y_offset;            // 0x1c
  nuhspecial_s special_handle; // 0x20
  NUVEC special_position;      // 0x2c
  i32 rotation;                // 0x38
  i32 rotation_offset;         // 0x3c
  f32 base_radius;             // 0x40
  f32 base_height;             // 0x44
  u8 enabled;                  // 0x48
  u8 game_flags;               // 0x49
  u8 type;                     // 0x4a
  u8 has_special;              // 0x4b
  u8 unknown_4c_b[0x4];        // 0x4c

  union { // size 0x8

    struct {              // size 0x8
      u8 special_type;    // 0x50
      u8 unknown_51[0x7]; // 0x51
    };

    i64 object_mask; /* the grabber's single-frame node: the objects it keeps
                        away */

    u32 excluded_character_types[2]; /* one bit per object id */
  }; // 0x50
};

struct AISYS_s {                // size 0x16a4
  void *storage;                // 0x00
  VARIPTR storage_end;          // 0x04
  VARIPTR storage_cursor;       // 0x08
  i32 storage_size;             // 0x0c
  VARIPTR script_buffer;        // 0x10
  VARIPTR script_buffer_end;    // 0x14
  VARIPTR script_buffer_start;  // 0x18
  char *script_names[0x80];     // 0x1c, ends with a NULL
  AIPATHSYS_s *path_sys;        // 0x21c
  i32 creature_count;           // 0x220
  AICREATURE_s *creatures;      // 0x224
  NULISTHDR scripts;            // 0x228
  i32 locator_count;            // 0x230
  AILOCATOR_s *locators;        // 0x234
  i32 locator_set_count;        // 0x238
  AILOCATORSET_s *locator_sets; // 0x23c
  i32 area_count;               // 0x240
  AIAREA_s *areas;              // 0x244
  AIGROUP_s groups[16];         // 0x248
  i32 antinode_count;           // 0x1688
  AIANTINODE *antinodes;        // 0x168c
  u8 pad1690[2];
  u8 flags1692; // 0x1692, bit 2: referenced scripts are resolved
  u8 pad1693[0x1698 - 0x1693];
  APIOBJECT_s *player_1; // 0x1698
  APIOBJECT_s *player_2; // 0x169c
  nugscn_s *scene;       // 0x16a0
};

typedef struct AISCRIPTPARAMS_s {
  char *name;
  f32 default_val;
} AISCRIPTPARAMS;

typedef struct AISTATE_s {
  NULISTLNK list_node;
  NULISTHDR conditions;
  NULISTHDR actions;
  char *name;
  NULISTHDR ref_scripts;
} AISTATE;

typedef struct AISCRIPT_s {
  NULISTLNK list_node;
  char *name;         // 0x8
  u16 was_replaced;   // 0x0c, a script loaded again took its place
  char *derived_from; // 0x10
  NULISTHDR states;   // 0x14
  AISCRIPTPARAMS params[4];
  AISTATE *base_state;
  union {
    u32 flags; // 0x40
    struct {
      u32 is_level_script : 1;
      u32 is_derived : 1;
      u32 is_derived_from_level_script : 1;
    };
  };
  NULISTHDR ref_scripts;
  NULISTHDR condition_macros;
  NULISTHDR action_macros;
} AISCRIPT;

typedef struct AISCRIPTPROCESSSTACK_s {
  f32 complex_params[4];
  u8 is_first_time_state;
  u8 force_complex_eval;
} AISCRIPTPROCESSSTACK;

typedef struct AIREFSCRIPT_s {
  NULISTLNK list_node;
  char *name;
  struct AISCRIPT_s *script;
  char *return_state_name;
  struct AISTATE_s *return_state;
  union {
    u32 flags; // 0x18
    struct {
      u32 check_global_scripts : 1;
      u32 check_level_scripts : 1;
    };
  };
  NULISTHDR conditions; // 0x1c
} AIREFSCRIPT;

typedef struct AISCRIPTPROCESS_s {
  AISCRIPT *base_script;
  AISCRIPT *script;

  AISTATE *state;
  NULISTLNK *action_node;
  AISTATE *next_state;
  f32 params[4];
  f32 script_timer;

  AISCRIPTPROCESSSTACK param_stack[2];

  u32 is_first_time_action : 1;
  u32 is_disabled : 1;
  u32 unknown_flag_4 : 1;

  AIREFSCRIPT *active_refs[4];
  i32 active_ref_count;

  union {
    u8 action_data_1;
    u8 hold_special_button;
  };
  u8 action_data_2;
  u16 action_data_6;
  union {
    void *action_data_3;
    APIOBJECT_s *override_control_object;
    i32 speeder_ahead_latched;
  };
  union {
    f32 action_data_4;
    f32 follow_direction_fire_range;
    GameObject_s *action_object;
  };
  union {
    f32 action_data_5;
    f32 follow_direction_fire_interval;
  };

  NUVEC action_pos;

  AIPATHINFO path_info; // 0x84, 0x1c bytes in Batman (saga 0x18)

  // Saga's names; every field below sits 4 bytes later than in saga.
  f32 action_timer;     // 0xa0
  AIAREA_s *unknown_a0; // 0xa4
  union {
    AILOCATOR_s *unknown_a4;
    AILOCATOR_s *locator;
  }; // 0xa8
  union {
    AILOCATORSET_s *unknown_a8;
    AILOCATORSET_s *locator_set;
  }; // 0xac
  NUGSPLINE *unknown_ac; // 0xb0

  // Types uncertain.
  union {
    u8 unknown_b0;
    u8 creature_set;
  }; // 0xb4
  u8 if_state : 2; // 0xb5, Action_If/ElseIf/Else
  u16 unknown_b2;  // 0xb6

  u8 interrupt_priority;
  u8 interrupt_id;

  u16 action_data_7;

  f32 interrupt_timer;
  AISTATE *interrupt_state;
  AISTATE *return_to_state;

  AILOCALMESSAGE_s *local_messages;
} AISCRIPTPROCESS;

// saga-pc's AIPACKET with every AIPATHINFO 4 bytes larger, so the fields after
// 0x158 sit +4 and after 0x1cc +8.
struct AIPACKET_s {                      // size 0x29c
  AISCRIPTPROCESS_s process;             // 0x00
  AIPACKET_s *alternate_processor;       // 0xcc
  APIOBJECT_s *owner;                    // 0xd0
  APIOBJECT_s *nearest_opponent;         // 0xd4
  f32 nearest_opponent_range;            // 0xd8
  APIOBJECT_s *pending_nearest_opponent; // 0xdc
  f32 pending_nearest_opponent_range;    // 0xe0
  APIOBJECT_s *opponent;                 // 0xe4
  f32 opponent_range;                    // 0xe8
  APIOBJECT_s *pending_opponent;         // 0xec
  f32 pending_opponent_range;            // 0xf0
  APIOBJECT_s *dont_avoid_character;     // 0xf4
  u8 padf8[0x104 - 0xf8];
  nuvec_s movement_destination;   // 0x104
  f32 movement_stopping_distance; // 0x110
  nuvec_s movement_position;      // 0x114
  f32 mover_height;               // 0x120
  i16 inside_path_node;           // 0x124
  i16 animation_override_from;    // 0x126
  i16 animation_override_to;      // 0x128
  u8 pad12a[0x130 - 0x12a];
  u32 route_mask_low;   // 0x130
  u32 route_mask_high;  // 0x134
  u8 creature_index;    // 0x138, into AISYS_s::creatures
  u8 path_update_flag;  // 0x139
  u16 available_routes; // 0x13a
  u8 current_route;     // 0x13c
  u8 next_route;        // 0x13d
  u8 reset_mode;        // 0x13e, 2: active
  u8 goal_speed_mode;   // 0x13f
  u8 pad140[0x142 - 0x140];
  u8 nearest_node_probe;        // 0x142, next node AIBugNearestNode measures
  u8 nearest_node;              // 0x143, into path_info.path->nodes
  AIGROUP_s *group;             // 0x144
  u8 group_member_index;        // 0x148
  u8 group_column;              // 0x149
  u8 group_row;                 // 0x14a
  u8 movement_target_direction; // 0x14b
  nuvec_s terrain_origin;       // 0x14c, Action_SetLocator nearest origin
  AIPATHINFO path_info;         // 0x158
  nuvec_s last_path_position;   // 0x174, AIMoveInstruction target
  AIPATHNODE_s *goal_path_node; // 0x180
  f32 movement_instruction_parameter;          // 0x184
  void *path_target;                           // 0x188
  AIPATHCNX_s *movement_target;                // 0x18c
  f32 antinode_timer;                          // 0x190
  AIPATHCNX_s *intersection_connection;        // 0x194
  AIPATHCNX_s *intersection_target_connection; // 0x198
  nuvec_s right_diversion;                     // 0x19c
  nuvec_s left_diversion;                      // 0x1a8
  void *respawn_locator;                       // 0x1b4
  nuvec_s fallback_destination;                // 0x1b8
  f32 fallback_stopping_distance;              // 0x1c4
  f32 movement_parameter;                      // 0x1c8
  u8 pad1cc[0x1d0 - 0x1cc];
  AIPATHINFO fallback_path_info; // 0x1d0
  nuvec_s *movement_look_target; // 0x1ec
  union {
    u32 flags; // 0x1f0
    struct {
      u32 movement_mode : 3; // bits 0-2, AIMoveInstruction
      u32 : 6;
      u32 circle_clockwise : 1; // bit 9, Action_CircleLocator
      u32 : 1;
      u32 opponent_is_a_threat : 1;         // bit 11
      u32 pending_opponent_is_a_threat : 1; // bit 12
      u32 : 1;
      u32 draws_attention : 1;    // bit 14
      u32 antinode_clockwise : 1; // bit 15
      u32 : 1;
      u32 needs_line_of_sight : 1; // bit 17
    };
  };
  u32 navigation_flags;       // 0x1f4
  f32 movement_target_radius; // 0x1f8
  u32 capabilities;           // 0x1fc
  i32 frame_state;            // 0x200
  u32 spawn_count;            // 0x204
  u8 pad208[0x210 - 0x208];
  f32 time_off_path; // 0x210
  f32 turn_x;        // 0x214
  f32 turn_z;        // 0x218
  i32 route_count;   // 0x21c
  union {
    struct {
      i32 route_first;  // 0x220
      i32 route_second; // 0x224
    };
    i32 route_nodes[15]; // 0x220
  };
  i32 route_links[15]; // 0x25c
  i32 reset_route;     // 0x298
};

typedef APIOBJECT_s *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);

extern AIGETNAMEDAPIOBJECT *GetNamedAPIObjectFn;

f32 AIParamToFloat(AISCRIPTPROCESS_s *process, char *str);
f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS_s *process, char *str);
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *process, char *name);
void AIScriptProcess(AISYS_s *sys, GameObject_s *obj, AIPACKET_s *packet,
                     AISCRIPTPROCESS_s *process, f32 elapsed);
