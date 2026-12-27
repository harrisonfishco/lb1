// batman/unk_0067b780.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

// saga-pc nu2api/nu3d/nuobject.h, size 0x40; only `active` has evidence here.
struct PC_NUFADEGROUP_s {
  i16 active; // 0x00
  u8 pad2[0xc - 2];
  void *terrain; // 0x0c
  u8 pad10[0x18 - 0x10];
  i16 *platforms; // 0x18
  u8 pad1c[0x2a - 0x1c];
  i16 count; // 0x2a
  u8 pad2c[0x40 - 0x2c];
};
struct FadeGrpView {
  i16 active;
  u8 pad2[2];
  void *scene;
  void *special;
  u8 pad10[8];
  numtx_s *matrices;
  u8 pad18[0x28 - 0x18];
  u8 drawn;
  u8 in_range;
  i16 count;
  u8 pad2c[4];
  f32 near_distance;
  f32 far_distance;
  u8 pad38[8];
};

// GLOBAL: LEGOBATMAN 0x009690c0
i32 NuFadeObjEnabled = 1;
// GLOBAL: LEGOBATMAN 0x00ad3950
i32 NuFadeObjWave = 0;
// GLOBAL: LEGOBATMAN 0x00ad3954
i32 NuFadeObjDataIndex = 0;
// GLOBAL: LEGOBATMAN 0x00ad3958
i32 NuFadeObjDir = 0;
// GLOBAL: LEGOBATMAN 0x00ad395c
i32 NuFadeObjDir2 = 0;
// GLOBAL: LEGOBATMAN 0x00ad3960
i32 g_unk00ad3960 = 0;
// GLOBAL: LEGOBATMAN 0x00ad3964
i32 g_unk00ad3964 = 0;
// GLOBAL: LEGOBATMAN 0x00ad3968
static i32 NuFadeMaxDataPC = 0;
// GLOBAL: LEGOBATMAN 0x00ad396c
static i32 NuFadeMaxGroupsPC = 0;
// GLOBAL: LEGOBATMAN 0x00ad3970
i16 *NuFadeData = 0;
// GLOBAL: LEGOBATMAN 0x00ad3974
struct PC_NUFADEGROUP_s *NuFadeObjGroup = NULL;
// GLOBAL: LEGOBATMAN 0x00ad3978
FadeGrpView *NuFadeObjCurGrp = 0;

// FUNCTION: LEGOBATMAN 0x0067b780
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067b780(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

extern "C" struct TERRSET *TerrainGetCur(void);
extern "C" void TerrainSetCur(void *terrain);
extern "C" i32 DeletePlatinst(i32 index);

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOBATMAN 0x0067b7a0
void NuFadeObjInit(void) {
  i32 group;
  i32 i;
  i16 *platform;
  void *terrain;
  NuFadeObjDir = 0;
  NuFadeObjDir2 = 0;
  NuFadeObjWave = 0;
  NuFadeObjDataIndex = 0;
  terrain = TerrainGetCur();
  for (group = 0; group < NuFadeMaxGroupsPC; ++group) {
    if (NuFadeObjGroup[group].active) {
      TerrainSetCur(NuFadeObjGroup[group].terrain);
      platform = NuFadeObjGroup[group].platforms;
      for (i = 0; i < NuFadeObjGroup[group].count; ++i, ++platform) {
        if (*platform != -1) {
          DeletePlatinst(*platform);
        }
      }
      NuFadeObjGroup[group].active = 0;
    }
  }
  TerrainSetCur(terrain);
}

// FUNCTION: LEGOBATMAN 0x0067b860
void FUN_0067b860(i32 a, i32 b) {
  g_unk00ad3960 = a;
  g_unk00ad3964 = b;
}

// from saga-pc nu2api/nuobject.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x0067b880
struct PC_NUFADEGROUP_s *NuFadeObjAllocateGrp(void) {
  i32 index;
  for (index = 0; index < NuFadeMaxGroupsPC; ++index) {
    if (!NuFadeObjGroup[index].active) {
      NuFadeObjGroup[index].active = 1;
      return &NuFadeObjGroup[index];
    }
  }
  return NULL;
}

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOBATMAN 0x0067b8c0
void NuFadeObjFreeGrp(struct PC_NUFADEGROUP_s *group) { group->active = 0; }

// from saga-pc nu2api/nuobject.c
// FUNCTION: LEGOBATMAN 0x0067b8d0
i16 *NuFadeObjAllocData(i32 count) {
  if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
    NuFadeObjDataIndex += count;
    return &NuFadeData[NuFadeObjDataIndex - count];
  }
  return NULL;
}

struct FadeGeom {
  FadeGeom *next; // 0x0
};

// from saga-pc nu2api/nuobject.c (exact there, same size)
// FUNCTION: LEGOBATMAN 0x0067b900
i32 NuFadeSetFxCodeMtls(FadeGeom *geometry, u8 *codes) {
  i32 count = 1;
  while (geometry != NULL) {
    geometry = geometry->next;
    ++count;
  }
  return count;
}
struct FadeSpecial {
  void *scene;
  void *b;
  void *special;
};
int NuSpecialDrawAt(struct nuhspecial_s *sp, numtx_s *mtx);

