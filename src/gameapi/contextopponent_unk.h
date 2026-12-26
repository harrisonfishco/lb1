#pragma once
// What a context move acts on: a character or a blowup.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct BlowupTarget_s;

typedef struct CONTEXTOPPONENT_s {
  GameObject_s *object;   // 0x00
  BlowupTarget_s *blowup; // 0x04
  u32 pad08[2];
} CONTEXTOPPONENT;
