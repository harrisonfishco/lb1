// The NuQFnt fonts, the display scenes and the display lists (0x0072e150 to
// 0x0073bbb0). Part of one unit in the original (saga-pc:
// nu2api/nu3d_includes.cpp, with the files before it); file name unproven.

#include "../../batman/pcsettings_unk.h"
#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/numem.h"
#include "nu3d_types.h"
#include "nudisplaylist_unk.h"
#include "nudynamiclight_unk.h"
#include "nuqfnt.h"
#include "nurndr_dbg.h"
#include "nurndrlibscene.h"
#include "nurndrstat.h"
#include "pc/pc_types.h"
#include "shader_alloc_unk.h"
#include <stddef.h>
#include <string.h>

struct NUHGOBJ_EVAL;
struct nugscn_s;
struct Cam716b20;
// GLOBAL: LEGOBATMAN 0x029f3d90
extern Cam716b20 g_cam29f3d90;
// GLOBAL: LEGOBATMAN 0x029f3fb8
extern Cam716b20 *g_cam29f3fb8;
void NuCameraSet(i32 a);

// An empty function (0x006fceb0 is a lone `ret`) in another TU.
void AnimationDiagnosticNoOp(void);

#include "numtl.h"

typedef struct QFntFile_s {
  u8 pad0[6];
  u16 flags; // 0x06
  i32 size;  // 0x08
  u8 padc[0x34 - 0xc];
  u32 glyphs;      // 0x34
  u32 unicode_map; // 0x38
  u8 pad3c[0x40 - 0x3c];
  NUMTL *mtl; // 0x40
} QFNTFILE;

// GLOBAL: LEGOBATMAN 0x029f4640
extern i32 numtl_renderplane;

extern "C" void NuMtlUpdatePS(NUMTL *material);

// NuMtlUpdate as this unit's callers inline it.
#define NuMtlUpdateInline(mtl)                                                 \
  {                                                                            \
    NUMTL *mtl_v = (mtl);                                                      \
    NuMtlUpdatePS(mtl_v);                                                      \
    mtl_v->version++;                                                          \
  }

// Likewise NuMtlCreate and NuMtlCreate3D.
#define NuMtlCreateInline(count)                                               \
  ((NUMTL *)FUN_00727b60(0, (count), numtl_renderplane))

#include "../nucore/nuthread.h"
// GLOBAL: LEGOBATMAN 0x029f45f4
extern i32 g_unk029f45f4;
struct QFntLoadMtl;
struct NUMTL_PS;
// GLOBAL: LEGOBATMAN 0x029ee864
extern u8 *g_unk029ee864;
// GLOBAL: LEGOBATMAN 0x029f189c
extern i32 g_unk029f189c;
struct QFntLoadMtl {
  char pad0[0x40];
  u32 word;
  char pad1[0x54 - 0x44];
  f32 r, g, b;
  char pad2[0x70 - 0x60];
  f32 opacity;
  i16 tex;
  char pad3[0x2c0 - 0x76];
  u16 count;
};
struct QFntMtlFlags1f0 {
  u32 lo : 18;
  u32 is_2d : 1;
  u32 hi : 13;
};
struct NUMTL_PS;
void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);
// FUNCTION: LEGOBATMAN 0x0072c750
void NuAnimDataChunkDestroy(NUANIMDATACHUNK *chunk) {
  int destroy_curves = chunk->shared_data == 0;

  for (int i = 0; i < chunk->curve_set_count; i++) {
    if (chunk->curve_sets[i] != 0) {
      NuAnimCurveSetDestroy(chunk->curve_sets[i], destroy_curves);
    }
  }

  if (chunk->curve_data != 0) {
    NuMemFreeFn(chunk->curve_data, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x551);
  }
  if (chunk->shared_data != 0) {
    NuMemFreeFn(chunk->shared_data, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x553);
  }
  if (chunk->curve_sets != 0) {
    NuMemFreeFn(chunk->curve_sets, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp",
                0x556);
  }
  NuMemFreeFn(chunk, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x558);
}

// FUNCTION: LEGOBATMAN 0x0072c7f0
f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special_) {
  SpecialEndView *special = (SpecialEndView *)special_;
  SpecialEndLegacy *legacy;
  SpecialEndDisplay *display;
  InstAnimEndFrameView *animation_instance;
  GScnEndFrameView *fallback_table;
  void *animation;
  void *animation_data;
  u32 animation_index;

  if (special == NULL || special->scene == NULL) {
    return 0.0f;
  }
  legacy = special->special;
  if (legacy != NULL) {
    animation = legacy->instance->animation;
  } else {
    display = special->display_special;
    if (display == NULL || display->instance_animation == (void *)-1 ||
        display->instance_animation == NULL) {
      return 0.0f;
    }
    animation = display->instance_animation;
  }
  if (animation == NULL) {
    return 0.0f;
  }

  animation_instance = (InstAnimEndFrameView *)animation;
  animation_data =
      special->scene
          ->instance_animation_data[animation_instance->animation_index];
  if (animation_data != NULL) {
    return NuAnimEndFrameOld(animation_data);
  }

  animation_index = animation_instance->flags >> 22;
  if (animation_index == 0) {
    return 0.0f;
  }
  fallback_table = special->scene;
  if (fallback_table->end_frame_lookup == NULL) {
    return 0.0f;
  }
  return (f32)fallback_table->end_frame_lookup[animation_index - 1].end_frame;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3_QuatB)
// The two equal arms after the failed allocation are a guess: they leave no
// code, but without the second read of `scales` the callback loop swaps ebx and
// esi. They may have been two error messages that this build drops.
// FUNCTION: LEGOBATMAN 0x0072c870
void FUN_0072c870(NUMTX *base, ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                  NUMTX *matrices, Unk0072d000RootFn root_fn,
                  NUVEC *root_translation, void *root_data) {
  void *callback_data[256];
  __declspec(align(16)) NUQUAT identity;
  NUQUAT *quaternions;
  NUQUAT *rotation;
  NUVEC *scales;
  NUVEC *scale;
  NUVEC *parent_scale;
  NUVEC *root_scale;
  NUVEC root_values;
  NUVEC *root_unscaled = NULL;
  ANI3_JOINT *joint;
  NUHGOBJ_EVAL_JOINT *nodes;
  NUMTX *matrix;
  i32 count;
  i32 index;
  i32 parent;
  u8 flags;
  u8 *joint_flags;
  ANI3_BUFFER *evaluated;

  count = buffer->joint_count;
  if (count > object->joint_count) {
    count = object->joint_count;
  }
  quaternions = (NUQUAT *)NuScratchAlloc128((count + 2) * sizeof(NUQUAT));
  scales = (NUVEC *)NuScratchAlloc32((count + 2) * sizeof(NUVEC));
  if (quaternions == NULL || scales == NULL) {
    if (((u32)scales & 3) != 0) {
      AnimationDiagnosticNoOp();
    } else {
      AnimationDiagnosticNoOp();
    }
  }
  identity.x = identity.y = identity.z = 0.0f;
  quaternions = (NUQUAT *)(((u32)quaternions + 15) & ~15);
  rotation = quaternions;
  identity.w = 1.0f;
  evaluated = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
  if (g_unk029f3eec.data != NULL && g_unk029f3eec.joints != NULL) {
    memset(callback_data, 0, object->joint_count * sizeof(void *));
    for (index = 0; g_unk029f3eec.data[index] != NULL; ++index) {
      if (g_unk029f3eec.joints[index] >= 0 &&
          g_unk029f3eec.joints[index] < object->joint_override_map_count) {
        parent = object->joint_override_map[g_unk029f3eec.joints[index]];
        if (parent != 255) {
          callback_data[parent] = g_unk029f3eec.data[index];
        }
      }
    }
  }
  root_scale = &scales[count];
  if (base != NULL) {
    *root_scale = NuMtxGetScale(base);
    NuMtxToQuat(base, &quaternions[count]);
  } else {
    root_scale->x = root_scale->y = root_scale->z = 1.0f;
    quaternions[count] = identity;
  }
  joint = evaluated->joints;
  nodes = object->joints;
  matrix = matrices;
  scale = scales;
  root_values.x = root_values.y = root_values.z = 0.0f;
  joint_flags = evaluated->joint_flags;
  for (index = 0; index < count;
       ++index, ++rotation, ++nodes, ++joint, ++matrix, ++scale) {
    parent = nodes->parent_index;
    flags = *joint_flags++;
    if ((flags & 1) != 0) {
      *rotation = *(NUQUAT *)&joint->rotation;
    } else {
      *rotation = identity;
    }
    if (parent != 255) {
      NuQuatMulAligned((f32 *)rotation, (f32 *)&quaternions[parent],
                       (f32 *)rotation);
      parent_scale = &scales[parent];
    } else {
      parent_scale = root_scale;
    }
    NuQuatToMtx(rotation, matrix);
    if ((flags & 0x10) != 0) {
      if ((flags & 8) != 0) {
        scale->x = joint->scale.x;
        scale->y = joint->scale.y;
        scale->z = joint->scale.z;
        if (root_unscaled != NULL) {
          scale->x *= root_unscaled->x;
          scale->y = root_unscaled->y * scale->y;
          scale->z = root_unscaled->z * scale->z;
        }
      } else {
        *scale = *root_scale;
      }
    } else {
      if ((flags & 8) != 0) {
        scale->x = joint->scale.x * parent_scale->x;
        scale->y = parent_scale->y * joint->scale.y;
        scale->z = parent_scale->z * joint->scale.z;
      } else {
        *scale = *parent_scale;
      }
    }
    if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
      NuMtxPreScaleVU0(matrix, scale);
    }
    if ((flags & 2) != 0) {
      root_values.x = joint->translation.x;
      root_values.y = joint->translation.y;
      root_values.z = -joint->translation.z;
      if (parent != 255) {
        NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation,
                          &matrices[parent]);
      } else if (base != NULL) {
        NuVecMtxTransform((NUVEC *)&matrix->m30, (NUVEC *)&joint->translation,
                          base);
      } else {
        *(NUVEC *)&matrix->m30 = *(NUVEC *)&joint->translation;
      }
    } else if (parent != 255) {
      matrix->m30 = matrices[parent].m30;
      matrix->m31 = matrices[parent].m31;
      matrix->m32 = matrices[parent].m32;
      matrix->m33 = matrices[parent].m33;
    } else if (base != NULL) {
      matrix->m30 = base->m30;
      matrix->m31 = base->m31;
      matrix->m32 = base->m32;
      matrix->m33 = base->m33;
    }
    if (parent == 255) {
      if (root_fn != NULL) {
        root_fn(matrix, root_data, &root_values, &root_values, root_translation,
                0.0f);
        root_fn = NULL;
      }
      if ((flags & 0x40) != 0) {
        root_unscaled = scale;
        *root_scale = *scale;
      }
    }
    if (g_unk029f3eec.callback != NULL && callback_data[index] != NULL) {
      NuMtxMirrorZ(matrix);
      g_unk029f3eec.callback(matrix, callback_data[index], rotation);
      NuMtxMirrorZ(matrix);
      NuMtxToQuat(matrix, rotation);
    }
  }
  matrix -= count;
  for (index = 0; index < count; ++index, ++matrix) {
    NuMtxMirrorZ(matrix);
  }
  for (; index < object->joint_count; ++index, ++matrix) {
    matrix->m00 = vumtx_identity.m00;
    matrix->m01 = vumtx_identity.m01;
    matrix->m02 = vumtx_identity.m02;
    matrix->m03 = vumtx_identity.m03;
    matrix->m10 = vumtx_identity.m10;
    matrix->m11 = vumtx_identity.m11;
    matrix->m12 = vumtx_identity.m12;
    matrix->m13 = vumtx_identity.m13;
    matrix->m20 = vumtx_identity.m20;
    matrix->m21 = vumtx_identity.m21;
    matrix->m22 = vumtx_identity.m22;
    matrix->m23 = vumtx_identity.m23;
    matrix->m30 = vumtx_identity.m30;
    matrix->m31 = vumtx_identity.m31;
    matrix->m32 = vumtx_identity.m32;
    matrix->m33 = vumtx_identity.m33;
  }
  g_unk029f3eec.callback = NULL;
  g_unk029f3eec.data = NULL;
  g_unk029f3eec.joints = NULL;
  NuScratchRelease();
  NuScratchRelease();
}

// from saga-pc nu2api/nu3d_includes.cpp (NuAnimBuffEvaluate_3)
// FUNCTION: LEGOBATMAN 0x0072d000
void FUN_0072d000(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, NUMTX *matrices,
                  Unk0072d000RootFn root_fn, NUVEC *root_translation,
                  void *root_data) {
  void *callback_data[256];
  ANI3_BUFFER *current;
  ANI3_JOINT *joint;
  NUHGOBJ_EVAL_JOINT *hierarchy_joint;
  NUVEC *scale;
  NUVEC *parent_scale;
  NUVEC inverse;
  NUVEC translation;
  NUVEC root_values;
  NUVEC rotation;
  NUANGVEC angles;
  NUMTX *matrix;
  i32 index;
  i32 count;
  i32 parent;
  u8 flags;
  u8 *joint_flags;
  ANI3_BUFFER *requested = buffer;

  current = buffer != NULL ? buffer : (ANI3_BUFFER *)globalbuffer;
  if (current->use_quaternions != 0) {
    FUN_0072c870(NULL, current, object, matrices, root_fn, root_translation,
                 root_data);
    return;
  }
  if (g_unk029f3eec.data != NULL && g_unk029f3eec.joints != NULL) {
    memset(callback_data, 0, object->joint_count * sizeof(void *));
    for (index = 0; g_unk029f3eec.data[index] != NULL; ++index) {
      if (g_unk029f3eec.joints[index] >= 0 &&
          g_unk029f3eec.joints[index] < object->joint_override_map_count) {
        parent = object->joint_override_map[g_unk029f3eec.joints[index]];
        if (parent != 255) {
          callback_data[parent] = g_unk029f3eec.data[index];
        }
      }
    }
  }
  g_unk02a10c68[255].x = g_unk02a10c68[255].y = g_unk02a10c68[255].z = 1.0f;
  matrix = matrices;
  hierarchy_joint = object->joints;
  joint = current->joints;
  count = requested->joint_count;
  if (count > object->joint_count) {
    count = object->joint_count;
  }
  root_values.x = root_values.y = root_values.z = 0.0f;
  joint_flags = current->joint_flags;
  scale = g_unk02a10c68;
  for (index = 0; index < count;
       ++index, ++matrix, ++joint, ++scale, ++hierarchy_joint) {
    parent = hierarchy_joint->parent_index;
    flags = *joint_flags++;
    if ((flags & 1) != 0) {
      rotation.x = joint->rotation.x;
      rotation.y = joint->rotation.y;
      rotation.z = joint->rotation.z;
      angles.x = (i32)(rotation.x * 10430.3779296875);
      angles.y = (i32)(rotation.y * 10430.3779296875);
      angles.z = (i32)(rotation.z * 10430.3779296875);
      NuMtxSetRotateXYZVU0(matrix, &angles);
      if ((flags & 0x20) != 0) {
        NuMtxMulRVU0(matrix, matrix, &hierarchy_joint->bind_matrix);
      }
    } else {
      if ((flags & 0x20) != 0) {
        NuMtxCopyRaw(matrix, &hierarchy_joint->bind_matrix);
      } else {
        NuMtxCopyRaw(matrix, &vumtx_identity);
      }
    }
    if ((flags & 8) != 0) {
      scale->x = joint->scale.x;
      scale->y = joint->scale.y;
      scale->z = joint->scale.z;
      NuMtxPreScaleVU0(matrix, scale);
      parent_scale = &g_unk02a10c68[parent];
      scale->x = parent_scale->x * scale->x;
      scale->y = parent_scale->y * scale->y;
      scale->z = parent_scale->z * scale->z;
    } else {
      *scale = g_unk02a10c68[object->joints[index].parent_index];
    }
    if ((flags & 0x10) != 0) {
      parent_scale = &g_unk02a10c68[parent];
      if (parent_scale->x != 0.0f && parent_scale->y != 0.0f &&
          parent_scale->z != 0.0f) {
        f32 sx = parent_scale->x;
        inverse.x = 1.0f / sx;
        inverse.y = 1.0f / parent_scale->y;
        inverse.z = 1.0f / parent_scale->z;
        scale->x *= inverse.x;
        scale->y *= inverse.y;
        scale->z *= inverse.z;
      } else {
        inverse.x = inverse.y = inverse.z = 0.0f;
        scale->x = scale->y = scale->z = 0.0f;
      }
      NuMtxScaleVU0(matrix, &inverse);
    }
    if ((flags & 2) != 0) {
      translation.x = joint->translation.x;
      translation.y = joint->translation.y;
      translation.z = joint->translation.z;
      root_values.x = translation.x;
      root_values.y = translation.y;
      root_values.z = -translation.z;
      NuMtxTranslate(matrix, &translation);
    }
    matrix->m02 = -matrix->m02;
    matrix->m12 = -matrix->m12;
    matrix->m20 = -matrix->m20;
    matrix->m21 = -matrix->m21;
    matrix->m23 = -matrix->m23;
    matrix->m32 = -matrix->m32;
    if (root_fn != NULL) {
      root_fn(matrix, root_data, &root_values, &root_values, root_translation,
              0.0f);
      root_fn = NULL;
    }
    if (parent == 255) {
      if ((flags & 0x40) != 0) {
        scale->x = scale->y = scale->z = 1.0f;
      }
    } else {
      NuMtxMulVU0(matrix, matrix, &matrices[parent]);
    }
    if (g_unk029f3eec.callback != NULL && callback_data[index] != NULL) {
      g_unk029f3eec.callback(matrix, callback_data[index], NULL);
    }
  }
  for (; index < object->joint_count; ++index, ++matrix) {
    matrix->m00 = vumtx_identity.m00;
    matrix->m01 = vumtx_identity.m01;
    matrix->m02 = vumtx_identity.m02;
    matrix->m03 = vumtx_identity.m03;
    matrix->m10 = vumtx_identity.m10;
    matrix->m11 = vumtx_identity.m11;
    matrix->m12 = vumtx_identity.m12;
    matrix->m13 = vumtx_identity.m13;
    matrix->m20 = vumtx_identity.m20;
    matrix->m21 = vumtx_identity.m21;
    matrix->m22 = vumtx_identity.m22;
    matrix->m23 = vumtx_identity.m23;
    matrix->m30 = vumtx_identity.m30;
    matrix->m31 = vumtx_identity.m31;
    matrix->m32 = vumtx_identity.m32;
    matrix->m33 = vumtx_identity.m33;
  }
  g_unk029f3eec.callback = NULL;
  g_unk029f3eec.data = NULL;
  g_unk029f3eec.joints = NULL;
}

// FUNCTION: LEGOBATMAN 0x0072d530
void FUN_0072d530(ANI3_BUFFER *buffer, ANI3_PLAYHEADER *anim, f32 frame,
                  i32 blend_anim, f32 blend, i32 first_joint, void *object,
                  ANI3_JOINT *out) {
  i32 count;
  NUHGOBJ_EVAL *eval = (NUHGOBJ_EVAL *)object;
  if (buffer == NULL) {
    buffer = (ANI3_BUFFER *)globalbuffer;
  }
  buffer->joint_count = anim->node_count;
  if (first_joint != 0) {
    count = findrange(eval, first_joint) + 1;
  } else {
    count = eval->joint_count;
  }
  count -= first_joint;
  if (blend_anim != 0) {
    FUN_0070c860(anim, frame - 1.0f, buffer, count, first_joint, eval);
    if (out != NULL) {
      out->translation.x = buffer->joints->translation.x;
      out->translation.y = buffer->joints->translation.y;
      out->translation.z = -buffer->joints->translation.z;
      out->rotation.x = buffer->joints->rotation.x;
      out->rotation.y = buffer->joints->rotation.y;
      out->rotation.z = buffer->joints->rotation.z;
      out->scale.x = buffer->joints->scale.x;
      out->scale.y = buffer->joints->scale.y;
      out->scale.z = buffer->joints->scale.z;
    }
  } else {
    FUN_0070d900(anim, frame - 1.0f, buffer, blend, count, first_joint,
                 (f32 *)out, eval);
  }
}

// FUNCTION: LEGOBATMAN 0x0072d640
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix) {
  Unk0072d640Ang angles;
  u32 flags = anim->node_flags[node];
  Unk0072d640Vals *values =
      (Unk0072d640Vals *)((GlobalBufView *)globalbuffer)->animation_values;
  ANI_Ani3ExtractAllNodeCurves((ANI3_PLAYHEADER *)anim, frame - 1.0,
                               (f32 *)values, node, 0);
  if (flags & 1) {
    angles.x = (i32)(values->rot[0] * 10430.3779296875);
    angles.y = (i32)(values->rot[1] * 10430.3779296875);
    angles.z = (i32)(values->rot[2] * 10430.3779296875);
    NuMtxSetRotateXYZUnk(matrix, (struct CutAngVec3 *)&angles);
  } else {
    NuMtxSetIdentity(matrix);
  }
  if (flags & 8) {
    NuMtxPreScale(matrix, &values->scale);
  }
  NuMtxTranslate(matrix, (nuvec_s *)values);
  Nu3dIncludesMtxFlipZ(matrix);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d730
i32 NuSpecialSetAlphaBlend(Unk0072d730Handle *special) {
  i32 found = 0;
  if (special->scene == NULL) {
    return 0;
  }
  Unk0072d730List *list = special->scene->display_list;
  Unk0072d730Display *display = special->display_special;
  Unk0072d730Clip *clip = display->clip_objects;
  for (i32 i = 0; i < clip->material_count; ++i) {
    Mtl727b60 *material = list->display_materials[clip->material_ids[i]];
    if (material == NULL) {
      break;
    }
    found = 1;
    for (; material != NULL; material = material->next) {
      material->attribs.alpha_mode = 1;
      NuMtlUpdate((NUMTL *)material);
    }
  }
  return found;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d7c0
void NuSpecialBurstDrawAt(nuhspecial_s *special, u32 count, NUMTX *matrices,
                          i32 clip) {
  NUSPECIAL_LEGACY *runtime;
  nuhspecial_s *handle = special;
  if (handle == NULL || handle->scene == NULL) {
    return;
  }

  runtime = NUSPECIAL_LEGACY_OF(handle);
  if (runtime != NULL && runtime->instance != NULL) {
    /* Legacy specials draw their scene object once per matrix. */
    void *object = handle->scene->objects[runtime->instance->object_index];
    i32 i;
    for (i = 0; i < (i32)count; ++i) {
      NuRndrGobj(object, &matrices[i]);
    }
    return;
  }
  if (handle->display_special == NULL) {
    return;
  }
  NuDisplayListBurstRndrSpecial(special, count, matrices, clip);
}

// FUNCTION: LEGOBATMAN 0x0072d820
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx) {
  SetMtxSpecial *special = (SetMtxSpecial *)special_;
  SetMtxM *matrix = (SetMtxM *)mtx;
  SetMtxLegacy *legacy;
  SetMtxDisplay *display;
  SetMtxList *display_list;

  if (special == NULL || special->scene == NULL) {
    return;
  }
  legacy = special->special;
  if (legacy != NULL) {
    *legacy->matrix = *matrix;
    return;
  }
  display = special->display_special;
  display->draw_matrix = *matrix;
  display_list = special->scene->display_list;
  if ((display_list->vis & 1) != 0) {
    NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
    special->display_special->flags |= 0x400;
  }
}

// FUNCTION: LEGOBATMAN 0x0072d880
void NuSpecialSetDrawPos(nuhspecial_s *special_, nuvec_s *position_) {
  SetPosSpecial *special = (SetPosSpecial *)special_;
  f32 *position = (f32 *)position_;
  SetPosList *display_list;
  if (special == NULL || special->scene == NULL) {
    return;
  }
  if (special->special != NULL) {
    special->special->instance->x = position[0];
    special->special->instance->y = position[1];
    special->special->instance->z = position[2];
  } else {
    special->display_special->x = position[0];
    special->display_special->y = position[1];
    special->display_special->z = position[2];
    display_list = special->scene->display_list;
    if ((display_list->vis & 1) != 0) {
      NuDisplayListUpdateSpecial((struct nuhspecial_s *)special);
      special->display_special->flags |= 0x400;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072d910
void NuSpecialUpdate(nuhspecial_s *special) {
  if (special == NULL || special->display_special == NULL ||
      special->scene == NULL) {
    return;
  }
  if (special->scene->display_list == NULL ||
      (special->scene->display_list->instance_visibility_enabled & 1) == 0) {
    return;
  }
  special->display_special->flags |= 0x400;
  NuDisplayListUpdateSpecial(special);
}

// FUNCTION: LEGOBATMAN 0x0072d950
void NuQFntDestroy(VUFNT *fontp) {
  QFntDestroyView *font = (QFntDestroyView *)fontp;
  if (font != NULL) {
    i32 texture_id = *(i16 *)(font->material + 0x74);
    NuMtlDestroy((struct MtlFlags *)font->material);
    if ((font->flags & 1) == 0) {
      NuTexDestroy(texture_id);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0072d980
QFntLoadResult *NuQFntReadPS(void *font, i32 texture_id, i32 flags, i32 plane,
                             void *buffer_in, i32 end) {
  QDesc description;
  QFntW *reader = (QFntW *)font;
  NUQFNT_RENDER_DATA *platform;
  QBuffer *buffer = (QBuffer *)buffer_in;
  reader->material = (Mtl727b60 *)FUN_00727b60(0, 1, numtl_renderplane);
  reader->material->diffuse_r = 1.0f;
  reader->material->diffuse_g = 1.0f;
  reader->material->diffuse_b = 1.0f;
  reader->material->word = (reader->material->word & ~0x1000U) | 0x2000U;
  reader->material->word |= 0xc000U;
  reader->material->opacity = 1.0f;
  reader->material->word = (reader->material->word & ~14U) | 1U;
  reader->material->word |= 0x40000U;
  reader->material->texture_id = (i16)texture_id;
  reader->material->word = (reader->material->word & ~0x200U) | 0x100U;
  reader->material->word = (reader->material->word & ~0x800U) | 0x400U;
  memset(&description, 0, sizeof(description));
  description.default_scale = 1.0f;
  description.layer_flags |= 0x1000;
  description.flags = 0x1000;
  description.diffuse_map_ids[0] = texture_id;
  description.diffuse_colours[0] = 0xffffffff;
  description.vertex_format = (description.vertex_format & ~0x3000U) | 0x40901U;
  NuMtlSetShaderDesc((MtlColourView *)reader->material,
                     (MtlShaderDescBlob *)&description);
  NuMtlUpdate((NUMTL *)reader->material);
  platform = (NUQFNT_RENDER_DATA *)((buffer->addr + 15) & ~15U);
  reader->platform_data = platform;
  buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(*platform);
  platform = reader->platform_data;
  reader->x_scale = &platform->x_scale;
  reader->y_scale = &platform->y_scale;
  reader->color_abgr = &platform->colour;
  reader->hdr = NULL;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072db00
__declspec(noinline) QFntLoadResult *FUN_0072db00(const char **path, i32 a,
                                                  i32 b) {
  if (*path == NULL) {
    return NULL;
  }
  i32 *blk = (i32 *)NuPtrBlockFix((void *)*path);
  QFntLoadResult *font = (QFntLoadResult *)blk[0];
  i32 v = blk[1];
  char **pp = (char **)a;
  char *tex = *pp;
  *pp = tex + 0x80;
  *(i32 *)(tex + 0x74) = v;
  *(i32 *)(tex + 0x78) = 0x200000;
  i32 id = NuTexCreateNative((nunativetex_s *)tex);
  NuQFntReadPS(font, id, 4, 0, pp, b);
  return font;
}

// FUNCTION: LEGOBATMAN 0x0072db50
QFntLoadResult *FUN_0072db50(char *name, u32 *cursor, u32 limit) {
  char path[0x404];
  if (!NuStrFixExtPlatform(path, name, "fnt", 0x400, "pc")) {
    Unk_006fcec0();
    return 0;
  }
  if (*cursor < limit && *cursor != 0 && limit != 0) {
    i32 file = NuFileOpen(path, 0);
    if (file == 0)
      return 0;
    u32 size = (u32)NuFileOpenSize(file);
    u32 old = *cursor;
    *cursor = (old + 0x1f) & 0xffffffe0;
    const char *buf = (const char *)*cursor;
    *cursor += size;
    if (*cursor > limit) {
      *cursor = old;
      return 0;
    }
    NuFileRead(file, (void *)buf, size);
    NuFileClose(file);
    return FUN_0072db00(&buf, (i32)cursor, limit);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072dc80
void FUN_0072dc80(i32 a, i32 b) {
  const char *path = g_unk009a2490;
  QFntLoadResult *font = FUN_0072db00(&path, a, b);
  *(QFntLoadResult **)(QFntView **)&system_qfont = font;
  if (font != NULL) {
    font->scale = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0072dcb0
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height) {
  u16 glyph_index;
  f32 x_scale;
  f32 y_scale;
  QFntView *font = (QFntView *)fontp;
  if (font == NULL) {
    font = (*(QFntView **)&system_qfont);
  }
  if (font == NULL) {
    return;
  }
  glyph_index = QFntEncodeM(font);
  if (glyph_index != 0xffff) {
    x_scale = (f32)(width * 7.0 / font->glyphs[glyph_index].width);
    y_scale = (f32)(height * 18.0 / font->height);
  } else {
    y_scale = (f32)(height * 18.0 / font->height);
    x_scale = y_scale / height;
  }
  *font->scale_x = x_scale;
  if (NuQFntMode & 4) {
    *font->scale_y = y_scale;
  } else {
    *font->scale_y = (f32)(y_scale * 0.5);
  }
  NuQFntSetScale2d((VUFNT *)font, x_scale, y_scale);
}

// FUNCTION: LEGOBATMAN 0x0072dd90
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z) {
  void *stream;
  if (font == NULL) {
    font = system_qfont;
    if (font == NULL) {
      return;
    }
  }
  if (NuQFntMode & 2) {
    stream = NULL;
  } else {
    stream = (char *)*(void **)((char *)font + 0x40) + 4;
  }
  NuQFntMoveRS(stream, font, x, y, z);
}

// FUNCTION: LEGOBATMAN 0x0072dde0
VUFNT *NuQFntCreate(QfLegacy *font, i32 flags, i32 options, VARIPTR *buffer,
                    VARIPTR *end) {
  i32 sort_priority = options >> 16;
  options &= 0xffff;
  f32 width = (f32)g_unk029f1884[font->material->tex_id - 1]->width;
  f32 height = (f32)g_unk029f1884[font->material->tex_id - 1]->height;
  VUFNT *result = (VUFNT *)((buffer->addr + 15) & ~15U);
  i32 i;
  i32 index;
  buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(*result) +
                 sizeof(NUQFNT_RENDER_DATA);
  memset(result, 0, sizeof(*result) + sizeof(NUQFNT_RENDER_DATA));
  result->platform_data = (NUQFNT_RENDER_DATA *)(result + 1);
  result->glyph_count = font->glyph_count;
  result->legacy_font = font;
  result->height = font->height;
  result->baseline = font->baseline;
  result->ic_gap = font->ic_gap;
  result->space_width = font->glyphs[0].u1 * width - font->glyphs[0].u0 * width;
  result->hdr = buffer->void_ptr;
  *buffer->f32_ptr = result->ic_gap;
  buffer->addr += 4;
  *buffer->f32_ptr = result->height;
  buffer->addr += 4;
  *buffer->f32_ptr = 1.0f / width;
  buffer->addr += 4;
  *buffer->f32_ptr = 1.0f / height;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  *buffer->f32_ptr = result->space_width;
  buffer->addr += 4;
  *(i32 *)buffer->void_ptr = 0;
  buffer->addr += 4;
  result->x_scale = buffer->f32_ptr;
  *buffer->f32_ptr = 1.0f;
  buffer->addr += 4;
  result->y_scale = buffer->f32_ptr;
  *buffer->f32_ptr = 0.5f;
  buffer->addr += 4;
  result->glyphs = (VUFNTCHAR *)buffer->void_ptr;
  for (i = 0; i < (font->glyph_count < 256 ? font->glyph_count : 256); ++i) {
    f32 x = font->glyphs[i].u0 * width;
    *buffer->f32_ptr = x;
    buffer->addr += 4;
    *buffer->f32_ptr = font->glyphs[i].v0 * height;
    buffer->addr += 4;
    *buffer->f32_ptr = font->glyphs[i].u1 * width - font->glyphs[i].u0 * width;
    buffer->addr += 4;
  }
  result->unicode_map = (VUCHARIDX *)buffer->void_ptr;
  for (i = 0; i < 256; ++i) {
    index = font->character_map[i];
    if (index == 255) {
      index = 0;
    }
    *buffer->char_ptr++ = (char)(i == 32 ? font->glyph_count : index);
  }
  result->material = (struct numtl_s *)((buffer->addr + 15) & ~15U);
  buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(NUMTL);
  memcpy(result->material, font->material, sizeof(NUMTL));
  Unk_006f01e0((QfMtl *)result->material, options);
  if (flags & 8) {
    result->material->attribs.word2 &= ~4U;
  } else {
    result->material->attribs.word2 |= 4U;
  }
  result->material->attribs.word =
      (result->material->attribs.word & ~0x10000U) | 0x20000U;
  if (flags & 2) {
    result->material->attribs.word &= ~15U;
  } else {
    result->material->attribs.word =
        (result->material->attribs.word & ~14U) | 1U;
  }
  if (flags & 0x40) {
    result->material->attribs.word &= ~0xc000U;
  } else if (flags & 0x20) {
    result->material->attribs.word =
        (result->material->attribs.word & ~0x8000U) | 0x4000U;
  } else {
    result->material->attribs.word |= 0xc000U;
  }
  if (flags & 4) {
    result->material->attribs.word =
        (result->material->attribs.word & ~0x20U) | 0x10U;
  } else if (flags & 0x10) {
    result->material->attribs.word =
        (result->material->attribs.word & ~0x10U) | 0x20U;
  } else {
    result->material->attribs.word &= ~0x30U;
  }
  result->material->sort_priority = (i16)sort_priority;
  NUMTL *m = result->material;
  NuMtlUpdatePS(m);
  m->version += 1;
  result->platform_data->x = result->platform_data->y =
      result->platform_data->z = 0.0f;
  return result;
}

// from saga nu2api/nu3d/nuqfnt.cpp
// FUNCTION: LEGOBATMAN 0x0072e150
vufnt_s *NuQFntDuplicate(vufnt_s *font_, i32 flags, i32 plane, VARIPTR *buffer,
                         VARIPTR *end) {
  QFNTFILE *font = (QFNTFILE *)font_;
  QFNTFILE *reader = font;
  QFNTFILE *duplicate;
  i32 previous_plane;
  if (font == NULL) {
    NuErrorUnk006fceb0();
  }
  duplicate = (QFNTFILE *)((buffer->addr + 15) & ~15U);
  buffer->addr = (buffer->addr + 15) & ~15U;
  buffer->addr += reader->size;
  if (buffer->addr < end->addr) {
    NuMemCpy((unsigned char *)duplicate, (unsigned char *)font, reader->size);
    duplicate->flags |= 1;
    duplicate->glyphs = duplicate->glyphs + (u32)duplicate - (u32)font;
    duplicate->unicode_map =
        duplicate->unicode_map + (u32)duplicate - (u32)font;
  }
  previous_plane = NuMtlSetCurrentRenderPlane(plane);
  if (flags & 8) {
    duplicate->mtl = ((NUMTL *)FUN_00727b60(1, 1, numtl_renderplane));
  } else {
    duplicate->mtl = NuMtlCreateInline(1);
  }
  duplicate->mtl->attribs = font->mtl->attribs;
  duplicate->mtl->tex_id = font->mtl->tex_id;
  duplicate->mtl->sort_priority = font->mtl->sort_priority;
  duplicate->mtl->attribs.word =
      (duplicate->mtl->attribs.word & ~0x10000U) | 0x20000U;
  if (flags & 8) {
    duplicate->mtl->attribs.word2 &= ~0x800000U;
  }
  if (flags & 0x40) {
    duplicate->mtl->attribs.word &= ~0xc000U;
  }
  NuMtlUpdateInline(duplicate->mtl);
  NuMtlSetCurrentRenderPlane(previous_plane);
  return (vufnt_s *)duplicate;
}

void NuTimeBarInitEx(i32 a, i32 b);

void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z);
struct vufnt_s;
extern vufnt_s *system_qfont;
// GLOBAL: LEGOBATMAN 0x029f3f38
extern u32 NuQFntMode;

// The platform data NuQFntLoadPtr appends to a font.
struct QFntRenderData {
  u32 colour;
  char pad4[0x50 - 4];
  f32 x_scale;
  f32 y_scale;
};
struct QFntLoadView {
  char pad0[0x2c];
  f32 *x_scale;
  f32 *y_scale;
  u32 glyphs;
  u32 unicode_map;
  char pad3c[0x40 - 0x3c];
  QFntLoadMtl *mtl;
  u32 *color_abgr;
  QFntRenderData *platform_data;
};
extern "C" int sprintf(char *, const char *, ...);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);
struct QFntLoadResult *FUN_0072db50(char *name, u32 *cursor, u32 limit);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
void NuTexDestroy(int);
// FUNCTION: LEGOBATMAN 0x0072e270
vufnt_s *NuQFntLoadPtr(char *name, char *texture_path, i32 flags, i32 plane,
                       VARIPTR *buffer, VARIPTR *end) {
  VARIPTR saved;
  i32 texture_id;
  char filename[1024];
  QFntRenderData *platform;
  QFntLoadView *reader;
  i32 size;
  QFntLoadView *font =
      (QFntLoadView *)FUN_0072db50(name, (u32 *)buffer, end->addr);
  u32 address;
  char unused;
  if (font != NULL) {
    return (vufnt_s *)font;
  }
  saved = *buffer;
  buffer->addr = (buffer->addr + 15) & ~15U;
  sprintf(filename, "%s.qfn", name);
  address = buffer->addr;
  size = NuFileLoadBuffer(filename, buffer->void_ptr, end->addr - address);
  if (size != 0) {
    u32 unicode_map;
    u32 relocated;
    font = (QFntLoadView *)buffer->void_ptr;
    reader = font;
    reader->glyphs = reader->glyphs + (u32)font;
    relocated = reader->unicode_map + (u32)font;
    unicode_map = relocated;
    reader->unicode_map = unicode_map;
    buffer->addr = (buffer->addr + size + 15) & ~15U;
    platform = (QFntRenderData *)buffer->void_ptr;
    reader->platform_data = platform;
    buffer->addr += sizeof(*platform);
    platform = reader->platform_data;
    reader->x_scale = &platform->x_scale;
    reader->y_scale = &platform->y_scale;
    reader->color_abgr = &platform->colour;
    if (texture_path == NULL) {
      sprintf(filename, "%s", name);
    } else {
      sprintf(filename, "%s", texture_path);
    }
    texture_id = ((i32 (*)(char *, u32 *, u32))NuTexRead)(
        filename, (u32 *)buffer, end->addr);
    if (texture_id != 0) {
      font->mtl = (QFntLoadMtl *)NuMtlCreateInline(1);
      if (font->mtl != NULL) {
        u32 attribs;
        QFntLoadMtl *material;
        font->mtl->r = 1.0f;
        font->mtl->g = 1.0f;
        font->mtl->b = 1.0f;
        material = font->mtl;
        material->word = (font->mtl->word & ~0x1000U) | 0x2000U;
        attribs = font->mtl->word;
        font->mtl->word = attribs | 0xc000U;
        font->mtl->opacity = 1.0f;
        font->mtl->word = (font->mtl->word & ~14U) | 1U;
        font->mtl->word |= 0x40000U;
        font->mtl->tex = (i16)texture_id;
        NuMtlUpdateInline((NUMTL *)font->mtl);
        return (vufnt_s *)font;
      }
      NuTexDestroy(texture_id);
    }
  }
  NuDebugUnk006fced0(name);
  *buffer = saved;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0072e430
void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags) {
  NUQFNT_RENDER_DATA *render_data = font->platform_data;
  f32 x = render_data->x;
  f32 y = render_data->y;
  f32 z = render_data->z;
  f32 inverse_texture_width;
  f32 inverse_texture_height;
  f32 height;
  f32 space_width;
  u32 colour;
  u32 is_3d;
  u16 character;

  if (text != NULL) {
    if (font->material->tex_id > 0) {
      inverse_texture_width =
          1.0f / g_unk029f1884[font->material->tex_id - 1]->width;
      inverse_texture_height =
          1.0f / g_unk029f1884[font->material->tex_id - 1]->height;
    } else {
      inverse_texture_width = 1.0f;
      inverse_texture_height = 1.0f;
    }

    height = font->height * *font->y_scale;
    if (nuqfnt_space_width != 0.0f) {
      space_width = nuqfnt_space_width * *font->x_scale;
    } else {
      space_width = font->space_width * *font->x_scale;
    }

    g_unk029dcd40++;
    FUN_006ef3d0(0);
    is_3d = flags & 4;
    if (is_3d) {
      FUN_006f5cc0(12, 7, (PrimMtl *)font->material,
                   (struct DLMtx *)&font->platform_data->matrix);
    } else {
      FUN_006f5b20(16, 7, (PrimMtl *)font->material);
    }

    colour = render_data->colour;
    while ((character = *text) != 0) {
      ++text;
      VUFNTCHAR *glyph = &font->glyphs[character];
      f32 glyph_width;
      if (character == 0x20) {
        glyph_width = space_width;
      } else {
        glyph_width = glyph->width * *font->x_scale;
      }
      f32 left;
      f32 top;
      f32 bottom;
      f32 right;

      if (is_3d) {
        top = y - height;
        bottom = y;
      } else {
        top = y;
        bottom = y + height;
      }
      if ((flags & 1) != 0 && (u16)(character - 0x30) <= 9) {
        i16 zero_index = (i16)NuQFntEncodeUnicodeChar(font, 0x30);
        VUFNTCHAR *zero = &font->glyphs[zero_index];
        f32 digit_width = zero->width * *font->x_scale;
        f32 offset = digit_width - glyph_width;
        left = offset + x;
        right = offset + x + glyph_width;
        glyph_width = digit_width;
      } else {
        left = x;
        right = left + glyph_width;
      }
      if (character != 0x20) {
        if (is_3d) {
          f32 u0 = inverse_texture_width * glyph->x;
          f32 v0 = inverse_texture_height * glyph->y;
          f32 u1 = (glyph->width + glyph->x) * inverse_texture_width;
          f32 v1 = (glyph->y + font->height) * inverse_texture_height;
          QFNT_VERTEX(colour, left, top, z, u0, v1);
          QFNT_VERTEX(colour, right, top, z, u1, v1);
          QFNT_VERTEX(colour, right, bottom, z, u1, v0);
          QFNT_VERTEX(colour, right, bottom, z, u1, v0);
          QFNT_VERTEX(colour, left, bottom, z, u0, v0);
          QFNT_VERTEX(colour, left, top, z, u0, v1);
        } else {
          struct Unk029dcd34 *vertex;
          f32 u0;
          f32 v0;
          f32 u1;
          f32 v1;
          NuPrim2DAddCLR(colour);
          v0 = inverse_texture_height * glyph->y;
          u0 = inverse_texture_width * glyph->x;
          vertex = *g_unk029dcd34;
          vertex->u = u0;
          vertex->v = v0;
          NuPrim2DAddXYZ(left, top, 0.0f);
          NuPrim2DAddCLR(colour);
          v1 = (glyph->y + font->height) * inverse_texture_height;
          u1 = (glyph->x + glyph->width) * inverse_texture_width;
          vertex = *g_unk029dcd34;
          vertex->u = u1;
          vertex->v = v1;
          NuPrim2DAddXYZ(right, bottom, 0.0f);
        }
      }
      x += font->ic_gap * *font->x_scale + glyph_width;
    }

    if (is_3d) {
      NuPrimFlushCount2();
    } else {
      NuPrimFlushCount();
    }
    g_unk029dcd40--;
    FUN_006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
  }
}

// FUNCTION: LEGOBATMAN 0x0072e8f0
void NuQFntMove2d(QFNTFILE *font, f32 x, f32 y, f32 z) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  if (font == NULL) {
    font = (QFNTFILE *)system_qfont;
  }
  if (font != NULL) {
    NuQFntMoveRS(0, (vufnt_s *)font, x, y, z);
  }
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

struct Unk0072e970Buf {
  i32 joint_count;
  i16 max_joints;
  void *joints;
  u8 *joint_flags;
};
struct Unk0072e970Anim {
  char pad0[4];
  u16 count;
};
struct Unk0072e970Obj {
  char pad0[0x168];
  i32 f168;
};
struct Unk0072e970Glob {
  char pad0[4];
  i16 count;
};
struct ANI3_BUFFER;
extern ANI3_BUFFER *globalbuffer;
// GLOBAL: LEGOBATMAN 0x029f3efc
extern void (*JointProcAnimFn)(Unk0072e970Buf *, Unk0072e970Obj *, void *,
                               void *);
extern "C" void *NuScratchAlloc32(i32 size);
extern "C" void NuScratchRelease(void);
i32 FUN_0070c860(struct ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object);
void FUN_0072d000(ANI3_BUFFER *buf, NUHGOBJ_EVAL *obj, numtx_s *a,
                  void (*b)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *,
                            float),
                  nuvec_s *v, void *c);
struct NUHGOBJ_EVAL;
i32 findrange(NUHGOBJ_EVAL *object, i32 first_joint);

// Joints to play from first_joint on: its subtree, or all of them for 0
// (as FUN_0072d530 counts them).
static __forceinline i32 JointRangeCount(Unk0072e970Obj *obj, i32 first_joint) {
  i32 count;
  if (first_joint != 0) {
    count = findrange((NUHGOBJ_EVAL *)obj, first_joint) + 1;
  } else {
    count = obj->f168;
  }
  count -= first_joint;
  return count;
}

// FUNCTION: LEGOBATMAN 0x0072e970
void FUN_0072e970(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                  void *a4, void *a5, void *a6, void *a7, void *a8) {
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  f32 adjusted_time;
  root_translation.x = root_translation.y = root_translation.z = 0.0f;
  buffer.max_joints = ((Unk0072e970Glob *)globalbuffer)->count;
  buffer.joint_count = 0;
  buffer.joints =
      (void *)(((u32)NuScratchAlloc32((buffer.max_joints + 1) * 48) + 15u) &
               ~15u);
  buffer.joint_flags = (u8 *)NuScratchAlloc32(buffer.max_joints);
  buffer.joint_count = anim->count;
  adjusted_time = time - 1.0;
  i32 first_joint = 0;
  i32 count = JointRangeCount(obj, first_joint);
  FUN_0070c860((struct ani3_playheader_s *)anim, adjusted_time,
               (ANI3_BUFFER *)&buffer, count, first_joint, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buffer, obj, a4, a5);
  }
  FUN_0072d000(
      (ANI3_BUFFER *)&buffer, (NUHGOBJ_EVAL *)obj, (numtx_s *)a6,
      (void (*)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *, float))a7,
      (nuvec_s *)&root_translation.x, a8);
  NuScratchRelease();
  NuScratchRelease();
}

struct nuanimbuff_s;
void NuAnimBuffCreateScratch(nuanimbuff_s *buffer);
void NuAnimBuffDestroyScratch(nuanimbuff_s *buffer);
struct numtx_s;
void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count, void *override_data,
                 numtx_s *matrices);

// FUNCTION: LEGOBATMAN 0x0072ea60
i32 FUN_0072ea60(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                 void *matrices, i32 count) {
  i32 joint_count = obj->f168;
  if (joint_count < count) {
    return 0;
  }
  if (anim == NULL) {
    obj->f168 = count;
    NuHGobjEval((NUHGOBJ_EVAL *)obj, 0, anim, (numtx_s *)matrices);
    obj->f168 = joint_count;
    return 1;
  }
  if (anim->count != joint_count) {
    return 0;
  }
  if (anim->count < count) {
    return 0;
  }
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  anim->count = count;
  obj->f168 = count;
  NuAnimBuffCreateScratch((nuanimbuff_s *)&buffer);
  buffer.joint_count = anim->count;
  f32 adjusted_time = time - 1.0;
  i32 first_joint = 0;
  i32 joints = JointRangeCount(obj, first_joint);
  FUN_0070c860((struct ani3_playheader_s *)anim, adjusted_time,
               (ANI3_BUFFER *)&buffer, joints, first_joint, obj);
  FUN_0072d000((ANI3_BUFFER *)&buffer, (NUHGOBJ_EVAL *)obj, (numtx_s *)matrices,
               NULL, (nuvec_s *)&root_translation.x, NULL);
  NuAnimBuffDestroyScratch((nuanimbuff_s *)&buffer);
  anim->count = joint_count;
  obj->f168 = joint_count;
  return 1;
}

union DWA_CURVE_CELL;
struct AnimHdrView;
void NuAnimData2CalcTime(struct NUANIMDATA2 *anim, f32 frame,
                         NUANIM_TIME2 *time);
void PCBuildLegacySkeletalJoint(DWA_CURVE_CELL *curves, i8 *formats,
                                u8 node_flags, NUANIM_TIME2 *time,
                                NUHGOBJ_EVAL_JOINT *joint, NUVEC *scale,
                                NUVEC *parent_scale, NUMTX *matrix,
                                NUHGOBJ_JOINT_OVERRIDE *override,
                                NUVEC *root_translation,
                                NUVEC *locator_translation);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
// GLOBAL: LEGOBATMAN 0x029f3f58
extern i32 ddmaxjoints;
// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX numtx_identity;

struct Unk0072eb50Obj {
  char pad0[0x168];
  i32 joint_count;            // 0x168
  NUHGOBJ_EVAL_JOINT *joints; // 0x16c
  char pad170[0x178 - 0x170];
  i32 override_map_count; // 0x178
  u8 *override_map;       // 0x17c
};
struct Unk0072eb50Anim {
  u32 magic;              // 0x00
  i16 node_count;         // 0x04
  i16 curve_count;        // 0x06
  u32 pad8;               // 0x08
  DWA_CURVE_CELL *curves; // 0x0c
  i8 *curve_types;        // 0x10
  i8 *node_flags;         // 0x14
};
typedef void (*Unk0072eb50RootFn)(NUMTX *, void *, NUVEC *, void *, NUVEC *,
                                  f32);

// FUNCTION: LEGOBATMAN 0x0072eb50
void NuHGobjEvalAnim2Root(NUHGOBJ_EVAL *object_, struct ANI3_HEADER *animation_,
                          f32 time, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices,
                          Unk0072eb50RootFn root_fn, void *root_data) {
  Unk0072eb50Obj *object = (Unk0072eb50Obj *)object_;
  Unk0072eb50Anim *animation = (Unk0072eb50Anim *)animation_;
  NUVEC scales[256];
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
  NUANIM_TIME2 anim_time;
  NUMTX local_matrix;
  NUVEC translation;
  NUVEC locator_translation;
  u8 i;
  if ((animation->magic & 0xffffff00) == 0x414e4900) {
    FUN_0072e970((Unk0072e970Obj *)object, (Unk0072e970Anim *)animation, time,
                 (void *)override_count, overrides, matrices, (void *)root_fn,
                 root_data);
    return;
  }
  if (object->joint_count > ddmaxjoints) {
    ddmaxjoints = object->joint_count;
  }
  scales[255].x = 1.0f;
  scales[255].y = 1.0f;
  scales[255].z = 1.0f;
  NuAnimData2CalcTime((struct NUANIMDATA2 *)animation, time, &anim_time);
  if (override_count != 0) {
    memset(joint_overrides, 0, object->joint_count * 4);
    for (i = 0; (i32)i < override_count; ++i) {
      if ((i32)overrides[i].joint_index < object->override_map_count) {
        u8 index = object->override_map[overrides[i].joint_index];
        if (index != 255) {
          joint_overrides[index] = &overrides[i];
        }
      }
    }
  }
  for (i = 0; (i32)i < object->joint_count; ++i) {
    NUMTX *output = &matrices[i];
    NUHGOBJ_JOINT_OVERRIDE *override_anim;
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 flags;
    if ((i32)i >= animation->node_count) {
      *output = numtx_identity;
      continue;
    }
    override_anim = override_count != 0 ? joint_overrides[i] : NULL;
    curves = (DWA_CURVE_CELL *)((u32)animation->curves +
                                i * animation->curve_count * 4);
    types = &animation->curve_types[i * animation->curve_count];
    flags = animation->node_flags[i];
    if (i == 0) {
      PCBuildLegacySkeletalJoint(
          curves, types, flags, &anim_time, &object->joints[i], &scales[i],
          &scales[object->joints[i].parent_index], &local_matrix, override_anim,
          &translation, &locator_translation);
    } else {
      PCBuildLegacySkeletalJoint(curves, types, flags, &anim_time,
                                 &object->joints[i], &scales[i],
                                 &scales[object->joints[i].parent_index],
                                 &local_matrix, override_anim, NULL, NULL);
    }
    if (i == 0 && root_fn != NULL) {
      root_fn(&local_matrix, root_data, &translation, NULL,
              &locator_translation, 0.0f);
    }
    u8 parent = object->joints[i].parent_index;
    if (parent == 255) {
      if (flags & 0x40) {
        scales[i].x = 1.0f;
        scales[i].y = 1.0f;
        scales[i].z = 1.0f;
      }
      *output = local_matrix;
    } else {
      NuMtxMulVU0(output, &local_matrix, &matrices[parent]);
    }
  }
}

struct Unk0072ee60Anim {
  char pad0[4];
  u16 count;
  char pad6[0xd];
  u8 flag;
};
// GLOBAL: LEGOBATMAN 0x029f3e02
extern unsigned char ForceEulerToQuat;
extern int NumQuatPushes;
// GLOBAL: LEGOBATMAN 0x029ee7a0
extern unsigned char QuatPushes[4];
void FUN_0072d530(ANI3_BUFFER *buffer, struct ani3_playheader_s *anim,
                  f32 frame, i32 blend_anim, f32 blend, i32 first_joint,
                  void *object, ANI3_JOINT *out);
i32 FUN_0070d900(struct ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object);

// FUNCTION: LEGOBATMAN 0x0072ee60
void FUN_0072ee60(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  Unk0072e970Buf buf;
  NUVEC root;
  __declspec(align(16)) f32 blend[12];
  buf.max_joints = ((Unk0072e970Glob *)globalbuffer)->count;
  buf.joint_count = 0;
  void *p = NuScratchAlloc32((buf.max_joints + 1) * 0x30);
  buf.joints = (void *)(((u32)p + 0xf) & ~0xf);
  buf.joint_flags = (u8 *)NuScratchAlloc32(buf.max_joints);
  root.x = root.y = root.z = 0.0f;
  unsigned char prev = ForceEulerToQuat;
  unsigned char nv = (a1->flag | a2->flag) & 1 | prev;
  if (NumQuatPushes < 4) {
    QuatPushes[NumQuatPushes++] = ForceEulerToQuat;
    ForceEulerToQuat = nv;
  } else {
    NuErrorUnk006fceb0();
  }
  i32 first_joint = 0;
  FUN_0072d530((ANI3_BUFFER *)&buf, (struct ani3_playheader_s *)a1, t1, 1, 0.0f,
               first_joint, obj, (ANI3_JOINT *)blend);
  buf.joint_count = a2->count;
  i32 joints = JointRangeCount(obj, first_joint);
  FUN_0070d900((struct ani3_playheader_s *)a2, t2 - 1.0f, (ANI3_BUFFER *)&buf,
               w, joints, first_joint, blend, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buf, obj, a4, a5);
  }
  FUN_0072d000(
      (ANI3_BUFFER *)&buf, (NUHGOBJ_EVAL *)obj, (numtx_s *)a6,
      (void (*)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *, float))a7,
      (nuvec_s *)&root.x, a8);
  NuScratchRelease();
  NuScratchRelease();
  if (NumQuatPushes != 0) {
    ForceEulerToQuat = QuatPushes[--NumQuatPushes];
  } else {
    AnimationDiagnosticNoOp();
  }
}

// FUNCTION: LEGOBATMAN 0x0072efe0
void Unk_0072efe0(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  if ((*(u32 *)a1 & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60(obj, a1, t1, a2, t2, w, a4, a5, a6, a7, a8);
    return;
  }
  AnimationDiagnosticNoOp();
}

struct MaskMtl72f140 {
  char pad0[0x40];
  u32 word;
  u32 word2;
};
void RenderPostViewportReset(void);
struct PrimMtl;
// Also defined static in nuanim_gen.cpp, which creates both materials. Static
// is needed for the match: FUN_00737e20 does not reload after storing through.

// FUNCTION: LEGOBATMAN 0x0072f040
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha) {
  currentScene.clear_alpha = alpha;
  currentScene.clear_flags_08 |= clear_flags;
  currentScene.bg_colour = background_colour;
  NuVpGetPosition2(&currentScene.viewport_x, &currentScene.viewport_y);
  currentScene.calc_1c =
      (f32)(vpCurrent_29e3ae0.width * 0.0625 / ((f64)PS2_REZ_W / PS2_VREZ_W));
  currentScene.calc_20 =
      (f32)(vpCurrent_29e3ae0.height * 0.0625 / ((f64)PS2_REZ_H / PS2_VREZ_H));
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072f0b0
void NuLightSpeedBlur(i32 reuse_camera, f32 scale) {
  NU_POST_SPEED_PARAMETERS *parameters = &currentScene.speed_blur;
  f32 frame_time;
  if (g_unk009a6ea8 == 0) {
    return;
  }
  parameters->enabled = 1;
  if (reuse_camera == 0) {
    NuMtxMulH(&g_unk02a118a8, &parameters->current, &g_unk009a6f10);
    NuMtxMulH(&g_unk02a11868, &vmtx, &g_unk009a6f10);
  }
  frame_time = nuapi.frametime;
  parameters->previous = g_unk02a11868;
  parameters->current = g_unk02a118a8;
  parameters->frame_time = frame_time;
  parameters->scale = scale;
}

// FUNCTION: LEGOBATMAN 0x0072f140
void NuRndrInitGeneric(void) {
  i32 saved_plane = (i32)numtl_renderplane;
  numtl_renderplane = 22;
  if (g_unk029f3f94 == NULL) {
    MaskMtl72f140 *material;
    g_unk029f3f94 = (PrimMtl *)FUN_00727b60(0, 1, numtl_renderplane);
    material = (MaskMtl72f140 *)g_unk029f3f94;
    material->word = (material->word & 0xff9fbff2u) | 0x00108002;
    NuMtlUpdateInline((NUMTL *)g_unk029f3f94);
  }
  if (g_unk029f3f98 == NULL) {
    MaskMtl72f140 *material;
    g_unk029f3f98 = (PrimMtl *)FUN_00727b60(0, 1, numtl_renderplane);
    material = (MaskMtl72f140 *)g_unk029f3f98;
    material->word2 &= ~3u;
    material->word = (material->word & 0x806fbff2u) | 0x00608002;
  }
  if (saved_plane >= 24 || saved_plane < 0) {
    AnimationDiagnosticNoOp();
  }
  numtl_renderplane = saved_plane;
  RenderPostViewportReset();
}

// FUNCTION: LEGOBATMAN 0x0072f1f0
i32 NuRndrHighResScreenGrab(char *prefix, f32 scale, f32 a, f32 b, f32 c,
                            i32 number) {
  static f32 yTiles;
  static f32 xTiles;
  static SCREENGRAB_TILE_PARAMS params;
  static i32 fh;
  static f32 yPos;
  static f32 xPos;
  static i32 header_size;
  static i32 delay;
  static i32 xOffsetHack;
  char path[256];
  ScreenGrabBmpFileHeader file_header;
  ScreenGrabBmpInfoHeader info_header;
  u8 *tile = NULL;
  f32 remainder;
  f32 w;
  f32 h;
  u8 *data;
  i32 bytes;
  i32 width;
  i32 height;
  i32 y;
  i32 row;
  __int64 offset;

  remainder = NuFmod(scale, 0.5f);
  scale -= remainder;
  if (remainder > 0.25f) {
    scale += 0.5;
  }
  if (scale < 0.5f) {
    scale = 0.5f;
  } else if (scale > 4.0f) {
    scale = 4.0f;
  }
  {
    f32 n = scale / 0.75;
    f32 whole = (f32)(i32)n;
    xTiles = yTiles = n > whole ? whole + 1.0 : whole;
  }
  if (dump_state == -1) {
    NuRndrDoingScreenGrab = 1;
    Unk_006ed650(&params, (i32)(xTiles * xTiles), b, a, c);
    if (number >= 0) {
      sprintf(path, "%s%d.bmp", prefix, number);
    } else {
      i32 index;
      sprintf(path, "%s.bmp", prefix);
      index = 0;
      while (NuFileSize(path) > 0) {
        sprintf(path, "%s%03d.bmp", prefix, index++);
      }
    }
    width = (u32)(PS2_REZ_W * scale);
    height = (u32)(scale * PS2_REZ_H);
    file_header.bfType = 0x4d42;
    file_header.bfSize = PS2_REZ_W * PS2_REZ_H * 12 + 0x36;
    file_header.bfReserved1 = 0;
    file_header.bfReserved2 = 0;
    file_header.bfOffBits = 0x36;
    info_header.biSize = 0x28;
    info_header.biWidth = width;
    info_header.biHeight = height;
    info_header.biPlanes = 1;
    info_header.biBitCount = 0x18;
    info_header.biCompression = 0;
    info_header.biSizeImage = info_header.biWidth * info_header.biHeight * 3;
    info_header.biXPelsPerMeter = 1;
    info_header.biYPelsPerMeter = 1;
    info_header.biClrUsed = 0;
    info_header.biClrImportant = 0;
    fh = NuFileOpen(path, 1);
    if (fh == 0) {
      Unk_006ed660(&params);
      dump_state = -1;
      xTiles = yTiles = xPos = yPos = 0.0f;
      RenderPostViewportReset();
      return 0;
    }
    NuFileWrite(fh, &file_header, sizeof(file_header));
    NuFileWrite(fh, &info_header, sizeof(info_header));
    NuFileSeek(fh, info_header.biSizeImage - 1, 1);
    // Only extends the file to its full size: the byte itself is never set.
    NuFileWrite(fh, &row, 1);
    yPos = xPos = 0.0f;
    header_size = file_header.bfOffBits;
    dump_state = 0;
    delay = 3;
    xOffsetHack = 0;
    h = (f32)PS2_VREZ_H;
    w = (f32)PS2_VREZ_W;
    {
      f64 sy = h * yPos * 0.75;
      f64 border_y = -0.125 * h;
      f64 sx = w * xPos * 0.75;
      f64 border_x = -0.125 * w;
      NuVpSetRegions((sx + border_x) / scale, (sy + border_y) / scale,
                     (w + sx + border_x) / scale, (h + sy + border_y) / scale,
                     0.0f, 0.0f, w, h);
    }
    return 1;
  }
  if (delay != 0) {
    --delay;
    return 1;
  }
  Unk_ClearOut_006ed670((i32 *)&tile);
  if (tile == NULL) {
    Unk_006ed660(&params);
    dump_state = -1;
    NuFileClose(fh);
    xTiles = yTiles = xPos = yPos = 0.0f;
    RenderPostViewportReset();
    return 0;
  }
  if (params.channels[3] != -1 || params.channels[0] != 0 ||
      params.channels[1] != 1 || params.channels[2] != 2) {
    u8 *out;
    i32 x;
    bytes = params.channels[3] != -1 ? 4 : 3;
    out = tile;
    for (row = 0; row < PS2_REZ_H; ++row) {
      for (x = 0; x < bytes * PS2_REZ_W; x += bytes) {
        u8 rgba[4];
        rgba[0] = tile[params.width * bytes * row + x];
        rgba[1] = tile[params.width * bytes * row + x + 1];
        rgba[2] = tile[params.width * bytes * row + x + 2];
        rgba[3] = tile[params.width * bytes * row + x + 3];
        *out++ = rgba[params.channels[0]];
        *out++ = rgba[params.channels[1]];
        *out++ = rgba[params.channels[2]];
      }
    }
  }
  f32 rez_w = (f32)PS2_REZ_W;
  width = (i32)(rez_w * 0.75);
  f32 rez_h = (f32)PS2_REZ_H;
  height = (i32)(rez_h * 0.75);
  if (xPos == xTiles - 1.0f) {
    width = (i32)(scale * rez_w - (xTiles - 1.0f) * 0.75 * rez_w);
  }
  if (yPos == yTiles - 1.0f) {
    height = (i32)(scale * rez_h - (yTiles - 1.0f) * 0.75 * rez_h);
  }
  data = tile + (u32)(xOffsetHack * 3 * rez_w / PS2_VREZ_W * scale) -
         (u32)(params.width * -3.0 * 0.125 * rez_h) -
         (u32)(rez_w * -0.125 * 3.0);
  if (yPos == yTiles - 1.0f) {
    data += (u32)((rez_h * 0.75 - height) * rez_w * 3.0);
  }
  offset = (__int64)(i32)((scale * rez_h - yPos * 0.75 * rez_h) * rez_w *
                          scale * 3.0) -
           (i32)(height * PS2_REZ_W * scale * 3.0) +
           (i32)(xPos * 0.75 * rez_w * 3.0) + header_size;
  for (y = 0; y < height; ++y) {
    NuFileSeek(fh, offset, 0);
    offset += (i32)(PS2_REZ_W * scale * 3.0);
    NuFileWrite(fh, data, width * 3);
    data += params.width * 3;
  }
  Unk_006ed680((i32 *)&tile);
  ++dump_state;
  if ((f32)dump_state < yTiles * xTiles) {
    f32 left;
    f32 right;
    f64 x0;
    f64 border_x;
    f64 y0;
    f64 border_y;
    xPos += 1.0f;
    if (xPos >= xTiles) {
      xPos = 0.0f;
      yPos += 1.0f;
    }
    w = (f32)PS2_VREZ_W;
    x0 = w * xPos * 0.75;
    border_x = -0.125 * w;
    left = (f32)((x0 + border_x) / scale);
    right = (f32)((w + x0 + border_x) / scale);
    if (right > w) {
      xOffsetHack = (i32)(right - w);
      right = w;
      left -= xOffsetHack;
    } else {
      xOffsetHack = 0;
    }
    h = (f32)PS2_VREZ_H;
    y0 = h * yPos * 0.75;
    border_y = -0.125 * h;
    NuVpSetRegions(left, (f32)((y0 + border_y) / scale), right,
                   (f32)((h + y0 + border_y) / scale), 0.0f, 0.0f, w, h);
    delay = 3;
    return 1;
  }
  Unk_006ed660(&params);
  dump_state = -1;
  NuFileClose(fh);
  xTiles = yTiles = xPos = yPos = 0.0f;
  h = (f32)PS2_VREZ_H;
  w = (f32)PS2_VREZ_W;
  NuVpSetRegions(0.0f, 0.0f, w, h, 0.0f, 0.0f, w, h);
  NuRndrDoingScreenGrab = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0072fc40
void OctreeRndr(u8 *results, NUVISIOCTREENODE *root, i32 instance_count) {
  OCTREE_STACK_ENTRY stack[128];
  i32 depth;
  if (root == NULL || instance_count == 0) {
    return;
  }
  depth = 0;
  stack[0].node = root;
  stack[0].next_child = 0;
  do {
    NUVISIOCTREENODE *node = stack[depth].node;
    f32 distance;
    i32 clip = FUN_00715be0(&node->minimum, &node->maximum, &numtx_identity,
                            node->far_clip, 1, &distance);
    if (clip != 0) {
      if (clip == 1) {
        if (OctreeDrawBounds != 0) {
          NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity,
                            0xff0000ff);
        }
        OctreeSetClipResults(results, node->inside_instances, 1,
                             node->inside_count);
      } else {
        i32 child;
        OctreeSetClipResults(results, node->partial_instances, 2,
                             node->partial_count);
        if (node->child_count == 0 && OctreeDrawBounds != 0) {
          NuRndrBoundingBox(&node->minimum, &node->maximum, &numtx_identity,
                            0xff00ff00);
        }
        child = stack[depth].next_child++;
        if (child != node->child_count) {
          ++depth;
          stack[depth].next_child = 0;
          stack[depth].node = node->children[child];
          continue;
        }
      }
    }
    --depth;
  } while (depth >= 0);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0072fd50
void NuVisiOctree(Unk0072fd50Result *result) {
  if (result->octree != NULL && do_octree != 0) {
    OctreeRndr(result->clip_results, result->octree->root,
               result->instance_count);
    result->flags |= 4;
  } else {
    result->flags &= ~4u;
  }
}

// FUNCTION: LEGOBATMAN 0x0072fd90
void FUN_0072fd90(NUMTX *out, NUMTX *in, Unk0072fd90Cam *cam, i32 flag) {
  if (flag == 0) {
    f32 far_clip;
    f32 near_clip;
    f32 half_fov;
    f32 cotangent;
    f32 horizontal;
    i32 angle;
    if (cam->f58 == 0.0f) {
      far_clip = cam->f50 - g_unk009a6ecc;
    } else {
      far_clip = cam->f58 - g_unk009a6ecc;
    }
    if (cam->f54 == 0.0f) {
      near_clip = cam->f4c;
    } else {
      near_clip = cam->f54;
    }
    half_fov = cam->f40 * 0.5;
    angle = (i32)((f64)half_fov * 10430.3779296875);
    cotangent = NuSinApprox(angle + 0x4000) / NuSinApprox(angle);
    horizontal = (cam->f48 * cotangent) * vpCurrent_29e3ae0.projection_scale_x;
    memset(&g_unk009a7090, 0, sizeof(g_unk009a7090));
    g_unk009a7090.m00 = horizontal;
    g_unk009a7090.m11 = vpCurrent_29e3ae0.projection_scale_y * cotangent;
    g_unk009a7090.m22 = (far_clip + near_clip) / (far_clip - near_clip);
    g_unk009a7090.m23 = 1.0f;
    g_unk009a7090.m32 =
        ((-2.0f * far_clip) * near_clip) / (far_clip - near_clip);
    g_unk009a7090.m33 = 0.0f;
  }
  NuMtxMulVU0(out, in, &g_unk009a7090);
}

// Scissor clip matrix: rebuilds the cached projection unless `fast` is set.
// FUNCTION: LEGOBATMAN 0x0072feb0
void FUN_0072feb0(NUMTX *out, NUMTX *view, Unk0072fd90Cam *cam, i32 fast) {
  if (fast == 0) {
    f32 far_clip;
    f32 near_clip;
    if (cam->f58 == 0.0f) {
      far_clip = cam->f50 - g_unk009a6ecc;
    } else {
      far_clip = cam->f58 - g_unk009a6ecc;
    }
    if (cam->f54 == 0.0f) {
      near_clip = cam->f4c;
    } else {
      near_clip = cam->f54;
    }
    f32 half_fov = cam->f40 * 0.5;
    i32 angle = (i32)(half_fov * 10430.3779296875);
    f32 cotangent = NuSinApprox(angle + 0x4000) / NuSinApprox(angle);
    f32 horizontal = cam->f48 * vpCurrent_29e3ae0.scissor_scale_x * cotangent;
    memset(g_unk02a11910, 0, sizeof(g_unk02a11910));
    g_unk02a11910[0] = horizontal;
    g_unk02a11910[5] = vpCurrent_29e3ae0.scissor_scale_y * cotangent;
    g_unk02a11910[10] = (far_clip + near_clip) / (far_clip - near_clip);
    g_unk02a11910[11] = 1.0f;
    g_unk02a11910[14] = far_clip * -2.0 * near_clip / (far_clip - near_clip);
  }
  NuMtxMulVU0(out, view, (NUMTX *)g_unk02a11910);
}

// from saga-pc nu2api/nu3d_includes.cpp (NuCameraSetEx)
// FUNCTION: LEGOBATMAN 0x0072ffc0
void FUN_0072ffc0(Unk0072fd90Cam *camera, i32 fast) {
  Unk0072fd90Cam *current = (Unk0072fd90Cam *)&global_camera;
  *current = *camera;
  ((void (*)(i32))Unk_006edfe0)(NuAtan2D(-current->mtx.m20, -current->mtx.m22));
  if (fast == 0) {
    NuVpUpdate();
  }
  if (g_unk029f3fb0 == 0) {
    FUN_006922f0(&vmtx, &current->mtx);
    NuMtxScaleVU0(&vmtx, &current->scale);
  } else {
    NUMTX mirror;
    NUMTX camera_inverse;
    NUMTX reflection_inverse;
    NuMtxCopyRaw((f32 *)&mirror, (f32 *)&vumtx_identity);
    mirror.m11 = -1.0f;
    NuMtxInv(&camera_inverse, &current->mtx);
    NuMtxInv(&reflection_inverse, &global_reflect.mtx);
    vmtx = reflection_inverse;
    if (g_unk029f3fb0 == 1) {
      NuMtxMul(&vmtx, &vmtx, &mirror);
    }
    NuMtxMul(&vmtx, &vmtx, &global_reflect.mtx);
    NuMtxMul(&vmtx, &vmtx, &camera_inverse);
  }
  if (fast == 0) {
    if (current->f44 == 0.0f) {
      NuMtxSetPerspectiveUnk((f32 *)&g_unk009a6f10, current->f40, current->f48,
                             current->f4c, current->f50);
    } else {
      NuMtxSetOrthoUnk((f32 *)&g_unk009a6f10, current->f44, current->f48,
                       current->f4c, current->f50);
    }
  }
  FUN_0072fd90(&vpc_vport_mtx, &vmtx, current, fast);
  if (g_unk029f3fbc != g_unk029f3fc0) {
    fast = 0;
    g_unk029f3fc0 = g_unk029f3fbc;
  }
  if (g_unk029f3fbc != 0) {
    FUN_0072fd90(&vpc_sci_mtx, &vmtx, current, fast);
  } else {
    FUN_0072feb0(&vpc_sci_mtx, &vmtx, current, fast);
  }
  g_unk009a6f90 = NuCameraScalingTemplate;
  NuMtxMulH(&g_unk009a6fd0, &vmtx, &g_unk009a6f10);
  NuMtxMulH(&g_unk009a70d0, &g_unk009a6fd0, &g_unk009a6f90);
  NuMtxMulH(&g_unk009a7110, &g_unk009a6f10, &g_unk009a6f90);
  if (fast == 0) {
    f32 half_fov = (f32)((f64)current->f40 * 0.5);
    i32 angle = (i32)((f64)half_fov * 10430.3779296875);
    f32 side;
    f32 squared;
    f32 reciprocal;
    zy = NuSinApprox(angle) / NuSinApprox(angle + 0x4000);
    zx = zy / current->f48;
    g_unk029e3c6c = g_unk009a1e48 * zx / PS2_REZ_W;
    g_unk029edc9c = zy * g_unk009a1e4c / PS2_REZ_H;
    g_unk009a7150.m02 = 0.0f;
    g_unk009a7150.m12 = NuSinApprox(angle + 0x4000);
    g_unk009a7150.m22 = NuSinApprox(angle);
    g_unk009a7150.m32 = 0.0f;
    g_unk009a7150.m03 = 0.0f;
    g_unk009a7150.m13 = -g_unk009a7150.m12;
    g_unk009a7150.m23 = g_unk009a7150.m22;
    g_unk009a7150.m33 = 0.0f;
    side = (g_unk009a7150.m22 / g_unk009a7150.m12) / camera->f48;
    squared = side * side + 1.0;
    reciprocal = 1.0f / NuFsqrt(squared);
    g_unk009a7150.m00 = -reciprocal;
    g_unk009a7150.m10 = 0.0f;
    g_unk009a7150.m20 = reciprocal * side;
    g_unk009a7150.m30 = 0.0f;
    g_unk009a7150.m11 = 0.0f;
    g_unk009a7150.m01 = reciprocal;
    g_unk009a7150.m21 = g_unk009a7150.m20;
    g_unk009a7150.m31 = 0.0f;
    FUN_00715310();
  }
  ((int (*)(NUMTX *, NUMTX *, NUMTX *))Unk_ReturnZero_006edfd0)(
      &g_unk009a70d0, &vpc_vport_mtx, &vpc_sci_mtx);
  g_unk029f1be8 = 1;
  g_unk029f1bfc = 0;
  NuRndrSetSpecularLightPS(NULL, NULL);
  FUN_006eb340();
  if ((*(Unk0072ffc0Occlusion *)&g_OcclusionManager).initialized != 0 &&
      (*(Unk0072ffc0Occlusion *)&g_OcclusionManager).enabled != 0) {
    (*(Unk0072ffc0Occlusion *)&g_OcclusionManager)
        .current_set->queries_prepared = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007303c0
void NuMtxCalcFaceY(NUMTX *m, NUVEC *v) {
  NUVEC world_up = {0.0f, 1.0f, 0.0f};
  NUVEC right;
  NUVEC up;
  NUVEC forward;
  NUVEC camera_position;

  NuMtxGetTranslation(&global_camera.mtx, &camera_position);
  NuVecSub(&forward, &camera_position, v);
  NuVecCross(&right, &world_up, &forward);
  NuVecNorm(&right, &right);
  NuVecCross(&up, &world_up, &right);
  NuVecNorm(&up, &up);

  m->m00 = right.x;
  m->m10 = world_up.x;
  m->m20 = up.x;
  m->m01 = right.y;
  m->m11 = world_up.y;
  m->m21 = up.y;
  m->m02 = right.z;
  m->m12 = world_up.z;
  m->m22 = up.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = v->x;
  m->m31 = v->y;
  m->m32 = v->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007304b0
void NuMtxCalcFaceOn(NUMTX *m, NUVEC *v) {
  NUVEC world_up = {0.0f, 1.0f, 0.0f};
  NUVEC right;
  NUVEC up;
  NUVEC forward;
  NUVEC camera_position;
  f32 projection;

  NuMtxGetTranslation(&global_camera.mtx, &camera_position);
  NuVecSub(&forward, &camera_position, v);
  NuVecNorm(&forward, &forward);

  projection = NuVecDot(&world_up, &forward);
  up.x = world_up.x - forward.x * projection;
  up.y = world_up.y - forward.y * projection;
  up.z = world_up.z - forward.z * projection;
  NuVecNorm(&up, &up);
  NuVecCross(&right, &up, &forward);

  m->m00 = right.x;
  m->m10 = up.x;
  m->m20 = forward.x;
  m->m01 = right.y;
  m->m11 = up.y;
  m->m21 = forward.y;
  m->m02 = right.z;
  m->m12 = up.z;
  m->m22 = forward.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = v->x;
  m->m31 = v->y;
  m->m32 = v->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007305d0
void NuMtxCalcCheapFaceOn(NUMTX *m, NUVEC *position) {
  NUMTX *view = &vmtx;

  m->m00 = -view->m00;
  m->m10 = view->m01;
  m->m20 = -view->m02;
  m->m01 = -view->m10;
  m->m11 = view->m11;
  m->m21 = -view->m12;
  m->m02 = -view->m20;
  m->m12 = view->m21;
  m->m22 = -view->m22;
  m->m03 = m->m13 = m->m23 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = position->x;
  m->m31 = position->y;
  m->m32 = position->z;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730660
extern "C" void NuMtxCalcCheapFaceY(NUMTX *m, NUVEC *position) {
  NUMTX *view = &vmtx;
  NUVEC right;
  NUVEC forward;

  right.x = -view->m00;
  right.y = 0.0f;
  right.z = -view->m20;
  NuVecNorm(&right, &right);
  m->m00 = right.x;
  m->m01 = right.y;
  m->m02 = right.z;
  m->m10 = 0.0f;
  m->m11 = 1.0f;
  m->m12 = 0.0f;
  forward.x = -view->m02;
  forward.y = 0.0f;
  forward.z = -view->m22;
  NuVecNorm(&forward, &forward);
  m->m20 = forward.x;
  m->m21 = forward.y;
  m->m22 = forward.z;
  m->m23 = 0.0f;
  m->m13 = 0.0f;
  m->m03 = 0.0f;
  m->m33 = 1.0f;
  m->m30 = position->x;
  m->m31 = position->y;
  m->m32 = position->z;
}

// FUNCTION: LEGOBATMAN 0x00730730
void FUN_00730730(f32 *m, NUVEC *dir) {
  NUVEC *row0 = (NUVEC *)m;
  NUVEC *row1 = (NUVEC *)(m + 4);
  NuVecCross(row0, dir, (NUVEC *)&global_camera.mtx.m20);
  NuVecNorm(row0, row0);
  *row1 = *dir;
  NuVecCross((NUVEC *)(m + 8), row0, row1);
  m[11] = 0.0f;
  m[7] = 0.0f;
  m[3] = 0.0f;
  m[14] = 0.0f;
  m[13] = 0.0f;
  m[12] = 0.0f;
  m[15] = 1.0f;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730790
void NuMtxCalcDebrisFaceOn(NUMTX *m) {
  NUMTX *view = &vmtx;

  m->m00 = -view->m00;
  m->m10 = view->m01;
  m->m20 = -view->m02;
  m->m01 = -view->m10;
  m->m11 = view->m11;
  m->m21 = -view->m12;
  m->m02 = -view->m20;
  m->m12 = view->m21;
  m->m22 = -view->m22;
  m->m03 = m->m13 = m->m23 = 0.0f;
  m->m33 = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00730810
void NuTimeBarInitEx(i32 a, i32 b) {
  memset(g_timeBarTable, 0, 0x40);
  CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 10);
  CreateTimeBar((VARIPTR *)a, *(VARIPTR *)&b, NULL, 0x10);
  g_unk029f3fdc = (Mtl727b60 *)FUN_00727b60(0, 1, numtl_renderplane);
  g_unk029f3fdc->word = (g_unk029f3fdc->word & 0xfffffff2u) | 2;
  NuMtlUpdate((NUMTL *)g_unk029f3fdc);
  g_nuTimeBarEnabled = 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730880
void NuTimeBarInit(void) {
  VARIPTR unused_buffer;
  unused_buffer.addr = 0;
  ((void (*)(VARIPTR *, VARIPTR))NuTimeBarInitEx)(NULL, unused_buffer);
}

struct Unk00731950List {
  i32 *ids;
  i32 count;
  NUNATIVETEX **tex;
};
int NuTexGetUnresolvedTextureTIDPS();

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00730890
void NuPortalDrawDebugBox(NUVEC *center, NUVEC *extent, i32 colour) {
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  maximum.x = center->x + extent->x;
  maximum.y = center->y + extent->y;
  maximum.z = center->z + extent->z;
  minimum.x = center->x - extent->x;
  minimum.y = center->y - extent->y;
  minimum.z = center->z - extent->z;
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  NuRndrBoundingBox(&minimum, &maximum, &numtx_identity, colour);
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
f32 NuPlnLine3(NUPLANE *plane, NUVEC *pnt, NUVEC *v, NUVEC *out);
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *v);
extern i32 NuPortalDebugEnabled;

// FUNCTION: LEGOBATMAN 0x00730930
static void drawFullPortal(NUPORTAL *portal, NuPortalVisRoom *room) {
  i32 i;
  NUVEC nearest;
  NUVEC direction;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC *a = &portal->vertices[i];
    NUVEC *b = &portal->vertices[(i + 1) % portal->vertex_count];
    NuVecSub(&direction, a, b);
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xffff00ffU);
  }
  for (i = 0; i < portal->vertex_count; ++i) {
    f32 nearest_distance;
    i32 plane_index;
    NuVecSub(&direction, &portal->vertices[i], &NuPortalWorldCamera);
    NuVecNorm(&direction, &direction);
    nearest_distance = 3.402823466e+38f;
    nearest.x = 0.0f;
    nearest.y = 0.0f;
    nearest.z = 0.0f;
    for (plane_index = 0; plane_index < room->plane_count; ++plane_index) {
      NUVEC point;
      f32 distance = NuPlnLine3(&room->planes[plane_index],
                                &portal->vertices[i], &direction, &point);
      if (distance > 0.0f && distance < nearest_distance) {
        nearest = point;
        nearest_distance = distance;
      }
    }
    NuRndrLine3dDbg(nearest.x, nearest.y, nearest.z, portal->vertices[i].x,
                    portal->vertices[i].y, portal->vertices[i].z,
                    (i32)0xffff00ffU);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

// Partial view of the scene (TCS NUGSCN layout, offsets checked against
// 0x731560, 0x731370 and 0x731140).
typedef struct PortalScene {
  char pad0[0x6c];
  i32 max_portals;        // 0x6c
  NUPORTAL *portals;      // 0x70
  i32 num_rooms;          // 0x74
  NuPortalVisRoom *rooms; // 0x78
  char pad7c[0x9c - 0x7c];
  NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x9c
  i32 num_portal_frusta;               // 0xdc
  i32 camera_room;                     // 0xe0
  i32 portal_depth;                    // 0xe4
  char pade8[0xf0 - 0xe8];
  i32 sphere_count;          // 0xf0
  i32 portal_instance_count; // 0xf4
  char *spheres;             // 0xf8
} PortalScene;
void NuRndrSphere(nuvec_s *center, f32 radius, i32 colour, f32 a);

void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecScale(NUVEC *out, NUVEC *v, float s);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" NUCAMERA global_camera;

struct Unk00730b40Vert {
  f32 x, y, z, w;
  u32 col;
  f32 u, v;
};
i32 FUN_0071b1e0(f32 *p, void *material, i32 count);

// FUNCTION: LEGOBATMAN 0x00730b40
static void drawPortalRectangle(NUVEC *minimum, NUVEC *maximum, i32 colour) {
  Unk00730b40Vert vertices[8];
  vertices[0].x = minimum->x * 0.5 + 0.5;
  vertices[0].y = 0.5 - minimum->y * 0.5;
  vertices[0].z = 1.0f;
  vertices[0].col = (u32)colour;
  vertices[1].x = minimum->x * 0.5 + 0.5;
  vertices[1].y = 0.5 - maximum->y * 0.5;
  vertices[1].z = 1.0f;
  vertices[1].col = (u32)colour;
  vertices[2].x = minimum->x * 0.5 + 0.5;
  vertices[2].y = 0.5 - maximum->y * 0.5;
  vertices[2].z = 1.0f;
  vertices[2].col = (u32)colour;
  vertices[3].x = maximum->x * 0.5 + 0.5;
  vertices[3].y = 0.5 - maximum->y * 0.5;
  vertices[3].z = 1.0f;
  vertices[3].col = (u32)colour;
  vertices[4].x = maximum->x * 0.5 + 0.5;
  vertices[4].y = 0.5 - maximum->y * 0.5;
  vertices[4].z = 1.0f;
  vertices[4].col = (u32)colour;
  vertices[5].x = maximum->x * 0.5 + 0.5;
  vertices[5].y = 0.5 - minimum->y * 0.5;
  vertices[5].z = 1.0f;
  vertices[5].col = (u32)colour;
  vertices[6].x = maximum->x * 0.5 + 0.5;
  vertices[6].y = 0.5 - minimum->y * 0.5;
  vertices[6].z = 1.0f;
  vertices[6].col = (u32)colour;
  vertices[7].x = minimum->x * 0.5 + 0.5;
  vertices[7].y = 0.5 - minimum->y * 0.5;
  vertices[7].z = 1.0f;
  vertices[7].col = (u32)colour;
  FUN_0071b1e0((f32 *)vertices, 0, 8);
}

// FUNCTION: LEGOBATMAN 0x00730c80
void drawInitialFrustum(void) {
  NUVEC rays[4];
  NUVEC corners[4];
  i32 i;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  rays[0].x = zx * -1.0;
  rays[0].y = zy * -1.0;
  rays[0].z = 1.0f;
  NuVecMtxRotate(&rays[0], &rays[0], &global_camera.mtx);
  rays[1].x = zx * -1.0;
  rays[1].y = zy;
  rays[1].z = 1.0f;
  NuVecMtxRotate(&rays[1], &rays[1], &global_camera.mtx);
  rays[2].x = zx;
  rays[2].y = zy;
  rays[2].z = 1.0f;
  NuVecMtxRotate(&rays[2], &rays[2], &global_camera.mtx);
  rays[3].x = zx;
  rays[3].y = zy * -1.0;
  rays[3].z = 1.0f;
  NuVecMtxRotate(&rays[3], &rays[3], &global_camera.mtx);
  for (i = 0; i < 4; ++i) {
    NuVecScale(&corners[i], &rays[i], 0.2f);
    NuVecAdd(&corners[i], &corners[i], &NuPortalWorldCamera);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  for (i = 0; i < 4; ++i) {
    NUVEC *a = &corners[i];
    NUVEC *b = &corners[(i + 1) % 4];
    NuRndrLine3dDbg(NuPortalWorldCamera.x, NuPortalWorldCamera.y,
                    NuPortalWorldCamera.z, a->x, a->y, a->z, -1);
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xffff0000U);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

// FUNCTION: LEGOBATMAN 0x00730e70
static void drawPartialPortal(NUPORTAL *portal, NuPortalVisRoom *room,
                              NUVEC *minimum, NUVEC *maximum) {
  NUVEC rays[4];
  NUVEC corners[4];
  NUVEC nearest;
  i32 i;
  f32 temp3;
  if (NuPortalDebugEnabled == 0) {
    return;
  }
  temp3 = minimum->x;
  rays[0].x = temp3 * zx;
  rays[0].y = zy * minimum->y;
  rays[0].z = 1.0f;
  NuVecMtxRotate(&rays[0], &rays[0], &global_camera.mtx);
  rays[1].x = minimum->x * zx;
  rays[1].y = maximum->y * zy;
  rays[1].z = 1.0f;
  NuVecMtxRotate(&rays[1], &rays[1], &global_camera.mtx);
  rays[2].x = maximum->x * zx;
  rays[2].y = maximum->y * zy;
  rays[2].z = 1.0f;
  NuVecMtxRotate(&rays[2], &rays[2], &global_camera.mtx);
  rays[3].x = maximum->x * zx;
  rays[3].y = zy * minimum->y;
  rays[3].z = 1.0f;
  NuVecMtxRotate(&rays[3], &rays[3], &global_camera.mtx);
  for (i = 0; i < 4; ++i) {
    NuPlnLine3(&portal->plane, &NuPortalWorldCamera, &rays[i], &corners[i]);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f3d90));
  }
  drawPortalRectangle(minimum, maximum, 0xff00);
  for (i = 0; i < 4; ++i) {
    NUVEC *a = &corners[i];
    NUVEC *b = &corners[(i + 1) % 4];
    NuRndrLine3dDbg(a->x, a->y, a->z, b->x, b->y, b->z, (i32)0xff0000ffU);
  }
  for (i = 0; i < 4; ++i) {
    f32 nearest_distance;
    i32 plane_index;
    NuVecNorm(&rays[i], &rays[i]);
    nearest_distance = 3.402823466e+38f;
    nearest.x = 0.0f;
    nearest.y = 0.0f;
    nearest.z = 0.0f;
    for (plane_index = 0; plane_index < room->plane_count; ++plane_index) {
      NUVEC point;
      f32 distance =
          NuPlnLine3(&room->planes[plane_index], &corners[i], &rays[i], &point);
      if (distance > 0.0f && nearest_distance > distance) {
        nearest = point;
        nearest_distance = distance;
      }
    }
    NuRndrLine3dDbg(nearest.x, nearest.y, nearest.z, corners[i].x, corners[i].y,
                    corners[i].z, (i32)0xff0000ffU);
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((NUCAMERA *)&g_cam29f2de0));
  }
}

// FUNCTION: LEGOBATMAN 0x00731140
static void drawSceneSphere(PortalScene *scene, i32 sphere_index) {
  if (sphere_index != -1 && sphere_index < scene->sphere_count) {
    char *sphere = scene->spheres + sphere_index * 16;
    NuRndrSphere((nuvec_s *)sphere, *(f32 *)(sphere + 0xc), 0x400000, 1.0f);
  }
}

extern "C" void NuVecCross(NUVEC *out, const NUVEC *left, const NUVEC *right);
// GLOBAL: LEGOBATMAN 0x029df930
extern NUMTX NuPortalLocalView;

struct PFR_ROOM;
struct PFR_SCN;
void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene);
void FUN_006ef5e0(PortalScene *scene, NUGSCNROOM *room,
                  NUPORTAL_FRUSTUM *frustum);

// FUNCTION: LEGOBATMAN 0x00731180
// drawPartialPortal's caller.
static i32 clipPartialPortal(NUPORTAL *portal, NuPortalVisRoom *room,
                             i32 room_id, NUPORTAL_FRUSTUM *frustum,
                             NUPORTAL_FRUSTUM **result) {
  i32 i;
  i32 in_front = 0;
  NUVEC portal_minimum;
  NUVEC portal_maximum;
  for (i = 0; i < portal->vertex_count; ++i) {
    NUVEC *vertex = &portal->vertices[i];
    f32 distance = NuPortalCameraPlane.a * vertex->x +
                   NuPortalCameraPlane.b * vertex->y +
                   NuPortalCameraPlane.c * vertex->z + NuPortalCameraPlane.d;
    if (distance > 0.0f) {
      ++in_front;
    }
  }
  if (in_front == 0) {
    return 0;
  }
  if (in_front != portal->vertex_count) {
    return 4;
  }
  computePortalExtents(portal, &portal_maximum, &portal_minimum);
  if (!intersectPortalExtents(&portal_minimum, &portal_maximum,
                              &frustum->minimum, &frustum->maximum,
                              &portal_minimum, &portal_maximum)) {
    return 0;
  }
  drawPartialPortal(portal, room, &portal_minimum, &portal_maximum);
  *result = buildFrustrum(&portal_minimum, &portal_maximum, room_id);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029e3c24
extern i16 NuPortalRoomsVisited[16];

// FUNCTION: LEGOBATMAN 0x00731370
static void roomRecursive(PortalScene *scene, NUPORTAL_FRUSTUM *frustum,
                          i16 room_id, i16 previous_room, i32 depth) {
  NuPortalVisRoom *room = &scene->rooms[room_id];
  NUPORTAL_FRUSTUM *next;
  i32 i;
  for (i = 0; i < depth - 1; ++i) {
    if (NuPortalRoomsVisited[i] == room_id) {
      return;
    }
  }
  if (depth < 16) {
    NuPortalRoomsVisited[depth] = room_id;
    if (room_id == NuPortalCameraRoom) {
      PortalFlagRoomVisible((PFR_ROOM *)room, (PFR_SCN *)scene);
    } else {
      FUN_006ef5e0(scene, (NUGSCNROOM *)room, frustum);
    }
    room->flags |= 4;
    if (depth >= scene->portal_depth) {
      return;
    }
    for (i = 0; (u32)i < room->portal_count; ++i) {
      NUPORTAL *portal = &scene->portals[room->portal_indices[i]];
      i16 next_room = portal->front_room;
      i32 clip;
      if (portal->front_room == (u16)room_id) {
        next_room = portal->back_room;
      }
      if (next_room == previous_room) {
        continue;
      }
      clip = (portal->flags & 1) != 0
                 ? clipPortalAgainstFrustrum((NUGSCN *)scene, room_id, portal,
                                             frustum, next_room)
                 : 0;
      switch (clip) {
      case 0:
        break;
      case 1: {
        drawFullPortal(portal, &scene->rooms[next_room]);
        next = buildPortalFrustrum(portal, next_room);
        roomRecursive(scene, next, next_room, room_id, depth + 1);
        break;
      }
      case 2: {
        switch (clipPartialPortal(portal, &scene->rooms[next_room], next_room,
                                  frustum, &next)) {
        case 1:
          roomRecursive(scene, next, next_room, room_id, depth + 1);
          break;
        case 4:
          next = copyFrustrum(frustum);
          next->room_id = next_room;
          roomRecursive(scene, next, next_room, room_id, depth + 1);
          break;
        }
        break;
      }
      default:
        roomRecursive(scene, frustum, next_room, room_id, depth + 1);
        break;
      }
    }
  } else {
    Unk_006fcec0();
  }
}

// GLOBAL: LEGOBATMAN 0x029f3ff0
extern NUVEC *NuPortalOverrideCamera;
// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 g_unk009a7214;
// GLOBAL: LEGOBATMAN 0x029df930
extern NUMTX NuPortalLocalView;
// GLOBAL: LEGOBATMAN 0x029f1d00
NUPLANE NuPortalNearPlane = {0};
NULGTLASER NuLgtLaserData[64] = {0};
// GLOBAL: LEGOBATMAN 0x009695ec
extern NUVEC NuPortalBoundsMinusOne;
// GLOBAL: LEGOBATMAN 0x009695e0
extern NUVEC NuPortalBoundsOne;
// GLOBAL: LEGOBATMAN 0x009a7218
extern i32 NuPortalDebugDraw;
extern "C" void Initialise_PS(void *state);
struct SAIV_SCN;
void SetAllInstancesVisible(SAIV_SCN *scene);
void SetAllInstancesHidden(SAIV_SCN *scene);
struct nugscn_s;
struct nuvec_s;
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x00731560
i32 NuPortalVisibility(PortalScene *scene) {
  NUVEC *camera_position;
  f32 near_clip;
  NUVEC near_position;
  NUPORTAL_FRUSTUM *frustum;
  i16 camera_room;
  u32 i;
  Initialise_PS(scene);
  camera_position = NuPortalOverrideCamera != NULL ? NuPortalOverrideCamera
                                                   : &NuPortalWorldCamera;
  if (g_unk009a7214 == 0) {
    SetAllInstancesVisible((SAIV_SCN *)scene);
    return 0;
  }
  if (scene->max_portals == 0 || scene->num_rooms == 0 ||
      scene->portal_instance_count == 0) {
    return 0;
  }
  NuPortalFrustumCount = &scene->num_portal_frusta;
  scene->num_portal_frusta = 0;
  NuPortalFrusta = scene->portal_frusta;
  SetAllInstancesHidden((SAIV_SCN *)scene);
  NuPortalCamera = &global_camera;
  NuPortalLocalView = global_camera.mtx;
  NuPortalWorldCamera = *(NUVEC *)&global_camera.mtx.m30;
  near_clip = global_camera.near_clip;
  camera_room = NuPortalCameraRoom =
      NuPortalWhichRoom((nugscn_s *)scene, camera_position);
  scene->camera_room = camera_room;
  if (camera_room == -1) {
    return 0;
  }
  NuPortalCameraPlane.a = NuPortalNearPlane.a = NuPortalLocalView.m20;
  NuPortalCameraPlane.b = NuPortalNearPlane.b = NuPortalLocalView.m21;
  NuPortalCameraPlane.c = NuPortalNearPlane.c = NuPortalLocalView.m22;
  near_position.x = near_clip * NuPortalLocalView.m20 + NuPortalWorldCamera.x;
  near_position.y = near_clip * NuPortalLocalView.m21 + NuPortalWorldCamera.y;
  near_position.z = near_clip * NuPortalLocalView.m22 + NuPortalWorldCamera.z;
  NuPortalNearPlane.d = -(NuPortalNearPlane.a * near_position.x +
                          NuPortalNearPlane.b * near_position.y +
                          NuPortalNearPlane.c * near_position.z);
  NuPortalCameraPlane.d = -(NuPortalCameraPlane.a * NuPortalWorldCamera.x +
                            NuPortalCameraPlane.b * NuPortalWorldCamera.y +
                            NuPortalCameraPlane.c * NuPortalWorldCamera.z);
  frustum = buildFrustrum(&NuPortalBoundsMinusOne, &NuPortalBoundsOne, -2);
  drawInitialFrustum();
  for (i = 0; i < (u32)scene->num_rooms; ++i) {
    u32 *flags = &scene->rooms[i].flags;
    *flags &= ~4U;
  }
  roomRecursive(scene, frustum, (u16)NuPortalCameraRoom, -1, 0);
  drawSceneSphere(scene, NuPortalDebugDraw);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00731760
int FUN_00731760(Unk00731760Scene *scene, int id) {
  if (id == -1) {
    return 0;
  }
  int idx = id & 0x3fff;
  if (idx < scene->count && idx >= 0) {
    if (id & 0x4000) {
      int r = FUN_00728340(scene, id);
      if (r != 0) {
        return r;
      }
      Unk_006fcec0();
      int tid = NuTexGetUnresolvedTextureTIDPS();
      NuTexAddReference(tid, (NUGSCN *)scene);
      return tid;
    }
    return scene->table[id];
  }
  Unk_006fcec0(*scene->p110);
  return 0;
}

struct Unk007317d0Mtl {
  char pad0[0x44];
  u32 flags44;
  char pad48[0x74 - 0x48];
  i16 w74;
  char pad76[0xb8 - 0x76];
  i32 f_b8, f_bc, f_c0, f_c4;
  char pad_c8[0xe8 - 0xc8];
  i32 f_e8, f_ec;
  char pad_f0[0xfc - 0xf0];
  i32 f_fc, f_100, f_104, f_108, f_10c, f_110;
  char pad114[0x24c - 0x114];
  i32 f_24c;
  char pad250[0x298 - 0x250];
  i32 f_298, f_29c;
  char pad2a0[0x2c0 - 0x2a0];
  u16 w2c0;
};
struct Unk007317d0Scene {
  char pad0[0xc];
  Unk007317d0Mtl **mtls;
  i32 count;
};
void FUN_006f0c00(struct Unk006f0cd0Obj *scene);

// FUNCTION: LEGOBATMAN 0x007317d0
void FUN_007317d0(Unk007317d0Scene *s) {
  i32 i;
  for (i = 0; i < s->count; i++) {
    Unk007317d0Mtl *m = s->mtls[i];
    s->mtls[i]->w74 = 0;
    m->f_fc = FUN_00731760((Unk00731760Scene *)s, m->f_fc);
    m->f_e8 = FUN_00731760((Unk00731760Scene *)s, m->f_e8);
    m->f_100 = FUN_00731760((Unk00731760Scene *)s, m->f_100);
    m->f_ec = FUN_00731760((Unk00731760Scene *)s, m->f_ec);
    m->f_104 = FUN_00731760((Unk00731760Scene *)s, m->f_104);
    m->f_24c = FUN_00731760((Unk00731760Scene *)s, m->f_24c);
    m->f_108 = FUN_00731760((Unk00731760Scene *)s, m->f_108);
    m->f_b8 = FUN_00731760((Unk00731760Scene *)s, m->f_b8);
    m->f_bc = FUN_00731760((Unk00731760Scene *)s, m->f_bc);
    m->f_c0 = FUN_00731760((Unk00731760Scene *)s, m->f_c0);
    m->f_c4 = FUN_00731760((Unk00731760Scene *)s, m->f_c4);
    m->f_10c = FUN_00731760((Unk00731760Scene *)s, m->f_10c);
    m->f_110 = FUN_00731760((Unk00731760Scene *)s, m->f_110);
    m->f_298 = FUN_00731760((Unk00731760Scene *)s, m->f_298);
    m->f_29c = FUN_00731760((Unk00731760Scene *)s, m->f_29c);
    s->mtls[i]->flags44 &= 0xffbfffff;
    Unk007317d0Mtl *m2 = s->mtls[i];
    NuMtlUpdatePS((NUMTL *)m2);
    m2->w2c0 += 1;
  }
  FUN_006f0c00((struct Unk006f0cd0Obj *)s);
}

// FUNCTION: LEGOBATMAN 0x00731950
int FUN_00731950(Unk00731950List *list, int tid) {
  NUNATIVETEX *texture;
  i32 result = -1;
  u32 i;
  i32 j;
  i32 matched;

  if (tid != 0) {
    if (tid == NuTexGetUnresolvedTextureTIDPS()) {
      if (tid > 0) {
        NUNATIVETEX *ref_texture = g_unk029f1884[tid - 1];
        if (ref_texture != NULL) {
          --ref_texture->ref_count;
        }
      }
    } else {
      texture = tid <= 0 ? NULL : g_unk029f1884[tid - 1];
      for (i = 0; i != (u32)list->count; ++i) {
        matched = 1;
        for (j = 0; j < 16; ++j) {
          if (texture->checksum[j] != list->tex[i]->checksum[j]) {
            matched = 0;
            break;
          }
        }
        if (!matched) {
          continue;
        }
        if (list->ids[i] != tid) {
          continue;
        }
        if (list->tex[i]->ref_count < 0) {
          if (tid > 0) {
            NUNATIVETEX *ref_texture = g_unk029f1884[tid - 1];
            if (ref_texture != NULL) {
              --ref_texture->ref_count;
            }
          }
          result = i | 0x4000;
        } else {
          result = i;
        }
        break;
      }
      if (result == -1) {
        Unk_006fcec0();
      }
    }
  }
  return result;
}

void Unk_006f0cd0(struct Unk006f0cd0Obj *scene);

struct Unk00731a50Sub {
  int pad0;
  int f4, f8, fc, f10;
  char pad14[0x34 - 0x14];
  int f34, f38;
  char pad3c[0x48 - 0x3c];
  int f48, f4c, f50, f54, f58, f5c;
  char pad60[0x198 - 0x60];
  int f198;
  char pad19c[0x1e4 - 0x19c];
  int f1e4, f1e8;
};
struct Unk00731a50Item {
  char pad0[0xb4];
  Unk00731a50Sub sub;
};

// FUNCTION: LEGOBATMAN 0x00731a50
void FUN_00731a50(Unk00731950List *list) {
  for (int i = 0; i < *(int *)((char *)list + 0x10); i++) {
    Unk00731a50Sub *s = &(*(Unk00731a50Item ***)((char *)list + 0xc))[i]->sub;
    s->f48 = FUN_00731950(list, s->f48);
    s->f34 = FUN_00731950(list, s->f34);
    s->f4c = FUN_00731950(list, s->f4c);
    s->f38 = FUN_00731950(list, s->f38);
    s->f50 = FUN_00731950(list, s->f50);
    s->f198 = FUN_00731950(list, s->f198);
    s->f54 = FUN_00731950(list, s->f54);
    s->f4 = FUN_00731950(list, s->f4);
    s->f8 = FUN_00731950(list, s->f8);
    s->fc = FUN_00731950(list, s->fc);
    s->f10 = FUN_00731950(list, s->f10);
    s->f58 = FUN_00731950(list, s->f58);
    s->f5c = FUN_00731950(list, s->f5c);
    s->f1e4 = FUN_00731950(list, s->f1e4);
    s->f1e8 = FUN_00731950(list, s->f1e8);
  }
  Unk_006f0cd0((struct Unk006f0cd0Obj *)list);
}

#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"

extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
int NuFileRead(int file, void *buf, int size);
__int64 NuFileOpenSize(int id);
void *NuPtrBlockFix(void *block);
i32 NuFileReadInt(int file);
u32 NuFileReadUnsignedInt(int file);
i32 FUN_006f0520(VARIPTR *cursor, VARIPTR end, i32 file, void *a4,
                 struct Unk6f0520Scene *scene);
struct nunativetex_s;
i32 NuTexCreateNative(nunativetex_s *tex);
struct NuTexAnm;
NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4);
struct NUDISPLAY_LIST_VIEW;
void FUN_00720810(NUDISPLAY_LIST_VIEW *sc, u32 *p);

struct Unk00731b70Tex {
  char pad0[0x18];
  i32 refcnt;
};
struct Unk00731b70Anim {
  Unk00731b70Anim *next; // 0x00
  Unk00731b70Anim *prev; // 0x04
  u32 ids;               // 0x08
  i16 count;             // 0x0c
  u8 flags;              // 0x0e
  u8 pad0f;
  u32 mtl;              // 0x10
  NuTexAnm *env;        // 0x14
  u32 pad18;            // 0x18
  const char *progname; // 0x1c
};
struct Unk00731b70Prog {
  Unk00731b70Prog *next; // 0x00
  u32 f4;
  char name[1]; // 0x08
};
struct Unk00731b70Node {
  void *list;            // 0x00
  Unk00731b70Node *link; // 0x04
  Unk00731b70Node *back; // 0x08
};
struct Unk00731b70Dl {
  char pad0[0x48];
  u8 *vis; // 0x48
  char pad4c[0x6c - 0x4c];
  i32 vcount; // 0x6c
  char pad70[0x80 - 0x70];
  u32 local_state; // 0x80
};
struct Unk00731b70Scene {
  u32 *tids;             // 0x00
  i32 ntex;              // 0x04
  Unk00731b70Tex **texs; // 0x08
  u32 *mtls;             // 0x0c
  char pad10[0x40 - 0x10];
  u32 f40, f44;
  char pad48[0x60 - 0x48];
  i32 nanim;              // 0x60
  Unk00731b70Anim *anims; // 0x64
  u16 *idtab;             // 0x68
  u32 f6c;
  char pad70[0xe4 - 0x70];
  u32 fe4;
  char pade8[0x110 - 0xe8];
  Unk00731b70Dl *dl; // 0x110
  char pad114[0x168 - 0x114];
  i32 charver; // 0x168
  char pad16c[0x1d4 - 0x16c];
  u32 f1d4, f1d8;
  char pad1dc[0x1f4 - 0x1dc];
  i32 legacy; // 0x1f4
};
i32 NuInitItemLinks(struct Unk006f0bb0Obj *obj, u32 *unused0, u32 unused1,
                    char *unused2);
void FUN_007317d0(Unk007317d0Scene *s);
void FUN_006f0da0(struct Unk006f0da0Scene *scene);

// GLOBAL: LEGOBATMAN 0x029f4004
extern volatile i32 g_unk029f4004;
struct PC_TEXTURE_ANIM_LIST;
// GLOBAL: LEGOBATMAN 0x029f3f4c
extern PC_TEXTURE_ANIM_LIST *ntal_first;
struct NuTexAnmNode;
extern NuTexAnmNode *g_nta_free;
// GLOBAL: LEGOBATMAN 0x009a6ddc
extern i32 nutexanm_critical_section;
static __forceinline void QfntTexAnimAddList(Unk00731b70Anim *anims) {
  Unk00731b70Node *node;
  if (anims == 0) {
    return;
  }
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  if (g_nta_free != 0) {
    node = (Unk00731b70Node *)g_nta_free;
    if (((Unk00731b70Node *)g_nta_free)->link == 0) {
      Unk_006fcea0();
    }
    g_nta_free = (NuTexAnmNode *)((Unk00731b70Node *)g_nta_free)->link;
    node->link = (*(Unk00731b70Node **)&ntal_first);
    node->back = 0;
    node->list = anims;
    if (node->link != 0) {
      node->link->back = node;
    }
    (*(Unk00731b70Node **)&ntal_first) = node;
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// FUNCTION: LEGOBATMAN 0x00731b70
static Unk00731b70Scene *FUN_00731b70(char *path, u32 *buf, variptr_u end,
                                      u32 *data) {
  char converted_path[1024 + 1];
  Unk00731b70Scene *scene;
  i32 file;
  i32 size;
  i32 version;
  i32 max_version;
  i32 i;
  u32 start;
  u32 data_start;
  g_unk029f4004 = 0;
  start = 0;
  // Exact, but this spelling is a guess: `size` is 0 on both paths and the
  // compiler only sees that late, so it keeps the zero in edi for the open.
  size = data != 0 ? (i32)start : 0;
  if (data == 0) {
    u32 magic;
    u32 file_version;
    u32 gfx_offset;
    NuFileExtConvert(converted_path, path, sizeof(converted_path) - 1);
    if (*buf >= end.addr || *buf == 0 || end.addr == 0) {
      return 0;
    }
    start = *buf;
    file = NuFileOpen(converted_path, 0);
    if (file == size) { // a guess too: 0, compared in edi
      Unk_006fcec0(converted_path);
      file = 0;
      goto fail;
    }
    magic = NuFileReadUnsignedInt(file);
    size = -NuFileReadInt(file);
    file_version = NuFileReadUnsignedInt(file);
    gfx_offset = NuFileReadUnsignedInt(file);
    if (magic != 0x3032554e) {
      i32 remaining;
      i32 uploaded;
      i32 done;
      i32 chunk;
      char *dest;
      u32 *header;
      NuFileClose(file);
      file = NuFileOpen(converted_path, 0);
      remaining = (i32)NuFileOpenSize(file);
      *buf = (*buf + 31) & ~31u;
      data_start = *buf;
      uploaded = ((i32 (*)(u32 *, u32, i32, char *, void *))FUN_006f0520)(
          buf, end.addr, file, converted_path, 0);
      if (uploaded < 0) {
        goto fail;
      }
      remaining -= uploaded;
      *buf = (*buf + 31) & ~31u;
      header = (u32 *)*buf;
      *buf += remaining;
      if (*buf > end.addr) {
        Unk_006fcea0(converted_path);
        goto fail;
      }
      done = 0;
      dest = (char *)header;
      for (i = 0; i < remaining; i += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = remaining - done;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if (g_unk029f4004 != 0) {
          goto fail;
        }
      }
      size = remaining;
      header += 2;
      version = header[0];
      header += 4;
      scene = *(Unk00731b70Scene **)NuPtrBlockFix(header);
    } else {
      i32 done;
      i32 chunk;
      i32 remaining;
      char *dest;
      if (gfx_offset == 0) {
        size = (i32)NuFileOpenSize(file);
      }
      data_start = (*buf + 31) & ~31u;
      *buf = data_start + size;
      if (*buf > end.addr) {
        Unk_006fcea0(converted_path);
        goto fail;
      }
      ((u32 *)data_start)[0] = 0x3032554e;
      ((u32 *)data_start)[1] = size;
      ((u32 *)data_start)[2] = file_version;
      ((u32 *)data_start)[3] = gfx_offset;
      dest = (char *)data_start + 16;
      remaining = size - 16;
      done = 0;
      for (i = 0; i < remaining; i += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = size - done - 16;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if (g_unk029f4004 != 0) {
          goto fail;
        }
      }
      version = ((u32 *)data_start)[2];
      scene = *(Unk00731b70Scene **)NuPtrBlockFix((u32 *)data_start + 6);
      if (gfx_offset != 0) {
        *buf = (*buf + 31) & ~31u;
        if (((i32 (*)(u32 *, u32, i32, char *, void *))FUN_006f0520)(
                buf, end.addr, file, converted_path, scene) < 0) {
          goto fail;
        }
      }
    }
    NuFileClose(file);
    file = -1;
  } else {
    data_start = (u32)data;
    version = data[2];
    scene = *(Unk00731b70Scene **)NuPtrBlockFix(data + 6);
  }
  if (scene == 0) {
    return 0;
  }
  max_version = 3;
  if (scene->charver > 0) {
    max_version = 4;
  }
  if (version < 0 || version > max_version) {
    Unk_006fcea0(converted_path, version, 0, max_version);
    goto fail;
  }
  if (version < 2) {
    scene->legacy = 1;
  }
  scene->dl->local_state = (*buf + 15) & ~15u;
  *buf = ((*buf + 15) & ~15u) + 0x29c;
  if (*buf > end.addr) {
    Unk_006fcea0(converted_path);
    goto fail;
  }
  memset((void *)scene->dl->local_state, 0, 0x29c);
  scene->f1d4 = data_start;
  if (data == 0) {
    scene->f1d8 = size;
  } else {
    scene->f1d8 = 0;
  }
  if (NuInitItemLinks((struct Unk006f0bb0Obj *)scene, buf, end.addr,
                      converted_path) == 0) {
    goto fail;
  }
  for (i = 0; i < scene->ntex; i++) {
    Unk00731b70Tex *texture = scene->texs[i];
    if (texture->refcnt < 0) {
      scene->tids[i] = 0xabcdabcd;
    } else {
      scene->tids[i] = NuTexCreateNative((nunativetex_s *)texture);
      if (scene->tids[i] == 0) {
        Unk_006fcea0(converted_path);
        goto fail;
      }
    }
  }
  // Exact, but this spelling is a guess: both arms make the same call.
  if (version < 2) {
    FUN_007317d0((Unk007317d0Scene *)scene);
  } else {
    FUN_007317d0((Unk007317d0Scene *)scene);
  }
  {
    i32 texture_count = 0;
    i32 last;
    for (i = 0; i < scene->nanim; i++) {
      last = scene->anims[i].ids + scene->anims[i].count;
      if (last > texture_count) {
        texture_count = last;
      }
    }
    for (i = 0; i < texture_count; i++) {
      u16 index = scene->idtab[i];
      scene->idtab[i] = (u16)scene->tids[index];
    }
  }
  for (i = 0; i < scene->nanim; i++) {
    Unk00731b70Anim *anim = &scene->anims[i];
    Unk00731b70Prog *prog = (Unk00731b70Prog *)g_texAnmProgs;
    const char *name;
    anim->next = 0;
    anim->prev = 0;
    anim->ids = (u32)(scene->idtab + anim->ids);
    anim->flags = 0;
    anim->mtl = scene->mtls[anim->mtl];
    name = anim->progname;
    while (prog != 0) {
      if (NuStrICmp(name, prog->name) == 0) {
        break;
      }
      prog = prog->next;
    }
    anim->env = NuTexAnimEnvCreate((int *)buf, anim->mtl, anim->ids, (int)prog);
  }
  for (i = 0; i < scene->nanim - 1; i++) {
    scene->anims[i].next = &scene->anims[i + 1];
    scene->anims[i + 1].prev = &scene->anims[i];
  }
  QfntTexAnimAddList(scene->anims);
  if (scene->dl != 0) {
    FUN_00720810((NUDISPLAY_LIST_VIEW *)scene->dl, buf);
  }
  scene->fe4 = scene->f6c;
  FUN_006f0da0((struct Unk006f0da0Scene *)scene);
  scene->f1d8 = *buf - data_start;
  scene->f40 = 0;
  scene->f44 = 0;
  for (i = 0; i != scene->dl->vcount; i++) {
    if (nuapi.loading_hgobj != 0) {
      if (nuapi.force_shadows_on_characters != 0) {
        scene->dl->vis[i] |= 0x20;
      }
    } else {
      scene->dl->vis[i] &= ~0x20;
    }
  }
  return scene;
fail:
  if (file > 0) {
    NuFileClose(file);
  }
  if (start != 0) {
    i32 used = *buf - start;
    if (used > 0) {
      memset((void *)start, 0, used);
    }
    *buf = start;
  }
  g_unk029f4004 = 0;
  return 0;
}

void FUN_00712d80(i32 key);
void NuTexDestroyPS(nunativetex_s *tex_);
void FUN_00720900(NUDISPLAY_LIST_VIEW *v);
void NuPtrBlockRelocate(void *block, unsigned int base);
// The original passes buf and size too; the callee reads only two arguments.
void PCRebaseNativeScene(nugscn_s *, u32);
// Stand-in for 0x006f10b0 (empty, lives in unk_006f3b70.cpp).
static void Unk_006f10b0(...) {}
struct NuTex;
void NuTexCreatePS(nunativetex_s *tex_);
// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;
static inline i32 QfntTexCreateNative(NUNATIVETEX *tex) {
  if (tex == 0) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == 0) {
      g_unk029f1884[i] = tex;
      g_unk029f1aac[i] = g_unk029e6510++;
      NuTexCreatePS((nunativetex_s *)tex);
      return i + 1;
    }
  }
  Unk_006fcec0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00732220
Unk00731b70Scene *FUN_00732220(Unk00731b70Scene *scene, u32 *buf) {
  u32 saved[0xa7];
  u32 size;
  u8 *source;
  i32 delta;
  i32 i;
  size = scene->f1d8;
  source = (u8 *)scene->f1d4;
  *buf = (*buf + 0x1f) & 0xffffffe0;
  delta = (u8 *)*buf - source;
  if (size == 0 || source == 0) {
    AnimationDiagnosticNoOp();
    return 0;
  }
  NuMemCpy((unsigned char *)saved, (unsigned char *)scene->dl->local_state,
           0x29c);
  FUN_00731a50((Unk00731950List *)scene);
  FUN_00712d80((i32)scene->anims);
  FUN_00720900((NUDISPLAY_LIST_VIEW *)((i32)scene->dl));
  for (i = 0; i < scene->ntex; i++) {
    {
      i32 index = scene->tids[i] - 1;
      if (NuTexGetRefCount(scene->tids[i]) <= 0) {
        NuTexDestroyPS((nunativetex_s *)g_unk029f1884[index]);
        g_unk029f1884[index] = 0;
      } else {
        NUNATIVETEX *t = g_unk029f1884[index];
        if (t != 0) {
          --t->ref_count;
        }
      }
    }
  }
  Unk_006f10b0(scene);
  NuDebugUnk006fced0(source, *buf);
  NuMemCpy((unsigned char *)*buf, source, size);
  Unk00731b70Scene *moved = (Unk00731b70Scene *)((u8 *)scene + delta);
  u32 data = moved->f1d4 + delta;
  NuPtrBlockRelocate(source + delta + 0x18, delta);
  moved->f1d4 = data;
  *buf += size;
  ((void (*)(struct nugscn_s *, u32, u32 *, u32))PCRebaseNativeScene)(
      (struct nugscn_s *)moved, delta, buf, size);
  for (i = 0; i != moved->nanim; i++) {
    Unk00731b70Anim *a = &moved->anims[i];
    a->mtl += delta;
    a->env = (NuTexAnm *)((u8 *)a->env + delta);
  }
  for (i = 0; i < moved->nanim - 1; i++) {
    moved->anims[i].next =
        (Unk00731b70Anim *)((u8 *)moved->anims[i].next + delta);
    moved->anims[i + 1].prev =
        (Unk00731b70Anim *)((u8 *)moved->anims[i + 1].prev + delta);
  }
  for (i = 0; i < moved->ntex; i++) {
    moved->tids[i] = QfntTexCreateNative((NUNATIVETEX *)moved->texs[i]);
  }
  FUN_007317d0((Unk007317d0Scene *)moved);
  QfntTexAnimAddList(moved->anims);
  moved->dl->local_state = (*buf + 0xf) & 0xfffffff0;
  *buf = ((*buf + 0xf) & 0xfffffff0) + 0x29c;
  NuMemCpy((unsigned char *)moved->dl->local_state, (unsigned char *)saved,
           0x29c);
  moved->f40 = 0;
  moved->f44 = 0;
  if (moved->dl != 0) {
    FUN_00720810((NUDISPLAY_LIST_VIEW *)moved->dl, buf);
  }
  return moved;
}

struct nugscn_s;

// FUNCTION: LEGOBATMAN 0x00732510
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path) {
  return (nugscn_s *)FUN_00731b70(path, (u32 *)buf, buf_end, 0);
}

struct Unk00732530Obj {
  char pad0[0xc];
  int *items;
  int count;
};

// FUNCTION: LEGOBATMAN 0x00732530
NUHGOBJ_EVAL *NuGHGRead(char *path, variptr_u *buf_, variptr_u end) {
  u32 *buf = (u32 *)buf_;
  int i = 0;
  nuapi.loading_hgobj = 1;
  Unk00732530Obj *obj = (Unk00732530Obj *)FUN_00731b70(path, buf, end, 0);
  if (obj != 0 && obj->count != 0) {
    do {
      char *m = (char *)obj->items[i];
      *(unsigned *)(m + 0x270) |= 0x400000;
      char *m2 = (char *)obj->items[i];
      NuMtlUpdatePS((NUMTL *)m2);
      *(short *)(m2 + 0x2c0) += 1;
      i++;
    } while (i != obj->count);
    nuapi.loading_hgobj = 0;
    return (NUHGOBJ_EVAL *)obj;
  }
  nuapi.loading_hgobj = i;
  return (NUHGOBJ_EVAL *)obj;
}

// FUNCTION: LEGOBATMAN 0x007325c0
void NuGScnRemove(nugscn_s *obj_) {
  Unk007325c0Obj *obj = (Unk007325c0Obj *)obj_;
  if (obj->key != 0) {
    FUN_00712d80(obj->key);
  }
  FUN_00731a50((Unk00731950List *)obj);
  for (i32 i = 0; i < obj->count; i++) {
    if (obj->tex[i]->ref_count >= 0) {
      NuTexDestroy(obj->ids[i]);
    }
  }
  if (obj->p40 != 0) {
    for (i32 i = 0; obj->p40[i] != 0; i++) {
      FUN_00720900((struct NUDISPLAY_LIST_VIEW *)obj->p40[i]->f110);
    }
  }
  FUN_00720900((struct NUDISPLAY_LIST_VIEW *)obj->f110);
  FUN_006f0f50((struct Unk6f0f50Arg *)obj);
}

// FUNCTION: LEGOBATMAN 0x00732690
void NuHGobjDestroy(void *obj) { NuGScnRemove((nugscn_s *)obj); }

struct InitMtl {
  u32 pad0[0x40 / 4];
  u32 f0 : 4;
  u32 f4 : 8;
  u32 f12 : 2;
  u32 f14 : 2;
  u32 f16 : 16;
  u8 pad44[0x2c0 - 0x44];
  u16 version;
};
// GLOBAL: LEGOBATMAN 0x029edb64
extern InitMtl *g_defaultMtl29edb64;
extern InitMtl *g_unk029de420;
// GLOBAL: LEGOBATMAN 0x029e3c5c
extern InitMtl *g_unk029e3c5c;
void FUN_006fce60(...);

// FUNCTION: LEGOBATMAN 0x007326a0
Unk00731b70Scene *FUN_007326a0(u32 *data) {
  variptr_u end;
  end.void_ptr = 0;
  return FUN_00731b70(0, 0, end, data);
}

// FUNCTION: LEGOBATMAN 0x007326c0
Unk00731b70Scene *FUN_007326c0(u32 *data, u32 *buf, variptr_u end) {
  return FUN_00731b70(0, buf, end, data);
}

// nu2api/nu3d, file unknown: NuMotionFilterGen::initResources (RTTI vtable
// 0x89842c slot 1; Mac binds four shader parameters by name).

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/numem.h"
#include "../nucore/nuthread.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nucamera.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

// GLOBAL: LEGOBATMAN 0x029f82f0
NuDataPortManager g_unk029f82f0; // the data port manager

void NuVpSetPosition2(f32 x, f32 y);

// GLOBAL: LEGOBATMAN 0x00968f60
extern i32 PS2_VCNTR_X;

extern i32 PS2_VREZ_W;

// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;

// GLOBAL: LEGOBATMAN 0x00968f64
extern i32 PS2_VCNTR_Y;

extern i32 PS2_VREZ_H;

// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007326e0
void NuVpSetPosition(f32 x, f32 y) {
  f32 pixel_height = (f32)PS2_REZ_H;
  f32 virtual_height = (f32)PS2_VREZ_H;
  f32 y_ratio = NuFdiv(pixel_height, virtual_height);
  f32 y_offset = (f32)((f64)y * 0.0625 - ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1)));
  f32 new_y = NuFdiv(y_offset, y_ratio);
  f32 pixel_width = (f32)PS2_REZ_W;
  f32 virtual_width = (f32)PS2_VREZ_W;
  f32 x_ratio = NuFdiv(pixel_width, virtual_width);
  f32 x_offset = (f32)((f64)x * 0.0625 - ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1)));
  f32 new_x = NuFdiv(x_offset, x_ratio);
  NuVpSetPosition2(new_x, new_y);
}

void NuVpSetSize2(f32 width, f32 height);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00732840
void NuVpSetSize(f32 width, f32 height) {
  f32 new_height = (height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H);
  f32 new_width = (width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W);
  NuVpSetSize2(new_width, new_height);
}

void NuTexDestroy(int);

void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);

// FUNCTION: LEGOBATMAN 0x007328a0
void FUN_007328a0(nuvec_s *p_, f32 r, i32 a, u16 b, u16 c, u16 d) {
  f32 *p = (f32 *)p_;
  FUN_0071ddc0(p, r, a, b, c, d, 0);
}

struct NuTexDim734bd0 {
  i32 width;
  i32 height;
  char pad8[0x10];
  i32 ref_count;
};

// GLOBAL: LEGOBATMAN 0x029f1884
struct Unk00731950Tex;

#define Unk_TexDim(id)                                                         \
  ((id) <= 0 ? 0 : ((NuTexDim734bd0 **)g_unk029f1884)[(id) - 1])

void NuStrCat(char *dst, const char *src);
// The original passes end too; the callee reads only two arguments.

u32 NuTexUnk006e6880(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h,
                     i32 mode);

// FUNCTION: LEGOBATMAN 0x007328d0
i32 FUN_007328d0(i32 *obj, u32 idx, char *path, u32 *buf, i32 end) {
  if (obj != 0 && idx < 8) {
    if (obj[idx] >= 0)
      NuTexDestroy(obj[idx]);
    if (obj[idx + 8] >= 0)
      NuTexDestroy(obj[idx + 8]);
    i32 id = ((i32 (*)(char *, u32 *, u32))NuTexRead)(path, buf, end);
    obj[idx] = id;
    if (id != 0) {
      obj[16] = NuTexUnk006e6880(buf, end, id, Unk_TexDim(id)->width,
                                 Unk_TexDim(id)->height, 1);
      NuStrCat(path, "tree");
      id = ((i32 (*)(char *, u32 *, u32))NuTexRead)(path, buf, end);
      obj[idx + 8] = id;
      if (id != 0)
        obj[17] = NuTexUnk006e6880(buf, end, id, Unk_TexDim(id)->width,
                                   Unk_TexDim(id)->height, 1);
    } else {
      obj[idx] = -1;
    }
    return obj[idx];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x007329e0
void FUN_007329e0(int *obj, int idx) {
  if (obj != 0) {
    if (obj[idx] > 0) {
      NuTexDestroy(obj[idx]);
      obj[idx] = -1;
      obj[0x10] = 0;
    }
    if (obj[0x11] != 0) {
      NuTexDestroy(obj[idx + 8]);
      obj[idx + 8] = -1;
      obj[0x11] = 0;
    }
  }
}

struct NUDISPLAY_LIST_VIEW;
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer,
                                    u32 end, i32 item_count, i32 material_count,
                                    i32 unused5, i32 unused6, i32 sort_count,
                                    i32 unused8, i32 unused9);

struct Unk6eaf10;
void NuDisplayListResetStateCache(struct nurndrlibstate_s *state);

// GLOBAL: LEGOBATMAN 0x009a7830
extern char *g_unk009a7830;
struct Unk71fe90Obj;
// Declared as PrimMtl** further down.
struct PrimMtl;
struct QFntLoadMtl;

struct Mtl732d50 {
  u8 pad0[0x10];
  u8 type; // 0x10
  u8 pad11[0x2f - 0x10];
};
struct Obj732d50 {
  u32 pad0;
  i32 id;              // 0x04
  Unk6eaf10 *o;        // 0x08
  char *mtl;           // 0x0c
  DynItem732a40 *head; // 0x10
  DynItem732a40 *tail; // 0x14
};
struct Scene732d50 {
  u8 pad0[0x54];
  Obj732d50 **objs;     // 0x54
  u8 *material_used[2]; // 0x58
  u8 pad60[0x74 - 0x60];
  u32 flags; // 0x74
};
struct Node732d50 {
  u32 a; // 0x00
  u32 pad4;
  Node732d50 *next; // 0x08
  u32 padc[2];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct DynScene732d50 {
  u32 a;                // 0x00
  DynItem732a40 *items; // 0x04
  u32 pad8[3];
  u32 flags; // 0x14
  u32 pad18;
  Scene732d50 *scene; // 0x1c
  u16 count;          // 0x20
  u16 first;          // 0x22
};
struct SceneList732d50 {
  i32 count;
  void **entries;
  u32 pad8;
  u32 padc;
  DynItem732a40 item; // 0x10
};

struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
struct NUDISPLAYSORTNODE;
// GLOBAL: LEGOBATMAN 0x029f4530
extern i32 g_unk029f4530;
// GLOBAL: LEGOBATMAN 0x029f4534
extern void *g_unk029f4534[24];

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListCreateDynMtlList)
// FUNCTION: LEGOBATMAN 0x00732a40
void FUN_00732a40(int buffer_ptr, int end) {
  u32 *buffer = (u32 *)buffer_ptr;
  i32 i;
  NuDisplayListCreate(
      (NUDISPLAY_LIST_VIEW *)((char *)&PCDisplaySceneList.dynamic_scene),
      buffer, end, g_unk009a7264 * 128, 128, 0, 0, 128, 0, 0);
  i32 geometry = g_unk009a7268;
  i32 block = g_unk009a7264;
  PCDisplaySceneList.dynamic_scene.sort_count = 0;
  *(char **)((char *)&PCDisplaySceneList.dynamic_scene) = g_unk009a7830;
  for (i = 0; i < 128; i += 4) {
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->mtl_item =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) + i * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) + i * block +
        geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i]
        ->material_id = i;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->mtl_item = ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
                     (i + 1) * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
        (i + 1) * block + geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 1]
        ->material_id = i + 1;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->mtl_item = ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
                     (i + 2) * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
        (i + 2) * block + geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 2]
        ->material_id = i + 2;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->mtl_item = ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
                     (i + 3) * block;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->dynamic_geometry =
        ((DynItem732a40 *)PCDisplaySceneList.dynamic_scene.items) +
        (i + 3) * block + geometry;
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->scene = ((char *)&PCDisplaySceneList.dynamic_scene);
    ((DynList732a40 **)PCDisplaySceneList.dynamic_scene.material_lists)[i + 3]
        ->material_id = i + 3;
  }
  *buffer = (*buffer + 15) & ~15u;
  PCDisplaySceneList.new_material_count = 0;
  (*(QFntLoadMtl ***)&PCDisplaySceneList.new_materials) =
      (QFntLoadMtl **)*buffer;
  *buffer += 0x200;
  PCDisplaySceneList.deleted_material_count = 0;
  (*(u32 *)&PCDisplaySceneList.deleted_materials) = *buffer;
  *buffer += 0x200;
  PCDisplaySceneList.material_used = (u8 *)*buffer;
  *buffer += 0x80;
  PCDisplaySceneList.material_buffers_used = (u8 *)*buffer;
  *buffer += 0x80;
  memset(PCDisplaySceneList.material_used, 0, 0x80);
  memset(PCDisplaySceneList.material_buffers_used, 0, 0x80);
  PCDisplaySceneList.material_buffer = (*buffer + 15) & ~15u;
  *buffer = ((*buffer + 15) & ~15u) + 0x4000;
  PCDisplaySceneList.material_buffer_end = *buffer;
  DynItem732a40 *first = PCDisplaySceneList.particles.first;
  first->type = 0x8d;
  first->next = 0;
  first->id = 1;
  (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last) =
      PCDisplaySceneList.particles.first;
  PCDisplaySceneList.particles.state = (Unk6eaf10 *)((*buffer + 3) & ~3u);
  *buffer = ((*buffer + 3) & ~3u) + 0x24;
  NuDisplayListResetStateCache(
      (struct nurndrlibstate_s *)PCDisplaySceneList.particles.state);
  PCDisplaySceneList.dynamic_scene.render_flags |= 0x10;
  (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last) =
      PCDisplaySceneList.particles.first;
}

// GLOBAL: LEGOBATMAN 0x00851088
extern const f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x0085ad50
extern const f64 g_unk0085ad50;
// GLOBAL: LEGOBATMAN 0x00898298
extern const f64 g_unk00898298;
// GLOBAL: LEGOBATMAN 0x008982a0
extern const f64 g_unk008982a0;
// GLOBAL: LEGOBATMAN 0x009a7270
extern i32 g_unk009a7270;
// GLOBAL: LEGOBATMAN 0x009a7274
extern i32 g_unk009a7274;
// GLOBAL: LEGOBATMAN 0x009a7278
extern i32 NuLgtSeed;
// GLOBAL: LEGOBATMAN 0x009a727c
extern i32 g_unk009a727c;
// GLOBAL: LEGOBATMAN 0x02a10c44
extern f32 g_unk02a10c44;

// GLOBAL: LEGOBATMAN 0x00851088
extern const f64 g_unk00851088 = 1.0;
// GLOBAL: LEGOBATMAN 0x0085ad50
extern const f64 g_unk0085ad50 = 0.0078125;
// GLOBAL: LEGOBATMAN 0x00898298
extern const f64 g_unk00898298 = 256.0;
// GLOBAL: LEGOBATMAN 0x008982a0
extern const f64 g_unk008982a0 = -256.0;
// GLOBAL: LEGOBATMAN 0x009a7270
i32 g_unk009a7270 = 1;
// GLOBAL: LEGOBATMAN 0x009a7274
i32 g_unk009a7274 = 1;
// GLOBAL: LEGOBATMAN 0x009a7278
i32 NuLgtSeed = 12345;
// GLOBAL: LEGOBATMAN 0x009a727c
i32 g_unk009a727c = 1;

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplayListAddRenderScene)
// FUNCTION: LEGOBATMAN 0x00732d50
i32 NuDisplayListAddRenderScene(void) {
  i32 n = 0;
  void **list = NULL;
  *(u32 *)(u32 **)NuDisplayListStreamCursor =
      (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
  u32 *cursor = (u32 *)(u32 **)NuDisplayListStreamCursor;
  if (nuapi.unkb4 == 0) {
    list = (void **)*cursor;
    *cursor += PCDisplaySceneList.sort_count * 4 + 4;
    for (Node732d50 *node =
             (Node732d50 *)(*(int *)&PCDisplaySceneList.sort_list);
         node != NULL; node = node->next) {
      if (node->scene != NULL && (node->scene->flags & 0x10) != 0) {
        if ((node->scene->flags & 2) != 0) {
          DynScene732d50 *out = (DynScene732d50 *)((*cursor + 3) & ~3u);
          *cursor = ((*cursor + 3) & ~3u) + 0x24;
          out->a = node->a;
          out->items = (DynItem732a40 *)*cursor;
          out->scene = node->scene;
          out->count = node->count;
          out->first = node->first;
          i32 v = 0;
          for (i32 k = 0; k < node->count; ++k) {
            Obj732d50 *obj = node->scene->objs[node->first + k];
            if (obj->tail != obj->head) {
              char *mtl = obj->mtl;
              if (*(u8 *)(mtl + 0x10) == 0x80) {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x10);
              } else {
                out->items[v] = *(DynItem732a40 *)(mtl + 0x30);
              }
              ++v;
              out->items[v] = *obj->head;
              ++v;
              obj->tail->next = (u8 *)&out->items[v];
              obj->tail = obj->head;
              NuDisplayListResetStateCache((struct nurndrlibstate_s *)obj->o);
            }
          }
          out->items[v].id = 4;
          out->items[v].next = NULL;
          out->items[v].type = 0x84;
          ++v;
          *cursor += v * 16;
          list[n] = out;
          ++n;
          out->flags |= 2;
        }
      } else if ((node->flags & 2) == 0 &&
                 (node->scene == NULL || (node->scene->flags & 6) != 0)) {
        i32 visible = 0;
        for (i32 k = 0; k < node->count; ++k) {
          Obj732d50 *obj = node->scene->objs[node->first + k];
          u8 *used = node->scene->material_used[(node->scene->flags >> 15) & 1];
          if (((1 << (obj->id % 8)) & used[obj->id / 8]) != 0) {
            ++visible;
          }
        }
        if (visible > 0) {
          list[n] = node;
          ++n;
          node->flags |= 2;
        }
      }
    }
  }
  if (n == 0 && (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last) ==
                    PCDisplaySceneList.particles.first) {
    return -1;
  }
  g_unk029f4534[g_unk029f4530] = (void *)((*cursor + 3) & ~3u);
  *cursor = ((*cursor + 3) & ~3u) + 0x20;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->count = n;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->entries = list;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->pad8 = 0;
  ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->padc = 0;
  DynItem732a40 *end =
      (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last);
  if (end != PCDisplaySceneList.particles.first) {
    end->type = 0x84;
    end->next = NULL;
    end->id = 4;
    ((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item =
        *PCDisplaySceneList.particles.first;
    NuDisplayListResetStateCache(
        (struct nurndrlibstate_s *)PCDisplaySceneList.particles.state);
    (*(DynItem732a40 **)&PCDisplaySceneList.particles.mtl_last) =
        PCDisplaySceneList.particles.first;
  } else {
    DynItem732a40 *item =
        &((SceneList732d50 *)g_unk029f4534[g_unk029f4530])->item;
    item->type = 0x84;
    item->next = NULL;
    item->id = 4;
  }
  g_unk029f4530++;
  return g_unk029f4530 - 1;
}

struct DrawBucket007330f0 {
  i32 n0;
  void **l0;
  i32 n1;
  void **l1;
};
extern i32 g_unk029f45f4;
void NuDisplayListDrawItems(void *items);

// FUNCTION: LEGOBATMAN 0x007330f0
void DrawBucketFlush_007330f0(i32 idx, u8 flag) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  DrawBucket007330f0 **slot = &g_unk029f4594[idx];
  i32 n;
  void **list;
  if (flag) {
    n = (*&g_unk029f4594[idx])->n1;
    list = (*&g_unk029f4594[idx])->l1;
  } else {
    n = (*&g_unk029f4594[idx])->n0;
    list = (*&g_unk029f4594[idx])->l0;
  }
  i32 i = 0;
  if (n != 0) {
    do {
      NuDisplayListDrawItems(((void **)list[i])[1]);
      i++;
    } while (i != n);
  }
  if (!flag) {
    NuDisplayListDrawItems((char *)*&g_unk029f4594[idx] + 0x10);
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct Pool00734d00 {
  char items[0x2d00];
  char bits[0x20];
  i32 next;
  void *Alloc();
};

void NuSetInnerClamped(struct Unk006f1c80Obj *obj, i32, f32 v);
extern void Unk_0058fc70(i32 id);
extern i32 g_unk029f557c;
// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;

void FUN_007200b0(void);
void Unk_006f1af0(void);
void FUN_00722430(void);

// GLOBAL: LEGOBATMAN 0x029f4534
extern void *g_unk029f4534[24];

struct numtl_s;
extern "C" void NuMtlUpdatePS(numtl_s *material);
void NuMemSet128(void *dst, u8 value, i32 count);
void NuDisplaySceneAddPS(struct NuDisplayScene *scene);
i32 Unk006f1b70(struct Unk006f1b70Obj *a, struct Unk006f1b70Obj *b, u32 *cursor,
                u32 limit);
// GLOBAL: LEGOBATMAN 0x029f45f8
extern int g_unk029f45f8;

// The display scene and its parts (saga NUDISPLAY_LIST).
struct Item733170 { // size 0x10
  u8 type;          // 0x00
  u8 id;            // 0x01
  u8 pad2[2];
  void *next; // 0x04
  u32 pad8[2];
};
struct Scene733170;
struct State733170 {
  u8 pad0[0x24];
};
struct List733170 {     // size 0x44
  Scene733170 *scene;   // 0x00
  i32 material_id;      // 0x04
  State733170 *state;   // 0x08
  Item733170 *mtl_item; // 0x0c
  Item733170 *first;    // 0x10
  Item733170 *mtl_last; // 0x14
  Item733170 *dynamic;  // 0x18
  u32 pad1c[3];
  Item733170 *scene_first[2]; // 0x28
  Item733170 *scene_next;     // 0x30
  i32 scene_buffer;           // 0x34
  i32 scene_item_count;       // 0x38
  u32 pad3c[2];
};
struct Mtl733170 { // size 0x2c4
  u8 pad0[0x3c];
  List733170 *display_list; // 0x3c
  u8 pad40[0x2c0 - 0x40];
  u16 version; // 0x2c0
  u16 pad2c2;
};
struct SortPri733170 { // size 0x24
  i32 sort_pri;        // 0x00
  Item733170 *items;   // 0x04
  SortPri733170 *next; // 0x08
  u32 padc;
  SortPri733170 *self; // 0x10
  u32 pad14[2];
  Scene733170 *scene; // 0x1c
  u32 pad20;
};
struct Anim733170 { // size 0x10
  Scene733170 *scene;
  u32 pad4[2];
  i32 next;
};
struct Unk78_733170 {
  u8 pad0[0x12c];
  u32 addr12c;
};
struct Scene733170 { // size 0x90
  u32 pad0;
  i32 item_count;    // 0x04
  Item733170 *items; // 0x08
  u32 padc;
  i32 clip_count; // 0x10
  u32 pad14[7];
  void *clip_used[2]; // 0x30
  u32 pad38[5];
  u32 material_count;          // 0x4c
  Mtl733170 **materials;       // 0x50
  List733170 **material_lists; // 0x54
  void *material_used[2];      // 0x58
  i32 sort_count;              // 0x60
  SortPri733170 *sort_pris;    // 0x64
  u32 pad68[3];                // 0x68
  u32 render_flags;            // 0x74
  Unk78_733170 *p78;           // 0x78
  u32 pad7c;                   // 0x7c
  void *local_state;           // 0x80
  u32 pad84[2];                // 0x84
  Anim733170 *material_anims;  // 0x8c
};

// The scene registry: the count at 0x029f4018, the scenes right after it.
struct SceneList733170 {
  i32 count;
  Scene733170 *scenes[1];
};

static inline u32 AlignUp(u32 value, u32 align) {
  return (value + (align - 1)) & ~(align - 1);
}

// from saga-pc nu2api/nu3d_includes.cpp (NuDisplaySceneClone)
// FUNCTION: LEGOBATMAN 0x00733170
Scene733170 *NuDisplaySceneClone(Scene733170 *source, VARIPTR *buffer,
                                 VARIPTR buffer_end) {
  u32 original;
  Scene733170 *scene;
  List733170 *first_list;
  State733170 *states;
  Item733170 *heads;
  Mtl733170 *materials;
  i32 i;
  i32 j;
  i32 clip_bytes;
  i32 material_bytes;

  NuThreadCriticalSectionBegin(g_unk029f45f4);
  original = buffer->addr;
  scene = (Scene733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += sizeof(*scene);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return NULL;
  }
  *scene = *source;
  scene->items = (Item733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->item_count * sizeof(Item733170);
  clip_bytes = (((source->clip_count + 7) / 8) * 2 / 16 + 1) * 16;
  scene->clip_used[0] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += clip_bytes;
  scene->clip_used[1] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += clip_bytes;
  material_bytes = (((i32)((source->material_count + 7) >> 3) >> 4) + 1) * 16;
  scene->material_used[0] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += material_bytes;
  scene->material_used[1] = (void *)AlignUp(buffer->addr, 16);
  buffer->addr = AlignUp(buffer->addr, 16);
  buffer->addr += material_bytes;
  first_list = (List733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*first_list);
  scene->material_lists = (List733170 **)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->material_lists);
  states = (State733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*states);
  heads = (Item733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*heads);
  materials = (Mtl733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*materials);
  scene->materials = (Mtl733170 **)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->material_count * sizeof(*scene->materials);
  if (source->material_anims != NULL) {
    scene->material_anims = (Anim733170 *)AlignUp(buffer->addr, 4);
  }
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += sizeof(Anim733170);
  scene->local_state = (void *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += 0x29c;
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    NuThreadCriticalSectionEnd(g_unk029f45f4);
    return NULL;
  }
  memcpy(scene->items, source->items, source->item_count * sizeof(Item733170));
  scene->sort_pris = (SortPri733170 *)AlignUp(buffer->addr, 4);
  buffer->addr = AlignUp(buffer->addr, 4);
  buffer->addr += source->sort_count * sizeof(SortPri733170);
  memset(scene->clip_used[0], 0, clip_bytes);
  memset(scene->clip_used[1], 0, clip_bytes);
  memset(scene->material_used[0], 0, material_bytes);
  memset(scene->material_used[1], 0, material_bytes);
  memset(states, 0, source->material_count * sizeof(*states));
  memset(heads, 0, source->material_count * sizeof(*heads));
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->material_lists[i] = &first_list[i];
    *scene->material_lists[i] = *source->material_lists[i];
    scene->material_lists[i]->scene = scene;
    scene->material_lists[i]->state = &states[i];
    scene->material_lists[i]->mtl_item =
        scene->items + (source->material_lists[i]->mtl_item - source->items);
    scene->material_lists[i]->dynamic =
        scene->items + (source->material_lists[i]->dynamic - source->items);
    scene->material_lists[i]->first = &heads[i];
    scene->material_lists[i]->mtl_last = scene->material_lists[i]->first;
    scene->material_lists[i]->scene_first[0] =
        (Item733170 *)AlignUp(buffer->addr, 16);
    buffer->addr = AlignUp(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    scene->material_lists[i]->scene_first[1] =
        (Item733170 *)AlignUp(buffer->addr, 16);
    buffer->addr = AlignUp(buffer->addr, 16);
    buffer->addr +=
        source->material_lists[i]->scene_item_count * sizeof(Item733170);
    {
      Item733170 *head = scene->material_lists[i]->first;
      head->type = 0x8d;
      head->next = NULL;
      head->id = 1;
    }
  }
  for (i = 0; i < (i32)source->material_count; ++i) {
    scene->materials[i] = &materials[i];
    *scene->materials[i] = *source->materials[i];
    scene->materials[i]->display_list =
        &first_list[source->materials[i]->display_list -
                    source->material_lists[0]];
    {
      Mtl733170 *material = scene->materials[i];
      NuMtlUpdatePS((numtl_s *)material);
      ++material->version;
    }
  }
  memcpy(scene->sort_pris, source->sort_pris,
         source->sort_count * sizeof(SortPri733170));
  for (i = 0; i < source->sort_count; ++i) {
    scene->sort_pris[i].items =
        scene->items + (source->sort_pris[i].items - source->items);
    scene->sort_pris[i].scene = scene;
    scene->sort_pris[i].self = &scene->sort_pris[i];
  }
  for (i = 0; i < source->item_count; ++i) {
    switch (scene->items[i].type) {
    case 0x80: {
      void *next = source->items[i].next;
      for (j = 0; j < (i32)source->material_count; ++j) {
        if (next == source->materials[j]) {
          scene->items[i].next = scene->materials[j];
          break;
        }
      }
      break;
    }
    case 0x85:
      scene->items[i].next =
          scene->items + ((Item733170 *)source->items[i].next - source->items);
      break;
    }
  }
  if (scene->material_anims != NULL) {
    *scene->material_anims = *source->material_anims;
    scene->material_anims->scene = scene;
    scene->material_anims->next = g_unk029f45f8;
    g_unk029f45f8 = (int)scene->material_anims;
  }
  memset(scene->local_state, 0, 0x29c);
  if (!Unk006f1b70((Unk006f1b70Obj *)source, (Unk006f1b70Obj *)scene,
                   &buffer->addr, buffer_end.addr)) {
    goto fail;
  }
  {
    SceneList733170 *list = (SceneList733170 *)(i32 *)&PCDisplaySceneList;
    list->scenes[list->count] = scene;
    list->count++;
  }
  ResetSceneBeforeFramePC((NUDISPLAY_LIST_VIEW *)scene, 1);
  for (i = 0; i < scene->sort_count; ++i) {
    scene->sort_pris[i].sort_pri &= 0x1ffff;
    if (numtl_renderplane != 0) {
      scene->sort_pris[i].sort_pri += numtl_renderplane << 17;
    }
    {
      // The inlined copy of DisplayInsertSortPC (0x0071fce0).
      SortPri733170 *node = &scene->sort_pris[i];
      SortPri733170 *prev = NULL;
      SortPri733170 *cur =
          (SortPri733170 *)(*(int *)&PCDisplaySceneList.sort_list);

      if ((*(int *)&PCDisplaySceneList.sort_list) == 0) {
        (*(int *)&PCDisplaySceneList.sort_list) = (int)node;
        node->next = NULL;
      } else {
        while (cur != NULL && cur->sort_pri < node->sort_pri) {
          prev = cur;
          cur = cur->next;
        }
        if (prev == NULL) {
          node->next = (SortPri733170 *)(*(int *)&PCDisplaySceneList.sort_list);
          (*(int *)&PCDisplaySceneList.sort_list) = (int)node;
        } else {
          node->next = cur;
          prev->next = node;
        }
      }
      PCDisplaySceneList.sort_count++;
    }
  }
  scene->render_flags = (scene->render_flags & ~0x10u) | 0x2000;
  {
    i32 bytes = (source->clip_count + 7) / 8;
    source->p78->addr12c = AlignUp(buffer->addr, 128);
    buffer->addr = AlignUp(buffer->addr, 128);
    buffer->addr += bytes;
  }
  NuDisplaySceneAddPS((NuDisplayScene *)scene);
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  if (buffer->addr > buffer_end.addr) {
    buffer->addr = original;
    return NULL;
  }
  return scene;

fail:
  buffer->addr = original;
  NuThreadCriticalSectionEnd(g_unk029f45f4);
  return NULL;
}

// Display scene as the clip walkers see it (saga NUDISPLAY_LIST).
struct ClipObjects7338b0 {
  i32 material_count;
  i32 *material_ids;
  i32 pad8;
};
struct ClipScene7338b0 {
  u32 pad0[3];
  f32 *fade_ranges;                // 0x0c
  i32 clip_count;                  // 0x10
  ClipObjects7338b0 *clip_objects; // 0x14
  u32 pad18[4];
  f32 *fade_levels;     // 0x28
  f32 *far_clip_ranges; // 0x2c
  u8 *clip_used[2];     // 0x30
  u32 pad38[3];
  NUVEC4 *clip_bounds;  // 0x44
  i8 *visibility_flags; // 0x48
  u32 pad4c[3];
  u8 *material_used[2]; // 0x58
  u32 pad60[2];
  f32 *alpha_values; // 0x68
  u32 pad6c[2];
  u32 render_flags; // 0x74
  struct {
    u8 pad[0x12c];
    u8 *bits12c;
  } *p78; // 0x78
};
struct ClipVisibility7338b0 {
  u32 pad0[6];
  void *portal_marker; // 0x18
  u8 *portal_bits;     // 0x1c
  u32 pad20;
  u8 *instance_tree_bits; // 0x24
};

i32 NuCameraClipTestExtentsAxisAligned(nuvec_s *min, nuvec_s *max,
                                       f32 far_clip);
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
struct Unk0072bd40Obj;
void FUN_0072bd40(Unk0072bd40Obj *obj);

#define SetBit7338b0(bits, n)                                                  \
  {                                                                            \
    u8 *bits_v = (bits);                                                       \
    u32 n_v = (n);                                                             \
    u32 byte = n_v >> 3;                                                       \
    u8 *p = bits_v + byte;                                                     \
    *p |= (u8)(1 << (n_v - byte * 8));                                         \
  }

static __forceinline void VecSub7338b0(NUVEC4 &out, const NUVEC4 &a,
                                       const NUVEC4 &b) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
}
static __forceinline f32 LenSq7338b0(const NUVEC4 &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipFallbackPC)
// FUNCTION: LEGOBATMAN 0x007338b0
static void FUN_007338b0(ClipScene7338b0 *scene,
                         ClipVisibility7338b0 *visibility) {
  i32 instance_index = 0;
  i32 fade_mask = 0;
  i32 clip_index;
  scene->alpha_values = NULL;
  if (scene->fade_ranges != NULL) {
    *(u32 *)(u32 **)NuDisplayListStreamCursor =
        (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
    f32 **cursor = (f32 **)(u32 **)NuDisplayListStreamCursor;
    scene->alpha_values = (f32 *)(((u32)*cursor + 3) & ~3u);
    *cursor = (f32 *)(((u32)*cursor + 3) & ~3u);
    *cursor += scene->clip_count;
    fade_mask = 0x40;
  }
  memset(scene->p78->bits12c, 0, (scene->clip_count + 7) / 8);
  for (clip_index = 0; clip_index < scene->clip_count;
       ++instance_index, ++clip_index) {
    i32 visible = 1;
    i32 flags;
    if (visibility != NULL && visibility->instance_tree_bits != NULL) {
      visible = (visibility->instance_tree_bits[instance_index >> 3] >>
                 (instance_index % 8)) &
                1;
    }
    flags = scene->visibility_flags[instance_index];
    if (visibility->portal_marker != NULL && g_unk009a7214 != 0) {
      if ((flags & 8) != 0) {
        visible = 1;
      } else {
        visible = (visibility->portal_bits[instance_index >> 3] >>
                   (instance_index & 7)) &
                  1;
      }
    }
    if (visible == 1 && (flags & 1) != 0) {
      __declspec(align(16)) NUVEC4 delta;
      VecSub7338b0(delta, *(NUVEC4 *)(NUVEC *)&global_camera.mtx.m30,
                   scene->clip_bounds[instance_index * 2]);
      f32 distance = LenSq7338b0(delta);
      if (scene->fade_levels[clip_index] != 0.0f) {
        while (distance < scene->fade_levels[clip_index]) {
          ++clip_index;
        }
      }
      SetBit7338b0(scene->p78->bits12c, clip_index);
      f32 far_clip = scene->far_clip_ranges[clip_index];
      if ((flags & fade_mask) != 0 &&
          scene->fade_ranges[instance_index * 2 + 1] >
              scene->fade_ranges[instance_index * 2]) {
        far_clip = scene->fade_ranges[instance_index * 2 + 1];
      }
      i32 result = NuCameraClipTestExtentsAxisAligned(
          (nuvec_s *)(&scene->clip_bounds[instance_index * 2]),
          (nuvec_s *)(&scene->clip_bounds[instance_index * 2 + 1]), far_clip);
      if (result != 0) {
        if (scene->alpha_values != NULL) {
          scene->alpha_values[clip_index] = 1.0f;
          if ((flags & fade_mask) != 0) {
            scene->alpha_values[clip_index] = DisplaySceneDistanceFadePC(
                distance, scene->fade_ranges[instance_index * 2],
                scene->fade_ranges[instance_index * 2 + 1]);
          }
        }
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(result << ((clip_index & 3) * 2));
      }
    } else {
      SetBit7338b0(scene->p78->bits12c, clip_index);
    }
    while (scene->fade_levels[clip_index] != 0.0f) {
      ++clip_index;
    }
  }
  FUN_0072bd40((Unk0072bd40Obj *)scene);
}

// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

static __forceinline bool TestBounds00733bf0(PCFrustumClipSet *set,
                                             const NUVEC4 *bounds,
                                             const NUVEC4 *half, i32 group) {
  __declspec(align(16)) NUVEC extent;
  extent.x = half->x;
  extent.y = half->y;
  extent.z = half->z;
  __declspec(align(16)) NUVEC4 centre;
  centre.x = bounds[0].x;
  centre.y = bounds[0].y;
  centre.z = bounds[0].z;
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  minimum.x = centre.x - extent.x;
  minimum.y = centre.y - extent.y;
  minimum.z = centre.z - extent.z;
  maximum.x = centre.x + extent.x;
  maximum.y = centre.y + extent.y;
  maximum.z = centre.z + extent.z;
  return set->TestBox(&minimum, &maximum, group);
}

// Stand-in register convention: `scene` in esi.
// from saga-pc nu2api/nu3d_includes.cpp (DisplayClipMaterialsPC)
// FUNCTION: LEGOBATMAN 0x00733bf0
static void FUN_00733bf0(ClipScene7338b0 *scene) {
  i32 clip_index = 0;
  i32 group_index = 0;
  while (clip_index < scene->clip_count) {
    f32 *range = &scene->fade_levels[clip_index];
    if (*range != 0.0f) {
      if ((scene->visibility_flags[group_index] & 0x20) != 0) {
        __declspec(align(16)) NUVEC4 delta;
        delta.x = global_camera.mtx.m30 - scene->clip_bounds[group_index * 2].x;
        delta.y = global_camera.mtx.m31 - scene->clip_bounds[group_index * 2].y;
        delta.z = global_camera.mtx.m32 - scene->clip_bounds[group_index * 2].z;
        f32 distance =
            (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
        while (*range > distance) {
          ++range;
          ++clip_index;
        }
        if (TestBounds00733bf0(
                (PCFrustumClipSet *)nuspecial_shadow_manager.first,
                &scene->clip_bounds[group_index * 2],
                &scene->clip_bounds[group_index * 2 + 1],
                *(i32 *)((u8 *)nuspecial_shadow_manager.first + 0x12e8))) {
          for (i32 material = 0;
               material < scene->clip_objects[clip_index].material_count;
               ++material) {
            u32 index =
                (u32)scene->clip_objects[clip_index].material_ids[material];
            scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
                (u8)(1u << (index & 7));
          }
          scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
              (u8)(1u << ((clip_index & 3) * 2));
        }
      }
      range = &scene->fade_levels[clip_index];
      while (*range != 0.0f) {
        ++range;
        ++clip_index;
      }
    } else if ((scene->visibility_flags[group_index] & 0x20) != 0) {
      if (TestBounds00733bf0(
              (PCFrustumClipSet *)nuspecial_shadow_manager.first,
              &scene->clip_bounds[group_index * 2],
              &scene->clip_bounds[group_index * 2 + 1],
              *(i32 *)((u8 *)nuspecial_shadow_manager.first + 0x12e8))) {
        for (i32 material = 0;
             material < scene->clip_objects[clip_index].material_count;
             ++material) {
          u32 index =
              (u32)scene->clip_objects[clip_index].material_ids[material];
          scene->material_used[(scene->render_flags >> 15) & 1][index >> 3] |=
              (u8)(1u << (index & 7));
        }
        scene->clip_used[(scene->render_flags >> 15) & 1][clip_index >> 2] |=
            (u8)(1u << ((clip_index & 3) * 2));
      }
    }
    ++group_index;
    ++clip_index;
  }
}

// FUNCTION: LEGOBATMAN 0x00733f50
void FUN_00733f50(void) {
  NuThreadCriticalSectionBegin(g_unk029f45f4);
  if (nuapi.unkb4 == 0) {
    FUN_007200b0();
    Unk_006f1af0();
    FUN_00722300((Unk722300 *)((char *)&PCDisplaySceneList.dynamic_scene));
    i32 i = 0;
    if (i < (*(i32 *)&PCDisplaySceneList)) {
      Unk007213d0 **slot = ((Unk007213d0 **)PCDisplaySceneList.scenes);
      do {
        Unk007213d0 *scene = *slot;
        if (scene->flags & 4) {
          FUN_00721520(scene);
          FUN_007213d0(scene);
        }
        if (scene->flags & 6) {
          FUN_00722300((Unk722300 *)scene);
        }
        i++;
        slot++;
      } while (i < (*(i32 *)&PCDisplaySceneList));
    }
    FUN_00722430();
  }
  for (i32 i = 0; i < 24; i++) {
    ((void **)g_unk029f4594)[i] = g_unk029f4534[i];
  }
  NuThreadCriticalSectionEnd(g_unk029f45f4);
}

struct NuTex734bd0;
void *FUN_006f3890(i32 id);
void NuEffectTexDestroy(struct nueffecttex_s *t_);

struct PrimMtl {
  u32 pad0[0x40 / 4];
  u32 f0 : 4;
  u32 f4 : 8;
  u32 f12 : 2;
  u32 f14 : 2;
  u32 f16 : 16;
  u8 pad44[0x74 - 0x44];
  i16 texture_id;
  u8 pad76[0x2c0 - 0x76];
  u16 version;
};

struct Mtl7340f0 {
  u8 pad0[0x74];
  i16 texture_id;
};

struct BloomParams7340f0 {
  u32 unk_0x00;
  f32 near_angle;           // 0x04
  f32 near_scale;           // 0x08
  f32 far_angle;            // 0x0c
  f32 far_scale;            // 0x10
  f32 intensity;            // 0x14
  i32 clear_screen;         // 0x18
  u32 unk_0x1c[3];          // 0x1c
  i32 directional;          // 0x28
  NUVEC direction;          // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct RPV_PREFIX {
  u32 words[16];
};
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RPV_PREFIX RenderPostViewportPrefix;
// GLOBAL: LEGOBATMAN 0x029e6410
extern u8 g_unk029e6410[256];

void RenderPostViewportReset(void);
extern "C" void RenderPostClearScreen(void);
extern "C" u8 FUN_00723fc0(i32 minimum_unused, i32 maximum_unused, f32 value);
extern "C" float NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
float NuVecDot(nuvec_s *a, nuvec_s *b);
f32 NuPow(f32 x, f32 y);
void FUN_006ef3d0(i32 mode);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);
i16 NuASin(f32 sin);

// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029dcd34
extern Unk029dcd34 **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 g_unk029dcd40; // coordinate-system stack depth
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[];

// FUNCTION: LEGOBATMAN 0x007340f0
void FUN_007340f0(i32 rows, i32 cols, Mtl7340f0 *material,
                  i32 use_pixel_offsets, BloomParams7340f0 *parameters) {
  f32 inv_col = 1.0f / (cols - 1);
  f32 inv_row = 1.0f / (rows - 1);
  f32 x0 = (0.0f * inv_row) * 2.0f - 1.0f;
  f32 y0 = 0.0f * inv_col * 2.0f - 1.0f;
  f32 y_start = y0;
  f32 x1 = inv_row * 2.0f - 1.0f;
  f32 step_y = inv_col * 2.0f;
  f32 step_x = inv_row * 2.0f;
  f32 near_scale = parameters->near_scale * 128.0f;
  f32 far_scale = parameters->far_scale * 128.0f;
  f32 near_angle = parameters->near_angle / 180.0f;
  f32 far_angle = parameters->far_angle / 180.0f;
  f32 scale_delta = far_scale - near_scale;
  f32 angle_delta = far_angle - near_angle;
  RPV_PREFIX saved_prefix = RenderPostViewportPrefix;
  __declspec(align(16)) NUCAMERA camera;
  // GLOBAL: LEGOBATMAN 0x02a11964
  static f32 pixelOffsetX = 0;
  // GLOBAL: LEGOBATMAN 0x02a11960
  static f32 pixelOffsetY = 0;
  // GLOBAL: LEGOBATMAN 0x009a7834
  static i32 first = 1;
  // GLOBAL: LEGOBATMAN 0x02a1195c
  static f32 camFov = 0;
  // GLOBAL: LEGOBATMAN 0x02a11958
  static f32 adjacent = 0;
  // GLOBAL: LEGOBATMAN 0x02a11954
  static i32 row = 0;
  // GLOBAL: LEGOBATMAN 0x02a11950
  static i32 col = 0;
  RenderPostViewportReset();

  camera = global_camera;
  if (parameters->clear_screen != 0) {
    RenderPostClearScreen();
  }
  if (parameters->directional) {
    NuVecNorm(&parameters->direction, &parameters->direction);
  }

  if (use_pixel_offsets) {
    pixelOffsetX =
        0.5f / (f32)((NuTexDim734bd0 **)g_unk029f1884)[material->texture_id - 1]
                   ->width;
    pixelOffsetY =
        0.5f / (f32)((NuTexDim734bd0 **)g_unk029f1884)[material->texture_id - 1]
                   ->height;
  }

  if (first) {
    f32 half_fov;
    camFov = camera.fov;
    half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    first = 0;
  }
  if (camFov != camera.fov) {
    f32 half_fov = camera.fov * 0.5f;
    f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
    adjacent =
        1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
    camera.fov = camFov;
  }
  camera.mtx.m30 = 0.0f;
  camera.mtx.m31 = 0.0f;
  camera.mtx.m32 = 0.0f;
  camera.mtx.m33 = 1.0f;

  g_unk029dcd40++;
  FUN_006ef3d0(1);
  for (row = 0; row < rows - 1; ++row) {
    const i32 strip_row = row > 0;
    FUN_006f5b20(13, 7, (PrimMtl *)material);
    for (col = 0; col < cols; ++col, y0 += step_y) {
      NUVEC4 direction;
      f32 brightness;
      const f32 direction_y = ((1.0f + y0) - 1.0f) * -camera.aspect;
      direction.x = (1.0f + x0) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (strip_row) {
        NuPrim2DAddCLRInline(((u32)g_unk029e6410[col] << 24) | 0x808080);
      } else {
        if (brightness <= near_angle) {
          brightness = parameters->intensity * near_scale;
        } else if (brightness >= far_angle) {
          brightness = parameters->intensity * far_scale;
        } else {
          brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                        near_scale) *
                       parameters->intensity;
        }
        if (parameters->directional) {
          f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
          f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
          if (angle < parameters->direction_near_angle) {
            brightness += parameters->direction_far_scale * 128.0;
          } else if (!(angle > parameters->direction_far_angle)) {
            brightness +=
                ((1.0f -
                  (parameters->direction_bias == 1.0f
                       ? (angle - parameters->direction_near_angle) /
                             (parameters->direction_far_angle -
                              parameters->direction_near_angle)
                       : NuPow((angle - parameters->direction_near_angle) /
                                   (parameters->direction_far_angle -
                                    parameters->direction_near_angle),
                               parameters->direction_bias))) *
                     (parameters->direction_far_scale -
                      parameters->direction_near_scale) +
                 parameters->direction_near_scale) *
                128.0;
          }
        }
        NuPrim2DAddCLRInline(((u32)FUN_00723fc0(0, 255, brightness) << 24) |
                             0x808080);
      }
      NuPrim2DAddUVInline((f32)row * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);

      direction.x = (1.0f + x1) - 1.0f;
      direction.y = direction_y;
      direction.z = adjacent;
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction,
                        &camera.mtx);
      NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
      direction.w = 1.0f;
      brightness = direction.y * 0.5 + 0.5;
      if (brightness <= near_angle) {
        brightness = parameters->intensity * near_scale;
      } else if (brightness >= far_angle) {
        brightness = parameters->intensity * far_scale;
      } else {
        brightness = ((brightness - near_angle) * scale_delta / angle_delta +
                      near_scale) *
                     parameters->intensity;
      }
      if (parameters->directional) {
        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.0054931640625;
        if (angle < parameters->direction_near_angle) {
          brightness += parameters->direction_far_scale * 128.0;
        } else if (!(angle > parameters->direction_far_angle)) {
          brightness +=
              ((1.0f - (parameters->direction_bias == 1.0f
                            ? (angle - parameters->direction_near_angle) /
                                  (parameters->direction_far_angle -
                                   parameters->direction_near_angle)
                            : NuPow((angle - parameters->direction_near_angle) /
                                        (parameters->direction_far_angle -
                                         parameters->direction_near_angle),
                                    parameters->direction_bias))) *
                   (parameters->direction_far_scale -
                    parameters->direction_near_scale) +
               parameters->direction_near_scale) *
              128.0;
        }
      }
      g_unk029e6410[col] =
          (u8)(MAX(0.0f, brightness) > 255.0f ? 255.0f : MAX(0.0f, brightness));
      NuPrim2DAddCLRInline(((u32)g_unk029e6410[col] << 24) | 0x808080);
      NuPrim2DAddUVInline((f32)(row + 1) * inv_row + pixelOffsetX,
                          ((f32)col * inv_col + pixelOffsetY) * 0.9f);
      NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
    }
    NuPrimFlushCount();
    y0 = y_start;
    x0 += step_x;
    x1 += step_x;
  }
  i32 restore_mode = g_unk00b0bab8[--g_unk029dcd40];
  FUN_006ef3d0(restore_mode);
  RenderPostViewportPrefix = saved_prefix;
}

// FUNCTION: LEGOBATMAN 0x007349e0
void FUN_007349e0(u32 *buffer, i32 material_count) {
  MtlShaderDescBlob desc2d;
  MtlShaderDescBlob desc3d;
  InitMtl *material;
  FUN_006fce60(buffer);
  g_unk029f189c = material_count;
  u32 addr = *buffer;
  g_unk029ee864 = (u8 *)((addr + 15u) & ~15u);
  *buffer = ((addr + 15u) & ~15u) + material_count * sizeof(InitMtl);
  InitMtl *pool = (InitMtl *)((addr + 15u) & ~15u);
  memset(pool, 0, material_count * sizeof(InitMtl));
  g_unk029de420 = (InitMtl *)FUN_00727b60(1, 1, numtl_renderplane);
  g_unk029e3c5c = (InitMtl *)FUN_00727b60(1, 1, numtl_renderplane);
  g_defaultMtl29edb64 = (InitMtl *)FUN_00727b60(0, 1, numtl_renderplane);
  g_defaultMtl29edb64->f14 = 3;
  memset(&desc2d, 0, sizeof(desc2d));
  desc2d.default_scale = 1.0f;
  desc2d.vertex_format |= 0x40101;
  desc2d.layer_flags |= 0x1000;
  desc2d.flags = 0x1000;
  desc2d.diffuse_map_ids[0] = 0;
  desc2d.diffuse_colours[0] = 0xffffffff;
  memset(&desc3d, 0, sizeof(desc3d));
  desc3d.layer_flags |= 0x1000;
  desc3d.default_scale = 1.0f;
  desc3d.vertex_format |= 0x101;
  desc3d.flags = 0x1000;
  desc3d.diffuse_map_ids[0] = 0;
  desc3d.diffuse_colours[0] = 0xffffffff;
  NuMtlSetShaderDesc((MtlColourView *)g_defaultMtl29edb64, &desc2d);
  NuMtlSetShaderDesc((MtlColourView *)g_unk029de420, &desc3d);
  g_unk029e3c5c->f14 = 1;
  g_unk029e3c5c->f0 = 1;
  g_unk029e3c5c->f12 = 2;
  material = g_defaultMtl29edb64;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
  material = g_unk029de420;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
  material = g_unk029e3c5c;
  NuMtlUpdatePS((NUMTL *)material);
  ++material->version;
}

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" extern struct numtx_s vumtx_identity;

// FUNCTION: LEGOBATMAN 0x00734bd0
void NuTexDestroyId(i32 texture_id) {
  if (texture_id == 0) {
    return;
  }
  bool persistent = false;
  if (texture_id > 0) {
    NuTexDim734bd0 *dimensions =
        ((NuTexDim734bd0 **)g_unk029f1884)[texture_id - 1];
    persistent = dimensions != 0 && dimensions->ref_count == -1;
  }
  if (!persistent) {
    void *render_texture = FUN_006f3890(texture_id);
    if (render_texture != 0) {
      NuEffectTexDestroy((struct nueffecttex_s *)render_texture);
    }
    NuTexDestroyPS(
        (nunativetex_s *)(((NuTexDim734bd0 **)g_unk029f1884)[texture_id - 1]));
  }
  ((NuTexDim734bd0 **)g_unk029f1884)[texture_id - 1] = 0;
}

// SYNTHETIC: LEGOBATMAN 0x00734c40 NuDataPort<struct NuFramebuffer *>::~NuDataPort<struct NuFramebuffer *>
// SYNTHETIC: LEGOBATMAN 0x00734c60 NuDataPort<struct NuFramebuffer *>::registerData
// SYNTHETIC: LEGOBATMAN 0x00734ca0 NuDataPort<struct NuProxyAttachment *>::~NuDataPort<struct NuProxyAttachment *>
// SYNTHETIC: LEGOBATMAN 0x00734cc0 NuDataPort<struct NuProxyAttachment *>::registerData
// FUNCTION: LEGOBATMAN 0x00734d00
void *Pool00734d00::Alloc() {
  i32 i;
  for (i = next; i < 0xf0; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  for (i = 0; i < next; i++) {
    if (!((bits[i >> 3] >> (i & 7)) & 1)) {
      bits[i >> 3] |= (u8)(1 << (i & 7));
      next = (i + 1) % 0xf0;
      return items + i * 0x30;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00734de0
NuMotionFilterGen::NuMotionFilterGen()
    : scale(0.0f), maximum(0.0f), falloff(1.0f) {}

// SYNTHETIC: LEGOBATMAN 0x00734e20 NuMotionFilterGen::~NuMotionFilterGen
// SYNTHETIC: LEGOBATMAN 0x007386c0 NuMotionFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00734e80
void NuMotionFilterGen::initResources() {
  out_framebuffer.registerData("postEffect.outFramebuffer", 0, g_unk029f82f0);
  color_buffer.registerData("postEffect.colorBuffer", 0, g_unk029f82f0);
  velocity_buffer.registerData("postEffect.velocityBuffer", 0, g_unk029f82f0);
  depth_buffer.registerData("postEffect.depthBuffer", 0, g_unk029f82f0);
}

struct Unk007325c0Obj;
void NuGScnRemove(nugscn_s *obj_);

// The vtable pointer is stored after the members a constructor sets, so
// those belong to the Gen class of the filter.
struct NuMotionFilter : NuMotionFilterGen {
  __forceinline NuMotionFilter() : NuMotionFilterGen(0) { falloff = 1.0f; }
};

// FUNCTION: LEGOBATMAN 0x00734f40
#if 0
NuMotionFilter::NuMotionFilter();
#endif
#pragma inline_depth(0)
inline void *operator new(size_t, void *p) { return p; }
#pragma inline_depth()

// SYNTHETIC: LEGOBATMAN 0x00734f80 NuMotionFilter::~NuMotionFilter
// SYNTHETIC: LEGOBATMAN 0x00738b70 NuMotionFilter::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00734f90
void FUN_00734f90(Unk007325c0Obj **obj) {
  NuDebugUnk006fced0();
  NuGScnRemove((nugscn_s *)(*obj));
}

#include "../numath/numtx.h"
#include "nucamera.h"

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00734fb0
void OcclusionManager::Init(u32 capacity, VARIPTR *buffer, VARIPTR buffer_end) {
  if (capacity != 0) {
    sets[0].Init(capacity, buffer, buffer_end);
    sets[1].Init(capacity, buffer, buffer_end);
    occluder_dot_threshold = 0.3f;
    building_set = &sets[0];
    current_set = &sets[1];
    occluder_screen_threshold = -1.0f;
    initialized = true;
    enabled = true;
  }
}

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

void NuQFntPrintCharW(VUFNT *font, u16 *text, u32 flags);

// FUNCTION: LEGOBATMAN 0x00735020
bool OcclusionManager::IsOccludedSphere(const NUVEC *center, f32 radius) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedSphere(center, radius);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x00735080
bool OcclusionManager::IsOccludedOBB(const NUVEC *a, const NUVEC *b,
                                     const NUMTX *m) {
  if (!initialized || !enabled) {
    return false;
  }
  if (!current_set->queries_prepared) {
    current_set->PrepareForQueries(&vmtx, &g_unk009a6fd0);
  }
  query_count++;
  bool r = current_set->IsOccludedOBB(a, b, m);
  if (r) {
    occluded_count++;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x007350e0
extern "C" void NuOcclusionManagerInit(u32 capacity, VARIPTR *buffer,
                                       VARIPTR buffer_end) {
  g_OcclusionManager.Init(capacity, buffer, buffer_end);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735100
extern "C" i32 NuOcclusionManagerIsOccludedSphere(const NUVEC *center,
                                                  f32 radius) {
  return g_OcclusionManager.IsOccludedSphere(center, radius) ? 1 : 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00735120
extern "C" i32 NuOcclusionManagerIsOccludedOBB(const NUVEC *minimum,
                                               const NUVEC *maximum,
                                               const NUMTX *matrix) {
  return g_OcclusionManager.IsOccludedOBB(minimum, maximum, matrix) ? 1 : 0;
}

struct FrustumSub00736e20 {
  u32 pad[0x2d0 / 4];
};
// Light-like object: mode 0/1 use the sub-object array at +0x180, mode 2 the
// matrices and planes that overlap it.
struct Frustum00736e20 {
  i32 mode;
  u16 pad04;
  u8 on;
  u8 pad07;
  u32 pad08[2];
  f32 pos[4];
  f32 dir[4];
  u32 pad30;
  f32 f34;
  f32 f38;
  f32 f3c;
  f32 f40;
  u32 pad44[7];
  NUMTX m060;
  NUMTX m0a0;
  NUMTX m0e0;
  NUMTX m120;
  u32 pad160[8];
  union {
    FrustumSub00736e20 subs[6];
    struct {
      NUMTX m180;
      NUMTX m1c0;
      NUMTX m200;
      u32 pad240[(0x300 - 0x240) / 4];
      f32 planes[6][4];
      u32 pad360[24];
      i32 count;
    };
  };
  i32 i1260;
  f32 f1264;
  f32 f1268;
  void FUN_00736e20();
  void FUN_00737020();
};

extern int g_unk029ee87c;
extern f32 g_unk009a7878[3];
void NuMtxTranspose(numtx_s *m, numtx_s *m0);
void NuMtxInv(numtx_s *m, numtx_s *m0);
void NuMtxLookAtD3D(NUMTX *mtx, NUVEC *eye, NUVEC *center, NUVEC *up);
void FUN_006889b0(NUMTX *mtx, f32 fovy, f32 aspect, f32 zNear, f32 zFar);

void PostShadowComputeFrustumCube(const NUCAMERA *camera, NUVEC4 *corners,
                                  NUVEC4 *plane);
i32 PostShadowComputePlanes(const NUVEC4 *direction, const NUVEC4 *corners,
                            NUVEC4 *planes);
void PostShadowComputeCapsule(const NUVEC4 *direction, const NUVEC4 *corners,
                              NUVEC4 *center, NUVEC4 *endpoint, f32 *radius);

// Same object as Frustum00736e20, seen as saga PC_SPECIAL_SHADOW_LIGHT.
struct Unk736ba0 {
  u32 pad0[8];
  NUVEC4 direction; // 0x020
  u32 pad30[12];
  NUMTX inverse_view; // 0x060
  NUMTX perspective;  // 0x0a0
  NUMTX view;         // 0x0e0
  NUMTX projection;   // 0x120
  u32 pad160[8];
  Unk72b080 sets[6];      // 0x180
  i32 set_count;          // 0x1260
  f32 distances[7];       // 0x1264
  NUVEC4 split_planes[6]; // 0x1280
  void FUN_00736ba0(void *camera, f32 *splits, i32 count);
};

struct DynLight738df0 {
  void *f0;
  char f4;
  char pad[0x12e4 - 5];
  int f12e4;
  char pad2[0x12f0 - 0x12e8];
};
struct NuDynamicLight;
// GLOBAL: LEGOBATMAN 0x029f8ef0
extern NuDynamicLight g_dynamicLights[20];
// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];

struct Cam00705500;
Cam00705500 *NuDynamicLightAlloc(void);

// FUNCTION: LEGOBATMAN 0x00735140
extern "C" Cam00705500 *FUN_00735140(void) { return NuDynamicLightAlloc(); }

// FUNCTION: LEGOBATMAN 0x00735150
void FUN_00735150(DynLight738df0 *light) {
  for (i32 i = 0; i < 20; i++) {
    if (&((DynLight738df0 *)g_dynamicLights)[i] == light)
      g_dynamicLightUsed[i] = 0;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp (SetupCustomCameraFrustum)
// FUNCTION: LEGOBATMAN 0x00736ba0
void Unk736ba0::FUN_00736ba0(void *camera_ptr, f32 *splits, i32 count) {
  if (nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    return;
  }
  NUCAMERA *camera = (NUCAMERA *)camera_ptr;
  f32 aspect = 1.0f / camera->aspect;
  f32 fov = (f32)(((f64)camera->fov * 180.0) / 3.1415927410125732);
  FUN_006889b0(&perspective, fov, aspect, camera->near_clip, camera->far_clip);
  NuMtxInv(&inverse_view, &camera->mtx);
  i32 cascades = count - 1;
  set_count = cascades;
  for (i32 i = 0; i < count; ++i) {
    distances[i] = splits[i];
  }
  *(u32 *)(u32 **)NuDisplayListStreamCursor =
      (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
  f32 near_clip = camera->near_clip;
  u32 *mem = (u32 *)(u32 **)NuDisplayListStreamCursor;
  u32 end = g_unk029ee87c;
  f32 far_clip = camera->far_clip;
  for (i32 j = 0; j < cascades; ++j) {
    Unk72b080 &set = sets[j];
    set.Init(mem, end);
    camera->near_clip = splits[j];
    camera->far_clip = splits[j + 1];
    PostShadowComputeFrustumCube(camera, set.corners, &set.far_plane);
    set.plane_count =
        PostShadowComputePlanes(&direction, set.corners, set.planes);
    set.view = view;
    set.projection = projection;
    NuMtxMulH(&set.viewproj, &set.view, &set.projection);
    PostShadowComputeCapsule(&direction, set.corners, &set.center,
                             &set.endpoint, &set.radius);
  }
  for (i32 k = 0; k < cascades; ++k) {
    split_planes[k].x = 0.0f;
    split_planes[k].y = 0.0f;
    split_planes[k].z = 1.0f / splits[k + 1];
    split_planes[k].w = -1.0f;
  }
  camera->near_clip = near_clip;
  camera->far_clip = far_clip;
}

// FUNCTION: LEGOBATMAN 0x00736e20
void Frustum00736e20::FUN_00736e20() {
  NUMTX t;
  i1260 = 1;
  f1264 = f3c;
  f1268 = f34;
  ((VARIPTR *)(u32 **)NuDisplayListStreamCursor)->addr =
      (((VARIPTR *)(u32 **)NuDisplayListStreamCursor)->addr + 15) & ~15;
  VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
  ((Unk72b080 *)&subs[0])->Init((u32 *)NuDisplayListStreamCursor, end.addr);
  NuMtxMulH(&t, &m0e0, &m120);
  NuMtxTranspose(&t, &t);
  count = 6;
  f32 *p0 = planes[0];
  f32 *p1 = planes[1];
  f32 *p2 = planes[2];
  f32 *p3 = planes[3];
  f32 *p4 = planes[4];
  f32 *p5 = planes[5];
  p0[0] = t.m30 - t.m20;
  p0[1] = t.m31 - t.m21;
  p0[2] = t.m32 - t.m22;
  p0[3] = t.m33 - t.m23;
  p1[0] = t.m00 + t.m30;
  p1[1] = t.m01 + t.m31;
  p1[2] = t.m02 + t.m32;
  p1[3] = t.m03 + t.m33;
  p2[0] = t.m30 - t.m00;
  p2[1] = t.m31 - t.m01;
  p2[2] = t.m32 - t.m02;
  p2[3] = t.m33 - t.m03;
  p3[0] = t.m30 - t.m10;
  p3[1] = t.m31 - t.m11;
  p3[2] = t.m32 - t.m12;
  p3[3] = t.m33 - t.m13;
  p4[0] = t.m10 + t.m30;
  p4[1] = t.m11 + t.m31;
  p4[2] = t.m12 + t.m32;
  p4[3] = t.m13 + t.m33;
  p5[0] = t.m20;
  p5[1] = t.m21;
  p5[2] = t.m22;
  p5[3] = t.m23;
  f32 *q = planes[0];
  for (i32 i = 0; i != count; i++, q += 4) {
    f32 inv = 1.0f / NuVecMag((nuvec_s *)q);
    q[0] *= inv;
    q[1] *= inv;
    q[2] *= inv;
    q[3] *= inv;
  }
}

// FUNCTION: LEGOBATMAN 0x00737020
void Frustum00736e20::FUN_00737020() {
  if (mode == 2) {
    __declspec(align(16)) nuvec_s t;
    f32 *pp = pos;
    t.x = dir[0] + pp[0];
    t.y = dir[1] + pp[1];
    t.z = dir[2] + pp[2];
    NuMtxLookAtD3D((numtx_s *)&m0e0, (nuvec_s *)pp, (nuvec_s *)&t.x,
                   (nuvec_s *)g_unk009a7878);
    m180 = m0e0;
    FUN_006889b0(&m120, f38, f40, f3c, f34);
    m1c0 = m120;
    NuMtxMulH(&m200, &m180, &m1c0);
    FUN_006889b0(&m0a0, global_camera.fov * 180.0 / 3.1415927410125732,
                 1.0f / global_camera.aspect, global_camera.near_clip,
                 global_camera.far_clip);
    NuMtxInv(&m060, &global_camera.mtx);
    if (on != 0) {
      FUN_00736e20();
    }
    return;
  }
  if (mode == 1) {
    FUN_006889b0(&m0a0, global_camera.fov * 180.0 / 3.1415927410125732,
                 1.0f / global_camera.aspect, global_camera.near_clip,
                 global_camera.far_clip);
    NuMtxInv(&m060, &global_camera.mtx);
    if (on != 0) {
      *(u32 **)NuDisplayListStreamCursor =
          (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
      u32 **g = (u32 **)NuDisplayListStreamCursor;
      VARIPTR g2 = *(VARIPTR *)&g_unk029ee87c;
      i32 i = 0;
      if (i1260 != 0) {
        FrustumSub00736e20 *s = &subs[0];
        do {
          ((Unk72b080 *)s)->Init((u32 *)g, g2.addr);
          i++;
          s++;
        } while (i != i1260);
      }
    }
    i1260 = 0;
    return;
  }
  if (mode != 0) {
    return;
  }
  if (nuapi.unkd0 == 0) {
    return;
  }
  if (nuapi.unkd4 == 0) {
    return;
  }
  FUN_006889b0(&m0a0, global_camera.fov * 180.0 / 3.1415927410125732,
               1.0f / global_camera.aspect, global_camera.near_clip,
               global_camera.far_clip);
  NuMtxInv(&m060, &global_camera.mtx);
  if (on != 0) {
    *(u32 **)NuDisplayListStreamCursor =
        (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
    u32 **g = (u32 **)NuDisplayListStreamCursor;
    VARIPTR g2 = *(VARIPTR *)&g_unk029ee87c;
    i32 i = 0;
    if (i1260 != 0) {
      FrustumSub00736e20 *s = &subs[0];
      do {
        ((Unk72b080 *)s)->Init((u32 *)g, g2.addr);
        i++;
        s++;
      } while (i != i1260);
    }
  }
  i1260 = 0;
}

struct ShadowItem00737410 {
  u8 type;
  u8 id;
  u16 pad2;
  void *next;
};
struct ShadowList00737410 {
  u32 u0;
  u32 u4;
  u32 u8;
  u32 uc;
  ShadowItem00737410 *first;
  ShadowItem00737410 *last;
};
struct ShadowSet00737410 {
  ShadowList00737410 *lists[2];
  i32 count;
  i32 *pending;
  f32 mtx[16];
};
struct ShadowMtx00737410 {
  f32 m[16];
};
extern i32 g_unk009a1a7c;
// GLOBAL: LEGOBATMAN 0x009696a0
extern u32 g_unk009696a0[4];
// GLOBAL: LEGOBATMAN 0x00b109c0
extern NUVEC4 g_rndr_b109c0;
void FUN_006e7280(numtx_s *dst, numtx_s *mtx);
void PostShadowSelectHandlers(i32 mode);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// Cursor-bump placement allocators (16-byte aligned), as in the callers.
inline void *operator new(size_t sz, char **cur) {
  u32 p = ((u32)*cur + 15) & ~15;
  *cur = (char *)(p + sz);
  return (void *)p;
}
inline void *operator new[](size_t sz, char **cur) {
  *cur = (char *)(((u32)*cur + 15) & ~15);
  void *p = *cur;
  *cur += sz;
  return p;
}

struct Item00737320 {
  u8 pad0[0x284];
  i32 f284;
  i32 f288;
  u32 pad28c[(0x2ac - 0x28c) / 4];
  u32 list[8];
  i32 count; // 0x2cc
};
struct Out00737320 {
  i32 f0;
  i32 f4;
  i32 count;
  u32 *list;
  u32 mtx[0x20];
};
struct Src00737320 {
  i32 first;
};
void FUN_0072b170(Out00737320 *out, Src00737320 *src, Item00737320 *in);
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
extern const NUMTX g_unk00897df0;

// FUNCTION: LEGOBATMAN 0x00737320
Out00737320 *FUN_00737320(Src00737320 *src, Item00737320 *item, char **cursor,
                          i32 arg) {
  Out00737320 *out = new (cursor) Out00737320;
  out->f0 = item->f284;
  out->f4 = item->f288;
  out->count = item->count;
  out->list = new (cursor) u32[item->count];
  for (i32 i = 0; i < item->count; i++) {
    out->list[i] = item->list[i];
  }
  if (src->first == 0) {
    if (nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
      FUN_00707e60((Unk707da0Mtx *)item, (char *)out);
    } else {
      FUN_0072b170(out, src, item);
    }
  } else {
    FUN_00707da0((Unk707da0Mtx *)item, (char *)out);
  }
  FUN_00707f20((char *)src, (char *)out);
  return out;
}

// FUNCTION: LEGOBATMAN 0x00737410
void FUN_00737410(ShadowSet00737410 *set) {
  ShadowMtx00737410 axis;
  axis.m[0] = 1.0f;
  axis.m[1] = 0.0f;
  axis.m[2] = 0.0f;
  axis.m[3] = 0.0f;
  axis.m[4] = 0.0f;
  axis.m[5] = 1.0f;
  axis.m[6] = 0.0f;
  axis.m[7] = 0.0f;
  axis.m[8] = 0.0f;
  axis.m[9] = 0.0f;
  axis.m[10] = 0.5f;
  axis.m[11] = 0.0f;
  axis.m[12] = 0.0f;
  axis.m[13] = 0.0f;
  axis.m[14] = 0.5f;
  axis.m[15] = 1.0f;
  if (set->count <= 0) {
    i32 k;
    ShadowList00737410 *p;
    for (k = 0; k < 2; k++) {
      p = set->lists[k];
      if (p != 0 && p->first != p->last) {
        goto go;
      }
    }
    return;
  }
go:
  FUN_006e7280((numtx_s *)set->mtx, (numtx_s *)&axis);
  PostShadowSelectHandlers(1);
  for (i32 i = 0; i < 2; i++) {
    if (set->lists[i]->last != set->lists[i]->first) {
      ShadowItem00737410 *it = set->lists[i]->last;
      it->type = 0x84;
      it->next = 0;
      it->id = 4;
      g_unk009a1a7c = 0;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 1);
      PCDeviceSetRenderState(0x17, 4);
      ((u32 *)&g_rndr_b109c0)[0] = g_unk009696a0[0];
      ((u32 *)&g_rndr_b109c0)[1] = g_unk009696a0[1];
      ((u32 *)&g_rndr_b109c0)[2] = g_unk009696a0[2];
      ((u32 *)&g_rndr_b109c0)[3] = g_unk009696a0[3];
      FUN_00692d10(0x37, g_unk009696a0);
      NuDisplayListDrawItems(set->lists[i]->first);
    }
  }
  for (i32 i = 0; i < set->count; i++) {
    i32 idx = set->pending[i];
    NuThreadCriticalSectionBegin(g_unk029f45f4);
    DrawBucket007330f0 **slot = &g_unk029f4594[idx];
    i32 n = (*slot)->n0;
    void **list = (*slot)->l0;
    i32 j = 0;
    if (n != 0) {
      do {
        NuDisplayListDrawItems(((void **)list[j])[1]);
        j++;
      } while (j != n);
    }
    NuDisplayListDrawItems((char *)*slot + 0x10);
    NuThreadCriticalSectionEnd(g_unk029f45f4);
  }
  PostShadowSelectHandlers(0);
}

void FUN_0070b740(u32 *a, u32 param, u32 unused);
struct AnimFixHdr0072c390 *FUN_0072c390(struct AnimFixHdr0072c390 *data,
                                        u32 delta, i32 external_delta,
                                        u32 flags);
struct Fix0072c220A;
extern Fix0072c220A *FUN_0072c220(Fix0072c220A *a, u32 base);
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

struct AnimHeader007375e0 {
  i32 size;
  u32 base;
  Fix0072c220A *animation;
};

// FUNCTION: LEGOBATMAN 0x007375e0
extern "C" void *NuAnimData2Load(char *path, VARIPTR *buffer,
                                 VARIPTR *buffer_end) {
  buffer->addr = (buffer->addr + 15) & ~15u;
  i32 size = NuFileLoadBuffer(path, buffer->void_ptr,
                              (i32)(buffer_end->addr - buffer->addr));
  if (size == 0) {
    // The empty diagnostic stub leaves the caller's EAX, reused as the size.
    size = ((i32 (*)(char *))AnimationDiagnosticNoOp)(path);
  }
  AnimHeader007375e0 *header = (AnimHeader007375e0 *)buffer->void_ptr;
  buffer->addr += size;
  if (header->size != 1) {
    ((void (*)(char *))AnimationDiagnosticNoOp)(path);
  }
  header->base = (u32)header - header->base;
  header->animation = FUN_0072c220(header->animation, header->base);
  return header->animation;
}

struct Hdr00737650 {
  u32 a;
  u32 off;
  u8 *ptr;
};

// FUNCTION: LEGOBATMAN 0x00737650
void *FUN_00737650(u16 tag, Hdr00737650 **pp) {
  Hdr00737650 *p = *pp;
  u32 a = p->a;
  if ((p->off & 0xffffff00) == 0x414e4900) {
    return NuPtrBlockFix(p);
  }
  if ((a & 0xffffff00) == 0x414e4900) {
    FUN_0070b740((u32 *)p, (u32)p, 0);
    return p;
  }
  if (a != 2) {
    AnimationDiagnosticNoOp();
  }
  u32 base = (u32)p - p->off;
  (*pp)->ptr =
      (u8 *)FUN_0072c390((struct AnimFixHdr0072c390 *)p->ptr, base, 0, 0);
  *(u16 *)((*pp)->ptr + 0xa) = tag;
  (*pp)->off = (u32)*pp;
  return (*pp)->ptr;
}

struct HdrView;
struct RelocHdr;
i32 FUN_0070ae40(HdrView *h);
void FUN_0070ae80(RelocHdr *h, i32 d);

// FUNCTION: LEGOBATMAN 0x007376e0
void *FUN_007376e0(void **data, VARIPTR *cursor) {
  void *source = *data;
  if (source == 0)
    return 0;
  if ((*(u32 *)source & 0xffffff00) == 0x414e4900) {
    u32 size = FUN_0070ae40((HdrView *)source);
    void *destination = (void *)((cursor->addr + 15) & ~15u);
    cursor->addr = ((cursor->addr + 15) & ~15u) + size;
    *data = destination;
    NuMemCpy(destination, source, size);
    FUN_0070ae80((RelocHdr *)destination,
                 (i32)((u32)destination - (u32)source));
    return destination;
  }
  cursor->addr = (cursor->addr + 15) & ~15u;
  source = *data;
  NuMemCpy(cursor->void_ptr, source, *(i16 *)((char *)source + 0xa));
  u32 delta = cursor->addr - (u32)source;
  void *result =
      (void *)FUN_0072c390((struct AnimFixHdr0072c390 *)source, delta, 0, 0);
  cursor->addr += *(i16 *)((char *)result + 0xa);
  return result;
}

void FUN_0072d640(struct Unk0072d640Anim *anim, i32 node, f32 frame,
                  numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x00737780
void *FUN_00737780(i32 a, i32 b, i32 c, i32 *out) {
  u32 *cursor = (u32 *)b;
  u32 limit = (u32)c;
  *out = 0;
  u32 start = *cursor;
  u8 *buf;
  i32 size;
  i32 f;
  if (start < limit && start != 0 && limit != 0) {
    f = NuFileOpen((char *)a, 0);
    if (f == 0) {
      return ((void *(*)(i32))Unk_006fcec0)(a);
    }
    size = (i32)NuFileOpenSize(f);
    buf = (u8 *)((*cursor + 0xf) & 0xfffffff0);
    *cursor = ((*cursor + 0xf) & 0xfffffff0) + size;
    if (*cursor > limit) {
      Unk_006fcea0(a);
      *cursor = start;
      NuFileClose(f);
      return 0;
    }
    NuFileRead(f, buf, size);
    NuFileClose(f);
    void *r;
    if ((*(u32 *)(buf + 4) & 0xffffff00) == 0x414e4900) {
      r = NuPtrBlockFix(buf);
      *out = (i32)r;
    } else {
      *out = (i32)buf;
      r = FUN_00737650(size, (Hdr00737650 **)out);
    }
    return r;
  }
  Unk_006fcea0(a, start, limit);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00737880
void FUN_00737880(i32 a, i32 b, i32 c) {
  i32 v = 0;
  FUN_00737780(a, b, c, &v);
}

struct nuanimdatachunk_s;
void NuAnimDataChunkDestroy(nuanimdatachunk_s *chunk);
extern "C" void NuMemFreeFn(void *addr, const char *file, int line);

struct NuAnimData7378b0 {
  i32 unk00;                  // 0x00
  char *name;                 // 0x04
  i32 chunk_count;            // 0x08
  nuanimdatachunk_s **chunks; // 0x0c
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007378b0
void NuAnimDataDestroy(NuAnimData7378b0 *data) {
  for (i32 i = 0; i < data->chunk_count; ++i) {
    NuAnimDataChunkDestroy(data->chunks[i]);
  }
  if (data->name != NULL) {
    NuMemFreeFn(data->name, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x513);
  }
  NuMemFreeFn(data, SOURCE_DIR "\\nu2api\\nu3d\\nuanim_gen.cpp", 0x515);
}

// FUNCTION: LEGOBATMAN 0x00737910
void NuAnimData2CalcMatrix(i32 a, i32 b, f32 c, i32 d) {
  FUN_0072d640((struct Unk0072d640Anim *)a, b, c, (numtx_s *)d);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737930
void NuQFntPrintCharWHook(void *, VUFNT *font, u16 *text, u32 flags) {
  NuQFntPrintCharW(font, text, flags);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737950
void NuQFntPrintW(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    NuQFntPrintCharW(font, text, NuQFntMode);
  }
}

void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737980
void NuQFntPrintU(VUFNT *font, char *text) {
  u16 encoded[1024];
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL && text != NULL) {
    NuQFntUTF8toQCode(font, text, encoded);
    NuQFntPrintCharW(font, encoded, NuQFntMode);
  }
}

#include "nuspecial.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *,
                                   f32);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x00
  u16 node_count;            // 0x04
  u16 key_count;             // 0x06
  u16 key_stride;            // 0x08
  u16 frame_count;           // 0x0a
  u16 curve_count;           // 0x0c
  u16 first_frame;           // 0x0e
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12 (pointers fixed up after loading)
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[4];              // 0x18
  f32 minimum;               // 0x1c
  f32 scale;                 // 0x20
  ANI3_SCALEMIN *scale_min;  // 0x24
  i16 *constants;            // 0x28
  u16 *curve_types;          // 0x2c
  u8 *keys;                  // 0x30
  u8 *node_flags;            // 0x34
  void *extra_data;          // 0x38
} ANI3_HEADER;

void NuHGobjEvalAnim2Root(NUHGOBJ_EVAL *object_, struct ANI3_HEADER *animation_,
                          f32 time, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices,
                          Unk0072eb50RootFn root_fn, void *root_data);

// FUNCTION: LEGOBATMAN 0x007379f0
void NuQFntPrintV(VUFNT *font, const char *fmt, va_list args) {
  char buf[0x400];
  vsprintf(buf, fmt, args);
  NuQFntPrintU(font, buf);
}

f32 NuQFntStringWidthUTF8Unk(VUFNT *font, char *text);

// FUNCTION: LEGOBATMAN 0x00737a50
void NuQFntPrintEx(VUFNT *font, i32 x, i32 y, i32 alignment, const char *format,
                   ...) {
  char text[1024];
  va_list arguments;
  i32 width;
  i32 left;

  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  va_start(arguments, format);
  vsprintf(text, format, arguments);
  va_end(arguments);
  width = (i32)NuQFntStringWidthUTF8Unk(font, text);
  switch (alignment) {
  case 0x10:
    left = x;
    break;
  case 0x20:
    left = x - width;
    break;
  case 0x40:
    left = x - width / 2;
    break;
  default:
    left = x;
    break;
  }
  {
    VUFNT *f = font;
    if (f == NULL) {
      f = system_qfont;
    }
    if (f != NULL) {
      void *stream;
      if (NuQFntMode & 2) {
        stream = NULL;
      } else {
        stream = (char *)*(void **)((char *)f + 0x40) + 4;
      }
      NuQFntMoveRS(stream, (vufnt_s *)f, (f32)left, (f32)y, 0.0f);
    }
  }
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737b90
void NuQFntPrint2dW(VUFNT *font, u16 *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  NuQFntPrintW(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c00
void NuQFntPrint2dU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 2;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00737c60
void NuQFntPrint3DW(VUFNT *font, u16 *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 4;
  NuQFntPrintW(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737cd0
void NuQFntPrint3DU(VUFNT *font, char *text) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = 4;
  NuQFntPrintU(font, text);
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00737d30
void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation, f32 time,
                      i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides,
                      NUMTX *matrices) {
  NuHGobjEvalAnim2Root(object, animation, time, override_count, overrides,
                       matrices, NULL, NULL);
}

extern void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x00737d60
void FUN_00737d60(i32 a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g, i32 h,
                  i32 i) {
  if ((*b & 0xffffff00) == 0x414e4900) {
    FUN_0072ee60((Unk0072e970Obj *)a, (Unk0072ee60Anim *)b, c,
                 (Unk0072ee60Anim *)d, e, f, (void *)g, (void *)h, (void *)i, 0,
                 0);
    return;
  }
  AnimationDiagnosticNoOp();
}

// GLOBAL: LEGOBATMAN 0x029df988
extern i32 g_unk029df988;
i32 NuDisplayListAddRenderScene(void);

// FUNCTION: LEGOBATMAN 0x00737dc0
void NuRndrEndScene(void) {
  i32 scene_id = NuDisplayListAddRenderScene();
  currentScene.scene_id = scene_id;
  if (currentScene.dyn_light_count != 0 && scene_id != -1) {
    currentScene.scene_id = -1;
  }
  g_unk029e3dc0[g_unk029df988] = currentScene;
  g_unk029df988 += 1;
}

// FUNCTION: LEGOBATMAN 0x00737e10
void FUN_00737e10(i32 unused) { NuRndrEndScene(); }

i32 FUN_00713a10(void);
void NuRndrEndScene(void);

#define NuPrim2DColourUV(u_, v_)                                               \
  do {                                                                         \
    NuPrim2DAddCLR(0xff000000);                                                \
    Unk029dcd34 *vertex = *g_unk029dcd34;                                      \
    vertex->u = (u_);                                                          \
    vertex->v = (v_);                                                          \
  } while (0)

// from saga-pc nu2api/nu3d_includes.cpp (RndrMaskScreen)
// FUNCTION: LEGOBATMAN 0x00737e20
void FUN_00737e20(i32 texture, f32 clear_x, f32 clear_y, f32 clear_width,
                  f32 clear_height, f32 mask_x, f32 mask_y, f32 mask_width,
                  f32 mask_height, i32 coordinate_mode) {
  g_unk029f3f98->texture_id = (i16)texture;
  NuMtlUpdateInline((NUMTL *)g_unk029f3f98);
  FUN_00713a10();
  g_unk029dcd40++;
  FUN_006ef3d0(coordinate_mode);
  FUN_006f5b20(13, 7, g_unk029f3f94);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(clear_x, clear_y, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  f32 clear_right = clear_x + clear_width;
  NuPrim2DAddXYZ(clear_right, clear_y, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  f32 clear_bottom = clear_y + clear_height;
  NuPrim2DAddXYZ(clear_x, clear_bottom, 0.0f);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(clear_right, clear_bottom, 0.0f);
  NuPrimFlushCount();
  FUN_006ef3d0(g_unk00b0bab8[--g_unk029dcd40]);
  g_unk029dcd40++;
  FUN_006ef3d0(coordinate_mode);
  FUN_006f5b20(13, 7, g_unk029f3f98);
  NuPrim2DColourUV(0.0f, 0.0f);
  NuPrim2DAddXYZ(mask_x, mask_y, 1.0f);
  NuPrim2DColourUV(1.0f, 0.0f);
  f32 mask_right = mask_x + mask_width;
  NuPrim2DAddXYZ(mask_right, mask_y, 1.0f);
  NuPrim2DColourUV(0.0f, 1.0f);
  f32 mask_bottom = mask_y + mask_height;
  NuPrim2DAddXYZ(mask_x, mask_bottom, 1.0f);
  NuPrim2DColourUV(1.0f, 1.0f);
  NuPrim2DAddXYZ(mask_right, mask_bottom, 1.0f);
  NuPrimFlushCount();
  FUN_006ef3d0(g_unk00b0bab8[--g_unk029dcd40]);
  NuRndrEndScene();
}

struct Unk7380a0SourceScene {
  char pad0[0x1c];
  i32 num_instances;
};
struct Unk7380a0Result {
  i32 instance_count;
  char pad4[4];
  Unk7380a0SourceScene *source_scene;
  char padc[0x14 - 0xc];
  void *instance_tree;
  void *portal_marker;
  char pad1c[0x20 - 0x1c];
  u8 *clip_results;
  u8 *instance_tree_bits;
  u32 flags;
};
struct Unk7380a0Scene {
  char pad0[0x1c];
  i32 num_instances;
  char pad20[0x120 - 0x20];
  Unk7380a0Result visibility;
};
// GLOBAL: LEGOBATMAN 0x009a6eb8
extern i32 g_unk009a6eb8;
// GLOBAL: LEGOBATMAN 0x009a7210
extern i32 do_InstTree;
// GLOBAL: LEGOBATMAN 0x029f3fac
extern void *g_unk029f3fac;

struct PortalScene;
void SetCameraUnk716b20(Cam716b20 *cam);
i32 NuPortalVisibility(PortalScene *scene);
void NuVisiInstTree(struct Unk7183e0Result *result, void *scene);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007380a0
void *FUN_007380a0(void *scene_in, void *context) {
  Unk7380a0Scene *scene = (Unk7380a0Scene *)scene_in;
  Unk7380a0Result *result;
  if (context == 0 || g_unk009a6eb8 == 0) {
    return 0;
  }
  SetCameraUnk716b20((Cam716b20 *)g_unk029f3fac);
  result = &scene->visibility;
  result->clip_results = 0;
  result->instance_tree_bits = 0;
  if (result->source_scene != 0) {
    result->instance_count = result->source_scene->num_instances;
  } else {
    result->instance_count = scene->num_instances;
  }
  result->flags &= ~0x15u;
  if (result->portal_marker != 0 && g_unk009a7214 != 0) {
    NuPortalVisibility((PortalScene *)scene);
  } else if (result->instance_tree != 0 && do_InstTree != 0) {
    result->clip_results = (u8 *)context;
    NuVisiInstTree((struct Unk7183e0Result *)result, scene);
    result->flags |= 1;
  }
  if ((i32)g_cam29f3fb8 == 1) {
    NuCameraSet((i32)((i32)(i32 *)&g_cam29f3d90));
  }
  return result;
}

typedef struct state_anim_s STATE_ANIM;
i32 StateAnimEvaluate2(STATE_ANIM *state, u8 *index, u8 *value, f32 frame);
struct Unk0072d640Anim;
struct numtx_s;

f32 NuFloorF(f32 x);

struct AnimHeader738160 {
  u32 magic;
  u8 pad4[6];
  u16 length_a; // 0x0a
  u8 padc[2];
  u16 length_b; // 0x0e
  u8 pad10[6];
  u16 frames; // 0x16
};
struct Lookup738160 {
  u16 pad0;
  u16 end_frame; // 0x02
  u32 pad4[2];
};
struct Instance738160 {
  f32 m[12];
  f32 tx, ty, tz, tw; // 0x30
  f32 tfactor;        // 0x40
  f32 first_frame;    // 0x44
  f32 interval;       // 0x48
  f32 ltime;          // 0x4c
  u32 flags;          // 0x50
  u32 pad54;
  f32 prev_eval_time; // 0x58
  u16 anim_index;     // 0x5c
  u16 special_index;  // 0x5e
};
struct Special738160 {
  u8 pad0[0x70];
  f32 tx, ty, tz; // 0x70
  u8 pad7c[0xb8 - 0x7c];
  u32 flags; // 0xb8
  u8 padbc[0xd0 - 0xbc];
};
struct Display738160 {
  u8 pad0[0x70];
  Special738160 *specials; // 0x70
};
struct Gscn738160 {
  u8 pad0[0x48];
  i16 num_instances;         // 0x48
  i16 num_anims;             // 0x4a
  Instance738160 *instances; // 0x4c
  u8 *matrices;              // 0x50
  AnimHeader738160 **anims;  // 0x54
  u8 pad58[0x110 - 0x58];
  Display738160 *display; // 0x110
  u8 pad114[0x1e0 - 0x114];
  Lookup738160 *lookups; // 0x1e0
};

// from saga-pc nu2api/nu3d_includes.cpp (NuGScnUpdate)
// FUNCTION: LEGOBATMAN 0x00738160
void NuGScnUpdate(void *scene, f32 delta) {
  Gscn738160 *gscn = (Gscn738160 *)scene;
  u8 *matrix = gscn->matrices;
  f32 frame = 0.0f;
  if (gscn->anims == NULL) {
    return;
  }
  Display738160 *display = gscn->display;
  Instance738160 *instance = gscn->instances;
  if (gscn->lookups != NULL && ((i32 *)gscn->lookups)[-1] < 2) {
    gscn->lookups = NULL;
  }
  for (i32 i = 0; i < gscn->num_instances; ++i, ++instance, matrix += 0x40) {
    i32 visible = 1;
    if (instance->anim_index >= gscn->num_anims) {
      continue;
    }
    Special738160 *special = &display->specials[instance->special_index];
    if ((special->flags & 2) == 0) {
      visible = 0;
    }
    Lookup738160 *lookup = NULL;
    if ((instance->flags >> 22) != 0 && gscn->lookups != NULL) {
      lookup = &gscn->lookups[(instance->flags >> 22) - 1];
    } else if (!visible) {
      continue;
    }
    AnimHeader738160 *anim = gscn->anims[instance->anim_index];
    f32 end_frame;
    if (anim != NULL) {
      if ((anim->magic & 0xffffff00) == 0x414e4900) {
        if (anim->frames != 0) {
          end_frame = (f32)(i32)anim->frames;
        } else {
          end_frame = (f32)(anim->length_b + anim->length_a);
        }
      } else {
        end_frame = *(f32 *)anim;
      }
    } else if (lookup != NULL) {
      end_frame = (f32)lookup->end_frame;
    } else {
      continue;
    }
    if (end_frame == 0.0f) {
      continue;
    }
    if ((instance->flags & 1) != 0) {
      instance->ltime = delta * instance->tfactor + instance->ltime;
      if ((instance->flags & 4) != 0 &&
          instance->ltime >= instance->first_frame) {
        instance->flags &= ~4u;
        instance->ltime -= instance->first_frame - 1.0f;
      }
      if ((instance->flags & 4) == 0) {
        if (instance->ltime >= instance->interval + end_frame) {
          if ((instance->flags & 8) != 0) {
            // Floored through a pointer: by name, the period is kept across
            // the call.
            f32 *repeats = &frame;
            frame = (instance->ltime - 1.0f) /
                    (instance->interval + end_frame - 1.0f);
            *repeats = NuFloorF(frame);
            f32 elapsed = (instance->interval + end_frame - 1.0f) * *repeats;
            instance->ltime -= elapsed;
            frame = instance->ltime;
          } else {
            instance->flags &= ~1u;
            instance->ltime = end_frame;
            frame = end_frame;
          }
        } else if (instance->ltime > end_frame) {
          frame = end_frame;
        } else if (instance->ltime < 1.0f) {
          instance->flags &= ~1u;
          instance->ltime = 1.0f;
          frame = 1.0f;
        } else {
          frame = instance->ltime;
        }
        if ((instance->flags & 2) != 0) {
          frame = end_frame + 1.0f - frame;
        }
      }
    } else {
      frame = instance->ltime;
    }
    if (frame != instance->prev_eval_time) {
      if (lookup != NULL) {
        u32 flags = instance->flags;
        u8 index = (u8)(flags >> 14);
        u8 value;
        i32 changed =
            StateAnimEvaluate2((STATE_ANIM *)lookup, &index, &value, frame);
        instance->flags = (flags & ~0x3fc000u) | ((u32)index << 14);
        if (changed != 0) {
          u8 shown = value;
          i32 special_index = instance->special_index;
          if (special_index != 0xffff) {
            special = &display->specials[special_index];
            if (shown != 0) {
              special->flags |= 2;
            } else {
              special->flags &= ~2u;
            }
          }
          if (shown == 0) {
            anim = NULL;
          }
        }
      }
      if (anim != NULL) {
        FUN_0072d640((Unk0072d640Anim *)anim, 0, frame, (numtx_s *)matrix);
      }
      instance->prev_eval_time = frame;
    }
    if (anim != NULL) {
      NuMtxCopyRaw(instance->m, (f32 *)matrix);
      instance->tx += special->tx;
      instance->ty += special->ty;
      instance->tz += special->tz;
    }
  }
}

struct Gscn738510 { // size 0x25c
  u8 pad0[0x40];
  Gscn738510 **copies; // 0x40
  u8 pad44[0x110 - 0x44];
  Scene733170 *display; // 0x110
  u8 pad114[0x25c - 0x114];
};

void FUN_00720900(NUDISPLAY_LIST_VIEW *sc);
extern "C" i32 NuFileExtConvert(char *dest, char *path, i32 size);
i64 NuFileOpenSize(i32 file);
i32 NuFileRead(i32 file, void *dest, i32 size);
struct Unk007325c0Obj;

// FUNCTION: LEGOBATMAN 0x00738510
Gscn738510 *FUN_00738510(VARIPTR *buf, VARIPTR end, char *name, i32 count) {
  u32 original = buf->addr;
  Gscn738510 *scene = (Gscn738510 *)FUN_00731b70(name, &buf->addr, end, 0);
  if (scene == 0 || count == 1)
    return scene;
  Gscn738510 **copies = (Gscn738510 **)((buf->addr + 0x1f) & 0xffffffe0);
  buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + count * 4;
  i32 i;
  for (i = 0; i < count - 1; i++) {
    copies[i] = (Gscn738510 *)((buf->addr + 0x1f) & 0xffffffe0);
    buf->addr = ((buf->addr + 0x1f) & 0xffffffe0) + sizeof(Gscn738510);
  }
  if (buf->addr > end.addr) {
    NuGScnRemove((nugscn_s *)scene);
    buf->addr = original;
    Unk_006fcea0(name);
    return 0;
  }
  for (i = 0; i < count - 1; i++) {
    *copies[i] = *scene;
    copies[i]->display = NuDisplaySceneClone(scene->display, buf, end);
    if (copies[i]->display == 0) {
      for (i32 j = 0; j < i; j++)
        FUN_00720900((NUDISPLAY_LIST_VIEW *)copies[j]->display);
      NuGScnRemove((nugscn_s *)scene);
      buf->addr = original;
      Unk_006fcea0(name);
      return 0;
    }
    copies[i]->display->p78 = (Unk78_733170 *)copies[i];
  }
  copies[count - 1] = 0;
  scene->copies = copies;
  return scene;
}

// FUNCTION: LEGOBATMAN 0x007386b0
void *FUN_007386b0(void *unused, Pool00734d00 *pool) { return pool->Alloc(); }

// The post filter set-up: each filter is bump-allocated from the permanent
// buffer (16-byte aligned) and constructed in place.
struct NuSSAOFilter : NuPostFilterGen {
  NuSSAOFilter();
};

// GLOBAL: LEGOBATMAN 0x029f1960
extern u32 NuPostEffectInitialisedFlags;

// GLOBAL: LEGOBATMAN 0x029f4648
extern VirtualStackAllocator g_unk029f4648;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e04
extern NuPostFilterGen *g_filterParams;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e08
extern NuPostFilterGen *g_unk029f3e08;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e0c
extern NuPostFilterGen *g_unk029f3e0c;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e10
extern NuPostFilterGen *g_v6ff600B;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e14
extern NuPostFilterGen *g_unk029f3e14;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e18
extern NuPostFilterGen *g_unk029f3e18;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e1c
extern NuPostFilterGen *g_unk029f3e1c;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e20
extern NuPostFilterGen *g_unk029f3e20;
struct NuPostFilterGen;
// GLOBAL: LEGOBATMAN 0x029f3e24
extern NuPostFilterGen *g_unk029f3e24;
// GLOBAL: LEGOBATMAN 0x029f3e28
extern u32 g_unk029f3e28;
// GLOBAL: LEGOBATMAN 0x029df984
extern u32 g_unk029df984;
// GLOBAL: LEGOBATMAN 0x029f2d98
extern u32 g_unk029f2d98;
// GLOBAL: LEGOBATMAN 0x029f3dfc
extern i32 NuPostEffectsRan;
// GLOBAL: LEGOBATMAN 0x029f3e00
extern u8 NuPostLastFrameEffect;
void Unk_006e4790(i32 unused0, i32 unused1);
i32 Unk_006e47a0(void);
void FUN_006f6f50(u32 a, u32 b);
void InitPostFilterPrograms(u32 *a, i32 b, u32 w, u32 h);

#define PFPTR (*(u32 *)&g_unk029f4648.cursor)
#define PFALIGN (PFPTR = (PFPTR + 15) & ~15u)

// FUNCTION: LEGOBATMAN 0x007386e0
void FUN_007386e0(u32 flags, u32 *time, i32 arg2) {
  u32 w = PS2_REZ_W;
  u32 h = PS2_REZ_H;
  NuPostEffectInitialisedFlags = flags;
  if (flags & 0xc) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x168;
    NuPostFilterGen *r = m ? new (m) NuMainFilter() : 0;
    (*(NuPostFilterGen **)&g_filterParams) = r;
  }
  if (flags & 0x10) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xbc;
    NuPostFilterGen *r = m ? new (m) NuMotionFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e0c) = r;
    g_unk029f3e28 |= 0x20;
  }
  if (flags & 0x40) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0xb0;
    NuPostFilterGen *r = m ? new (m) NuMotionAccumFilter() : 0;
    (*(NuPostFilterGen **)&g_v6ff600B) = r;
  }
  if (flags & 0x80) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x20;
    NuPostFilterGen *r = m ? new (m) NuSpeedBlurFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e14) = r;
  }
  if (flags & 0x200) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x1c;
    NuPostFilterGen *r = m ? new (m) NuProcessColourFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e18) = r;
  }
  if (flags & 0x400) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x218;
    NuPostFilterGen *r = m ? new (m) NuSSAOFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e1c) = r;
  }
  if (flags & 0x100) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x28;
    NuPostFilterGen *r = m ? new (m) NuEdgeAAFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e20) = r;
  }
  if (flags & 0x20) {
    PFALIGN;
    void *m = (void *)PFPTR;
    PFPTR += 0x54;
    NuPostFilterGen *r = m ? new (m) NuDeferredFilter() : 0;
    (*(NuPostFilterGen **)&g_unk029f3e08) = r;
    g_unk029f3e28 |= 0x10;
  }
  PFALIGN;
  void *m = (void *)PFPTR;
  PFPTR += 0x10;
  NuPostFilterGen *r = m ? new (m) Unk897c70Filter() : 0;
  (*(NuPostFilterGen **)&g_unk029f3e24) = r;
  g_unk029df984 = *time;
  Unk_006e4790((i32)time, arg2);
  FUN_006f6f50(w, h);
  if (flags & 0xc) {
    (*(NuPostFilterGen **)&g_filterParams)->initTextureResources(w, h);
  }
  if (flags & 0x10) {
    (*(NuPostFilterGen **)&g_unk029f3e0c)->initTextureResources(w, h);
  }
  if (flags & 0x40) {
    (*(NuPostFilterGen **)&g_v6ff600B)->initTextureResources(w, h);
  }
  if (flags & 0x80) {
    (*(NuPostFilterGen **)&g_unk029f3e14)->initTextureResources(w, h);
  }
  if (flags & 0x200) {
    (*(NuPostFilterGen **)&g_unk029f3e18)->initTextureResources(w, h);
  }
  if (flags & 0x400) {
    (*(NuPostFilterGen **)&g_unk029f3e1c)->initTextureResources(w, h);
  }
  if (flags & 0x100) {
    (*(NuPostFilterGen **)&g_unk029f3e20)->initTextureResources(w, h);
  }
  if (flags & 0x20) {
    (*(NuPostFilterGen **)&g_unk029f3e08)->initTextureResources(w, h);
  }
  (*(NuPostFilterGen **)&g_unk029f3e24)->initTextureResources(w, h);
  Unk_006e47a0();
  u32 now = *time;
  g_unk029f2d98 = now;
  now -= g_unk029df984;
  NuDebugUnk006fced0((f32)now * 9.5367431640625e-07);
  InitPostFilterPrograms(time, arg2, w, h);
  if (flags & 0xc) {
    (*(NuPostFilterGen **)&g_filterParams)->initResources();
  }
  if (flags & 0x10) {
    (*(NuPostFilterGen **)&g_unk029f3e0c)->initResources();
  }
  if (flags & 0x40) {
    (*(NuPostFilterGen **)&g_v6ff600B)->initResources();
  }
  if (flags & 0x80) {
    (*(NuPostFilterGen **)&g_unk029f3e14)->initResources();
  }
  if (flags & 0x200) {
    (*(NuPostFilterGen **)&g_unk029f3e18)->initResources();
  }
  if (flags & 0x400) {
    (*(NuPostFilterGen **)&g_unk029f3e1c)->initResources();
  }
  if (flags & 0x100) {
    (*(NuPostFilterGen **)&g_unk029f3e20)->initResources();
  }
  if (flags & 0x20) {
    (*(NuPostFilterGen **)&g_unk029f3e08)->initResources();
  }
  (*(NuPostFilterGen **)&g_unk029f3e24)->initResources();
  NuPostEffectsRan = 0;
  NuPostLastFrameEffect = 0;
}

Pool00734d00 g_pool029f5580 = {0};

struct Unk738fb0 {
  char pad0[0xc0];
  f32 f0c0;
  f32 f0c4;
  char pad1[8];
  f32 f0d0;
  char pad2[0x240 - 0xd4];
  i32 f240;
  char pad3[0x284 - 0x244];
  i32 e[2];
  char padx[4];
  char pad4[0x2cc - 0x290];
  i32 f2cc;
  Unk738fb0 *FUN_00738fb0();
};

extern NuShadowLightManagerUnk nuspecial_shadow_manager;
// GLOBAL: LEGOBATMAN 0x029f3f2c
extern f32 nuqfnt_space_width;
// GLOBAL: LEGOBATMAN 0x009a6dc8
extern f32 qfnt_len_scale;
// GLOBAL: LEGOBATMAN 0x009a6dcc
extern f32 qfnt_height_scale;
// GLOBAL: LEGOBATMAN 0x009a6dc0
extern f32 qfnt_rezscale_w;
// GLOBAL: LEGOBATMAN 0x009a6dc4
extern f32 qfnt_rezscale_h;
// GLOBAL: LEGOBATMAN 0x029f3f24
extern f32 qfnt_offscale_x;
// GLOBAL: LEGOBATMAN 0x029f3f28
extern f32 qfnt_offscale_y;
// GLOBAL: LEGOBATMAN 0x029f3f34
extern i32 nuqfnt_cs_mode;
// GLOBAL: LEGOBATMAN 0x009a2334
extern i32 g_unk009a2334;

extern i32 NuRndrDoingScreenGrab;
// GLOBAL: LEGOBATMAN 0x029e3a90
extern i32 NuQFntCSModeStack[16];
extern i32 NuQFntCSModeStackIndex;
void NuQFntPushPrintMode(u32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
void NuQFntSetPointSize(VUFNT *fontp, f32 width, f32 height);
void NuQFntSetColour2d(VUFNT *font, u32 colour);
extern "C" int sprintf(char *, const char *, ...);

struct VuFntHead00738b90 {
  u8 pad[0x1c];
  f32 space_width; // 0x1c
  i32 mode;        // 0x20
};

// FUNCTION: LEGOBATMAN 0x00738b90
void OcclusionManager::RenderStats() const {
  if (!initialized || !enabled || NuRndrDoingScreenGrab != 0) {
    return;
  }
  NuQFntPushPrintMode(2);
  // NuQFntPushCoordinateSystem (lives in nuspecial_unk.cpp) with the
  // NuQFNT_CS_SIXTEENTHS case of NuQFntSetCoordinateSystem folded in.
  if (NuQFntCSModeStackIndex < 16) {
    NuQFntCSModeStack[NuQFntCSModeStackIndex++] = nuqfnt_cs_mode;
  }
  nuqfnt_cs_mode = 1;
  qfnt_rezscale_h = qfnt_rezscale_w = 0.0625f;
  qfnt_offscale_y = qfnt_offscale_x = 0.0f;
  qfnt_height_scale = qfnt_len_scale = 16.0f;
  {
    VUFNT *font = system_qfont;
    if (font == NULL) {
      font = system_qfont;
    }
    if (font != NULL) {
      ((VuFntHead00738b90 *)font)->mode = 1;
      nuqfnt_space_width = ((VuFntHead00738b90 *)font)->space_width;
    }
  }
  NuQFntSetScale(system_qfont, 0.7f, 0.7f);
  NuQFntSetPointSize(system_qfont, 0.7f, 0.7f);
  NuQFntMove2d((QFNTFILE *)system_qfont, 112.0f, 112.0f, 0.0f);
  NuQFntSetColour2d(system_qfont, 0x80000000);
  char text[256];
  sprintf(text, "Occluders : %2d, Queries : %2d, Occluded : %2d, Visible : %2d",
          current_set->count, query_count, occluded_count,
          query_count - occluded_count);
  NuQFntPrint2dU(system_qfont, text);
  NuQFntMove2d((QFNTFILE *)system_qfont, 112.0 - qfnt_len_scale,
               112.0 - qfnt_height_scale, 0.0f);
  NuQFntSetColour2d(system_qfont, 0xff00ffff);
  NuQFntPrint2dU(system_qfont, text);
  if (NuQFntCSModeStackIndex > 0) {
    NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
  }
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
  if (g_unk009a2334 != 0) {
    current_set->RenderOccluders(false);
  }
}

// FUNCTION: LEGOBATMAN 0x00738dc0
void FUN_00738dc0() { g_OcclusionManager.RenderStats(); }

// FUNCTION: LEGOBATMAN 0x00738dd0
void FUN_00738dd0(Unk736ba0 *self, void *camera_ptr, f32 *splits, i32 count) {
  self->FUN_00736ba0(camera_ptr, splits, count);
}

// FUNCTION: LEGOBATMAN 0x00738df0
void FUN_00738df0() {
  for (int i = 0; i != 20; i++) {
    DynLight738df0 *l = &((DynLight738df0 *)g_dynamicLights)[i];
    if (g_dynamicLightUsed[i] && l->f4 && l->f12e4 == 0) {
      if (l->f0 == 0) {
        nuspecial_shadow_manager.first = l;
      } else {
        nuspecial_shadow_manager.items[nuspecial_shadow_manager.count] = l;
        nuspecial_shadow_manager.count++;
      }
      l->f12e4 = 1;
      ((Frustum00736e20 *)l)->FUN_00737020();
    }
  }
}

struct __declspec(align(16)) ClipV4 {
  f32 x, y, z, w;
  void SumTo(ClipV4 *r, const ClipV4 *o) const {
    r->x = x + o->x;
    r->y = y + o->y;
    r->z = z + o->z;
  }
  void Set(f32 v) {
    x = v;
    y = v;
    z = v;
    w = v;
  }
  ClipV4 &operator=(const ClipV4 &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};
struct ClipV3 {
  f32 x, y, z;
};
struct ClipBox00738e60 {
  ClipV4 mn;
  ClipV4 mx;
};

// Local copies of the vec4 min/max statics of unk_007040c0.cpp (register
// convention only reproduces with a same-TU definition).
__declspec(noinline) static ClipV4 *ClipVec4Min(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w < b->w ? a->w : b->w;
  r.z = a->z < b->z ? a->z : b->z;
  r.y = a->y < b->y ? a->y : b->y;
  r.x = a->x < b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}
__declspec(noinline) static ClipV4 *ClipVec4Max(ClipV4 *out, const ClipV4 *a,
                                                const ClipV4 *b) {
  struct {
    f32 x, y, z, w;
  } r;
  r.w = a->w > b->w ? a->w : b->w;
  r.z = a->z > b->z ? a->z : b->z;
  r.y = a->y > b->y ? a->y : b->y;
  r.x = a->x > b->x ? a->x : b->x;
  out->x = r.x;
  out->y = r.y;
  out->z = r.z;
  out->w = r.w;
  return out;
}

struct ClipLight738e60 {
  i32 type;
  char pad04[0x2e0 - 4];
  ClipBox00738e60 boxes[1]; // stride 0x2d0
  char pad300[0x1260 - 0x300];
  i32 count;
  int FUN_00738e60(ClipV4 *a, ClipV4 *b);
  int FUN_00735180(ClipV4 *a, ClipV4 *b);
  int FUN_00736250(ClipV4 *a, ClipV4 *b);
};

extern "C" void NuMtxSetOrthoD3D(void *m, f32 a, f32 b, f32 c, f32 d, f32 e,
                                 f32 f);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
// GLOBAL: LEGOBATMAN 0x009a2338
extern f32 g_unk009a2338;
// GLOBAL: LEGOBATMAN 0x009a233c
extern f32 g_unk009a233c;

void NuVec4MtxTransform(nuvec4_s *out, const nuvec_s *v, const numtx_s *m);
void NuVec4MtxTransformH(nuvec4_s *out, const nuvec4_s *v, const numtx_s *m);
void FUN_00688a70(NUMTX *mtx, f32 w, f32 h, f32 n, f32 f);
int FUN_00716930(nuvec_s *pts, int count, numtx_s *m);
// GLOBAL: LEGOBATMAN 0x009a2340
extern f32 g_unk009a2340;

static inline f32 ClipLenSq(const NUVEC *a) {
  return (a->x * a->x) + (a->y * a->y) + (a->z * a->z);
}
static inline f32 ClipFabs(f32 v) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&v & 0x7fffffff;
  return rv;
}

struct ClipShadowItem { // stride 0x2d0
  NUMTX view;
  NUMTX proj;     // 0x40
  NUMTX viewproj; // 0x80
  f32 fc0;
  f32 fc4;
  char padc8[0x160 - 0xc8];
  ClipV4 mn; // 0x160
  ClipV4 mx; // 0x170
  char pad180[0x2d0 - 0x180];
};
struct ClipSpotLight { // ClipLight738e60 of type 1
  i32 type;
  char pad04[0xc];
  NUVEC pos; // 0x10
  char pad1c[0x34 - 0x1c];
  f32 range; // 0x34
  char pad38[0x180 - 0x38];
  ClipShadowItem items[6]; // 0x180
  i32 count;               // 0x1260
};

// Finds or makes the shadow frustum of a point light that covers the box a-b;
// returns the bit of the frustum used, 0 when there is none.
// FUNCTION: LEGOBATMAN 0x00735180
int ClipLight738e60::FUN_00735180(ClipV4 *a, ClipV4 *b) {
  ClipSpotLight *light = (ClipSpotLight *)this;
  ClipV4 corner[8];
  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  f32 range_sq = light->range * light->range;
  i32 i;
  bool in_range = false;
  for (i = 0; i != 8; i++) {
    ClipV4 d;
    NuVecSubInline((f32 *)((NUVEC *)&d), (f32 *)((NUVEC *)&corner[i]),
                   (f32 *)(&light->pos));
    f32 dist_sq = ClipLenSq((NUVEC *)&d);
    if (dist_sq < range_sq) {
      in_range = true;
      break;
    }
  }
  if (!in_range) {
    return 0;
  }

  {
    ClipV4 sum;
    ((NUVEC *)&sum)->x = ((NUVEC *)a)->x + ((NUVEC *)b)->x;
    ((NUVEC *)&sum)->y = ((NUVEC *)a)->y + ((NUVEC *)b)->y;
    ((NUVEC *)&sum)->z = ((NUVEC *)a)->z + ((NUVEC *)b)->z;
    ClipV4 centre;
    ((NUVEC *)&centre)->x = ((NUVEC *)&sum)->x * 0.5;
    ((NUVEC *)&centre)->y = ((NUVEC *)&sum)->y * 0.5;
    ((NUVEC *)&centre)->z = ((NUVEC *)&sum)->z * 0.5;
    ClipV4 dir;
    dir.x = centre.x - light->pos.x;
    dir.y = centre.y - light->pos.y;
    dir.z = centre.z - light->pos.z;
    NuVecNorm((nuvec_s *)&dir, (nuvec_s *)&dir);
    dir.w = 1.0f;
    f32 step = light->range / 3.0;
    dir.x = step * dir.x;
    dir.y = step * dir.y;
    dir.z = step * dir.z;
    NUVEC pts[8];
    for (i = 0; i != 8; i++) {
      pts[i] = *(NUVEC *)&corner[i];
    }
    if (FUN_00716930((nuvec_s *)pts, 8, NULL)) {
      bool visible = false;
      for (i = 0; i != 3; i++) {
        for (i32 k = 0; k != 8; k++) {
          pts[k].x += dir.x;
          pts[k].y += dir.y;
          pts[k].z += dir.z;
        }
        if (!FUN_00716930((nuvec_s *)pts, 8, NULL)) {
          visible = true;
          break;
        }
      }
      if (!visible) {
        return 0;
      }
    }
  }

  f32 fov = g_unk009a2340;
  f32 half = fov * 0.5;
  f32 tangent = NuSinApprox((i32)(half * 182.04444885253906)) /
                NuSinApprox(0x4000 - (i32)(half * -182.04444885253906));
  i32 best = -1;
  NUMTX best_view;
  NUMTX best_proj;
  NUMTX best_viewproj;
  for (i = 0; i != light->count; i++) {
    ClipShadowItem *it = &light->items[i];
    ClipV4 t0;
    ClipV4 t1;
    ClipV4 sum;
    ClipVec4Max(&t1, &it->mx, b)->SumTo(&sum, ClipVec4Min(&t0, &it->mn, a));
    ClipV4 at;
    at.x = sum.x * 0.5;
    at.y = sum.y * 0.5;
    at.z = sum.z * 0.5;
    NUVEC up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    NUMTX view;
    NuMtxLookAtD3D((numtx_s *)&view, (nuvec_s *)&light->pos, (nuvec_s *)&at,
                   (nuvec_s *)&up);
    NUMTX proj;
    FUN_006889b0(&proj, fov, 1.0f, 1.0f, 100.0f);
    NUMTX viewproj;
    NuMtxMulH(&viewproj, &view, &proj);
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransformH((nuvec4_s *)&p, (const nuvec4_s *)&corner[k],
                          &viewproj);
      if (p.w < 0.0f) {
        mx.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    if (mx.w <= 0.0f) {
      continue;
    }
    if (mn.w <= 0.0f) {
      return 0;
    }
    if (mx.x > 1.0f || mx.y > 1.0f || mn.x < -1.0f || mn.y < -1.0f) {
      continue;
    }
    ClipV4 mn2;
    ClipV4 mx2;
    mn2.Set(3.4028234663852886e+38f);
    mx2.Set(-3.4028234663852886e+38f);
    ClipV4 corner2[8];
    corner2[0].x = it->mn.x;
    corner2[0].y = it->mn.y;
    corner2[0].z = it->mn.z;
    corner2[0].w = 1.0f;
    corner2[1].x = it->mn.x;
    corner2[1].y = it->mx.y;
    corner2[1].z = it->mn.z;
    corner2[1].w = 1.0f;
    corner2[2].x = it->mx.x;
    corner2[2].y = it->mx.y;
    corner2[2].z = it->mn.z;
    corner2[2].w = 1.0f;
    corner2[3].x = it->mx.x;
    corner2[3].y = it->mn.y;
    corner2[3].z = it->mn.z;
    corner2[3].w = 1.0f;
    corner2[4].x = it->mn.x;
    corner2[4].y = it->mn.y;
    corner2[4].z = it->mx.z;
    corner2[4].w = 1.0f;
    corner2[5].x = it->mn.x;
    corner2[5].y = it->mx.y;
    corner2[5].z = it->mx.z;
    corner2[5].w = 1.0f;
    corner2[6].x = it->mx.x;
    corner2[6].y = it->mx.y;
    corner2[6].z = it->mx.z;
    corner2[6].w = 1.0f;
    corner2[7].x = it->mx.x;
    corner2[7].y = it->mn.y;
    corner2[7].z = it->mx.z;
    corner2[7].w = 1.0f;
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransformH((nuvec4_s *)&p, (const nuvec4_s *)&corner2[k],
                          &viewproj);
      if (p.w < 0.0f) {
        mn2.w = -1.0f;
        break;
      }
      p.x /= p.w;
      p.y /= p.w;
      p.z /= p.w;
      ClipV4 lo;
      mn2 = *ClipVec4Min(&lo, &mn2, &p);
      ClipV4 hi;
      mx2 = *ClipVec4Max(&hi, &mx2, &p);
    }
    if (mn2.w <= 0.0f) {
      continue;
    }
    if (mx2.x > 1.0f || mx2.y > 1.0f || mn2.x < -1.0f || mn2.y < -1.0f) {
      continue;
    }
    f32 mw = MAX(MAX(mx2.x, mx.x), MAX(ClipFabs(mn2.x), ClipFabs(mn.x)));
    f32 mh = MAX(MAX(mx2.y, mx.y), MAX(ClipFabs(mn2.y), ClipFabs(mn.y)));
    f32 w = mw * tangent;
    f32 h = mh * tangent;
    f32 zn = MAX(0.05f, MIN(mn2.w, mn.w));
    w *= zn;
    h *= zn;
    f32 zf = MAX(mx2.w, mx.w);
    FUN_00688a70(&proj, w * 2.0, h * 2.0, zn, zf);
    if (best >= 0) {
      f32 size = 1.0f / MIN(proj.m00, proj.m11);
      f32 best_size = 1.0f / MIN(best_proj.m00, best_proj.m11);
      if (!(size < best_size)) {
        continue;
      }
    }
    best = i;
    best_view = view;
    best_proj = proj;
    NuMtxMulH(&best_viewproj, &best_view, &best_proj);
  }

  if (best == -1) {
    best = light->count++;
    if (light->count >= 6) {
      light->count--;
      return 0;
    }
    {
      ClipV4 sum;
      sum.x = a->x + b->x;
      sum.y = a->y + b->y;
      sum.z = a->z + b->z;
      ClipV4 at;
      at.x = sum.x * 0.5;
      at.y = sum.y * 0.5;
      at.z = sum.z * 0.5;
      NUVEC up;
      up.x = 0.0f;
      up.y = 1.0f;
      up.z = 0.0f;
      NuMtxLookAtD3D((numtx_s *)&light->items[best].view,
                     (nuvec_s *)&light->pos, (nuvec_s *)&at, (nuvec_s *)&up);
    }
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k != 8; k++) {
      ClipV4 p;
      NuVec4MtxTransform((nuvec4_s *)&p, (NUVEC *)&corner[k],
                         &light->items[best].view);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &p);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &p);
    }
    f32 zn = MAX(0.05f, mn.z);
    f32 w = mx.x - mn.x;
    f32 h = mx.y - mn.y;
    f32 ratio = MAX(w, h) * 0.5 / zn;
    if (ratio > tangent) {
      light->count--;
      return 0;
    }
    FUN_00688a70(&light->items[best].proj, w, h, zn, light->range);
    NuMtxMulH(&light->items[best].viewproj, &light->items[best].view,
              &light->items[best].proj);
    *(u32 **)NuDisplayListStreamCursor =
        (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
    VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
    ((Unk72b080 *)&light->items[best])
        ->Init((u32 *)NuDisplayListStreamCursor, end.addr);
    light->items[best].fc0 = g_unk009a2338;
    light->items[best].fc4 = g_unk009a233c;
  } else {
    ClipShadowItem *it = &light->items[best];
    it->view = best_view;
    it->proj = best_proj;
    it->viewproj = best_viewproj;
  }
  ClipShadowItem *it = &light->items[best];
  {
    ClipV4 lo;
    it->mn = *ClipVec4Min(&lo, &it->mn, a);
  }
  {
    ClipV4 hi;
    it->mx = *ClipVec4Max(&hi, &it->mx, b);
  }
  return 1 << best;
}

// FUNCTION: LEGOBATMAN 0x00736250
int ClipLight738e60::FUN_00736250(ClipV4 *a, ClipV4 *b) {
  ClipV4 corner[8];
  NUMTX view;
  NUMTX proj;
  i32 best = -1;
  bool refit = false;

  corner[0].x = a->x;
  corner[0].y = a->y;
  corner[0].z = a->z;
  corner[0].w = 1.0f;
  corner[1].x = a->x;
  corner[1].y = b->y;
  corner[1].z = a->z;
  corner[1].w = 1.0f;
  corner[2].x = b->x;
  corner[2].y = b->y;
  corner[2].z = a->z;
  corner[2].w = 1.0f;
  corner[3].x = b->x;
  corner[3].y = a->y;
  corner[3].z = a->z;
  corner[3].w = 1.0f;
  corner[4].x = a->x;
  corner[4].y = a->y;
  corner[4].z = b->z;
  corner[4].w = 1.0f;
  corner[5].x = a->x;
  corner[5].y = b->y;
  corner[5].z = b->z;
  corner[5].w = 1.0f;
  corner[6].x = b->x;
  corner[6].y = b->y;
  corner[6].z = b->z;
  corner[6].w = 1.0f;
  corner[7].x = b->x;
  corner[7].y = a->y;
  corner[7].z = b->z;
  corner[7].w = 1.0f;

  for (i32 i = 0; i != count; i++) {
    char *it = (char *)this + 0x180 + i * 0x2d0;
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    f32 sx = 1.0f / *(f32 *)(it + 0x40);
    f32 sy = 1.0f / *(f32 *)(it + 0x54);
    if (mn.x >= -sx && mn.y >= -sy && mx.x <= sx && mx.y <= sy) {
      best = i;
      refit = false;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      NuMtxSetOrthoD3D(it + 0x40, -sx, sx, -sy, sy, z0, z1);
      break;
    }
    f32 w = MAX(mx.x, sx) - MIN(mn.x, -sx);
    f32 h = MAX(mx.y, sy) - MIN(mn.y, -sy);
    if (MAX(w, h) < 10.0f) {
      if (best >= 0) {
        f32 current = 2.0 / MIN(proj.m00, proj.m11);
        if (!(MAX(w, h) < current)) {
          continue;
        }
      }
      best = i;
      refit = true;
      f32 zn = -*(f32 *)(it + 0x78) / *(f32 *)(it + 0x68);
      f32 zf = zn + 1.0f / *(f32 *)(it + 0x68);
      f32 z0 = MIN(zn, mn.z);
      f32 z1 = MAX(zf, mx.z);
      view = *(NUMTX *)it;
      view.m30 -=
          (MAX(mx.x - sx, 0.0f) + (mn.x + sx < 0.0f ? sx + mn.x : 0.0f)) * 0.5;
      view.m31 -= (MAX(mx.y - sy, 0.0f) + MIN(mn.y + sy, 0.0f)) * 0.5;
      NuMtxSetOrthoD3D(&proj, -w * 0.5, w * 0.5, -h * 0.5, h * 0.5, z0, z1);
    }
  }

  if (best == -1) {
    best = count;
    count = best + 1;
    if (count >= 6) {
      count--;
      return 0;
    }
    char *it = (char *)this + 0x180 + best * 0x2d0;
    {
      ClipV4 sum;
      sum.x = a->x + b->x;
      sum.y = a->y + b->y;
      sum.z = a->z + b->z;
      ClipV4 c;
      c.x = sum.x * 0.5;
      c.y = sum.y * 0.5;
      c.z = sum.z * 0.5;
      f32 *dir = (f32 *)((char *)this + 0x20);
      ClipV4 back;
      back.x = dir[0] * 100.0;
      back.y = dir[1] * 100.0;
      back.z = dir[2] * 100.0;
      ClipV4 eye;
      eye.x = c.x - back.x;
      eye.y = c.y - back.y;
      eye.z = c.z - back.z;
      ClipV4 up;
      up.x = 0.0f;
      up.y = 1.0f;
      up.z = 0.0f;
      NuMtxLookAtD3D((numtx_s *)it, (nuvec_s *)&eye, (nuvec_s *)&c,
                     (nuvec_s *)&up);
    }
    ClipV4 mn;
    ClipV4 mx;
    mn.Set(3.4028234663852886e+38f);
    mx.Set(-3.4028234663852886e+38f);
    for (i32 k = 0; k < 8; k++) {
      ClipV4 v;
      NuVecMtxTransform((nuvec_s *)&v, (nuvec_s *)&corner[k], (numtx_s *)it);
      ClipV4 lo;
      mn = *ClipVec4Min(&lo, &mn, &v);
      ClipV4 hi;
      mx = *ClipVec4Max(&hi, &mx, &v);
    }
    mx.z += 20.0;
    NuMtxSetOrthoD3D(it + 0x40, mn.x, mx.x, mn.y, mx.y, mn.z, mx.z);
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)it, (numtx_s *)(it + 0x40));
    *(u32 **)NuDisplayListStreamCursor =
        (u32 *)(((u32) * (u32 **)NuDisplayListStreamCursor + 15) & ~15);
    VARIPTR end = *(VARIPTR *)&g_unk029ee87c;
    ((Unk72b080 *)it)->Init((u32 *)NuDisplayListStreamCursor, end.addr);
    *(f32 *)(it + 0xc0) = g_unk009a2338;
    *(f32 *)(it + 0xc4) = g_unk009a233c;
  } else if (refit) {
    char *it = (char *)this + 0x180 + best * 0x2d0;
    *(NUMTX *)it = view;
    *(NUMTX *)(it + 0x40) = proj;
    NuMtxMulH((numtx_s *)(it + 0x80), (numtx_s *)&view, (numtx_s *)&proj);
  }
  char *it = (char *)this + 0x180 + best * 0x2d0;
  {
    ClipV4 lo;
    *(ClipV4 *)(it + 0x160) = *ClipVec4Min(&lo, (ClipV4 *)(it + 0x160), a);
  }
  {
    ClipV4 hi;
    *(ClipV4 *)(it + 0x170) = *ClipVec4Max(&hi, (ClipV4 *)(it + 0x170), b);
  }
  return 1 << best;
}

// FUNCTION: LEGOBATMAN 0x00738e60
int ClipLight738e60::FUN_00738e60(ClipV4 *a, ClipV4 *b) {
  i32 i = 0;
  if (g_PCSettings.shadows_enabled == 0 || g_PCSettings.f45c != 2) {
    return 0;
  }
  ClipV4 mn;
  i = 0;

  ClipV4 mx;
  ClipVec4Min(&mn, a, b);
  ClipVec4Max(&mx, a, b);
  if (type == 1) {
    return FUN_00735180(&mn, &mx);
  }
  if (type == 0 && nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    return FUN_00736250(&mn, &mx);
  }
  i32 mask = 0;
  if (count != 0) {
    char *box = (char *)this + 0x2e8;
    do {
      if (((PCFrustumClipSet *)this)->TestBox((NUVEC *)&mn, (NUVEC *)&mx, i)) {
        ClipV4 t0;
        ClipV4 t1;
        ClipBox00738e60 *bx = (ClipBox00738e60 *)(box - 8);
        mask |= 1 << i;
        ClipV4 *r0 = ClipVec4Min(&t0, &bx->mn, &mn);
        bx->mn.x = r0->x;
        bx->mn.y = r0->y;
        bx->mn.z = r0->z;
        bx->mn.w = r0->w;
        ClipV4 *r1 = ClipVec4Max(&t1, &bx->mx, &mx);
        bx->mx.x = r1->x;
        bx->mx.y = r1->y;
        bx->mx.z = r1->z;
        bx->mx.w = r1->w;
      }
      i++;
      box += 0x2d0;
    } while (i != count);
  }
  return mask;
}

// FUNCTION: LEGOBATMAN 0x00738fb0
Unk738fb0 *Unk738fb0::FUN_00738fb0() {
  f0c0 = 0.01f;
  f2cc = 0;
  f240 = 0;
  f0c4 = 0.0f;
  f0d0 = 1.0f;
  i32 *p = e;
  for (int i = 2; i != 0; i--) {
    *(void **)(p + 2) = g_pool029f5580.Alloc();
    *p = 0;
    p++;
  }
  return this;
}

struct Item739020 {
  numtx_s m0;
  numtx_s proj;
  char pad80[0x2d0 - 0x80];
};

struct Unk739020Light {
  i32 type;
  u8 b4;
  u8 b5;
  u8 b6;
  u8 pad7[9];
  nuvec_s pos;
  u32 pad1c;
  nuvec_s dir;
  u32 pad2c;
  f32 f30, f34, f38, f3c, f40;
  i32 i44;
  nuvec_s colour;
  f32 f54, f58, f5c;
  numtx_s m60;
  char pad_a0[0x180 - 0xa0];
  Item739020 items[6];
  i32 count;
};

struct Vec4_739020 {
  f32 x, y, z, w;
};

struct Unk739020Out {
  i32 type;
  u8 b4, b5, pad6[2];
  nuvec_s pos;
  nuvec_s dir;
  Vec4_739020 tpos;
  nuvec_s tdir;
  u32 pad3c;
  f32 f40, f44, f48, f4c, f50;
  i32 i54;
  numtx_s inv;
  u8 b98;
  u8 pad99[3];
  nuvec_s colour;
  f32 fa8, fac, fb0;
  Vec4_739020 v_b4;
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm;
  i32 count;
  i32 *arr;
  char padx[0x23c - 0x12c];
};

struct Src007396f0;
extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxGetPerspectiveD3D(numtx_s *m, f32 *fovy, f32 *aspect, f32 *zn,
                            f32 *zf);

#define SetCorner739020(v, x_, y_, z_)                                         \
  do {                                                                         \
    (v)->x = (x_);                                                             \
    (v)->y = (y_);                                                             \
    (v)->z = (z_);                                                             \
  } while (0)

#ifdef LB1_GOG
// Only the GOG build compiles this block: prototype changes must reach it too.
// 1 when no corner is inside the view on any axis.
static __forceinline i32 ClipCorners739020(nuvec_s *pts, i32 count,
                                           numtx_s *m) {
  for (i32 i = 0; i != count; i++) {
    Vec4_739020 p;
    NuVec4MtxTransform((nuvec4_s *)&p, (NUVEC *)&pts[i], (NUMTX *)m);
    if (ClipFabs(p.x / p.w) <= 1.0f || ClipFabs(p.y / p.w) <= 1.0f ||
        p.z >= 0.0f || p.z / p.w <= 1.0) {
      return 0;
    }
  }
  return 1;
}
#endif

struct Src007396f0 {
  char pad0[0x180];
  char items[1];
  char pad1[0x1260 - 0x181];
  int count;
};

struct Dst007396f0 {
  char pad0[0x124];
  int count;
  void **arr;
};

struct Src007395c0 {
  char pad0[6];
  char f6;
  char pad7[0x10 - 7];
  int f10, f14, f18;
  char pad1c[4];
  int f20, f24, f28;
  char pad2c[0x180 - 0x2c];
  char items[1];
  char pad181[0x1260 - 0x181];
  int count;
};

struct Dst007395c0 {
  int f0;
  char f4;
  char f5;
  char pad6[2];
  int f8, fc, f10, f14, f18, f1c;
  char pad20[0x124 - 0x20];
  int f124;
  int *f128;
  char pad12c[0x23c - 0x12c];
};

// FUNCTION: LEGOBATMAN 0x00739020
void FUN_00739020(Unk739020Light *l, char **cursor, i32 arg, void **arr,
                  i32 *out) {
  *out = 0;
#ifndef LB1_GOG // GOG's does not clip the light's sphere
  f32 radius = l->f34;
  if (NuCameraClipTestSphere(&l->pos, radius, &numtx_identity)) {
    return;
  }
#endif
  if (l->b5 != 0) {
    Unk739020Out *d = (Unk739020Out *)(((u32)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->type = 1;
    d->b4 = 1;
    d->b5 = 0;
    d->pos = l->pos;
    NuVecMtxTransform((nuvec_s *)&d->tpos, &l->pos, &l->m60);
    d->f40 = l->f30;
    d->f44 = l->f34;
    d->colour = l->colour;
    d->fa8 = l->f54;
    d->fac = l->f58;
    d->fb0 = l->f5c;
    d->v_b4 = d->tpos;
    d->v_b4.w = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->colour.x;
    d->fc8 = d->colour.y;
    d->fcc = d->colour.z;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
  }
  u8 shadow = l->b6;
  if (g_PCSettings.shadows_enabled == 0 || g_PCSettings.f45c != 2) {
    shadow = 0;
  }
  if (shadow != 0) {
#ifdef LB1_GOG
    numtx_s viewproj;
    NuMtxMulH(&viewproj, &l->m60, (numtx_s *)l->pad_a0);
#endif
    for (i32 i = 0; i != l->count; i++) {
      Item739020 *item = &l->items[i];
      numtx_s invm;
      f32 fovy, aspect, zn, zf;
      NuMtxInv(&invm, &item->m0);
      NuMtxGetPerspectiveD3D(&item->proj, &fovy, &aspect, &zn, &zf);
      i32 ang = (i32)((f32)(fovy * 0.5) * (f64)182.04445f);
      f32 h = (f32)((NuSinApprox(ang) * zn) / NuSinApprox(ang + 0x4000));
      f32 w = h * aspect;
      f32 r = zf / zn;
      nuvec_s pts[8];
      SetCorner739020(&pts[0], -w, -h, zn);
      SetCorner739020(&pts[1], -w, h, zn);
      SetCorner739020(&pts[2], w, h, zn);
      SetCorner739020(&pts[3], w, -h, zn);
      SetCorner739020(&pts[4], -w * r, -h * r, zn * r);
      SetCorner739020(&pts[5], -w * r, h * r, zn * r);
      SetCorner739020(&pts[6], w * r, h * r, zn * r);
      SetCorner739020(&pts[7], w * r, -h * r, zn * r);
#ifdef LB1_GOG // GOG's clips the corners here
      numtx_s clip;
      NuMtxMulH(&clip, &invm, &viewproj);
      if (ClipCorners739020(pts, 8, &clip)) {
        continue;
      }
#else
      if (FUN_00716930(pts, 8, &invm)) {
        continue;
      }
#endif
      Unk739020Out *d = (Unk739020Out *)new (cursor) u8[0x23c];
      arr[*out] = d;
      *out += 1;
      d->type = 2;
      d->b4 = 0;
      d->b5 = 1;
      d->pos = l->pos;
      d->dir.x = *(f32 *)((u8 *)item + 0x00);
      d->dir.y = *(f32 *)((u8 *)item + 0x10);
      d->dir.z = *(f32 *)((u8 *)item + 0x20);
      NuVecMtxTransform((nuvec_s *)&d->tpos, &l->pos, &l->m60);
      NuVecMtxRotate(&d->tdir, &d->dir, &l->m60);
      d->f40 = l->f30;
      d->f44 = l->f34;
      d->colour = l->colour;
      d->fa8 = l->f54;
      d->fac = l->f58;
      d->fb0 = l->f5c;
      d->f48 = fovy;
      d->f50 = aspect;
      d->f4c = zn;
      d->i54 = -1;
      d->inv = invm;
      d->v_b4 = d->tpos;
      d->b98 = 1;
      d->v_b4.w = 1.0f / (d->f44 - d->f40);
      d->fc4 = d->colour.x;
      d->fc8 = d->colour.y;
      d->fcc = d->colour.z;
      d->fd0 = d->f40;
      d->fd4 = d->fb0;
      d->fd8 = d->fa8;
      d->fdc = d->fac;
      d->fe0 = 0.0f;
      NuMtxInv(&d->sm, &l->m60);
      NuMtxMulH(&d->sm, &d->sm, &item->m0);
      NuMtxMulH(&d->sm, &d->sm, &item->proj);
      NuMtxTranspose(&d->sm, &d->sm);
      d->count = 1;
      d->arr = (i32 *)new (cursor) u32[d->count];
      *d->arr = (i32)FUN_00737320((Src00737320 *)l, (Item00737320 *)item,
                                  cursor, arg);
      FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)l, i);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007395c0
static void FUN_007395c0(Src007395c0 *src, char **cursor, int arg, void **arr,
                         int *out) {
  *out = 0;
  if (src->f6 == 0) {
    return;
  }
  for (int i = 0; i != src->count; i++) {
    char *item = src->items + i * 0x2d0;
    Dst007395c0 *d = (Dst007395c0 *)(((unsigned)*cursor + 0xf) & ~0xf);
    *cursor = (char *)d + 0x23c;
    arr[*out] = d;
    *out += 1;
    d->f5 = 1;
    d->f0 = 0;
    d->f4 = 0;
    d->f8 = src->f10;
    d->fc = src->f14;
    d->f10 = src->f18;
    d->f14 = src->f20;
    d->f18 = src->f24;
    d->f1c = src->f28;
    d->f124 = 1;
    d->f128 = (int *)new (cursor) u32[d->f124];
    *d->f128 = (int)FUN_00737320((Src00737320 *)src, (Item00737320 *)item,
                                 cursor, arg);
    FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)src, i);
  }
}

inline void *operator new[](size_t sz, VARIPTR *cur) {
  cur->addr = (cur->addr + 15) & ~15;
  void *p = cur->void_ptr;
  cur->addr += sz;
  return p;
}

struct Obj007396d0 {
  char pad0[0x128];
  ShadowSet00737410 **sets; // 0x128
};

// FUNCTION: LEGOBATMAN 0x007396d0
void FUN_007396d0(Obj007396d0 *obj, i32 index) {
  FUN_00737410(obj->sets[index]);
}

// FUNCTION: LEGOBATMAN 0x007396f0
static void FUN_007396f0(Dst007396f0 *self, Src007396f0 *src, char **cursor,
                         int arg) {
  self->count = src->count;
  self->arr = new ((VARIPTR *)cursor) void *[self->count];
  for (int i = 0; i < self->count; i++) {
    void *p =
        FUN_00737320((Src00737320 *)src,
                     (Item00737320 *)(src->items + i * 0x2d0), cursor, arg);
    self->arr[i] = p;
  }
}

struct M16_00739780 {
  f32 m[16];
};
struct Set00739780 {
  char pad00[0x124];
  i32 count;
  i32 *sets;
};
struct Pass00739780 {
  char pad00[0x20];
  void *depth[2];
  void *color[2];
  void FUN_00739780(Set00739780 *set);
};
struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b109d0
extern NuTexMat16 g_unk00b109d0;
// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
void NuShaderManagerBindShader(struct ShaderPair *s);
void FUN_006f4a80(struct Unk006f4a80Tex *color, struct Unk006f4a80Tex *depth,
                  u32 level);
void FUN_006ea560(char flag);
void NuMovieGrabClear(u32 flags, u32 color, f32 z);

// FUNCTION: LEGOBATMAN 0x00739780
void Pass00739780::FUN_00739780(Set00739780 *set) {
  M16_00739780 saved_a = (*(M16_00739780 *)&g_unk00b109d0);
  M16_00739780 saved_b = (*(M16_00739780 *)&g_unk029965b0);
  Set00739780 *set_local = set;
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  NuShaderManagerBindShader(0);
  for (i32 i = 0; i < set_local->count; i++) {
    FUN_006f4a80((struct Unk006f4a80Tex *)color[i],
                 (struct Unk006f4a80Tex *)depth[i], 0);
    if (g_d3dCoreGrab.f750 == 0) {
      FUN_006ea560(1);
    }
    NuMovieGrabClear(0x300, 0xffffffff, 1.0f);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0x17, 4);
    FUN_00737410((ShadowSet00737410 *)set_local->sets[i]);
    if (g_d3dCoreGrab.f750 == 0) {
      FUN_006ea560(0);
    }
  }
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7280((numtx_s *)&saved_a, (numtx_s *)&saved_b);
}

// FUNCTION: LEGOBATMAN 0x007398c0
void *FUN_007398c0(Hdr00737650 *block, int tag) {
  int fixed = 0;
  void *r = block;
  if (tag == 0) {
    return 0;
  }
  if ((*(u32 *)((char *)block + 4) & 0xffffff00) == 0x414e4900) {
    fixed = 1;
    r = NuPtrBlockFix(block);
  }
  block = (Hdr00737650 *)r;
  if (fixed == 0) {
    r = FUN_00737650(tag, &block);
  }
  return r;
}

// GLOBAL: LEGOBATMAN 0x029e6514
extern int nuspecial_nshadowlights;
extern struct nulight_s *nuspecial_shadowlights[4];
struct QFntViewUnk;
f32 NuQFntPrintLenW(vufnt_s *font_, u16 *str);
u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode);
// GLOBAL: LEGOBATMAN 0x029ee850
extern int nuspecial_shadowLightClipOverrides[4];
// GLOBAL: LEGOBATMAN 0x029f1964
extern int nuspecial_shadowLightHaveClipOverrides;

// FUNCTION: LEGOBATMAN 0x00739910
extern "C" i32 _NuSpecialClipTestShadowLights(ClipV3 *minimum, ClipV3 *maximum,
                                              i32 force) {
  i32 any = 0;
  if (force) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  if (nuspecial_shadowLightHaveClipOverrides) {
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      if (nuspecial_shadowLightClipOverrides[light] > 0) {
        any = 1;
        break;
      }
    }
  } else {
    ClipV4 min_copy;
    ClipV4 max_copy;
    for (i32 light = 0; light != nuspecial_nshadowlights; ++light) {
      ClipLight738e60 *clip = (ClipLight738e60 *)nuspecial_shadowlights[light];
      *(ClipV3 *)&min_copy = *minimum;
      *(ClipV3 *)&max_copy = *maximum;
      ClipV4 min_box;
      ClipV4 max_box;
      max_box.x = max_copy.x;
      max_box.y = max_copy.y;
      max_box.z = max_copy.z;
      max_box.w = max_copy.w;
      min_box.x = min_copy.x;
      min_box.y = min_copy.y;
      min_box.z = min_copy.z;
      min_box.w = min_copy.w;
      i32 result = clip->FUN_00738e60(&min_box, &max_box);
      nuspecial_shadowLightClipOverrides[light] = result;
      if (result > 0) {
        any = 1;
      }
    }
    nuspecial_shadowLightHaveClipOverrides = 1;
  }
  return any;
}

// GLOBAL: LEGOBATMAN 0x009a6dd0
extern f32 qfnt_justify_squash;
// GLOBAL: LEGOBATMAN 0x009a6dd4
extern f32 qfnt_justify_stretch;

#define SetICGap739a50(font, ic_gap_)                                          \
  {                                                                            \
    VUFNT *font_v = (font);                                                    \
    f32 ic_gap_v = (ic_gap_);                                                  \
    if (font_v == NULL) {                                                      \
      font_v = system_qfont;                                                   \
    }                                                                          \
    if (font_v != NULL) {                                                      \
      font_v->ic_gap = ic_gap_v;                                               \
    }                                                                          \
  }

#define SetSpaceWidth739a50(font, width) (nuqfnt_space_width = (width))

#define PrintLen739a50(font, text) (NuQFntPrintLenW((vufnt_s *)(font), (text)))

#define SetScale739a50(stream, font, x_scale_, y_scale_)                       \
  do {                                                                         \
    VUFNT *vufnt = (font);                                                     \
    *vufnt->x_scale = (x_scale_);                                              \
    if (NuQFntMode & 4) {                                                      \
      *vufnt->y_scale = (y_scale_);                                            \
    } else {                                                                   \
      *vufnt->y_scale = (f32)((y_scale_) * 0.5);                               \
    }                                                                          \
  } while (0)

// from saga-pc nu2api/nu3d_includes.cpp (NuQFntPrintJustifiedRSW)
// FUNCTION: LEGOBATMAN 0x00739a50
f32 NuQFntPrintJustifiedRSW(void *stream, VUFNT *font, u16 *text, f32 x, f32 y,
                            f32 z, f32 sx, f32 sy, f32 width, f32 line_spacing,
                            u32 colour, NUMTX *matrix) {
  u16 line[256];
  u16 *word_start;
  u16 *line_start;
  i32 length;
  i32 words;
  i32 line_number;
  i32 punctuation_spaces;
  i32 extra_spaces;
  f32 word_width;
  f32 printed_space_width;
  f32 words_width;
  f32 line_height;
  f32 space_width;
  f32 saved_space_width;
  f32 saved_ic_gap;
  f32 scale;
  u16 hyphen;
  {
    // Scoped: the original shares this slot with word_start and scale.
    u16 encoded_space[2] = {0x20, 0};
    saved_space_width = nuqfnt_space_width;
    saved_ic_gap = font->ic_gap;
    space_width =
        nuqfnt_space_width == 0.0f ? font->space_width : nuqfnt_space_width;
    font->platform_data->colour = colour;
    SetScale739a50(stream, font, sx, sy);
    SetSpaceWidth739a50(font, space_width);
    printed_space_width = PrintLen739a50(font, encoded_space);
  }
  line_number = 0;
  if (matrix != NULL) {
    font->platform_data->matrix = *matrix;
  }
  f32 *y_scale = font->y_scale;
  i32 unicode_count = font->unicode_count;
  VUCHARIDX *unicode_map = font->unicode_map;
  line_height = font->height * *y_scale * qfnt_height_scale;
  hyphen = UnicodeToIndexFast(unicode_map, unicode_count, '-');
  do {
    words = 0;
    words_width = 0.0f;
    punctuation_spaces = 0;
    line_start = text;
    SetICGap739a50(font, saved_ic_gap);
    SetScale739a50(stream, font, sx, sy);
    for (;;) {
      word_start = text;
      length = 0;
      extra_spaces = 0;
      while (*text != 0 && *text != hyphen &&
             (*text != 0x20 || text[1] == '!' || text[1] == '?' ||
              text[1] == '.' || text[1] == ',')) {
        if (*text == 0x20) {
          ++extra_spaces;
        } else {
          line[length] = *text;
          line[length + 1] = 0;
          if (PrintLen739a50(font, line) > width) {
            line[length] = 0;
            break;
          }
          ++length;
        }
        ++text;
      }
      if (length > 256) {
        NuErrorUnk006fceb0();
      }
      if (*text == hyphen) {
        line[length++] = hyphen;
        ++text;
      }
      while (*text == 0x20) {
        ++text;
      }
      line[length] = 0;
      word_width = PrintLen739a50(font, line);
      if (words == 0 || (f32)(words + punctuation_spaces + extra_spaces) *
                                    printed_space_width +
                                (word_width + words_width) <=
                            width * qfnt_justify_squash) {
        words_width += word_width;
        ++words;
        punctuation_spaces += extra_spaces;
      } else {
        text = word_start;
        break;
      }
      if (*text == 0) {
        word_start = text;
        break;
      }
    }
    if ((word_start - line_start) > 256) {
      NuErrorUnk006fceb0();
    }
    length = 0;
    while (line_start < word_start) {
      if (*line_start == 0x20) {
        line[length++] = *line_start++;
        while (*line_start == 0x20) {
          ++line_start;
        }
      } else {
        line[length++] = *line_start++;
      }
    }
    line[length] = 0;
    if (*text == 0) {
      scale = MIN(1.0f, width / ((f32)(words - 1 + punctuation_spaces) *
                                     printed_space_width +
                                 words_width));
    } else if (words == 1) {
      scale = width / words_width;
    } else {
      scale = MIN(
          qfnt_justify_stretch,
          width / ((f32)(words - 1 + punctuation_spaces) * printed_space_width +
                   words_width));
    }
    SetScale739a50(stream, font, sx * scale, sy);
    words_width *= scale;
    if (*text == 0) {
      SetSpaceWidth739a50(font, space_width * scale);
    } else if (words == 1) {
      SetSpaceWidth739a50(font, space_width);
    } else {
      SetSpaceWidth739a50(font, (width - words_width) * space_width /
                                    (scale * printed_space_width *
                                     MAX(0, words - 1 + punctuation_spaces)));
    }
    {
      void *stream_ = stream;
      VUFNT *font_ = font;
      f32 x_ = x;
      f32 y_ = (f32)line_number * line_height * line_spacing + y;
      f32 z_ = z;
      if (nuqfnt_cs_mode != 4) {
        x_ = x_ * qfnt_rezscale_w + qfnt_offscale_x;
        y_ = y_ * qfnt_rezscale_h + qfnt_offscale_y -
             font_->baseline * *font_->y_scale;
      }
      font_->platform_data->x = x_;
      font_->platform_data->y = y_;
      font_->platform_data->z = z_;
    }
    if (matrix != NULL) {
      NuQFntPrintCharW(font, line, 4);
    } else {
      NuQFntPrintCharW(font, line, 0);
    }
    ++line_number;
  } while (*text != 0);
  SetSpaceWidth739a50(font, saved_space_width);
  SetICGap739a50(font, saved_ic_gap);
  return (f32)line_number * line_height * line_spacing;
}

#include "../nu2api_types.h"
#include "nu3d_types.h"
#include "nuspecial.h"

int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *mtx, int a, int b,
                             int c);

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct font_stream_anchor_s { // size 0x5
  u8 prefix[4];                       // 0x0
  u8 stream_anchor;                   // 0x4
} FONT_STREAM_ANCHOR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNTRNDR;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00739f90
f32 NuQFntPrintJustifiedW(VUFNTRNDR *font, u16 *text, f32 x, f32 y, f32 z,
                          f32 sx, f32 sy, f32 width, f32 line_spacing,
                          u32 colour, NUMTX *matrix) {
  if (font == NULL) {
    font = (VUFNTRNDR *)system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return NuQFntPrintJustifiedRSW(
      &((FONT_STREAM_ANCHOR *)font->material)->stream_anchor, (VUFNT *)font,
      text, x, y, z, sx, sy, width, line_spacing, colour, matrix);
}

// Display-list view of a material.
struct Unk73a000Material {
  u8 pad0[0x30];
  Unk73a000Material *next; // 0x30
  u8 pad34[8];
  struct Unk73a000List *list; // 0x3c
  u8 pad40[0x5a];
  u8 override_slot; // 0x9a
  u8 pad9b[0x5d];
  u8 blend_ops[3]; // 0xf8
  u8 padfb[0xf5];
  i32 vertex_format; // 0x1f0
  u8 pad1f4[0x74];
  u8 shadow_set : 4; // 0x268
};

struct Unk73a000Scene {
  u8 pad0[0x58];
  u8 *material_used[2]; // 0x58
  u8 pad60[0x14];
  u32 flags; // 0x74
};

struct Unk73a000Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73a000List {
  void *scene; // 0x00
  i32 material_id;
  u8 pad8[0x1c];
  Unk73a000Item *items; // 0x24
};

struct Unk73a000Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73a000Special {
  u8 pad0[0x80];
  NUVEC bounds_min; // 0x80
  u32 pad8c;
  NUVEC bounds_max; // 0x90
  u8 pad9c[0x14];
  Unk73a000Object *clip_objects; // 0xb0
  u32 padb4;
  u32 flags;       // 0xb8
  f32 *clip_range; // 0xbc
  i32 instance_ix; // 0xc0
  u32 padc4;
  i16 wind_scale; // 0xc8
  i16 wind_speed; // 0xca
};

struct Unk73a000Display {
  u8 pad0[8];
  Unk73a000Item *items; // 0x08
  f32 *fade_ranges;     // 0x0c
  u8 pad10[0x38];
  i8 *visibility_flags; // 0x48
  u32 pad4c;
  Unk73a000Material **materials; // 0x50
};

struct Unk73a000GScene {
  u8 pad0[0x110];
  Unk73a000Display *display_list; // 0x110
};

struct Unk73a000Handle {
  Unk73a000GScene *scene;
  u32 pad4;
  Unk73a000Special *display_special; // 0x08
};

struct Unk73a000Light {
  u8 pad0[0x404];
  u8 sets[6 * 0x2d0]; // shadow list pairs, one per 0x2d0 record
  u8 pad14e4[1];
};

struct nuspecial_s;
struct PartList_s;
struct Unk006f16d0Item;
struct Unk006f5070List;
struct Unk006f5070State;
struct Unk728050Obj;

void NuDisplayListLinkItems(Unk006f16d0Item *item, i32 count);
i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip,
                            i32 clip_screen);
void FUN_006f4d60(PartList_s *list_in, void *global_in);
void Unk_006f5070(Unk006f5070List *list, Unk006f5070State *src);
void FUN_00703f10(char *a);
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed);
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end);
Unk728050Obj *FUN_00728050(Unk728050Obj *a, void *b);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

extern int nuspecial_clip_state;
extern i32 nuspecial_nshadowlights;
extern i32 nuspecial_shadowLightHaveClipOverrides;

// GLOBAL: LEGOBATMAN 0x029f3f60
extern i32 g_unk029f3f60;
// GLOBAL: LEGOBATMAN 0x029f3f64
extern void *nurndr_forced_mtl;
// GLOBAL: LEGOBATMAN 0x029f3f68
extern Unk73a000Material **nurndr_forced_mtl_table;
// GLOBAL: LEGOBATMAN 0x029f3f20
extern i32 g_unk029f3f20;
// GLOBAL: LEGOBATMAN 0x029edc84
extern struct nulight_s *nuspecial_shadowlights[4];

struct DLVari;
struct DLMtx;
struct DLVec;
union SkinCursor;
struct SkinWeights;
struct SkinGeometry;
struct Unk006f1c80Obj;
struct Unk006f1cd0Obj;
void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing);
i32 Unk_006f18b0(i32 a, i32 b);
void *FUN_006f18c0(SkinCursor *buffer, NUMTX *skin, SkinWeights *weights,
                   SkinGeometry *geometry_in, void **render_geometry,
                   void *unused);
DLMtx *FUN_006f17b0(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag);
i32 Unk_006f1b10(i32 a, i32 b, i32 c);

void Unk_006f1cd0(Unk006f1cd0Obj *obj, i32 b, i32 c);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073a000
int NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *matrix, int skinned,
                             int skin, int weights) {
  Unk73a000Handle *handle = (Unk73a000Handle *)sp;
  NUMTX wind_matrix;
  NUVEC center;
  NUVEC minimum;
  NUVEC maximum;
  Unk73a000Item *first_and_last[3];
  Unk73a000Item *shadow_first_and_last[3];
  void *packet;
  if (handle == NULL) {
    return 0;
  }
  Unk73a000Special *special = handle->display_special;
  if (special->flags & 0x1000) {
    FUN_00703f10((char *)matrix);
  }
  if (handle->display_special->wind_speed != 0) {
    WindShear(&wind_matrix, matrix, special->wind_speed, special->wind_scale);
    matrix = &wind_matrix;
  }
  i32 clip;
  if (nuspecial_clip_state == -1) {
    clip = NuCameraClipTestExtents(&special->bounds_min, &special->bounds_max,
                                   matrix, 0.0f, 0);
  } else {
    clip = nuspecial_clip_state;
  }
  Unk73a000Display *scene = handle->scene->display_list;
  i32 previous_shadow;
  i32 shadow_clip;
  if ((scene->visibility_flags[special->instance_ix] & 0x20) != 0 &&
      nuspecial_nshadowlights > 0) {
    previous_shadow = nuspecial_shadowLightHaveClipOverrides;
    NuVecMtxTransform(&minimum, &special->bounds_min, matrix);
    NuVecMtxTransform(&maximum, &special->bounds_max, matrix);
    shadow_clip = _NuSpecialClipTestShadowLights((ClipV3 *)&minimum,
                                                 (ClipV3 *)&maximum, 0);
  } else {
    previous_shadow = 0;
    shadow_clip = 0;
  }
  if (clip == 0 && shadow_clip == 0) {
    if (previous_shadow == 0) {
      nuspecial_shadowLightHaveClipOverrides = 0;
    }
    return 0;
  }
  NuVecAdd(&center, &special->bounds_min, &special->bounds_max);
  NuVecScale(&center, &center, 0.5f);
  NuVecMtxTransform(&center, &center, matrix);
  f32 distance = NuVecDistSqr(&center, (NUVEC *)&global_camera.mtx.m30, NULL);
  if (distance < 0.0f) {
    distance = 0.0f;
  }
  Unk73a000Object *object;
  if (special->clip_range[0] != 0.0f) {
    if (g_unk029f3f60 != 0) {
      i32 lod = 0;
      while (special->clip_range[lod] != 0.0f && lod != g_unk029f3f60) {
        ++lod;
      }
      object = &special->clip_objects[lod];
    } else {
      i32 lod = 0;
      while (distance < special->clip_range[lod]) {
        ++lod;
      }
      object = &special->clip_objects[lod];
    }
  } else {
    object = special->clip_objects;
  }
  f32 alpha = 1.0f;
  if (scene->fade_ranges != NULL &&
      (scene->visibility_flags[special->instance_ix] & 0x40) != 0) {
    alpha = DisplaySceneDistanceFadePC(
        distance, scene->fade_ranges[special->instance_ix * 2],
        scene->fade_ranges[special->instance_ix * 2 + 1]);
    if (alpha == 0.0f) {
      return 0;
    }
  }
  packet = NULL;
  for (u32 i = 0; i < (u32)object->material_count; ++i) {
    Unk73a000Material *material = scene->materials[object->material_ids[i]];
    Unk73a000Material *replacement = NULL;
    if (nurndr_forced_mtl_table != NULL && material->override_slot != 0) {
      if (nurndr_forced_mtl_table[material->override_slot] != NULL) {
        replacement = nurndr_forced_mtl_table[material->override_slot];
      }
    } else if (((Unk73a000Material *)nurndr_forced_mtl) != NULL) {
      replacement = ((Unk73a000Material *)nurndr_forced_mtl);
    }
    if (replacement != NULL) {
      if (material->vertex_format != replacement->vertex_format) {
        material = (Unk73a000Material *)FUN_00728050((Unk728050Obj *)material,
                                                     replacement);
      } else {
        material = replacement;
      }
    }
    for (; material != NULL; material = material->next) {
      bool draw;
      if (PCDeviceHardwareVertexProcessingPC == 1) {
        draw = material->blend_ops[0] == 255 ||
               material->blend_ops[0] + material->blend_ops[1] +
                       material->blend_ops[2] ==
                   0;
      } else {
        draw = material->blend_ops[0] != 255;
      }
      if (!draw) {
        continue;
      }
      if (clip != 0) {
        Unk73a000List *list = material->list;
        ((Unk73a000Scene *)list->scene)->flags |= 2;
        ((Unk73a000Scene *)list->scene)
            ->material_used[(((Unk73a000Scene *)list->scene)->flags >> 15) & 1]
                           [list->material_id / 8] |=
            1 << (list->material_id % 8);
        FUN_006f4d60((PartList_s *)list, ((u8 *)&render_state));
        i32 index = object->item_indices[i];
        Unk73a000Item *geometry = scene->items + index;
        DisplayListProcessSpecialItemPC(
            (NUMTL *)material, (NUDISPLAYLIST *)list,
            (NUDISPLAYLISTITEM *)geometry, index,
            (NUDISPLAYLISTITEM **)first_and_last, matrix, &packet,
            (numtx_s *)skin, (void *)weights, alpha,
            (scene->visibility_flags[special->instance_ix] & 0x20) > 0);
      }
      if (shadow_clip != 0 && g_unk029f3f20 == 0) {
        for (i32 n = 0; n != nuspecial_nshadowlights; ++n) {
          u8 *light = (u8 *)nuspecial_shadowlights[n];
          const i32 count = *(i32 *)(light + 0x1260);
          i32 visible = nuspecial_shadowLightHaveClipOverrides == 0
                            ? -1
                            : nuspecial_shadowLightClipOverrides[n];
          for (i32 set = 0; set < count; ++set) {
            if (((visible >> set) & 1) == 0) {
              continue;
            }
            Unk73a000List *list =
                material->shadow_set > 0
                    ? *(Unk73a000List **)(light + 0x408 + set * 0x2d0)
                    : *(Unk73a000List **)(light + 0x404 + set * 0x2d0);
            list->scene = scene;
            ((VARIPTR * (*)(struct Unk006f16d0Item *, i32))
                 NuDisplayListLinkItems)((Unk006f16d0Item *)list, 1);
            list->items->type = 0x80;
            list->items->id = 3;
            list->items->next = material;
            list->items++;
            Unk_006f5070((Unk006f5070List *)list,
                         (Unk006f5070State *)((u8 *)&render_state));
            i32 index = object->item_indices[i];
            Unk73a000Item *geometry = scene->items + index;
            DisplayListProcessSpecialItemPC(
                (NUMTL *)material, (NUDISPLAYLIST *)list,
                (NUDISPLAYLISTITEM *)geometry, index,
                (NUDISPLAYLISTITEM **)shadow_first_and_last, matrix, &packet,
                (numtx_s *)skin, (void *)weights, alpha, 1);
          }
        }
      }
    }
  }
  if (previous_shadow == 0) {
    nuspecial_shadowLightHaveClipOverrides = 0;
  }
  return clip;
}

// FUNCTION: LEGOBATMAN 0x0073a5b0
NuDynamicLight::NuDynamicLight() {
  char *p = (char *)this + 0x180;
  for (int i = 5; i >= 0; i--) {
    ((Unk738fb0 *)p)->FUN_00738fb0();
    p += 0x2d0;
  }
}

struct Src007395c0;
struct Dst007396f0;
struct Src007396f0;
struct Unk707840Light;
struct Unk707840Dest;

// Light description read by the display list builder.
struct Unk73a5e0Light {
  i32 type; // 0x00: 0 point/dir, 1, 2 spot
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 b6;    // 0x06
  u8 pad7[9];
  nuvec_s pos; // 0x10
  u32 pad1c;
  nuvec_s dir; // 0x20
  u32 pad2c;
  f32 f30;        // 0x30
  f32 f34;        // 0x34
  f32 f38;        // 0x38
  f32 f3c;        // 0x3c
  f32 f40;        // 0x40
  i32 i44;        // 0x44
  nuvec_s colour; // 0x48
  f32 f54;        // 0x54
  f32 f58;        // 0x58
  f32 f5c;        // 0x5c
  numtx_s m60;    // 0x60
  numtx_s ma0;    // 0xa0
  numtx_s me0;    // 0xe0
  numtx_s m120;   // 0x120
};

struct Unk73a5e0Out {
  i32 type; // 0x00
  u8 b4;    // 0x04
  u8 b5;    // 0x05
  u8 pad6[2];
  nuvec_s pos;      // 0x08
  nuvec_s dir;      // 0x14
  Vec4_739020 tpos; // 0x20
  nuvec_s tdir;     // 0x30
  u32 pad3c;
  f32 f40;     // 0x40
  f32 f44;     // 0x44
  f32 f48;     // 0x48
  f32 f4c;     // 0x4c
  f32 f50;     // 0x50
  i32 i54;     // 0x54
  numtx_s inv; // 0x58
  u8 b98;      // 0x98
  u8 pad99[3];
  nuvec_s colour;   // 0x9c
  f32 fa8;          // 0xa8
  f32 fac;          // 0xac
  f32 fb0;          // 0xb0
  Vec4_739020 v_b4; // 0xb4
  f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
  numtx_s sm; // 0xe4
  char padx[0x23c - 0x124];
};

static inline void NuVecScaleInline(nuvec_s *out, nuvec_s *v, f32 s) {
  out->x = v->x * s;
  out->y = v->y * s;
  out->z = v->z * s;
}

extern "C++" int NuCameraClipTestSphere(nuvec_s *v, f32 r, numtx_s *m);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxInv(numtx_s *m, numtx_s *m0);
void NuMtxTranspose(numtx_s *m, numtx_s *m0);
void NuMtxInvH(NUMTX *mi, const NUMTX *m0);
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x0073a5e0
void FUN_0073a5e0(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out) {
#ifndef LB1_GOG
  __declspec(align(16)) nuvec_s a;
  __declspec(align(16)) nuvec_s b;
#endif
  Unk73a5e0Out *d;
  u8 shadow;
  if (light->b4 == 0) {
    *out = 0;
    return;
  }
  if (light->type == 0 && light->b6 == 0) {
    *out = 0;
    return;
  }
  if (light->type == 1) {
    FUN_00739020((Unk739020Light *)light, cursor, arg, arr, out);
    return;
  }
  if (light->type == 0 && nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    FUN_007395c0((Src007395c0 *)light, cursor, arg, arr, out);
    return;
  }
#ifndef LB1_GOG // GOG's does not clip these against the camera
  if (light->type == 2) {
    NuVecScaleInline(&b, &light->dir, light->f34 * 0.5);
    (&a)->x = (&light->pos)->x + (&b)->x;
    (&a)->y = (&light->pos)->y + (&b)->y;
    (&a)->z = (&light->pos)->z + (&b)->z;
    b = a;
    f32 len = light->f34;
    if (NuCameraClipTestSphere(&b, 0.5 * len, &numtx_identity) != 0)
      return;
  }
#endif
  d = (Unk73a5e0Out *)(((u32)*cursor + 0xf) & 0xfffffff0);
  *cursor = (char *)d + 0x23c;
  d->type = light->type;
  d->b4 = light->b5;
  d->b5 = light->b6;
  d->pos = light->pos;
  d->dir = light->dir;
  NuVecMtxTransform((nuvec_s *)&d->tpos, &light->pos, &light->m60);
  NuVecMtxRotate(&d->tdir, &light->dir, &light->m60);
  d->f40 = light->f30;
  d->f44 = light->f34;
  if (light->type == 2) {
    d->f48 = light->f38;
    d->f50 = light->f40;
    d->f4c = light->f3c;
    d->i54 = light->i44;
  }
  d->colour = light->colour;
  d->fa8 = light->f54;
  d->fac = light->f58;
  d->fb0 = light->f5c;
  d->b98 = 0;
  if (light->type == 2)
    NuMtxInv(&d->inv, &light->me0);
  if (light->b5 != 0) {
    d->v_b4 = d->tpos;
    d->v_b4.w = 1.0f / (d->f44 - d->f40);
    d->fc4 = d->colour.x;
    d->fc8 = d->colour.y;
    d->fcc = d->colour.z;
    d->fd0 = d->f40;
    d->fd4 = d->fb0;
    d->fd8 = d->fa8;
    d->fdc = d->fac;
    d->fe0 = 0.0f;
    if (light->type == 2) {
      NuMtxInv(&d->sm, &light->m60);
      NuMtxMulH(&d->sm, &d->sm, &light->me0);
      NuMtxMulH(&d->sm, &d->sm, &light->m120);
      NuMtxTranspose(&d->sm, &d->sm);
    }
  }
  shadow = light->b6;
  if (g_PCSettings.shadows_enabled == 0 || g_PCSettings.f45c != 2) {
    shadow = 0;
  }
  if (shadow != 0) {
    FUN_007396f0((Dst007396f0 *)d, (Src007396f0 *)light, cursor, arg);
    FUN_00707840((Unk707840Dest *)d, (Unk707840Light *)light, -1);
  }
  *arr = d;
  *out = 1;
}

struct Unk0073a920Item {
  char pad0[5];
  char flag5;
};
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[][2];
struct Unk0073a920 {
  char pad0[0xc];
  int f0c;
  int f10;
  int f14;
  char pad18[0x30];
  Unk0073a920Item *f48;
  Unk0073a920Item **list;
  int count;
  int Run(int a, int b);
};

// FUNCTION: LEGOBATMAN 0x0073a920
int Unk0073a920::Run(int a, int b) {
  int i;
  int n;
  int total;
  int *g;
  for (g = &((int *)PCDeviceSamplerInvalidation)[1];
       g != &((int *)PCDeviceSamplerInvalidation)[33]; g += 2) {
    g[-1] = -1;
    g[0] = -1;
  }
  Unk0073a920Item *first = f48;
  total = 0;
  if (first) {
    total = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      total++;
    }
  }
  f14 = (total % 2) ? f0c : f10;
  n = 0;
  if (first) {
    ((Pass00739780 *)this)->FUN_00739780((Set00739780 *)first);
    ((NuDeferredFilterGen *)this)
        ->FUN_007082f0((DeferredLight7082f0 *)f48, 1, (struct nueffecttex_s *)a,
                       (struct nueffecttex_s *)b);
    n = 1;
  }
  for (i = 0; i != count; i++) {
    if (list[i]->flag5) {
      ((Pass00739780 *)this)->FUN_00739780((Set00739780 *)list[i]);
      ((NuDeferredFilterGen *)this)
          ->FUN_007082f0((DeferredLight7082f0 *)list[i], n == 0,
                         (struct nueffecttex_s *)a, (struct nueffecttex_s *)b);
      n++;
    }
  }
  return n > 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa10
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx) {
  if (sp && sp->scene && sp->display_special)
    return NuDisplayListRndrSpecial(sp, mtx, 0, 0, 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0073aa40
i32 NuSpecialDrawSmoothSkin(nuhspecial_s *special, numtx_s *skin_matrices,
                            numtx_s *world_matrix) {
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special == NULL) {
    return 0;
  }
  return NuDisplayListRndrSpecial(special, world_matrix, 2, (int)skin_matrices,
                                  0);
}

// FUNCTION: LEGOBATMAN 0x0073aa70
i32 NuSpecialDrawSmoothSkinDwa(nuhspecial_s *special, numtx_s *skin_matrices,
                               numtx_s *world_matrix, void *blend_values) {
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special == NULL) {
    return 0;
  }
  return NuDisplayListRndrSpecial(special, world_matrix, 2, (int)skin_matrices,
                                  (int)blend_values);
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"

void NuDisplaySceneRndr(struct nudisplay_list_s *);

void NuMtxMul(numtx_s *m, numtx_s *m0, numtx_s *m1);
void *NuRndrGobj(void *object, numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x0073aaa0
i32 NuSpecialDrawWith(nuhspecial_s *special, NUMTX *matrix) {
  NUMTX combined;
  if (special->scene == NULL) {
    return 0;
  }
  if (special->display_special != NULL) {
    NuMtxMul(&combined, &special->display_special->instance_mtx, matrix);
    return NuDisplayListRndrSpecial(special, &combined, 0, 0, 0);
  }
  NuMtxMul(&combined, (numtx_s *)special->special, matrix);
  return (int)NuRndrGobj(
      special->scene->objects[special->special->instance->object_index],
      &combined);
}

struct Unk73ab20Part {
  const char *name;
  nuhspecial_s **rigid;
  nuhspecial_s *smooth;
  nuhspecial_s **alt_rigid;
  nuhspecial_s *alt_smooth;
};

struct Unk73ab20Hier {
  char pad0[0x168];
  i32 joint_count;
  char pad16c[0x174 - 0x16c];
  NUMTX *inverse_bind;
  char pad178[0x190 - 0x178];
  i32 render_count;
  Unk73ab20Part *parts;
  char pad198[4];
  void *shadow_groups;
  char pad1a0[0x1fc - 0x1a0];
  u8 *remap;
  Unk73ab20Hier *alt;
};

struct Unk6eac90Obj;
struct Unk006f2db0Obj;
struct NUHGOBJ_EVAL;

// GLOBAL: LEGOBATMAN 0x029e6514
extern i32 nuspecial_nshadowlights;
// GLOBAL: LEGOBATMAN 0x029f1964
extern i32 nuspecial_shadowLightHaveClipOverrides;
// GLOBAL: LEGOBATMAN 0x009a248c
extern int nuspecial_clip_state;

void FUN_00719db0(NUHGOBJ_EVAL *object, NUMTX *mtx, NUMTX *mtxs);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxMulArrayVU0(NUMTX *out, NUMTX *left, NUMTX *right, i32 count);
extern "C" i32 _NuSpecialClipTestShadowLights(struct ClipV3 *minimum,
                                              struct ClipV3 *maximum,
                                              i32 force);
i32 Unk_006f2db0(Unk006f2db0Obj *obj);
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap);
i32 FUN_0073c990(f32 value);
void *NuScratchAlloc128(i32 size);
extern "C" void NuScratchRelease(void);

// FUNCTION: LEGOBATMAN 0x0073ab20
i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *model, NUMTX *world, i32 render_count,
                      i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags) {
  Unk73ab20Hier *hier = (Unk73ab20Hier *)model;
  void **weights = (void **)weights_;
  NUMTX matrix;
  NUVEC min, max;
  i32 scratch_depth = 0;
  void *blend;
  void *skin;
  i32 drawn;
  i32 index;
  i32 shadow;
  i32 clip;
  i32 old_clip;
  Unk73ab20Hier *src = hier;
  i32 remap = 0;
  u8 *remap_table = NULL;
  i32 i;

  if (nuspecial_clip_state != -1) {
    clip = nuspecial_clip_state;
  } else {
    clip = ((i32 (*)(NUHGOBJ_EVAL *, NUMTX *, NUMTX *))FUN_00719db0)(
        (NUHGOBJ_EVAL *)hier, world, joints);
  }
  if (nuspecial_nshadowlights <= 0) {
    shadow = 0;
  } else {
    min.z = min.y = min.x = 3.402823466e+38f;
    max.z = max.y = max.x = -3.402823466e+38f;
    for (i = 0; i < hier->joint_count; i++) {
      NuMtxMulVU0(&matrix, &joints[i], world);
      if (!(min.x < matrix.m30))
        min.x = matrix.m30;
      if (!(min.y < matrix.m31))
        min.y = matrix.m31;
      if (!(min.z < matrix.m32))
        min.z = matrix.m32;
      if (!(matrix.m30 < max.x))
        max.x = matrix.m30;
      if (!(matrix.m31 < max.y))
        max.y = matrix.m31;
      if (!(matrix.m32 < max.z))
        max.z = matrix.m32;
    }
    const f64 grid = 0.2f;
    const f64 pad = grid * 0.6f;
    min.x -= grid;
    min.y -= grid;
    min.z -= grid;
    max.x += grid;
    max.y += grid;
    max.z += grid;
    min.x = (f32)(i32)((min.x - pad) / grid) * grid;
    min.y = (f32)(i32)((min.y - pad) / grid) * grid;
    min.z = (f32)(i32)((min.z - pad) / grid) * grid;
    max.x = (f32)(i32)((max.x + pad) / grid) * grid;
    max.y = (f32)(i32)((max.y + pad) / grid) * grid;
    max.z = (f32)(i32)((max.z + pad) / grid) * grid;
    shadow = _NuSpecialClipTestShadowLights((ClipV3 *)&min, (ClipV3 *)&max, 1);
  }
  if (clip != 0 || shadow != 0) {
    old_clip = nuspecial_clip_state;
    nuspecial_clip_state = clip;
    if (Unk_006f2db0((Unk006f2db0Obj *)hier)) {
      remap = 1;
      if (hier->shadow_groups == NULL && hier->alt != NULL) {
        src = hier->alt;
      }
      remap_table = src->remap;
    }
    FUN_006eac90((Unk6eac90Obj *)src, world, joints, remap_table);
    if (remap) {
      for (i = 0; i < hier->joint_count; i++) {
        if (hier->remap[i] != i) {
          joints[i] = joints[hier->remap[i]];
        }
      }
    }
    drawn = 0;
    for (index = 0; index < render_count; index++) {
      i32 layer;
      if (render_indices != NULL) {
        layer = render_indices[index];
        if (layer < 0 || layer >= hier->render_count) {
          continue;
        }
      } else {
        render_count = 1;
        layer = 0;
      }
      if (hier->parts[layer].smooth != NULL ||
          hier->parts[layer].alt_smooth != NULL) {
        *(u32 *)(u32 **)NuDisplayListStreamCursor =
            (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
        skin = NuScratchAlloc128(hier->joint_count << 6);
        scratch_depth++;
      }
      blend = weights != NULL ? weights[index] : NULL;
      if (hier->parts[layer].rigid != NULL) {
        for (i = 0; i < hier->joint_count; i++) {
          if (hier->parts[layer].rigid[i] != NULL) {
            nuhspecial_s *h;
            NuMtxMulVU0(&matrix, &joints[i], world);
            h = hier->parts[layer].rigid[i];
            drawn |=
                (h != NULL && h->scene != NULL && h->display_special != NULL)
                    ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                    : 0;
          }
        }
      }
      if (hier->parts[layer].alt_rigid != NULL) {
        for (i = 0; i < hier->joint_count; i++) {
          if (hier->parts[layer].alt_rigid[i] != NULL) {
            nuhspecial_s *h;
            NuMtxMulVU0(&matrix, &joints[i], world);
            h = hier->parts[layer].alt_rigid[i];
            drawn |=
                (h != NULL && h->scene != NULL && h->display_special != NULL)
                    ? NuDisplayListRndrSpecial(h, &matrix, 0, 0, 0)
                    : 0;
          }
        }
      }
      if (hier->parts[layer].smooth != NULL ||
          hier->parts[layer].alt_smooth != NULL) {
        NUMTX wcopy;
        nuhspecial_s *h;
        NuMtxMulArrayVU0((NUMTX *)skin, hier->inverse_bind, joints,
                         hier->joint_count);
        wcopy = *world;
        h = hier->parts[layer].smooth;
        if (h != NULL) {
          drawn |= (h->scene == NULL)
                       ? 0
                       : ((h->display_special == NULL)
                              ? 0
                              : NuDisplayListRndrSpecial(
                                    h, &wcopy, 2, (int)skin, (int)blend));
        }
        h = hier->parts[layer].alt_smooth;
        if (h != NULL) {
          drawn |= (h->scene == NULL)
                       ? 0
                       : ((h->display_special == NULL)
                              ? 0
                              : NuDisplayListRndrSpecial(
                                    h, &wcopy, 2, (int)skin, (int)blend));
        }
      }
      if (scratch_depth > 0) {
        NuScratchRelease();
        scratch_depth--;
      }
    }
    nuspecial_clip_state = old_clip;
    nuspecial_shadowLightHaveClipOverrides = 0;
    return drawn;
  }
  nuspecial_shadowLightHaveClipOverrides = 0;
  return 0;
}

struct Unk73b110Entry {
  char pad0[0xb8];
  u8 flags;
  char padb9[7];
  i32 idx;
  i32 handle;
  char pad[0xd0 - 0xc8];
};

struct Unk73b110Item {
  char pad0[0x48];
  u8 *bits;
  char pad4c[0x20];
  i32 count;
  Unk73b110Entry *entries;
  char pad74[2];
  u8 flags;
  char pad77;
  void *vis;
};

struct Unk73b110Vis {
  char pad0[0x18];
  i32 f18;
  u8 *bits;
};

struct Unk73b110Local {
  i32 pad0[0x44];
  Unk73b110Item *item;
  i32 pad114[0x52];
};

// GLOBAL: LEGOBATMAN 0x009a7270
extern i32 g_unk009a7270;
// GLOBAL: LEGOBATMAN 0x029f4618
extern i32 g_unk029f4618;
struct DynLight738df0;
extern NuShadowLightManagerUnk nuspecial_shadow_manager;
void *FUN_007380a0(void *a, void *b);

// FUNCTION: LEGOBATMAN 0x0073b110
void FUN_0073b110(Unk73b110Item *item, Unk73b110Vis *vis, i32 param3) {
  i32 a, b, i;
  Unk73b110Local local;
  void *p;
  Unk73b110Entry *e;
  struct {
    void *scene;
    void *special;
    void *e;
  } h;

  vis = (Unk73b110Vis *)FUN_007380a0(item->vis, &param3);
  a = (vis != 0 && g_unk009a7270 != 0 && vis->f18 != 0 && g_unk009a7214 != 0);
  b = (currentScene.dyn_light_count != 0 &&
       nuspecial_shadow_manager.first != 0);
  if ((item->flags & 1) == 0 && g_unk029f4618 == 0) {
    p = item->vis;
    if (p == 0) {
      local.item = item;
      h.scene = &local;
    } else {
      h.scene = p;
    }
    for (i = 0; i < item->count; i++) {
      if ((item->entries[i].flags & 2) == 0) {
        continue;
      }
      e = &item->entries[i];
      h.e = e;
      if (b != 0 && (item->bits[e->idx] & 0x20) == 0) {
        continue;
      }
      if (a != 0 && (item->bits[e->idx] & 8) == 0 &&
          ((vis->bits[e->idx >> 3] >> (e->idx & 7)) & 1) == 0) {
        continue;
      }
      if (e != 0 && e->handle != -1 && e->handle != 0) {
        NuDisplayListRndrSpecial((nuhspecial_s *)&h, (numtx_s *)e->handle, 0, 0,
                                 0);
      } else {
        NuDisplayListRndrSpecial((nuhspecial_s *)&h,
                                 (numtx_s *)((char *)e + 0x40), 0, 0, 0);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x029f4614
extern i32 g_unk029f4614;

void FUN_006eb810(NUGLOBALRNDRSTATE *p);
void Unk_006f1b00(void *scene);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073b270
void NuDisplaySceneRndr(nudisplay_list_s *list) {
  NuDisplayListData *scene = (NuDisplayListData *)list;
  u8 visibility_context[0x2800];
  Unk73b110Local temporary_scene;
  Unk73b110Vis *visibility;
  Unk73b110Item *gscene;
  struct {
    void *scene;
    void *special;
    void *e;
  } handle;
  i32 portal_filter;
  if (g_unk029f4614 != 0) {
    return;
  }
  if ((scene->render_flags & 4) != 0) {
    Unk_006fcec0();
    return;
  }
  FUN_006eb810(scene->local_state);
  visibility = (Unk73b110Vis *)FUN_007380a0(scene->gscene, visibility_context);
  if (currentScene.dyn_light_count != 0 &&
      nuspecial_shadow_manager.first != 0) {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_00733bf0((ClipScene7338b0 *)scene);
    }
  } else {
    if (visibility == 0 || (*((u8 *)visibility + 0x28) & 1) == 0) {
      FUN_007338b0((ClipScene7338b0 *)scene,
                   (ClipVisibility7338b0 *)visibility);
    }
  }
  if (scene->clip_count != 0) {
    scene->render_flags |= 4;
  }
  Unk_006f1b00(scene);
  gscene = scene->gscene;
  if (gscene == 0) {
    temporary_scene.item = (Unk73b110Item *)scene;
    handle.scene = &temporary_scene;
  } else {
    handle.scene = gscene;
  }
  portal_filter =
      g_unk009a7270 != 0 && visibility->f18 != 0 && g_unk009a7214 != 0;
  if ((*((u8 *)scene + 0x76) & 1) != 0 || g_unk029f4618 != 0) {
    return;
  }
  for (i32 i = 0; i < scene->nspecials; ++i) {
    if ((((Unk73b110Entry *)scene->specials)[i].flags & 2) == 0) {
      continue;
    }
    handle.e = &scene->specials[i];
    Unk73b110Entry *special = &((Unk73b110Entry *)scene->specials)[i];
    if (portal_filter != 0 &&
        (scene->visibility_flags[special->idx] & 8) == 0 &&
        ((visibility->bits[special->idx >> 3] >> (special->idx & 7)) & 1) ==
            0) {
      continue;
    }
    if (special != 0 && special->handle != -1 && special->handle != 0) {
      NuDisplayListRndrSpecial((nuhspecial_s *)&handle,
                               (numtx_s *)special->handle, 0, 0, 0);
    } else {
      NuDisplayListRndrSpecial((nuhspecial_s *)&handle,
                               (numtx_s *)((char *)special + 0x40), 0, 0, 0);
    }
  }
}

struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct PCEffectTexView;
struct Unk6f3d80Tex;
struct Unk6f3d80Tex;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
struct nushaderprogram_s;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;

void NuMovieGrabClear(u32 flags, u32 color, f32 z);
void FUN_006f49e0(i32 mode);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
void FUN_006e84a0();
void Unk_006ea580(i32 *width, i32 *height);
i32 PCGraphicsEffectTextureWidth(struct GRAPHICS_RENDER_TEXTURE *texture_);
i32 PCGraphicsEffectTextureHeight(struct GRAPHICS_RENDER_TEXTURE *texture_);
void PCGraphicsEffectTextureSetFilterFields(struct nueffecttex_s *tex,
                                            i32 first, i32 second, i32 third);

struct Unk73b470Item {
  u8 type;
  u8 id;
  u8 pad2[2];
  void *next;
  u32 pad8[2];
};

struct Unk73b470List {
  u8 pad0[0x14];
  Unk73b470Item *mtl_last;         // 0x14
  Unk73b470Item *dynamic_geometry; // 0x18
  u8 pad1c[8];
  Unk73b470Item *items; // 0x24
  u8 pad28[0x1c];
};

struct Unk73b470Record {
  u8 pad0[0x260];
  nuvec_s endpoint0; // 0x260
  u32 pad26c;
  nuvec_s endpoint1; // 0x270
  u32 pad27c;
  f32 shadow_radius;       // 0x280
  Unk73b470List *lists[2]; // 0x284
  u8 pad28c[8];
  Unk73b470Item *cursor[2]; // 0x294
  Unk73b470Item *first[2];  // 0x29c
  Unk73b470Item *last[2];   // 0x2a4
  u8 pad2ac[0x2d0 - 0x2ac];
};

struct Unk73b470Material {
  u8 pad0[0x268];
  u8 shadow_set : 4; // 0x268
};

struct Unk73b470Object {
  i32 material_count;
  i32 *material_ids;
  i32 *item_indices;
};

struct Unk73b470Display {
  u8 pad0[8];
  Unk73b470Item *items; // 0x08
  u32 pad0c;
  i32 clip_count;                // 0x10
  Unk73b470Object *clip_objects; // 0x14
  u8 pad18[0x10];
  f32 *fade_levels; // 0x28
  u8 pad2c[0x18];
  NUVEC4 *clip_bounds;  // 0x44
  u8 *visibility_flags; // 0x48
};

struct Unk73b470Bounds {
  NUVEC4 center;
  NUVEC4 extent;
};

struct Unk73b470Scene {
  u8 pad0[0xc];
  Unk73b470Material **materials; // 0x0c
  u8 pad10[0xec];
  Unk73b470Bounds *portal_boxes; // 0xfc
  u8 pad100[0x10];
  Unk73b470Display *display_list; // 0x110
};

struct Unk73b470Shadows {
  u8 pad0[0x180];
  Unk73b470Record render_sets[6]; // 0x180
  i32 render_set_count;           // 0x1260
  void FUN_0073b470(Unk73b470Scene *scene);
};

struct __declspec(align(16)) Unk73b470Vec {
  f32 x, y, z, w;
};

#define Unk73b470ItemSetCall(item) ((item)->id = 3)

static inline void Unk73b470ItemInit(Unk73b470Item *item, u8 type, u8 op,
                                     void *next) {
  item->type = type;
  item->next = next;
  item->id = op;
}

struct Unk73b440Eval {
  Unk73ab20Hier *hier;
};

// Joint remap that leaves every joint in place.
// GLOBAL: LEGOBATMAN 0x009a7888
extern i16 g_unk009a7888[32];

// FUNCTION: LEGOBATMAN 0x0073b440
i32 FUN_0073b440(Unk73b440Eval *eval, NUMTX *world, NUMTX *joints) {
  return NuHGobjRndrMtxDwa((NUHGOBJ_EVAL *)eval->hier, world,
                           eval->hier->render_count, g_unk009a7888, joints,
                           NULL, 0);
}

// An empty function (0x006fceb0 is a lone `ret`), see nutexanm_gen.cpp.

// from saga-pc nu2api/nu3d_includes.cpp
// (PC_SPECIAL_SHADOW_LIGHT::RenderSceneShadow)
// FUNCTION: LEGOBATMAN 0x0073b470
void Unk73b470Shadows::FUN_0073b470(Unk73b470Scene *scene) {
  if (nuapi.unkd0 != 0 && nuapi.unkd4 != 0) {
    return;
  }
  i32 set;
  for (set = 0; set < render_set_count; ++set) {
    for (i32 variant = 0; variant < 2; ++variant) {
      render_sets[set].last[variant] = render_sets[set].first[variant] =
          render_sets[set].cursor[variant] = 0;
    }
  }
  Unk73b470Display *display = scene->display_list;
  i32 instance = 0;
  for (i32 clip = 0; clip < display->clip_count; ++clip) {
    if ((display->visibility_flags[instance] & 0x21) != 0x21) {
      while (display->fade_levels[clip] != 0.0f) {
        ++clip;
      }
      ++instance;
      continue;
    }
    NUVEC4 *bounds = display->clip_bounds + instance * 2;
    __declspec(align(16)) NUVEC delta = {global_camera.mtx.m30 - bounds->x,
                                         global_camera.mtx.m31 - bounds->y,
                                         global_camera.mtx.m32 - bounds->z};
    f32 fade_level = display->fade_levels[clip];
    if (fade_level != 0.0f) {
      f32 distance =
          (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
      while (display->fade_levels[clip] > distance) {
        ++clip;
      }
    }
    Unk73b470Object *object = &display->clip_objects[clip];
    for (set = 0; set < render_set_count; ++set) {
      Unk73b470Record &record = render_sets[set];
      Unk73b470Vec sphere;
      sphere.x = scene->portal_boxes[instance].center.x;
      sphere.y = scene->portal_boxes[instance].center.y;
      sphere.z = scene->portal_boxes[instance].center.z;
      sphere.w = scene->portal_boxes[instance].center.w;
      if (ShadowSegmentClip(&render_sets[set].endpoint0,
                            &render_sets[set].endpoint1, (nuvec_s *)&sphere,
                            render_sets[set].shadow_radius,
                            scene->portal_boxes[instance].center.w) != 0) {
        Unk73b470Vec extent;
        Unk73b470Vec center;
        extent.x = scene->portal_boxes[instance].extent.x;
        extent.y = scene->portal_boxes[instance].extent.y;
        extent.z = scene->portal_boxes[instance].extent.z;
        center.x = scene->portal_boxes[instance].center.x;
        center.y = scene->portal_boxes[instance].center.y;
        center.z = scene->portal_boxes[instance].center.z;
        Unk73b470Vec minimum;
        Unk73b470Vec maximum;
        minimum.x = center.x - extent.x;
        minimum.y = center.y - extent.y;
        minimum.z = center.z - extent.z;
        maximum.x = center.x + extent.x;
        maximum.y = center.y + extent.y;
        maximum.z = center.z + extent.z;
        if (((PCFrustumClipSet *)this)
                ->TestBox((NUVEC *)&minimum, (NUVEC *)&maximum, set)) {
          for (i32 i = 0; i < object->material_count; ++i) {
            Unk73b470Material *material =
                scene->materials[object->material_ids[i]];
            Unk73b470List *list =
                material->shadow_set > 0 ? record.lists[1] : record.lists[0];
            i32 variant = list - record.lists[0];
            if (record.cursor[variant] >= record.last[variant]) {
              if (record.cursor[variant] > record.last[variant]) {
                NuErrorUnk006fceb0();
              }
              u32 *stream;
              *(u32 *)(u32 **)NuDisplayListStreamCursor =
                  (*(u32 *)(u32 **)NuDisplayListStreamCursor + 15) & ~15u;
              stream = (u32 *)(u32 **)NuDisplayListStreamCursor;
              record.cursor[variant] = (Unk73b470Item *)((*stream + 15) & ~15u);
              *stream = ((*stream + 15) & ~15u) + 0x310;
              if (record.last[variant] != 0) {
                Unk73b470ItemInit(record.last[variant], 0x8d, 1,
                                  record.cursor[variant]);
              } else {
                record.first[variant] = record.cursor[variant];
              }
              record.last[variant] = (Unk73b470Item *)(*stream - 0x10);
            }
            Unk73b470ItemInit(record.cursor[variant], 0x80, 3,
                              scene->materials[object->material_ids[i]]);
            record.cursor[variant][1] =
                display->items[object->item_indices[i] - 1];
            record.cursor[variant][2] = display->items[object->item_indices[i]];
            Unk73b470ItemSetCall(&record.cursor[variant][1]);
            Unk73b470ItemSetCall(&record.cursor[variant][2]);
            record.cursor[variant] += 3;
          }
        }
      }
    }
    while (display->fade_levels[clip] != 0.0f) {
      ++clip;
    }
    ++instance;
  }
  FUN_0073b110((Unk73b110Item *)display, 0, 0);
  for (set = 0; set < render_set_count; ++set) {
    Unk73b470Record &record = render_sets[set];
    for (i32 variant = 0; variant < 2; ++variant) {
      Unk73b470List *list = record.lists[variant];
      if (record.first[variant] != 0) {
        ((VARIPTR * (*)(struct Unk006f16d0Item *, i32))
             NuDisplayListLinkItems)((Unk006f16d0Item *)list, 1);
        {
          Unk73b470List *list_ = list;
          u8 type = 0x80;
          void *next = scene->materials[0];
          list_->items->type = type;
          Unk73b470ItemSetCall(list_->items);
          list_->items->next = next;
          list_->items++;
        }
        {
          Unk73b470List *list = record.lists[variant];
          void *next = record.first[variant];
          Unk73b470Item *item = record.cursor[variant];
          list->mtl_last->next = next;
          Unk73b470Item *target = &list->dynamic_geometry[1];
          item->type = 0x8d;
          item->next = target;
          item->id = 1;
          list->mtl_last = item;
        }
      }
    }
  }
}

extern "C" void PCDeviceSetRenderState(i32 state, u32 value);

// FUNCTION: LEGOBATMAN 0x0073b9c0
void NuDeferredFilterGen::render() {
  PCEffectTexView *tex = ((PCEffectTexView *)g_d3dCoreGrab.textures[0]);
  i32 mode = g_unk029dcc24;
  UnkRenderTexFilter *b = ((UnkRenderTexFilter *)g_d3dCoreGrab.textures[2]);
  UnkRenderTexFilter *a =
      (UnkRenderTexFilter *)((Unk6f3d80Tex *)g_d3dCoreGrab.textures[1]);
  UnkRenderTexFilter *c =
      (UnkRenderTexFilter *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]) != 0
          ? (UnkRenderTexFilter *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2])
          : ((UnkRenderTexFilter *)g_d3dCoreGrab.textures[3]);
  i32 width;
  NuMovieGrabClear(0x800, 0, 1.0f);
  char ok = (char)((Unk0073a920 *)this)->Run((i32)a, (i32)c);
  FUN_006f49e0(mode);
  if (mode == 3) {
    Nu3dSetShaders((Unk006fe540Shaders *)g_unk029f3e2c);
    if (tex != 0) {
      u32 *s = PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex);
      if (((int *)PCDeviceSamplerInvalidation)[0] != (i32)s[0] ||
          ((int *)PCDeviceSamplerInvalidation)[1] != (i32)s[1]) {
        PCGraphicsSetSamplerTuple(
            0, PCGraphicsEffectTextureSampler((UnkGraphicsRenderTexture *)tex));
      }
    }
    PCGraphicsBindEffectTexture(tex, 0);
    FUN_006e84a0();
  }
  i32 w = 0;
  i32 h = 0;
  Unk_006ea580(&w, &h);
  i32 filter;
  width = PCGraphicsEffectTextureWidth((struct GRAPHICS_RENDER_TEXTURE *)b);
  if (width == w &&
      PCGraphicsEffectTextureHeight((struct GRAPHICS_RENDER_TEXTURE *)b) == h) {
    filter = 1;
  } else {
    filter = 2;
  }
  PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)a, 1, 1, 0);
  PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)b, filter,
                                         filter, 0);
  PCGraphicsEffectTextureSetFilterFields((struct nueffecttex_s *)c, 1, 1, 0);
  ((DeferredItemList *)this)->FUN_00708c80((i32)b, (i32)a, (i32)c);
  if (ok != 0) {
    ((DeferredItemList *)this)->FUN_00708a40((i32)b, (i32)a, (i32)c);
  }
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 6);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0x34, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0073bb60
void NuGScnRndr(NUGSCN *scene) {
  if (scene->additional_scenes != NULL && scene->frame_reset_marker > 0) {
    NuDisplaySceneRndr(
        scene->additional_scenes[scene->frame_reset_marker - 1]->display_list);
  } else {
    NuDisplaySceneRndr(scene->display_list);
  }
  ++scene->frame_reset_marker;
}

// FUNCTION: LEGOBATMAN 0x0073bbb0
void FUN_0073bbb0(Unk73b470Shadows *shadows, Unk73b470Scene *scene) {
  shadows->FUN_0073b470(scene);
}

// GLOBAL: LEGOBATMAN 0x00897df0
extern const NUMTX g_unk00897df0;
// GLOBAL: LEGOBATMAN 0x009a7830
extern char *g_unk009a7830;
// GLOBAL: LEGOBATMAN 0x009a7878
extern f32 g_unk009a7878[3];
// GLOBAL: LEGOBATMAN 0x009a7888
extern i16 g_unk009a7888[32];

// GLOBAL: LEGOBATMAN 0x00897df0
extern const NUMTX g_unk00897df0 = {0.5f, 0.0f, 0.0f, 0.0f, 0.0f, -0.5f,
                                    0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.0f,
                                    0.5f, 0.5f, 0.5f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a7830
char *g_unk009a7830 = "Dynamic Material Display Scene";
// GLOBAL: LEGOBATMAN 0x009a7878
f32 g_unk009a7878[3] = {0.0f, 1.0f, 0.0f};
// GLOBAL: LEGOBATMAN 0x009a7888
i16 g_unk009a7888[32] = {0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10,
                         11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21,
                         22, 23, 24, 25, 26, 27, 28, 29, 30, 31};