struct FadeDispSpecial {
  u8 pad[0xc0];
  i16 instance_ix;
};
struct FadeSource {
  void *scene;
  void *pad4;
  FadeDispSpecial *special;
};
struct FadeGrpFull {
  i16 active;
  i16 flags;
  void *scene;
  void *special;
  void *terrain;
  i16 instance_index;
  u8 pad12[2];
  numtx_s *matrices;
  i16 *platforms;
  f32 cx, cy, cz;
  u8 pad28;
  u8 in_range;
  i16 count;
  f32 radius_squared;
  f32 near_distance;
  f32 far_distance;
  f32 cull_distance_squared;
  f32 fade_range;
};

// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm;
extern "C" f32 NewShadow(void *position, f32 a, f32 height, i32 terrain_mask);

// FUNCTION: LEGOBATMAN 0x0067b920
f32 *FUN_0067b920(f32 *out, void *pos) {
  out[1] = NewShadow(pos, 0.0f, 5.0f, 0);
  out[0] = (f32)NuAtan2D(ShadNorm.z, ShadNorm.y);
  out[2] = -(f32)NuAtan2D(
      ShadNorm.x, NuFsqrt(ShadNorm.z * ShadNorm.z + ShadNorm.y * ShadNorm.y));
  return out;
}

// FUNCTION: LEGOBATMAN 0x0067b9c0
void FUN_0067b9c0(f32 *m) {
  f32 *pos = m + 12;
  m[13] = NewShadow(pos, 0.0f, 5.0f, 0);
  f32 rot[4];
  rot[0] = (f32)NuAtan2D(ShadNorm.z, ShadNorm.y);
  rot[2] = -(f32)NuAtan2D(
      ShadNorm.x, NuFsqrt(ShadNorm.z * ShadNorm.z + ShadNorm.y * ShadNorm.y));
  f32 saved[4];
  saved[0] = pos[0];
  saved[1] = m[13];
  saved[2] = m[14];
  m[14] = 0.0f;
  m[13] = 0.0f;
  pos[0] = 0.0f;
  NuMtxRotateZ((numtx_s *)m, (i32)rot[2]);
  NuMtxRotateX((numtx_s *)m, (i32)rot[0]);
  pos[0] = saved[0];
  m[13] = saved[1];
  m[14] = saved[2];
}

// FUNCTION: LEGOBATMAN 0x0067bac0
FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source, numtx_s *matrices,
                                i16 count, f32 near_distance, f32 far_distance,
                                i32 flags) {
  FadeGrpFull *group;
  numtx_s *matrix = matrices;
  i16 *platform;
  i32 i;
  f32 min_x;
  f32 max_x;
  f32 min_y;
  f32 max_y;
  f32 min_z;
  f32 max_z;
  group = (FadeGrpFull *)NuFadeObjAllocateGrp();
  if (NuFadeObjDataIndex + count < NuFadeMaxDataPC) {
    NuFadeObjDataIndex += count;
    platform = &NuFadeData[NuFadeObjDataIndex - count];
  } else {
    platform = NULL;
  }
  if (group != NULL && matrices != NULL && platform != NULL) {
    group->matrices = matrices;
    group->platforms = platform;
    group->scene = source->scene;
    group->special = source->special;
    group->instance_index = (i16)source->special->instance_ix;
    group->terrain = TerrainGetCur();
    group->count = count;
    group->flags = (i16)flags;
    group->near_distance = near_distance;
    group->far_distance = far_distance;
    group->cull_distance_squared = far_distance * far_distance;
    group->fade_range = group->far_distance - group->near_distance;
    min_x = min_y = min_z = 10000000.0f;
    max_x = max_y = max_z = -10000000.0f;
    for (i = 0; i < count; ++i, ++matrix, ++platform) {
      *platform = -1;
      if (matrix->m30 < min_x) {
        min_x = matrix->m30;
      }
      if (matrix->m31 < min_y) {
        min_y = matrix->m31;
      }
      if (matrix->m32 < min_z) {
        min_z = matrix->m32;
      }
      if (matrix->m30 > max_x) {
        max_x = matrix->m30;
      }
      if (matrix->m31 > max_y && matrix->m31 < 2000000.0) {
        max_y = matrix->m31;
      }
      if (matrix->m32 > max_z) {
        max_z = matrix->m32;
      }
    }
    group->cx = (max_x + min_x) * 0.5;
    group->cy = (max_y + min_y) * 0.5;
    group->cz = (max_z + min_z) * 0.5;
    group->radius_squared = ((max_x - min_x) * 0.5) * ((max_x - min_x) * 0.5) +
                            ((max_y - min_y) * 0.5) * ((max_y - min_y) * 0.5) +
                            ((max_z - min_z) * 0.5) * ((max_z - min_z) * 0.5) +
                            1.0;
    group->cull_distance_squared += group->radius_squared;
    return group;
  }
  group->active = 0;
  return NULL;
}
extern "C" i32 NewPlatInst(void *object, i32 instance);
extern "C" void PlatInstRotate(i32 index, i32 rotate);
// FUNCTION: LEGOBATMAN 0x0067bce0
// from saga-pc nu2api/nuobject.c
void NuFadeObjUpdateArray(nuvec_s **positions) {
  i32 i;
  i32 g;
  i32 p;
  i32 nearby;
  numtx_s *matrix;
  i16 *platform;
  FadeGrpFull *group = (FadeGrpFull *)NuFadeObjGroup;
  void *terrain;
  NuFadeObjWave += 501;
  NuFadeObjDir += 133;
  NuFadeObjDir2 += 377;
  if (NuFadeObjEnabled == 0) {
    return;
  }
  terrain = TerrainGetCur();
  for (g = 0; g < NuFadeMaxGroupsPC; ++g, ++group) {
    if (group->active) {
      if ((group->cx - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) *
                  (group->cx - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) +
              (group->cy - global_camera.mtx.m31) *
                  (group->cy - global_camera.mtx.m31) +
              (group->cz - global_camera.mtx.m32) *
                  (group->cz - global_camera.mtx.m32) <
          group->cull_distance_squared) {
        group->in_range = 1;
        if (group->flags) {
          TerrainSetCur(group->terrain);
          matrix = group->matrices;
          platform = group->platforms;
          for (i = 0; i < group->count; ++i, ++matrix, ++platform) {
            nearby = 0;
            for (p = 0; p < 8; ++p) {
              if (positions[p]) {
                if ((matrix->m30 - positions[p]->x) *
                            (matrix->m30 - positions[p]->x) +
                        (matrix->m31 - positions[p]->y) *
                            (matrix->m31 - positions[p]->y) +
                        (matrix->m32 - positions[p]->z) *
                            (matrix->m32 - positions[p]->z) <
                    4.0) {
                  nearby = 1;
                  break;
                }
              }
            }
            if (nearby) {
              if (*platform == -1) {
                *platform = (i16)NewPlatInst(matrix, group->instance_index);
                PlatInstRotate(*platform, 1);
              }
            } else if (*platform != -1) {
              DeletePlatinst(*platform);
              *platform = -1;
            }
          }
        }
      } else {
        group->in_range = 0;
      }
    }
  }
  TerrainSetCur(terrain);
}

