// gameapi/chainnode_unk.h: the list nodes that unk_0058b6d0.cpp and
// unk_005912b0.cpp share.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "gameapi_types.h"

struct ChainNode {
  char pad0[8];
  ChainNode *next;
  ChainNode *prev;
};

// ChainOwnerB with its list of live blocks.
struct ChainTracked : ChainOwnerB {
  ChainNode *head; // 0x484
  ChainNode *cur;
  ChainNode *sub;
  void WalkChain();
};
