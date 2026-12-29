#pragma once
// Terrain setup (gamelib/terrain.c, C linkage).

#include "../../nu2api/nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif
void *TerrainInitEx(i32 level_num, void *buf, void *buf_end, i32 options,
                    char *path, void *gscn, i32 scene_id, u32 max_group_indices,
                    u32 max_groups, u32 max_platforms);
#ifdef __cplusplus
}
#endif
