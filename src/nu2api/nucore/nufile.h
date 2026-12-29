#pragma once
// Engine file API (nucore/nufile_gen.cpp).

#include "common.h"

void NuFileClose(int file);
int NuFileOpen(char *path, int mode);
