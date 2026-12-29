// nu2api/nu3d/nuspecial_unk.cpp: NuSpecial* handle API, between the
// nuanim_gen.cpp (0x0070b350) and nutexanm_gen.cpp (0x00711580) anchors.

#include "../nu2api_types.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../numath/nuvec_api.h"
#include "nu3d_types.h"
#include "nudynamiclight_unk.h"
#include "nuqfnt.h"
#include "nurndrstat.h"
#include "nuspecial.h"
#include "nutexanm.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The whole of a scene's nudisplay_list_s. Not in nuspecial.h: the extra
// members there change the code of other files.
struct NuDisplayListData {
  unsigned char pad0[0x0c];
  float *fade_ranges; // 0x0c
  int clip_count;     // 0x10
  unsigned char pad14[0x28 - 0x14];
  float *fade_levels; // 0x28
  unsigned char pad2c[0x44 - 0x2c];
  struct nuvec4_s *clip_bounds;    // 0x44
  unsigned char *visibility_flags; // 0x48, per instance, bit 0 = visible
  unsigned char pad4c[0x50 - 0x4c];
  struct numtl_s **display_materials; // 0x50
  unsigned char pad54[0x60 - 0x54];
  int sort_count;                // 0x60
  struct nusortpri_s *sort_pris; // 0x64
  unsigned char pad68[0x6c - 0x68];
  int nspecials;              // 0x6c
  NUDISPLAYSPECIAL *specials; // 0x70
  union {
    unsigned int render_flags; // 0x74: bit 2 clipped
    struct {
      unsigned int flags_74 : 5;
      unsigned int material_layer_mask : 8; // 0x74 bit 5
    };
    struct {
      unsigned char pad74[2];
      unsigned char instance_visibility_enabled; // 0x76, bit 0
    };
  };
  struct Unk73b110Item *gscene; // 0x78
  unsigned char pad7c[0x80 - 0x7c];
  struct nuglobalrndrstate_s *local_state; // 0x80
};

struct NuTexAnmNode;