// FUNCTION: LEGOBATMAN 0x0067be90
void NuFadeObjUpdateOne(nuvec_s *pos) {
  nuvec_s *positions[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  positions[0] = pos;
  NuFadeObjUpdateArray(positions);
}

// FUNCTION: LEGOBATMAN 0x0067bed0
void Unk_0067bed0(void) {}

// FUNCTION: LEGOBATMAN 0x0067bee0
void NuFadeObjDraw(void) {
  i32 i;
  i32 g;
  numtx_s *matrix;
  FadeGrpView *group;
  f32 near_squared;
  f32 far_squared;
  f32 distance_squared;
  FadeSpecial special;
  special.b = NULL;
  if (NuFadeObjEnabled == 0) {
    return;
  }
  group = (FadeGrpView *)NuFadeObjGroup;
  for (g = 0; g < NuFadeMaxGroupsPC; ++g, ++group) {
    if (group->active && group->in_range) {
      NuFadeObjCurGrp = group;
      group->drawn = 0;
      matrix = group->matrices;
      near_squared = group->near_distance * group->near_distance;
      far_squared = group->far_distance * group->far_distance;
      if (matrix == NULL) {
        continue;
      }
      for (i = 0; i < group->count; ++i, ++matrix) {
        distance_squared =
            (matrix->m30 - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) *
                (matrix->m30 - (*(f32 *)(NUVEC *)&global_camera.mtx.m30)) +
            (matrix->m31 - global_camera.mtx.m31) *
                (matrix->m31 - global_camera.mtx.m31) +
            (matrix->m32 - global_camera.mtx.m32) *
                (matrix->m32 - global_camera.mtx.m32);
        if (distance_squared < far_squared) {
          if (distance_squared < near_squared) {
            matrix->m23 = 0.0f;
          } else {
            matrix->m23 = 1.0e-11f;
          }
          special.scene = group->scene;
          special.special = group->special;
          if (NuSpecialDrawAt((struct nuhspecial_s *)&special, matrix)) {
            group->drawn = 1;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067c010
// from saga-pc nu2api/nuobject.c
void NuFadeObjSetup(variptr_u *buffer, variptr_u *buffer_end, i32 max_data,
                    i32 max_groups) {
  NuFadeMaxDataPC = max_data;
  NuFadeMaxGroupsPC = max_groups;
  buffer->addr = (buffer->addr + 15) & ~15;
  NuFadeObjGroup = (struct PC_NUFADEGROUP_s *)buffer->void_ptr;
  buffer->addr += max_groups * sizeof(struct PC_NUFADEGROUP_s);
  buffer->addr = (buffer->addr + 15) & ~15;
  NuFadeData = (i16 *)buffer->void_ptr;
  buffer->addr += max_data * sizeof(i16);
}

// FUNCTION: LEGOBATMAN 0x0067c060
void Unk_0067c060(void) {}
