// Where a character is on an AI path.

#pragma once

#include "../../nu2api/nucore/common.h"

struct AIPATH_s;
struct AIPATHCNX_s;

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
  AIPATHCNX_s *weighted_connection; // Batman only: where the character's
                                    // weight was last added (Unk_006a7820)
} AIPATHINFO;
