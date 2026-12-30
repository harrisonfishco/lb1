// gameapi/ai/aitriggerset_unk.h: AITRIGGERSET_s, AITRIGGERSETSYS_s.

#pragma once

#include "../gizflow_unk.h"
#include "../gizmo_unk.h"
#include "aisys_unk.h"

// A set of up to 8 gizmos that the characters work together.
struct AITRIGGERSET_s {   // size 0x254
  FLOWBOX *flowbox;       // 0x00
  GIZMO_s *triggers[8];   // 0x04
  AILOCATOR_s targets[8]; // 0x24
  i8 trigger_indices[8];  // 0x244, object index per trigger, -1 = none
  u8 trigger_count;       // 0x24c
  u8 pad24d[0x24e - 0x24d];
  u16 occupied; // 0x24e, a bit per trigger
  u16 flags;    // 0x250
  u8 pad252[0x254 - 0x252];
};

struct AITRIGGERSETSYS_s { // size 0x4b04
  AITRIGGERSET_s sets[32];
  i8 assigned_set[64];     // 0x4a80, by object index
  i8 assigned_trigger[64]; // 0x4ac0
  u8 pad4b00[4];
};
