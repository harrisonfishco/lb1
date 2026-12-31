// gameapi/gameobjects_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include <string.h>

i32 g_unk0095f474 = -1;
i32 g_unk0095f478 = -1;
i32 g_unk0095f47c = -1;
i32 g_unk0095f480 = -1;
i32 g_unk0095f484 = -1;
i32 g_unk0095f488 = -1;
i32 g_unk0095f48c = -1;
i32 g_unk0095f490 = -1;
i32 g_unk0095f494 = -1;
i32 g_unk0095f498 = -1;
i32 g_unk0095f49c = -1;
i32 g_unk0095f4a0 = -1;
i32 g_unk0095f4a4 = -1;
i32 g_unk0095f4a8 = -1;
i32 g_unk0095f4ac = -1;
i32 g_unk0095f4b0 = -1;
i32 g_unk0095f4b4 = -1;
i32 g_unk0095f4b8 = -1;
i32 g_unk0095f4bc = -1;
i32 g_unk0095f4c0 = -1;
i32 g_unk0095f4c4 = -1;
i32 g_unk0095f4c8 = -1;
i32 g_unk0095f4cc = -1;
i32 LEGOCONTEXT_WEAPONIN = -1;
i32 LEGOCONTEXT_WEAPONOUT = -1;
i32 g_unk0095f4d8 = -1;
i32 g_unk0095f4dc = -1;
i32 g_unk0095f4e0 = -1;
i32 g_unk0095f4e4 = -1;
i32 g_unk0095f4e8 = -1;
i32 g_unk0095f4ec = -1;
i32 g_unk0095f4f0 = -1;
i32 g_unk0095f4f4 = -1;
i32 g_unk0095f4f8 = -1;
i32 LEGOCONTEXT_SUPERCARRY = -1;
i32 g_unk0095f500 = -1;
i32 g_unk0095f504 = -1;
i32 g_unk0095f508 = -1;
i32 g_unk0095f50c = -1;
i32 g_unk0095f510 = -1;
i32 g_unk0095f514 = -1;
i32 g_unk0095f518 = -1;
i32 g_unk0095f51c = -1;
i32 g_unk0095f520 = -1;
i32 g_unk0095f524 = -1;
i32 LEGOCONTEXT_SPECIALMOVE = -1;
i32 g_unk0095f52c = -1;
i32 g_unk0095f530 = -1;
i32 g_unk0095f534 = -1;
i32 g_unk0095f538 = -1;
i32 g_unk0095f53c = -1;
i32 g_unk0095f540 = -1;
i32 g_unk0095f544 = -1;
i32 g_unk0095f548 = -1;
i32 g_unk0095f54c = -1;
i32 g_unk0095f550 = -1;
i32 g_unk0095f554 = -1;
i32 LEGOCONTEXT_TECHNO = -1;
i32 g_unk0095f55c = -1;
i32 g_unk0095f560 = -1;
i32 g_unk0095f564 = -1;
i32 g_unk0095f568 = -1;
i32 g_unk0095f56c = -1;
i32 g_unk0095f570 = -1;
i32 g_unk0095f574 = -1;
i32 g_unk0095f578 = -1;
i32 g_unk0095f57c = -1;
i32 g_unk0095f580 = -1;
i32 g_unk0095f584 = -1;
i32 g_unk0095f588 = -1;
i32 g_unk0095f58c = -1;
i32 g_unk0095f590 = -1;
i32 g_unk0095f594 = -1;
i32 g_unk0095f598 = -1;
i32 g_unk0095f59c = -1;
i32 g_unk0095f5a0 = -1;
i32 g_unk0095f5a4 = -1;
i32 g_unk0095f5a8 = -1;
i32 g_unk0095f5ac = -1;
i32 g_unk0095f5b0 = -1;
i32 g_unk0095f5b4 = -1;
i32 g_unk0095f5b8 = -1;
i32 g_unk0095f5bc = -1;
i32 g_unk0095f5c0 = -1;
