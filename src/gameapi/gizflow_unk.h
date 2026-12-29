// gameapi/gizflow_unk.h: the gizmo flow records.

#pragma once

#include "../nu2api/nu2api_types.h"

struct GIZMOSYS_s;

struct FLOWBOX;
struct FLOWBOX_s;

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
  void (*load)(GIZFLOW_s *gizflow, FLOWBOX_s *flowbox, char **parameters,
               i32 parameter_count);
};
