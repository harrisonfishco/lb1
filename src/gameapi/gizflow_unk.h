// gameapi/gizflow_unk.h: the gizmo flow records.

#pragma once

#include "../nu2api/nu2api_types.h"

struct GIZMOSYS_s;

// TCS layout, from saga-pc legoapi/gizmo/base/gizflow.h
struct FLOWBOX {        // size 0x20
  u8 parent_count;      // 0x00
  u8 loop_parent_count; // 0x01
  u8 child_count;       // 0x02
  u8 type;              // 0x03

  union { // size 0x4
    i32 runtime_id;

    struct {                          // size 0x4
      u8 ai_trigger_group;            // 0x04
      u8 unknown_05_trigger_group[3]; // 0x05
    };
  }; // 0x04

  u8 last_process_frame; // 0x08
  u8 loop_checksum;      // 0x09

  union { // size 0x2
    u16 state_flags;

    struct {                     // size 0x2
      u16 enabled : 1;           // 0x0a:0
      u16 finished : 1;          // 0x0a:1
      u16 start_invisible : 1;   // 0x0a:2
      u16 end_invisible : 1;     // 0x0a:3
      u16 end_deactivated : 1;   // 0x0a:4
      u16 latched : 1;           // 0x0a:5
      u16 reverse : 1;           // 0x0a:6
      u16 reverse_invisible : 1; // 0x0a:7
      u16 triggered : 1;         // 0x0a:8
      u16 monitor_inputs : 1;    // 0x0a:9
      u16 output_state : 1;      // 0x0a:10
      u16 unk0b : 1;             // 0x0a:11
      u16 output_only : 1;       // 0x0a:12
      u16 story_mode : 1;        // 0x0a:13
      u16 freeplay : 1;          // 0x0a:14
    };
  }; // 0x0a

  union {
    void *data;                      // 0x0c
    u8 *condition_data;              // 0x0c
    struct FLOWBOXACTION_s *actions; // 0x0c
  };
  FLOWBOX **parents;  // 0x10
  FLOWBOX **children; // 0x14
  u8 *output_indices; // 0x18
  char *name;         // 0x1c
};

struct GIZFLOW_s {        // size 0x10
  GIZMOSYS_s *gizmo_sys;  // 0x0
  i32 flowbox_count;      // 0x4
  FLOWBOX *flowboxes;     // 0x8
  u8 frame;               // 0xc
  u8 pointers_need_reset; // 0xd
};

struct GIZACTIONDEFN_s {
  char *name;
  void *action;
  void (*load)(GIZFLOW_s *gizflow, FLOWBOX *flowbox, char **parameters,
               i32 parameter_count);
};
