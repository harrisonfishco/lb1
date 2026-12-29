#pragma once
// SFX name lookup (numusic/sfx_unk.c). Alone here: gameapi/sfx_unk.h pulls
// in nuvec.h, which clashes with per-file nuvec_s views.

#include "../nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif
i32 GetSfxId(const char *name);
#ifdef __cplusplus
}
#endif
