#pragma once
// Memory helpers. NuMemCpy is the engine's (nucore/numem_gen.cpp); memset and
// memcpy are the CRT's, called from engine code with C linkage.

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
#ifdef __cplusplus
}
#endif

void NuMemCpy(void *destination, const void *source, u32 count);
