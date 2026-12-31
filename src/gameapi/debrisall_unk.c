// The sound groups, the debris, the terrain and the parts, compiled as one
// unit as in the original (0x557cf0..0x583790). C, not C++: the Mac symbols of
// all its functions are unmangled.

#include <stdlib.h>

// clang-format off: the order is the original's.
#include "../nu2api/numusic/sfx_unk.c"
#include "../batman/game_deb_unk.c"
#include "edtools/edtoolsall_plain_unk.c"
#include "gamelib/terrain.c"
#include "sfx_unk.c"
#include "parts_unk.c"
// clang-format on
