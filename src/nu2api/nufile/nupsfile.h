#pragma once
// Platform file layer (nufile/pc/nufile_ps_unk.cpp; Open is in
// nucore/pc/nufile_pc.cpp). C linkage: nupad_gen.cpp's callers need it.

#include "../nucore/common.h"

extern "C" i32 NuPSFileOpen(char *path, i32 mode);
extern "C" i32 NuPSFileClose(i32 fh);
extern "C" i32 NuPSFileRead(i32 fh, void *buf, i32 size);
extern "C" i32 NuPSFileWrite(i32 fh, void *buf, i32 size);
extern "C" i64 NuPSFileLSeek(i32 fh, i64 offset, i32 whence);
