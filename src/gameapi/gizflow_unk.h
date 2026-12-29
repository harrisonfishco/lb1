// gameapi/gizflow_unk.h: the gizmo flow records.

#pragma once

#include "../nu2api/nu2api_types.h"

struct GIZMOSYS_s;

struct GIZFLOW_s {
  GIZMOSYS_s *gizmo_sys; // 0x00
};

struct GIZACTIONDEFN_s {
  char *name;
  void *action;
  void *load;
};
