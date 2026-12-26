#pragma once
// AI script system types; only fields with evidence.

#include "../../nu2api/nu3d/nuspecial.h"
#include "../../nu2api/nucore/nulist.h"
#include "../gameobject_unk.h"

struct AISYS_s;
struct AISCRIPT_s;
struct AIPATH_s;
struct AIPATHCNX_s;
struct APIOBJECT_s;
struct AISCRIPTPROCESS_s;
struct AIAREA_s;
struct AILOCATOR_s;
struct AILOCATORSET_s;
struct AILOCALMESSAGE_s;

struct AICREATURE_s;
struct AIPATHSYS_s;
struct AIANTINODE;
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
  u32 unknown_24;                  // 0x24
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

// Per-character route cursor. This type is shared by the AI runtime packet,
// creature spawn records, and formation rows.
typedef struct AIPATHINFO_s {
  AIPATH_s *path;
  AIPATHCNX_s *connection;
  u8 direction;
  u8 path_index;

  u16 game_flags;
  u16 next_check;

  union {
    u16 flags_word; // 0x0e
    struct {
      u16 on_path : 1;
      u16 was_on_path : 1;
      u16 route_checked : 1;
      u16 narrow_path : 1;
    };
    u8 flags;
  };

  f32 distance;
  f32 width;
  u32 unk_0x18; // Batman only: copied as 7 dwords (rep movsd), role unknown
} AIPATHINFO;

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

struct AISYS_s {                // size 0x16a4
  void *storage;                // 0x00
  VARIPTR storage_end;          // 0x04
  VARIPTR storage_cursor;       // 0x08
  i32 storage_size;             // 0x0c
  u8 pad10[0x21c - 0x10];       // 0x10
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
  u8 pad248[0x1688 - 0x248];    // 0x248
  i32 antinode_count;           // 0x1688
  AIANTINODE *antinodes;        // 0x168c
  u8 pad1690[0x16a0 - 0x1690];
  nugscn_s *scene; // 0x16a0
};

// APIOBJECT_s in ref/saga/src/legoapi/items/base/apiobject.h: a GameObject_s*
// first, position at +0x5c.
struct AISCRIPTPROCESS_s;
struct Unk_AIPacketObj {
  GameObject_s *obj;            // 0x00
  struct AISCRIPTPROCESS_s *ai; // 0x04
  u8 pad0[0x50 - 8];
  struct AICHARMODEL_s *character_model; // 0x50, model id (i16) first
  struct Unk_GameObject54 *character;    // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s pos5c; // 0x5c
  u8 pad68[0x1b4 - 0x68];
  nuvec_s last_safe_pos; // 0x1b4
  u8 pad1c0[0x1cc - 0x1c0];
  nuvec_s respawn_pos; // 0x1cc
  u8 pad1d8[0x1f8 - 0x1d8];
  u32 flags1f8; // 0x1f8, Condition_Side
  u32 flags1fc; // 0x1fc, bit 0: in use
  u8 pad200[0x230 - 0x200];
  f32 viewdistance;  // 0x230
  f32 heardistance;  // 0x234
  f32 maxviewheight; // 0x238
  f32 minviewheight; // 0x23c
  u8 pad240[0x24c - 0x240];
  char b24c; // 0x24c, Action_SetLocator "indexed" suffix (0xff = none)
  u8 pad24d[0x257 - 0x24d];
  char b257; // 0x257
  u8 pad258[0x259 - 0x258];
  u8 b259; // 0x259, line-of-sight index
};

struct AIPACKET_s {
  u8 pad0[0xa8];
  union {
    char *locator_name;          // 0xa8, EngageLocator default
    struct AILOCATOR_s *locator; // 0xa8, Action_SetLocator
  };
  u8 padac[0xd0 - 0xac];
  Unk_AIPacketObj *pd0; // 0xd0
  Unk_AIPacketObj *pd4; // 0xd4
  u8 pad1[0xe4 - 0xd8];
  Unk_AIPacketObj *pe4; // 0xe4
  u8 pade8[0x120 - 0xe8];
  f32 mover_height; // 0x120
  u8 pad124[0x138 - 0x124];
  u8 origin_index; // 0x138, into AISYS_s +0x224 (0xa8-byte entries)
  u8 pad139[0x13f - 0x139];
  u8 goal_speed_mode; // 0x13f
  u8 pad140[0x144 - 0x140];
  struct AIGROUP_s *group; // 0x144
  u8 group_member_index;   // 0x148
  u8 group_column;         // 0x149
  u8 group_row;            // 0x14a
  u8 pad14b[0x14c - 0x14b];
  nuvec_s pos14c;             // 0x14c, Action_SetLocator nearest origin
  AIPATHINFO path_info;       // 0x158
  nuvec_s last_path_position; // 0x174, AIMoveInstruction target
  u8 pad180[0x184 - 0x180];
  f32 movement_param; // 0x184
  u8 pad188[0x1ec - 0x188];
  nuvec_s *look_target; // 0x1ec
  union {
    u32 movement_event_flags; // 0x1f0
    struct {
      u32 movement_mode : 3; // 0x1f0 bits 0-2, AIMoveInstruction
      u32 : 6;
      u32 circle_clockwise : 1; // 0x1f0 bit 9, Action_CircleLocator
      u32 : 1;
      u32 got_opponent : 1; // 0x1f0 bit 11, Action_SetSide clears it with pe4
    };
  };
  u8 pad1f4[0x1fc - 0x1f4];
  u32 cnx_capabilities; // 0x1fc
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
  char *derived_from; // ??
  u32 unkown;         // ?? NOTE: Could be before or after derived_from
  NULISTHDR states;   // 0x14
  AISCRIPTPARAMS params[4];
  AISTATE *base_state;
  u32 is_level_script : 1;
  u32 is_derived : 1;
  u32 is_derived_from_level_script : 1;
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
  u32 check_global_scripts : 1;
  u32 check_level_scripts : 1;
  NULISTHDR conditions;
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
  u16 unknown_b2; // 0xb6

  u8 interrupt_priority;
  u8 interrupt_id;

  u16 action_data_7;

  f32 interrupt_timer;
  AISTATE *interrupt_state;
  AISTATE *return_to_state;

  AILOCALMESSAGE_s *local_messages;
} AISCRIPTPROCESS;

typedef Unk_AIPacketObj *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);

// GLOBAL: LEGOBATMAN 0x00ad695c
extern AIGETNAMEDAPIOBJECT *GetNamedAPIObjectFn;

f32 AIParamToFloat(AISCRIPTPROCESS_s *process, char *str);
f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS_s *process, char *str);
i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *process, char *name);
void AIScriptProcess(AISYS_s *sys, GameObject_s *obj, AISCRIPTPROCESS_s *packet,
                     AISCRIPTPROCESS_s *process, f32 elapsed);
