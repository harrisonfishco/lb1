// gameapi/ai/aipathcnxtype_unk.h: AIPATHCNXTYPE_s, a kind of path connection.

#pragma once

#include "../../nu2api/nucore/common.h"

struct AIPATHCNXTYPE_s {
  u32 connection_flag;   // 0x00
  void *context;         // 0x04
  char name[0x40];       // 0x08
  char short_name[0x20]; // 0x48
  u32 flags;             // 0x68
};
