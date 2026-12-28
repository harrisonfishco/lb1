#pragma once
// The header statics of nuinline_fn_unk.h and seven constants. 254 objects of
// the exe start their .data with a copy of these 160 bytes, and the
// constructors behind them are what keeps each object's NuVec4Set.

#include "nuinline_fn_unk.h"

#ifdef __cplusplus
#include "nuvecclass_unk.h"

// Names unproven.
static const VuVec NuVec4XAxis(1.0f, 0.0f, 0.0f, 1.0f);
static const VuVec NuVec4YAxis(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec NuVec4ZAxis(0.0f, 0.0f, 1.0f, 1.0f);
static const VuVec NuVec4Up(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec NuVec4Down(0.0f, -1.0f, 0.0f, 1.0f);
static const VuVec NuVec4Origin(0.0f, 0.0f, 0.0f, 1.0f);
static const VuMtx NuMtxIdentity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                                 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                 1.0f);
#endif
