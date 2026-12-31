#pragma once

#include "../nu2api/nucore/common.h"

// Level title override: text idx is shown when the object's level pointer
// equals *key and the camera bit is in mask. Ends with a zero key.
struct Unk60f530Entry {
  i32 *key;
  u32 mask;
  u16 idx;
};
