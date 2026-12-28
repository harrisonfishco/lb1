#pragma once
// The header statics of nuinline_fn_unk.h and seven constants. 254 objects of
// the exe start their .data with a copy of these 160 bytes, and the
// constructors behind them are what keeps each object's NuVec4Set.

#include "nuinline_fn_unk.h"

#ifdef __cplusplus
#include "nuvecclass_unk.h"

// Names from the Mac build. VC8 orders constructed variables by a hash of their
// names, and these seven give the order they have in the exe.
static const VuVec VuVec_X(1.0f, 0.0f, 0.0f, 1.0f);
static const VuVec VuVec_Y(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Z(0.0f, 0.0f, 1.0f, 1.0f);
static const VuVec VuVec_Up(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Down(0.0f, -1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Zero(0.0f, 0.0f, 0.0f, 1.0f);
static const VuMtx VuMtx_Identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                  0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                  0.0f, 1.0f);
#endif