// GLOBAL: LEGOBATMAN 0x009a247c
float nuspecial_const_alpha = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a2480
nuvec_s nuspecial_const_tint = {1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x009a248c
int nuspecial_clip_state = -1;
// GLOBAL: LEGOBATMAN 0x029f3f08
int nuspecial_const_alpha_enabled = 0;
// GLOBAL: LEGOBATMAN 0x029f3f0c
int nuspecial_const_tint_enabled = 0;
// GLOBAL: LEGOBATMAN 0x029f3f10
unsigned int nuspecial_draw_state = 0;
// GLOBAL: LEGOBATMAN 0x029f3f14
int nuspecial_vertex_noffsets = 0;
// GLOBAL: LEGOBATMAN 0x029f3f18
unsigned int nuspecial_vertex_offsets = 0;
// GLOBAL: LEGOBATMAN 0x029f3f1c
void *nuspecial_vertex_states = 0;
// GLOBAL: LEGOBATMAN 0x029f3f20
i32 g_unk029f3f20 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f2c
f32 nuqfnt_space_width = 0.0f;
// GLOBAL: LEGOBATMAN 0x029f3f30
vufnt_s *system_qfont = 0;
// GLOBAL: LEGOBATMAN 0x029f3f38
u32 NuQFntMode = 0;
// GLOBAL: LEGOBATMAN 0x029f3f40
i32 g_unk029f3f40 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f4c
PC_TEXTURE_ANIM_LIST *ntal_first = 0;
// GLOBAL: LEGOBATMAN 0x029f3f50
extern NuTexAnmNode *g_nta_free;

// GLOBAL: LEGOBATMAN 0x029f3f04
extern int special_debug;

// First half addresses: the unit uses these before the special objects.
#include "../numath/numtx_api.h"
#include "../numath/nuplane.h"
#include "../numath/nuvec4.h"

// FUNCTION: LEGOBATMAN 0x0070eda0
// Merged from nuanim_gen.cpp as a static so the 0x70ee40 caller below makes a
// direct same-TU call (the original is static; the extern decl was removed).
// The guard's empty debug hook is the static NuDebugUnk006fced0 above: VC8
// keeps the call and knows it clobbers nothing, so it holds the zero in eax
// across it -- matching the original's register allocation byte for byte.
static i32 NuSpecialFindDisplay(nugscn_s *scene, nuhspecial_s *handle,
                                char *name, i32 report_missing) {
  NUDISPLAYSPECIAL *special;
  i32 index;
  if (scene == NULL) {
    return 0;
  }
  special = scene->display_list->specials;
  for (index = 0; index < scene->display_list->nspecials; ++index, ++special) {
    if (NuStrICmp(name, special->name) == 0) {
      handle->scene = scene;
      handle->display_special = special;
      handle->special = NULL;
      return 1;
    }
  }
  if (report_missing != 0 && special_debug != 0) {
    NuDebugUnk006fced0(name);
  }
  handle->scene = NULL;
  handle->special = NULL;
  handle->display_special = NULL;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070ee40
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 unused) {
  int i;
  nuspecial_s *sp;
  if (!scene || !name) {
    out->scene = 0;
    out->special = 0;
    out->display_special = 0;
    return 0;
  }
  if (scene->display_list)
    return NuSpecialFindDisplay(scene, out, name, 1);
  sp = scene->specials;
  for (i = 0; i < scene->special_count; i++, sp++) {
    if (NuStrICmp(name, sp->name) == 0) {
      out->scene = scene;
      out->special = sp;
      out->display_special = 0;
      return 1;
    }
  }
  out->scene = 0;
  out->special = 0;
  out->display_special = 0;
  return 0;
}

extern i32 NuStrICmpWC(char *pattern, char *name, char *wildcards);

// FUNCTION: LEGOBATMAN 0x0070eee0
static int NuSpecialFindMultiWC(nuhspecial_s *dest, nugscn_s *scene,
                                char (*wildcards)[20], char *pattern,
                                int capacity, int flags) {
  int count = 0;
  int index = 0;
  NUDISPLAYSPECIAL *special = scene->display_list->specials;
  for (; index < scene->display_list->nspecials; index++, special++) {
    int result;
    if (wildcards != NULL) {
      result = NuStrICmpWC(pattern, special->name, *wildcards);
    } else {
      result = NuStrICmpWC(pattern, special->name, NULL);
    }
    if (result == 0) {
      if (dest != NULL) {
        dest->scene = scene;
        dest->display_special = special;
        dest->special = NULL;
        dest++;
      }
      if (wildcards != NULL) {
        wildcards++;
      }
      if (++count >= capacity)
        return count;
    }
  }
  if (flags != 0 && special_debug != 0)
    NuDebugUnk006fced0(pattern);
  return count;
}
// FUNCTION: LEGOBATMAN 0x0070efa0
int NuSpecialFindWildcards(nugscn_s *scene, nuhspecial_s *dest,
                           char (*wildcards)[20], char *pattern, int capacity,
                           int flags) {
  int count;
  NUDISPLAYSPECIAL *display_special = NULL;
  if (scene != NULL) {
    nuspecial_s *special;
    int index;
    if (scene->display_list != NULL)
      return NuSpecialFindMultiWC(dest, scene, wildcards, pattern, capacity,
                                  flags);
    special = scene->specials;
    count = 0;
    for (index = 0; index < scene->special_count;
         ++index, ++special, ++display_special) {
      int result;
      if (wildcards != NULL) {
        result = NuStrICmpWC(pattern, special->name, *wildcards);
      } else {
        result = NuStrICmpWC(pattern, special->name, NULL);
      }
      if (result == 0) {
        if (dest != NULL) {
          dest->scene = scene;
          dest->special = special;
          dest->display_special =
              scene->display_list != NULL ? display_special : NULL;
          ++dest;
        }
        if (wildcards != NULL) {
          ++wildcards;
        }
        if (++count >= capacity)
          return count;
      }
    }
    if (flags != 0 && special_debug != 0)
      NuDebugUnk006fced0(pattern);
    return count;
  }
  NuDebugUnk006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f0a0
static int NuSpecialFindMulti(nuhspecial_s *dest, nugscn_s *scene,
                              char *pattern, int capacity, int flags) {
  int count = 0;
  int index = 0;
  NUDISPLAYSPECIAL *special = scene->display_list->specials;
  for (; index < scene->display_list->nspecials; index++, special++) {
    if (NuStrIStr(special->name, pattern) != NULL) {
      dest->scene = scene;
      dest->display_special = special;
      dest->special = NULL;
      count++;
      dest++;
      if (count >= capacity)
        return count;
    }
  }
  if (flags != 0 && special_debug != 0)
    NuDebugUnk006fced0(pattern);
  return count;
}

// FUNCTION: LEGOBATMAN 0x0070f130
int NuSpecialFindSubstr(nugscn_s *scene, nuhspecial_s *dest, char *pattern,
                        int capacity, int flags) {
  int count;
  NUDISPLAYSPECIAL *display_special = NULL;
  if (scene != NULL) {
    nuspecial_s *special;
    int index;
    if (scene->display_list != NULL)
      return NuSpecialFindMulti(dest, scene, pattern, capacity, flags);
    special = scene->specials;
    count = 0;
    for (index = 0; index < scene->special_count;
         ++index, ++special, ++display_special) {
      if (NuStrIStr(special->name, pattern) != NULL) {
        dest->scene = scene;
        dest->special = special;
        dest->display_special =
            scene->display_list != NULL ? display_special : NULL;
        ++dest;
        if (++count >= capacity)
          return count;
      }
    }
    if (flags != 0 && special_debug != 0)
      NuDebugUnk006fced0(pattern);
    return count;
  }
  NuDebugUnk006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f210
i32 NuSpecialTestAnim(nuhspecial_s *special) {
  if (special->display_special != NULL) {
    if (special->display_special->instance_animation != (nuinstanim_s *)-1 &&
        special->display_special->instance_animation != NULL) {
      return 1;
    }
  } else if (special->special != NULL &&
             special->special->instance->animation != NULL) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f250
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp) {
  if (sp->display_special)
    return (nuvec_s *)&sp->display_special->instance_mtx.m30;
  if (sp->special)
    return &sp->special->pos;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f270
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp) {
  nuinstance_s *info;
  nuinstanim_s *anim;
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return (nuvec_s *)&anim->mtx.m30;
    return (nuvec_s *)&sp->display_special->draw_mtx.m30;
  }
  if (sp->special) {
    info = sp->special->instance;
    if (info->animation)
      return (nuvec_s *)&info->animation->mtx.m30;
    return (nuvec_s *)&info->mtx.m30;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f2b0
numtx_s *NuSpecialGetMtx(nuhspecial_s *sp) {
  if (sp->display_special != 0)
    return (numtx_s *)sp->display_special;
  return (numtx_s *)sp->special;
}

// FUNCTION: LEGOBATMAN 0x0070f2c0
void NuSpecialSetMtx(nuhspecial_s *sp, numtx_s *matrix) {
  if (sp->display_special != 0)
    sp->display_special->instance_mtx = *matrix;
  else
    *(numtx_s *)sp->special = *matrix;
}

// FUNCTION: LEGOBATMAN 0x0070f2e0
void *NuSpecialGetAppData(nuhspecial_s *sp) {
  if (sp->display_special != 0)
    return sp->display_special->app_data;
  return sp->special->app_data;
}

// FUNCTION: LEGOBATMAN 0x0070f300
void NuSpecialSetAppData(nuhspecial_s *sp, void *data) {
  if (sp->display_special != 0)
    sp->display_special->app_data = data;
  else
    sp->special->app_data = data;
}

// FUNCTION: LEGOBATMAN 0x0070f330
char *NuSpecialGetName(nuhspecial_s *sp) {
  if (sp == 0)
    return 0;
  if (sp->display_special != 0)
    return sp->display_special->name;
  return sp->special != 0 ? sp->special->name : 0;
}

// FUNCTION: LEGOBATMAN 0x0070f360
void NuSpecialVertexStates(void *states) {
  nuspecial_vertex_states = states;
  ++render_state.global_id;
  ++render_state.vertex_groups_id;
}

// FUNCTION: LEGOBATMAN 0x0070f380
void NuSpecialVertexOffsets(int count, unsigned int offsets) {
  nuspecial_vertex_offsets = offsets;
  nuspecial_vertex_noffsets = count;
}

// FUNCTION: LEGOBATMAN 0x0070f3a0
int NuSpecialExistsFn(nuhspecial_s *sp) {
  if (sp && (sp->special || sp->display_special))
    return 1;
  return 0;
}

struct Unk73a000Material;
// GLOBAL: LEGOBATMAN 0x029f3f68
extern Unk73a000Material **nurndr_forced_mtl_table;

// GLOBAL: LEGOBATMAN 0x029f3f6c
extern int nurndr_nforced_mtls;

// FUNCTION: LEGOBATMAN 0x0070f3c0
void NuSpecialMtlMap(int count, void **materials) {
  if (count == 0) {
    (*(void ***)&nurndr_forced_mtl_table) = 0;
    nuspecial_draw_state &= ~4;
  } else {
    nuspecial_draw_state |= 4;
    (*(void ***)&nurndr_forced_mtl_table) = materials;
    nurndr_nforced_mtls = count;
  }
}

// GLOBAL: LEGOBATMAN 0x029f3f64
extern void *nurndr_forced_mtl;

// FUNCTION: LEGOBATMAN 0x0070f3f0
void NuSpecialForceMtl(void *material) {
  if (material != 0) {
    nuspecial_draw_state |= 8;
    nurndr_forced_mtl = material;
  } else {
    nuspecial_draw_state &= ~8;
    nurndr_forced_mtl = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0070f420
void NuSpecialMtl(void *material) { nurndr_forced_mtl = material; }

void RndrStateSetConstAlphaTint(u8 a, u8 b, f32 c, nuvec_s *v_);

// FUNCTION: LEGOBATMAN 0x0070f430
void NuSpecialConstAlpha(int enabled, float alpha) {
  if (enabled != 0) {
    nuspecial_const_alpha = alpha;
    nuspecial_draw_state |= 1;
  } else {
    enabled = 0;
    nuspecial_draw_state &= ~1;
  }
  nuspecial_const_alpha_enabled = enabled;
  ((void (*)(int, int, float, nuvec_s *))RndrStateSetConstAlphaTint)(
      nuspecial_const_alpha_enabled, nuspecial_const_tint_enabled,
      nuspecial_const_alpha, &nuspecial_const_tint);
}

// FUNCTION: LEGOBATMAN 0x0070f480
// one swap: orig zeroes ecx before the draw_state &= ~2, ours after.
void NuSpecialConstTint(int enabled, nuvec_s *tint) {
  if (enabled != 0) {
    nuspecial_const_tint_enabled = enabled;
    nuspecial_const_tint = *tint;
    nuspecial_draw_state |= 2;
  } else {
    nuspecial_const_tint_enabled = 0;
    nuspecial_draw_state &= ~2;
  }
  ((void (*)(int, int, float, nuvec_s *))RndrStateSetConstAlphaTint)(
      nuspecial_const_alpha_enabled, nuspecial_const_tint_enabled,
      nuspecial_const_alpha, &nuspecial_const_tint);
}

void RndrStateSetReflection(i32 reflection);

// FUNCTION: LEGOBATMAN 0x0070f4f0
extern "C" void NuSpecialReflection(i32 reflection) {
  g_unk029f3f20 = reflection;
  RndrStateSetReflection(reflection);
}

// from saga nu2api/nu3d/nuspecial.cpp
// FUNCTION: LEGOBATMAN 0x0070f510
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible) {
  nuhspecial_s *special = (nuhspecial_s *)special_ptr;
  if (special == NULL || special->scene == NULL)
    return;
  if (special->special != NULL) {
    if (special->special->instance != NULL)
      special->special->instance->visible = visible;
    if (visible != 0)
      special->special->flags |= 0x200;
    else
      special->special->flags &= ~0x200;
    return;
  }
  NUDISPLAYSPECIAL *display = special->display_special;
  if (display == NULL)
    return;
  if (visible != 0) {
    display->flags |= 0x202;
    if (special->scene->display_list->instance_visibility_enabled & 1)
      special->scene->display_list->visibility_flags[display->instance_ix] |= 1;
  } else {
    special->display_special->flags &= ~2;
    special->display_special->flags &= ~0x200;
    if (special->scene->display_list->instance_visibility_enabled & 1)
      special->scene->display_list->visibility_flags[display->instance_ix] &=
          ~1;
  }
}

// FUNCTION: LEGOBATMAN 0x0070f5d0
void NuSpecialSetCollision(nuhspecial_s *sp, int on) {
  if (sp && sp->scene) {
    if (sp->special) {
      if (on)
        sp->special->flags |= 0x200;
      else
        sp->special->flags &= ~0x200;
    } else if (sp->display_special) {
      if (on)
        sp->display_special->flags |= 0x200;
      else
        sp->display_special->flags &= ~0x200;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0070f630
int NuSpecialGetCollision(nuhspecial_s *sp) {
  if (sp && sp->scene) {
    if (sp->special)
      return sp->special->flags & 0x200;
    if (sp->display_special)
      return sp->display_special->flags & 0x200;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f670
int NuSpecialGetVisibilityFn(nuhspecial_s *sp) {
  if (sp->scene) {
    if (sp->special)
      return sp->special->instance->flags & 1;
    if (sp->display_special)
      return (sp->display_special->flags >> 1) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f6a0
void NuSpecialSetNoVisiTest(nuhspecial_s *special, int enabled) {
  if (special->scene == 0)
    return;
  if (special->special != 0) {
    special->special->instance->no_visibility_test = enabled;
    return;
  }
  if (special->display_special == 0)
    return;
  if (enabled != 0)
    special->display_special->flags |= 0x80;
  else
    special->display_special->flags &= ~0x80;
}

// FUNCTION: LEGOBATMAN 0x0070f6f0
int NuSpecialGetNoVisiTestFn(nuhspecial_s *special) {
  if (special->scene == 0)
    return 0;
  if (special->special != 0)
    return special->special->instance->no_visibility_test;
  NUDISPLAYSPECIAL *display = special->display_special;
  return display != 0 ? display->flags & 0x80 : 0;
}

// FUNCTION: LEGOBATMAN 0x0070f730
void NuSpecialSetOnScreen(nuhspecial_s *special, int enabled) {
  if (special->scene == 0)
    return;
  if (special->special != 0) {
    special->special->instance->on_screen = enabled;
    return;
  }
  if (special->display_special == 0)
    return;
  if (enabled != 0)
    special->display_special->flags |= 4;
  else
    special->display_special->flags &= ~4;
}

// FUNCTION: LEGOBATMAN 0x0070f780
int NuSpecialGetOnScreenFn(nuhspecial_s *special) {
  if (special->scene) {
    if (special->special)
      return special->special->instance->on_screen;
    if (special->display_special)
      return 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0070f7b0
int NuSpecialGetNumSpecials(nugscn_s *scene) {
  if (scene->special_count != 0)
    return scene->special_count;
  if (scene->display_list != 0 && scene->display_list->nspecials != 0)
    return scene->display_list->nspecials;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f7d0
int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags) {
  if (scene->specials != 0) {
    special->scene = scene;
    special->special = scene->specials;
    special->display_special = 0;
    return 1;
  }
  if (scene->display_list->nspecials != 0) {
    special->scene = scene;
    special->special = 0;
    special->display_special = scene->display_list->specials;
    return 1;
  }
  special->scene = 0;
  special->special = 0;
  special->display_special = 0;
  if (flags != 0)
    NuDebugUnk006fced0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f830
void NuSpecialGetNext(nuhspecial_s *special) {
  if (special->special != 0)
    special->special++;
  else if (special->display_special != 0)
    special->display_special++;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070f860
i32 NuSpecialGetInstanceix(nuhspecial_s *handle) {
  i32 i;
  if (handle->special != NULL) {
    for (i = 0; i < handle->scene->num_instances; ++i) {
      if (&handle->scene->instances[i] ==
          ((nuspecial_s *)handle->special)->instance) {
        return i;
      }
    }
    return -1;
  }
  if (handle->display_special != NULL) {
    return handle->display_special->instance_ix;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0070f8b0
int NuSpecialNumMtls(nuhspecial_s *special) {
  int count = 0;
  nuspecial_s *legacy = special->special;
  if (legacy != 0) {
    nugobject_s *object =
        special->scene->objects[legacy->instance->object_index];
    while (object->next != 0)
      object = object->next;
    for (numtllink_s *link = object->materials; link != 0; link = link->next)
      ++count;
    return count;
  }
  if (special->display_special != 0) {
    NUDISPLAYSPECIAL *display = special->display_special;
    int level = 0;
    while (display->clip_range[level] != 0.0f)
      ++level;
    return display->clip_objects[level].f0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f930
extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index) {
  nuspecial_s *legacy = special->special;
  if (legacy != 0) {
    nugobject_s *object =
        special->scene->objects[legacy->instance->object_index];
    while (object->next != 0)
      object = object->next;
    numtllink_s *link = object->materials;
    while (index != 0) {
      if (link == 0)
        return 0;
      --index;
      link = link->next;
    }
    return link->material;
  } else if (special->display_special != 0) {
    NUDISPLAYSPECIAL *display = special->display_special;
    int level = 0;
    while (display->clip_range[level] != 0.0f)
      ++level;
    return ((NuDisplayListData *)special->scene->display_list)
        ->display_materials[display->clip_objects[level].material_ids[index]];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070f9e0
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max) {
  if (special->special != 0) {
    nugobject_s *object =
        special->scene->objects[special->special->instance->object_index];
    while (object->next != 0)
      object = object->next;
    *min = object->min;
    *max = object->max;
  } else if (special->display_special != 0) {
    min->x = special->display_special->min.x;
    min->y = special->display_special->min.y;
    min->z = special->display_special->min.z;
    max->x = special->display_special->max.x;
    max->y = special->display_special->max.y;
    max->z = special->display_special->max.z;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fa90
extern "C" void NuSpecialSetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max) {
  if (special->special != 0) {
    nugobject_s *object;
    for (object =
             special->scene->objects[special->special->instance->object_index];
         object != 0; object = object->next) {
      object->min = *min;
      object->max = *max;
    }
  } else {
    special->display_special->min = *min;
    special->display_special->max = *max;
  }
}

// FUNCTION: LEGOBATMAN 0x0070fb20
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius) {
  nuvec_s *c;
  if (sp->special) {
    *radius = sp->scene->objects[sp->special->instance->object_index]->radius;
    c = &sp->scene->objects[sp->special->instance->object_index]->center;
    *center = *c;
  } else {
    c = &sp->display_special->center;
    *center = *c;
    *radius = sp->display_special->radius;
  }
}

// FUNCTION: LEGOBATMAN 0x0070fba0
float NuSpecialGetOriginRadius(nuhspecial_s *sp) {
  if (sp->special)
    return sp->scene->objects[sp->special->instance->object_index]
        ->origin_radius;
  return NuVecMag(&sp->display_special->center) + sp->display_special->radius;
}

// FUNCTION: LEGOBATMAN 0x0070fbf0
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp) {
  nuinstanim_s *anim;
  if (sp->special) {
    anim = sp->special->instance->animation;
    if (anim)
      return &anim->mtx;
    return &sp->special->instance->mtx;
  }
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return &anim->mtx;
    return &sp->display_special->draw_mtx;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fc30
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special) {
  if (special->special != 0)
    return (numtx_s *)special->special->instance;
  if (special->display_special != 0)
    return &special->display_special->draw_mtx;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fc50
void NuSpecialSetInstanceMtx(nuhspecial_s *special, numtx_s *matrix) {
  if (special != 0 && special->scene != 0 && special->special != 0)
    *(numtx_s *)special->special->instance = *matrix;
}

i32 NuCameraClipTestExtents(nuvec_s *min, nuvec_s *max, numtx_s *world,
                            f32 far_clip, i32 clip_screen);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fc80
i32 NuSpecialClipTestExtents(nuhspecial_s *special, numtx_s *matrix) {
  if (special->special != NULL) {
    return NuCameraClipTestExtents(
        &special->scene->objects[special->special->instance->object_index]->min,
        &special->scene->objects[special->special->instance->object_index]->max,
        matrix, 0.0f, 0);
  }
  return NuCameraClipTestExtents(&special->display_special->min,
                                 &special->display_special->max, matrix, 0.0f,
                                 0);
}

// FUNCTION: LEGOBATMAN 0x0070fce0
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp) {
  nuinstanim_s *anim;
  if (sp->special)
    return sp->special->instance->animation;
  if (sp->display_special) {
    anim = sp->display_special->instance_animation;
    if (anim != (nuinstanim_s *)-1 && anim)
      return anim;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fd10
int NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b) {
  if (a->special && a->special == b->special)
    return 1;
  if (a->display_special && a->display_special == b->display_special)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0070fd40
void NuSpecialClear(nuhspecial_s *special) {
  special->scene = 0;
  special->special = 0;
  special->display_special = 0;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuprim_vertex_group_source_s { // size 0x8
  u8 count;                                   // 0x0
  u8 block_count;                             // 0x1
  u8 flags;                                   // 0x2
  u8 unknown_03;                              // 0x3
  i8 *values;                                 // 0x4
} NUPRIM_VERTEX_GROUP_SOURCE;

struct Unk0072d730Clip {
  i32 material_count;
  i32 *material_ids;
};
struct Unk0072d730Display {
  char pad0[0xb0];
  Unk0072d730Clip *clip_objects;
};
struct Unk0072d730List {
  char pad0[0x50];
  Mtl727b60 **display_materials;
};
struct Unk0072d730Scene {
  char pad0[0x110];
  Unk0072d730List *display_list;
};
struct Unk0072d730Handle {
  Unk0072d730Scene *scene;
  void *special;
  Unk0072d730Display *display_special;
};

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

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nuspecial_legacy_s { // size 0x4c
  NUMTX matrix;                     // 0x00
  struct nuinstance_s *instance;    // 0x40
  char *name;                       // 0x44
  u32 flags;                        // 0x48
} NUSPECIAL_LEGACY;

#define NUSPECIAL_LEGACY_OF(handle) ((NUSPECIAL_LEGACY *)(handle)->special)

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

struct SetMtxM {
  f32 m[16];
};
struct SetMtxDisplay {
  char p[0x40];
  SetMtxM draw_matrix;
  char p2[0xb8 - 0x80];
  u32 flags;
};
struct SetMtxLegacy {
  char p[0x40];
  SetMtxM *matrix;
};
struct SetMtxList {
  char p[0x76];
  u8 vis;
};
struct SetMtxScene {
  char p[0x110];
  SetMtxList *display_list;
};
struct SetMtxSpecial {
  SetMtxScene *scene;
  SetMtxLegacy *special;
  SetMtxDisplay *display_special;
};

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
struct SetPosList {
  char pad0[0x76];
  u8 vis;
};
struct SetPosDisplay {
  char pad0[0x70];
  f32 x, y, z;
  char pad1[0xb8 - 0x7c];
  u32 flags;
};

struct SetPosInstance {
  char pad0[0x30];
  f32 x, y, z;
};
struct SetPosLegacy {
  char pad0[0x40];
  SetPosInstance *instance;
};
struct SetPosScene {
  char pad0[0x110];
  SetPosList *display_list;
};
struct SetPosSpecial {
  SetPosScene *scene;
  SetPosLegacy *special;
  SetPosDisplay *display_special;
};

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

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fd50
NUPRIM_VERTEX_GROUP_SOURCE *NuVertexStatesCreate(VARIPTR *buffer, i32 count) {
  NUPRIM_VERTEX_GROUP_SOURCE *states;
  i32 blocks;
  i32 size;
  i32 i;
  states = (NUPRIM_VERTEX_GROUP_SOURCE *)((buffer->addr + 3) & ~3);
  buffer->addr = ((buffer->addr + 3) & ~3) + sizeof(NUPRIM_VERTEX_GROUP_SOURCE);
  states->count = (u8)count;
  states->flags = 0;
  blocks = count / 16;
  if (count % 16 != 0) {
    ++blocks;
  }
  states->block_count = (u8)blocks;
  states->values = (i8 *)((buffer->addr + 15) & ~15);
  size = blocks * 16;
  buffer->addr = ((buffer->addr + 15) & ~15) + size;
  for (i = 0; i < size; ++i) {
    states->values[i] = 0;
  }
  return states;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0070fdd0
void NuVertexStatesSetGroupState(NUPRIM_VERTEX_GROUP_SOURCE *states, i32 group,
                                 i32 value) {
  states->values[group] = (i8)value;
}

// FUNCTION: LEGOBATMAN 0x0070fdf0
int NuSpecialSetClipping(int enabled, int state) {
  int previous = nuspecial_clip_state;
  if (enabled == 0)
    nuspecial_clip_state = -1;
  else
    nuspecial_clip_state = state;
  return previous;
}

// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

// FUNCTION: LEGOBATMAN 0x0070fe20
void NuSpecialAddShadowLight(nulight_s *light) {
  if (nuspecial_nshadowlights < 4 && light->enabled != 0 &&
      light->shadow_active == 0 && light->casts_shadow != 0) {
    light->shadow_active = 1;
    nuspecial_shadowlights[nuspecial_nshadowlights++] = light;
    nuspecial_shadowLightHaveClipOverrides = 0;
    ((InstSurfSlots *)&nuspecial_shadow_manager)->Add((InstSurfSlot *)light);
  }
}

// GLOBAL: LEGOBATMAN 0x029df970
extern unsigned char g_dynamicLightUsed[20];

// GLOBAL: LEGOBATMAN 0x029f8ef0
extern NuDynamicLight g_dynamicLights[20];

// FUNCTION: LEGOBATMAN 0x0070fe80
void Unk_0070fe80(void) {
  for (int i = 0; i != 20; i++) {
    nulight_s *light =
        g_dynamicLightUsed[i] ? (nulight_s *)&g_dynamicLights[i] : 0;
    if (light != 0 && light->enabled != 0 && light->casts_shadow != 0)
      NuSpecialAddShadowLight(light);
  }
}

// FUNCTION: LEGOBATMAN 0x0070fed0
void NuSpecialClearShadowLights(void) {
  for (int i = 0; i != nuspecial_nshadowlights; i++)
    nuspecial_shadowlights[i]->shadow_active = 0;
  nuspecial_shadowLightHaveClipOverrides = 0;
  nuspecial_nshadowlights = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ff10
int NuSpecialGetActiveShadowLights(void) { return nuspecial_nshadowlights; }

// FUNCTION: LEGOBATMAN 0x0070ff20
int NuSpecialHasActiveShadowLights(void) { return nuspecial_nshadowlights > 0; }

// FUNCTION: LEGOBATMAN 0x0070ff30
nulight_s *NuSpecialGetShadowLight(int index) {
  return nuspecial_shadowlights[index];
}

// FUNCTION: LEGOBATMAN 0x0070ff40
int NuSpecialHaveShadowClipTestResults(void) {
  return nuspecial_shadowLightHaveClipOverrides;
}

// FUNCTION: LEGOBATMAN 0x0070ff50
int NuSpecialGetShadowClipTestResult(int index) {
  if (nuspecial_shadowLightHaveClipOverrides == 0)
    return -1;
  return nuspecial_shadowLightClipOverrides[index];
}

// FUNCTION: LEGOBATMAN 0x0070ff70
void NuSpecialClearShadowClipTestResults(void) {
  nuspecial_shadowLightHaveClipOverrides = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ff80
void NuSpecialSetShadowClipTestResultsOff(void) {
  nuspecial_shadowLightHaveClipOverrides = 1;
  nuspecial_shadowLightClipOverrides[0] = 0;
  nuspecial_shadowLightClipOverrides[1] = 0;
  nuspecial_shadowLightClipOverrides[2] = 0;
  nuspecial_shadowLightClipOverrides[3] = 0;
}

// FUNCTION: LEGOBATMAN 0x0070ffb0
void NuSplineList(nugscn_s *scene) {
  if (scene != 0) {
    nugspline_s *spline = scene->splines;
    for (int i = 0; i < scene->spline_count; i++, spline++)
      NuDebugUnk006fced0(i, spline->name);
  }
}

// FUNCTION: LEGOBATMAN 0x0070ffe0
nugspline_s *NuSplineFind(nugscn_s *scene, char *name) {
  int i;
  nugspline_s *s;
  if (scene) {
    s = scene->splines;
    for (i = 0; i < scene->spline_count; i++, s++) {
      if (NuStrICmp(name, s->name) == 0)
        return s;
    }
  }
  return 0;
}

int NuStrNICmp(const char *a, const char *b, int n);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710030
i32 NuSplineFindAllSub(nugscn_s *scene, char *name, nugspline_s **results,
                       i32 capacity) {
  i32 count;
  nugspline_s *spline;
  i32 index;
  if (capacity <= 0 || scene == NULL) {
    return 0;
  }
  count = 0;
  spline = scene->splines;
  for (index = 0; index < scene->spline_count; ++spline, ++index) {
    if (NuStrIStr(spline->name, name) != NULL) {
      results[count++] = spline;
      if (count >= capacity) {
        return count;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00710090
int NuSplineFindAllBeg(nugscn_s *scene, char *name, nugspline_s **results,
                       int capacity) {
  if (capacity <= 0 || scene == 0)
    return 0;
  int count = 0;
  nugspline_s *spline = scene->splines;
  for (int i = 0; i < scene->spline_count; spline++, i++) {
    if (NuStrNICmp(name, spline->name, -1) == 0) {
      results[count++] = spline;
      if (count >= capacity)
        break;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x007100f0
nugspline_s *NuSplineFindNextBeg(nugscn_s *scene, char *name,
                                 nugspline_s *previous) {
  if (scene == 0)
    return 0;
  nugspline_s *spline = previous + 1;
  if (previous == 0)
    spline = scene->splines;
  nugspline_s *end = scene->splines + scene->spline_count;
  for (; spline < end; spline++) {
    if (NuStrNICmp(name, spline->name, -1) == 0)
      return spline;
  }
  return 0;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710150
void NuSplineGetRandomPoint(nugspline_s *spline, nuvec_s *point) {
  i32 index = rand() % spline->length;
  i32 next_index = (index + 1) % spline->length;
  nuvec_s *start = &spline->pts[index * spline->pt_size];
  nuvec_s *end = &spline->pts[next_index * spline->pt_size];
  NuVecLerp(point, start, end, (f32)((rand() & 0x7fff) * (1.0 / 32768.0)));
}

// FUNCTION: LEGOBATMAN 0x007101c0
void Unk_007101c0(i32 value) { NuQFntMode = value; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007101d0
void NuQFntPushPrintMode(u32 mode) {
  if (g_unk029f3f40 < 16) {
    g_unk029edb20[g_unk029f3f40++] = NuQFntMode;
  }
  NuQFntMode = mode;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710210
void NuQFntPopPrintMode(void) {
  if (g_unk029f3f40 > 0) {
    NuQFntMode = g_unk029edb20[--g_unk029f3f40];
  }
}

// FUNCTION: LEGOBATMAN 0x00710230
i32 Unk_00710230(void) { return NuQFntMode; }

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
int NuFileWrite(int file, void *data, int size);
__int64 NuFileOpenSize(int id);
int NuFileRead(int file, void *buf, int size);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710240
void NuQFntSetICGap(VUFNT *font, f32 ic_gap) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->ic_gap = ic_gap;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710260
void NuQFntSetSpaceWidth(VUFNT *font, f32 width) { nuqfnt_space_width = width; }

#define NUQFNT_CS_UNIT_Y_DOWN 4 /* unit scale, y down */

#define NUQFNT_CS_640X224                                                      \
  3 /* a 640 by 224 screen, y down from the top left                           \
     */

#define NUQFNT_CS_HALF_HEIGHT 2 /* unit width, half height */
// FUNCTION: LEGOBATMAN 0x00710270
float NuQFntGetLengthScale(void) { return qfnt_len_scale; }

// FUNCTION: LEGOBATMAN 0x00710280
float NuQFntGetHeightScale(void) { return qfnt_height_scale; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710290
i32 NuQFntSetCoordinateSystem(i32 mode) {
  i32 previous = nuqfnt_cs_mode;
  nuqfnt_cs_mode = mode;
  switch (mode) {
  case NUQFNT_CS_HALF_HEIGHT:
    qfnt_rezscale_w = 1.0f;
    qfnt_rezscale_h = 0.5f;
    qfnt_offscale_x = 1.0f;
    qfnt_offscale_y = 1.0f;
    qfnt_len_scale = 1.0f;
    qfnt_height_scale = 1.0f;
    break;
  case NUQFNT_CS_640X224:
    qfnt_rezscale_w = 320.0f;
    qfnt_rezscale_h = -112.0f;
    qfnt_offscale_x = 320.0f;
    qfnt_offscale_y = 112.0f;
    qfnt_len_scale = 0.003125f;
    qfnt_height_scale = -0.008928572f;
    break;
  case NUQFNT_CS_UNIT_Y_DOWN:
    qfnt_rezscale_w = 1.0f;
    qfnt_rezscale_h = 1.0f;
    qfnt_offscale_x = 0.0f;
    qfnt_offscale_y = 0.0f;
    qfnt_len_scale = 1.0f;
    qfnt_height_scale = -1.0f;
    break;
  default:
    qfnt_rezscale_w = 0.0625f;
    qfnt_rezscale_h = 0.0625f;
    qfnt_offscale_x = 0.0f;
    qfnt_offscale_y = 0.0f;
    qfnt_len_scale = 16.0f;
    qfnt_height_scale = 16.0f;
    break;
  }
  return previous;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710390
void NuQFntPushCoordinateSystem(i32 mode) {
  if (NuQFntCSModeStackIndex < 16) {
    NuQFntCSModeStack[NuQFntCSModeStackIndex++] = nuqfnt_cs_mode;
  }
  NuQFntSetCoordinateSystem(mode);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007103c0
void NuQFntPopCoordinateSystem(void) {
  if (NuQFntCSModeStackIndex > 0) {
    NuQFntSetCoordinateSystem(NuQFntCSModeStack[--NuQFntCSModeStackIndex]);
  }
}

// FUNCTION: LEGOBATMAN 0x007103e0
i32 Unk_007103e0(void) { return nuqfnt_cs_mode; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007103f0
u16 UnicodeToIndexFast(VUCHARIDX *map, i32 count, u16 unicode) {
  i32 middle = count / 2;
  i32 low;
  i32 high;
  if (unicode > map[count - 1].unicode) {
    return 0xffff;
  }
  low = 0;
  high = count - 1;
  while (map[middle].unicode != unicode) {
    if (high == low + 1) {
      if (map[high].unicode == unicode) {
        return map[high].index;
      }
      if (map[low].unicode == unicode) {
        return map[low].index;
      }
      return 0xffff;
    }
    if (map[middle].unicode > unicode) {
      high = middle;
      middle = (low + high) >> 1;
    } else if (map[middle].unicode < unicode) {
      low = middle;
      middle = (low + high) >> 1;
    } else if (high == low) {
      return 0xffff;
    }
  }
  return map[middle].index;
}

struct QFntDestroyView {
  char pad0[6];
  u8 flags;
  char pad1[0x39];
  char *material;
};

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
struct QBuffer {
  u32 addr;
};

struct QDesc {
  u32 flags;
  i32 diffuse_map_ids[1];
  char pad2[0x14 - 8];
  u32 diffuse_colours[1];
  char pad3[0x24 - 0x18];
  f32 default_scale;
  char pad4[0x13c - 0x28];
  u32 vertex_format;
  char pad5[0x1b8 - 0x140];
  u32 layer_flags;
  char pad6[0x208 - 0x1bc];
};

struct QFntLoadResult {
  char pad0[0x24];
  f32 scale;
};
struct QFntW {
  char pad0[0x2c];
  f32 *x_scale;
  f32 *y_scale;
  char pad1[0x3c - 0x34];
  void *hdr;
  Mtl727b60 *material;
  u32 *color_abgr;
  NUQFNT_RENDER_DATA *platform_data;
};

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

struct QFntGlyphView {
  u32 a;
  u32 b;
  f32 width;
};
struct QFntView {
  u8 pad0[0x10];
  i32 count;
  f32 height;
  u8 pad18[0x2c - 0x18];
  f32 *scale_x;
  f32 *scale_y;
  QFntGlyphView *glyphs;
  void *unicode_map;
};
extern char g_unk009a2490[];

// FUNCTION: LEGOBATMAN 0x0072dc80
void FUN_0072dc80(i32 a, i32 b) {
  const char *path = g_unk009a2490;
  QFntLoadResult *font = FUN_0072db00(&path, a, b);
  *(QFntLoadResult **)(QFntView **)&system_qfont = font;
  if (font != NULL) {
    font->scale = 1.0f;
  }
}

static inline u16 QFntEncodeM(QFntView *font) {
  if (font == NULL) {
    font = (*(QFntView **)&system_qfont);
  }
  if (font == NULL) {
    return 0xffff;
  }
  return UnicodeToIndexFast((vucharidx_s *)font->unicode_map, font->count, 'M');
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

// Likewise NuMtlCreate and NuMtlCreate3D.
#define NuMtlCreateInline(count)                                               \
  ((NUMTL *)FUN_00727b60(0, (count), numtl_renderplane))
struct QfGlyph {
  f32 u0, v0, u1, v1;
  u32 unk;
};
struct QfLegacy {
  char pad0[0xc];
  i16 height;
  char pad1[6];
  i16 baseline;
  i16 ic_gap;
  NUMTL *material;
  i32 glyph_count;
  u8 character_map[256];
  QfGlyph glyphs[256];
};
void Unk_006f01e0(QfMtl *mtl, i32 plane);

// FUNCTION: LEGOBATMAN 0x0072dde0
VUFNT *NuQFntCreate(QfLegacy *font, i32 flags, i32 options, VARIPTR *buffer,
                    VARIPTR *end) {
  i32 sort_priority = options >> 16;
  options &= 0xffff;
  f32 width = (f32)NuTexGetWidth(font->material->tex_id);
  f32 height = (f32)NuTexGetHeight(font->material->tex_id);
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

#define QFNT_VERTEX(colour, X, Y, Z, U, V)                                     \
  do {                                                                         \
    NuPrim2DAddCLR(colour);                                                    \
    NuPrim2DAddUVInline(U, V);                                                 \
    NuPrim2DAddXYZInline(X, Y, Z);                                             \
  } while (0)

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
QFntLoadResult *FUN_0072db00(const char **path, i32 a, i32 b);
QFntLoadResult *NuQFntReadPS(void *a, i32 b, i32 c, i32 d, void *e, i32 f);
struct QFntLoadResult *FUN_0072db50(char *name, u32 *cursor, u32 limit);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710490
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0xffff;
  }
  return UnicodeToIndexFast(font->unicode_map, font->unicode_count, character);
}

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007104c0
void NuQFntEncodeUnicodeString(VUFNT *font, u16 *text) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    while (*text != 0) {
      *text = UnicodeToIndexFast(font->unicode_map, font->unicode_count, *text);
      if (*text == 0xffff) {
        *text = '?';
      }
      ++text;
    }
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710510
void NuQFntUTF8toQCode(VUFNT *font, char *text, u16 *encoded) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return;
  }
  while (*text != '\0') {
    u16 character;
    text = (char *)NuUnicodeCharFromUTF8(&character, (u8 *)text);
    *encoded = NuQFntEncodeUnicodeChar(font, character);
    if (*encoded == 0xffff) {
      *encoded = NuQFntEncodeUnicodeChar(font, '?');
    }
    ++encoded;
  }
  *encoded = 0;
}

struct vufnt_s;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

// FUNCTION: LEGOBATMAN 0x007105a0
f32 NuQFntPrintLenW(vufnt_s *font_, u16 *str) {
  VUFNT *font = font_;
  VUFNT *vufnt;
  f32 length;
  f32 x_scale;
  u16 c;
  f32 width;
  if (font == NULL) {
    font = system_qfont;
    if (font == NULL) {
      return 0.0f;
    }
  }
  vufnt = (VUFNT *)font;
  length = 0.0f;
  x_scale = *vufnt->x_scale;
  while (*str != 0) {
    c = *str++;
    switch (c) {
    case ' ':
      if (nuqfnt_space_width != 0.0f) {
        width = nuqfnt_space_width;
        break;
      }
      width = vufnt->glyphs[c].width;
      break;
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
      if ((NuQFntMode & 1) != 0) {
        width = vufnt->glyphs[NuQFntEncodeUnicodeChar(vufnt, '0')].width;
      } else {
        width = vufnt->glyphs[c].width;
      }
      break;
    case 0xffff:
      width = 0.0f;
      break;
    default:
      width = vufnt->glyphs[c].width;
      break;
    }
    length += width + vufnt->ic_gap;
  }
  return length * qfnt_len_scale * x_scale;
}

struct QFntUtf8Unk {
  char pad0[0x10];
  i32 unicode_count; // 0x10
  char pad14[0x24 - 0x14];
  f32 spacing; // 0x24
  char pad28[4];
  f32 *x_scale; // 0x2c
  char pad30[4];
  VUFNTCHAR *glyphs;      // 0x34
  VUCHARIDX *unicode_map; // 0x38
};

// FUNCTION: LEGOBATMAN 0x007106b0
f32 NuQFntStringWidthUTF8Unk(vufnt_s *font_, char *str) {
  QFntUtf8Unk *font = (QFntUtf8Unk *)font_;
  VUFNT *vufnt;
  f32 length;
  f32 x_scale;
  if (font == NULL) {
    font = (QFntUtf8Unk *)system_qfont;
    if (font == NULL) {
      return 0.0f;
    }
  }
  vufnt = (VUFNT *)font;
  length = 0.0f;
  x_scale = *vufnt->x_scale;
  while (*str != 0) {
    u16 c;
    u16 idx;
    f32 w;
    str = (char *)NuUnicodeCharFromUTF8(&c, (u8 *)str);
    idx = NuQFntEncodeUnicodeChar(vufnt, c);
    if (idx == 0xffff) {
      idx = NuQFntEncodeUnicodeChar(vufnt, '?');
    }
    switch (c) {
    case 0x20:
      if (nuqfnt_space_width != 0.0f) {
        w = nuqfnt_space_width;
        break;
      }
      w = vufnt->glyphs[idx].width;
      break;
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
      if ((NuQFntMode & 1) != 0) {
        idx = NuQFntEncodeUnicodeChar(vufnt, '0');
        w = vufnt->glyphs[idx].width;
      } else {
        w = vufnt->glyphs[idx].width;
      }
      break;
    default:
      w = vufnt->glyphs[idx].width;
      break;
    }
    length += w + vufnt->ic_gap;
  }
  return length * qfnt_len_scale * x_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007107d0
f32 NuQFntHeight(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return *font->y_scale * font->height * qfnt_height_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710800
f32 NuQFntBaseline(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font == NULL) {
    return 0.0f;
  }
  return *font->y_scale * font->baseline * qfnt_height_scale;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710830
void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch) {
  qfnt_justify_squash = 1.0f > squash ? 1.0f : squash;
  qfnt_justify_stretch = 1.0f > stretch ? 1.0f : stretch;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710880
void NuQFntSetRS(void *stream, VUFNT *font) { font->mode = 1; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710890
void NuQFntSetMtxRS(void *stream, VUFNT *font, NUMTX *matrix) {
  font->platform_data->matrix = *matrix;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007108b0
void NuQFntSetScaleRS(void *stream, VUFNT *font, f32 x_scale, f32 y_scale) {
  *font->x_scale = x_scale;
  if ((NuQFntMode & 4) != 0) {
    *font->y_scale = y_scale;
    return;
  }
  *font->y_scale = (f32)(y_scale * 0.5);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007108f0
void NuQFntSetColourRS(void *stream, VUFNT *font, u32 colour) {
  font->platform_data->colour = colour;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710900
void NuQFntSet(VUFNT *font) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->mode = 1;
    nuqfnt_space_width = font->space_width;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710930
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    *font->x_scale = x_scale;
    if ((NuQFntMode & 4) != 0) {
      *font->y_scale = y_scale;
    } else {
      *font->y_scale = (f32)(y_scale * 0.5);
    }
  }
}

typedef void NUQFNT;

typedef struct rndrstream_s RNDRSTREAM;

void NuQFntSetMtxRS(RNDRSTREAM *stream, NUQFNT *font, NUMTX *mtx);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710980
void NuQFntSetMtx(VUFNT *font, NUMTX *mtx) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->platform_data->matrix = *mtx;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007109b0
void NuQFntSetColour(VUFNT *font, u32 colour) {
  if (font == NULL) {
    font = system_qfont;
  }
  if (font != NULL) {
    font->platform_data->colour = colour;
  }
}

// FUNCTION: LEGOBATMAN 0x007109d0
f32 NuQFntPrintLenV(vufnt_s *font_, const char *fmt, va_list args) {
  QFntUtf8Unk *font = (QFntUtf8Unk *)font_;
  char buf[1024];
  vsprintf(buf, fmt, args);
  return NuQFntStringWidthUTF8Unk((vufnt_s *)font, buf);
}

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

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710a30
void NuQFntMoveRS(void *stream, VUFNT *font, f32 x, f32 y, f32 z) {
  if (nuqfnt_cs_mode != 4) {
    x = x * qfnt_rezscale_w + qfnt_offscale_x;
    y = y * qfnt_rezscale_h + qfnt_offscale_y - font->baseline * *font->y_scale;
  }
  font->platform_data->x = x;
  font->platform_data->y = y;
  font->platform_data->z = z;
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIM_PROGRAM {     // size 0x1bc
  TEXTURE_ANIM_PROGRAM *next;     // 0x000
  TEXTURE_ANIM_PROGRAM *previous; // 0x004
  char name[32];                  // 0x008
  i32 on_signal[32];              // 0x028
  i32 off_signal[32];             // 0x0a8
  u32 on_mask;                    // 0x128
  u32 off_mask;                   // 0x12c
  i16 label_ids[32];              // 0x130
  i16 label_offsets[32];          // 0x170
  i32 label_count;                // 0x1b0
  i16 instruction_count;          // 0x1b4
  i16 flags;                      // 0x1b6
  u16 mask;                       // 0x1b8
  i16 instructions[1];            // 0x1ba
};

#define NUQFNT_MODE_2D 0x2

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710a90
void NuAccumulateDifference(i32 a, i32 b, i32 *total) { *total += a - b; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710aa0
void NuQFntWrite(char *path, VUFNT *font) {
  char text[256];
  i32 i;
  int file;
  sprintf(text, "%s.qfn", path);
  file = NuFileOpen(text, 1);
  if (file != 0) {
    VUFNTCHAR **glyphs = &font->glyphs;
    VUCHARIDX **unicode_map = &font->unicode_map;
    *glyphs = (VUFNTCHAR *)((u32)*glyphs - (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map - (u32)font);
    NuFileWrite(file, font, font->size);
    *glyphs = (VUFNTCHAR *)((u32)*glyphs + (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map + (u32)font);
    NuFileClose(file);
  }

  sprintf(text, "%s.htm", path);
  file = NuFileOpen(text, 1);
  if (file != 0) {
    sprintf(text, "<HTML><BODY><font face = courier><H2>Font name: %s</H2>\n",
            path);
    NuFileWrite(file, text, strlen(text));
    sprintf(text, "<P>Internal char list: (%d entries)\n<P>\n",
            font->glyph_count);
    NuFileWrite(file, text, strlen(text));
    for (i = 0; i < font->glyph_count; i++) {
      sprintf(text, "%.3d ('%c'): u=%.3d v=%.3d w=%.3d<BR>\n", i,
              (u8)(i < 32 ? 1 : i), (i32)(font->glyphs[i].x),
              (i32)(font->glyphs[i].y), (i32)(font->glyphs[i].width));
      NuFileWrite(file, text, strlen(text));
    }
    sprintf(text, "<P>Lookup table:\n<P>\n");
    NuFileWrite(file, text, strlen(text));
    for (i = 0; i < font->unicode_count; i++) {
      sprintf(text, "%.4d ('%c'): char=%.3d<BR>\n",
              font->unicode_map[i].unicode, (u8)font->unicode_map[i].unicode,
              font->unicode_map[i].index);
      NuFileWrite(file, text, strlen(text));
    }
    sprintf(text, "<P></BODY></HTML>");
    NuFileWrite(file, text, strlen(text));
    NuFileClose(file);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710d20
void NuQFntWriteUniversalFont(char *path, VUFNT *font, char *texture_path) {
  char filename[256];
  char buffer[1024];
  int file;
  int texture_file;
  i32 remaining;
  i32 size;
  sprintf(filename, "%s.ufn", path);
  file = NuFileOpen(filename, 1);
  texture_file = NuFileOpen(texture_path, 0);
  if (file != 0 && texture_file != 0) {
    VUFNTCHAR **glyphs = &font->glyphs;
    VUCHARIDX **unicode_map = &font->unicode_map;
    *glyphs = (VUFNTCHAR *)((u32)*glyphs - (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map - (u32)font);
    NuFileWrite(file, font, font->size);
    *glyphs = (VUFNTCHAR *)((u32)*glyphs + (u32)font);
    *unicode_map = (VUCHARIDX *)((u32)*unicode_map + (u32)font);
    remaining = NuFileOpenSize(texture_file);
    while (remaining != 0) {
      size =
          NuFileRead(texture_file, buffer, remaining < 1024 ? remaining : 1024);
      NuFileWrite(file, buffer, size);
      remaining -= size;
    }
    NuFileClose(texture_file);
    NuFileClose(file);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710e10
void NuQFntSet2d(VUFNT *font) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSet(font);
  NuQFntPopPrintMode();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710e80
void NuQFntSetScale2d(VUFNT *font, f32 x_scale, f32 y_scale) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetScale(font, x_scale, y_scale);
  NuQFntPopPrintMode();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710f10
void NuQFntSetColour2d(VUFNT *font, u32 colour) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetColour(font, colour);
  NuQFntPopPrintMode();
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h

void NuQFntSetMtx(VUFNT *font, NUMTX *mtx);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00710f80
void NuQFntSetMtx2d(VUFNT *font, NUMTX *matrix) {
  NuQFntPushPrintMode(NUQFNT_MODE_2D);
  NuQFntSetMtx(font, matrix);
  NuQFntPopPrintMode();
}

// TCS layout, from saga-pc nu2api/numath/nurand.h
typedef struct NURAND { // size 0x4
  i32 value;            // 0x0
} NURAND;

extern NURAND texanim_rand;

// GLOBAL: LEGOBATMAN 0x029edb68
static u32 nta_sig_on = 0;
// GLOBAL: LEGOBATMAN 0x029ee7ac
static u32 nta_sig_off = 0;

// GLOBAL: LEGOBATMAN 0x029df98c
static u32 nta_sig_old = 0;

extern int g_texAnmNumVars;

// GLOBAL: LEGOBATMAN 0x029edca0
extern "C" PC_TEXTURE_ANIM_LIST TextureAnimationListBuffer[64];

// GLOBAL: LEGOBATMAN 0x029f3f48
static struct NuTexAnmProg *g_texAnmProgs = NULL;
// GLOBAL: LEGOBATMAN 0x029f3f50
NuTexAnmNode *g_nta_free = 0;

// FUNCTION: LEGOBATMAN 0x00710ff0
void Unk_00710ff0(void) {}

// FUNCTION: LEGOBATMAN 0x00711000
void Unk_00711000(void) {}

// FUNCTION: LEGOBATMAN 0x00711010
u8 Unk_00711010(void) { return 32; }

// FUNCTION: LEGOBATMAN 0x00711020
u8 Unk_00711020(void) { return 32; }

// FUNCTION: LEGOBATMAN 0x00711030
void Unk_00711030(void) {}

// FUNCTION: LEGOBATMAN 0x00711040
void Unk_00711040(void) {}

// FUNCTION: LEGOBATMAN 0x00711050
void Unk_00711050(void) {}

// FUNCTION: LEGOBATMAN 0x00711060
i32 Unk_00711060(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711070
i32 Unk_00711070(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711080
i32 Unk_00711080(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711090
void Unk_00711090(i32 unused) {}

// FUNCTION: LEGOBATMAN 0x007110a0
void Unk_007110a0(void) {}

// FUNCTION: LEGOBATMAN 0x007110b0
i32 Unk_007110b0(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x007110c0
void Unk_007110c0(void) {}

// FUNCTION: LEGOBATMAN 0x007110d0
void Unk_007110d0(void) {}

// FUNCTION: LEGOBATMAN 0x007110e0
void Unk_007110e0(void) {}

// FUNCTION: LEGOBATMAN 0x007110f0
void Unk_007110f0(void) {}

// FUNCTION: LEGOBATMAN 0x00711100
i32 Unk_00711100(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711110
i32 Unk_00711110(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711120
i32 Unk_00711120(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711130
i32 Unk_00711130(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711140
i32 Unk_00711140(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x00711150
void Unk_00711150(void) {}

// FUNCTION: LEGOBATMAN 0x00711160
void Unk_00711160(void) {}

// FUNCTION: LEGOBATMAN 0x00711170
i32 Unk_00711170(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00711180
void Unk_00711180(void) {}

// FUNCTION: LEGOBATMAN 0x00711190
void Unk_00711190(void) {}

// FUNCTION: LEGOBATMAN 0x007111a0
i32 Unk_007111a0(void) { return 0; }

// GLOBAL: LEGOBATMAN 0x009a6ddc
extern i32 nutexanm_critical_section;

// FUNCTION: LEGOBATMAN 0x007111b0
void Unk_007111b0(void) {
  nutexanm_critical_section = NuThreadCreateCriticalSection();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007111c0
void NuTexAnimProgSysInit(void) {
  i32 i;
  g_texAnmProgs = NULL;
  for (i = 0; i < 63; i++) {
    TextureAnimationListBuffer[i].next = &TextureAnimationListBuffer[i + 1];
  }
  TextureAnimationListBuffer[63].next = NULL;
  g_nta_free = (NuTexAnmNode *)TextureAnimationListBuffer;
  ntal_first = NULL;
  g_texAnmNumVars = 0;
  nta_sig_old = 0;
  nta_sig_off = 0;
  nta_sig_on = 0;
  texanim_rand.value = 0;
}

// FUNCTION: LEGOBATMAN 0x00711220
void Unk_00711220(void) { g_texAnmProgs = 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711230
TEXTURE_ANIM_PROGRAM *NuTexAnimProgFind(const char *name) {
  TEXTURE_ANIM_PROGRAM *program;
  for (program = (TEXTURE_ANIM_PROGRAM *)g_texAnmProgs; program != NULL;
       program = program->next) {
    if (NuStrICmp(name, program->name) == 0) {
      break;
    }
  }
  return program;
}

extern "C" void NuMemFreeFn(void *addr, const char *file, int line);

// FUNCTION: LEGOBATMAN 0x00711260
void _NuTexAnimProgDestroy(TEXTURE_ANIM_PROGRAM *program) {
  if (program->previous != NULL) {
    program->previous->next = program->next;
  } else {
    g_texAnmProgs = (NuTexAnmProg *)program->next;
  }
  if (program->next != NULL) {
    program->next->previous = program->previous;
  }
  if ((program->flags & 1) != 0) {
    NuMemFreeFn(program, SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 353);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007112b0
void NuTexAnimProgInit(TEXTURE_ANIM_PROGRAM *program) {
  i32 i;
  if (program == NULL) {
    return;
  }
  for (i = 0; i < 32; ++i) {
    program->off_signal[i] = -1;
    program->on_signal[i] = -1;
  }
  program->instruction_count = 0;
  program->on_mask = 0;
  program->off_mask = 0;
  program->name[0] = 0;
  program->label_count = 0;
  program->flags &= ~1;
  program->mask = 1;
}

#define TEXANIM_OP_XREF 17

#define TEXANIM_OP_END 16

#define TEXANIM_OP_UNTILTEX 15

#define TEXANIM_OP_REPEND 14

#define TEXANIM_OP_REPEAT 13

#define TEXANIM_OP_RET 12

#define TEXANIM_OP_BTEX 11

#define TEXANIM_OP_GOSUB 10

#define TEXANIM_OP_GOTO 9

#define TEXANIM_OP_RATE 7

#define TEXANIM_OP_WAIT 4

#define TEXANIM_OP_TEXADJR 3

#define TEXANIM_OP_TEXADJ 2

#define TEXANIM_OP_TEXR 1

#define TEXANIM_OP_TEX 0

extern int g_texAnmNameOp[0x40];

// TCS layout, from saga-pc nu2api/nufile/nufile.h
typedef i32 NUFILE;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711320
TEXTURE_ANIM_PROGRAM *NuTexAnimProgCreate(VARIPTR *buffer, i32 extra_bytes,
                                          const char *name) {
  TEXTURE_ANIM_PROGRAM *program;
  if (buffer != NULL) {
    program = (TEXTURE_ANIM_PROGRAM *)buffer->addr;
    buffer->addr += sizeof(*program) + extra_bytes;
  } else {
    program = (TEXTURE_ANIM_PROGRAM *)NuMemAllocFn(
        sizeof(*program) + extra_bytes,
        SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 402);
  }
  if (program != NULL) {
    NuTexAnimProgInit(program);
    if (buffer == NULL) {
      program->flags |= 1;
    }
    if (name != NULL) {
      NuStrCpy(program->name, name);
    }
  }
  return program;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711390
void NuTexAnimProgWrite(char *path, TEXTURE_ANIM_PROGRAM *program) {
  NUFILE file = NuFileOpen(path, 1);
  if (file != 0) {
    NuFileWrite(file, program,
                sizeof(*program) + program->instruction_count * 2);
    NuFileClose(file);
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007113d0
TEXTURE_ANIM_PROGRAM *NuTexAnimProgRead(VARIPTR *buffer, char *path) {
  TEXTURE_ANIM_PROGRAM *program = NULL;
  TEXTURE_ANIM_PROGRAM *head;
  NUFILE file = NuFileOpen(path, 0);
  if (file != 0) {
    u32 size = NuFileOpenSize(file);
    if (buffer != NULL) {
      buffer->addr = (buffer->addr + 3) & ~3u;
      program = (TEXTURE_ANIM_PROGRAM *)buffer->addr;
      buffer->addr += size;
    } else {
      program = (TEXTURE_ANIM_PROGRAM *)NuMemAllocFn(
          size, SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 460);
    }
    NuFileRead(file, program, size);
    NuFileClose(file);
    head = (TEXTURE_ANIM_PROGRAM *)g_texAnmProgs;
    program->next = head;
    if (head != NULL) {
      head->previous = program;
    }
    program->previous = NULL;
    g_texAnmProgs = (NuTexAnmProg *)program;
    if (buffer != NULL) {
      program->flags &= ~1;
    } else {
      program->flags |= 1;
    }
  }
  return program;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711480
void NuTexAnimProgAssembleEnd(TEXTURE_ANIM_PROGRAM *program) {
  i16 index = 0;
  while (index < program->instruction_count) {
    switch (program->instructions[index]) {
    case TEXANIM_OP_TEX:
      index += 2;
      break;
    case TEXANIM_OP_TEXR:
      index += 2;
      break;
    case TEXANIM_OP_TEXADJ:
      index += 4;
      break;
    case TEXANIM_OP_TEXADJR:
      index += 5;
      break;
    case TEXANIM_OP_WAIT:
      index += 3;
      break;
    case TEXANIM_OP_RATE:
      index += 3;
      break;
    case TEXANIM_OP_GOTO:
      program->instructions[index + 1] =
          (i16)g_texAnmNameOp[program->instructions[index + 1]];
      index += 2;
      break;
    case TEXANIM_OP_GOSUB:
      program->instructions[index + 1] =
          (i16)g_texAnmNameOp[program->instructions[index + 1]];
      index += 2;
      break;
    case TEXANIM_OP_BTEX:
      program->instructions[index + 3] =
          (i16)g_texAnmNameOp[program->instructions[index + 3]];
      index += 4;
      break;
    case TEXANIM_OP_RET:
      ++index;
      break;
    case TEXANIM_OP_REPEAT:
      index += 3;
      break;
    case TEXANIM_OP_REPEND:
      ++index;
      break;
    case TEXANIM_OP_UNTILTEX:
      index += 3;
      break;
    case TEXANIM_OP_END:
      ++index;
      break;
    case TEXANIM_OP_XREF:
      index += 2;
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00711550
void _NuTexAnimEnvDestroy(PC_TEXTURE_ANIM_ENV *environment) {
  if ((environment->flags & 1) != 0) {
    NuMemFreeFn(environment, SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp",
                536);
  }
}
