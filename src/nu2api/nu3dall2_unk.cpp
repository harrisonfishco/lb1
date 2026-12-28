// nu2api: the second half of nu3d/nu3dall_unk.cpp (0x6fcc80..0x73bbb0), which
// the original compiled as one unit.

// NuASin is the first half's (0x006fcfc0): keep the header's static copy out of
// its way.
#define NuASin NuASinLocal
#include "numath/nuinline_fn_unk.h"
#undef NuASin

// clang-format off: the order is the original's.
#include "nu3d/nuspecial_unk.cpp"
#include "nu3d/nutexanm_gen.cpp"
#include "nu3d/nucamera_gen.cpp"
#include "nuportal_unk.cpp"
#include "nuvp_unk.cpp"
#include "nulgt_unk.cpp"
#include "nu3d/numtl_unk.cpp"
#include "nu3d/unk_00728fe0.cpp"
#include "nu3d/unk_00734e80.cpp"
// clang-format on
