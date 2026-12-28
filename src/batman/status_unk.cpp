// batman/, file unknown: Status_LoadVec and this TU's header statics. The
// status screen stages from 0x0047e790 are in unk_004782f0.cpp.

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

struct IndexEntryView {
  char *name;
  i32 *idx;
};
extern i32 dat_009c61d8[4];

// GLOBAL: LEGOBATMAN 0x0093d674
IndexEntryView dat_0093d674[5] = {
    {"flock_batman", &dat_009c61d8[2]},
    {"climb_batman", &dat_009c61d8[1]},
    {"pushobstacle_batman", &dat_009c61d8[0]},
    {"penguin_bomb", &dat_009c61d8[3]},
    {0, 0},
};
// GLOBAL: LEGOBATMAN 0x009c61d8
i32 dat_009c61d8[4] = {0};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00478110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// GLOBAL: LEGOBATMAN 0x00ad1fd0
extern i32 dat_00ad1fd0;
// GLOBAL: LEGOBATMAN 0x00ad1fd4
extern i32 g_unk00ad1fd4;
// GLOBAL: LEGOBATMAN 0x00ad1fd8
extern i32 g_unk00ad1fd8;
// GLOBAL: LEGOBATMAN 0x00ad1fdc
extern i32 g_unk00ad1fdc;
void edSpline_RegisterSplineTypes(struct IndexEntryView *entries);

static void Unk_00478190(void);

// FUNCTION: LEGOBATMAN 0x00478140
void Status_LoadVec(void) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_00478190();
  }
  edSpline_RegisterSplineTypes(dat_0093d674);
  g_unk00ad1fdc = dat_009c61d8[1];
  dat_00ad1fd0 = dat_009c61d8[2];
  g_unk00ad1fd8 = dat_009c61d8[0];
  g_unk00ad1fd4 = dat_009c61d8[3];
}

// FUNCTION: LEGOBATMAN 0x00478190
static void Unk_00478190(void) {}
