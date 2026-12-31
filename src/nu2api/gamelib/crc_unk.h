#pragma once
// CRC-32 over a table built once; defined in crc_unk.cpp, after
// ref/saga/src/gamelib/crc/crc.h.

#include "../nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif

extern u32 *g_crc_table;

// 0x558270. Two arguments, unlike saga's: InitSfx (0x55a442) pushes the
// buffer's end as well as the cursor, and the body never reads it.
void CRC_Init(VARIPTR *buffer_start, VARIPTR buffer_end);
// 0x558350
u32 CRC_Process(const void *data, u32 size);
// 0x558390
u32 CRC_ProcessString(const char *str);
// 0x5583d0
u32 CRC_ProcessStringN(const char *str, u32 size);
// 0x558420
u32 CRC_ProcessStringIgnoreCase(const char *str);
// 0x558460
u32 CRC_ProcessStringNIgnoreCase(const char *str, u32 size);

#ifdef __cplusplus
}
#endif
