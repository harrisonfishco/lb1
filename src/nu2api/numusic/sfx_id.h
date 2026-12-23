#pragma once
// SFX name lookup (numusic/sfx_unk.cpp). Alone here: gameapi/sfx_unk.h pulls
// in nuvec.h, which clashes with per-file nuvec_s views.

#include "../nucore/common.h"

extern "C" i32 GetSfxId(const char *name);
