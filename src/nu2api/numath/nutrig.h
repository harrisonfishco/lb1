#pragma once
// After ref/saga/src/nu2api/numath/nutrig.h. Declarations only: NuSinApprox
// and friends are header statics in nutrig_unk.h.

#include "../nucore/common.h"

i32 NuAtan2D(f32 dx, f32 dy);
#ifdef __cplusplus
extern "C" {
#endif
i32 NuAtan2DA(f32 dx, f32 dy);
#ifdef __cplusplus
}
#endif
