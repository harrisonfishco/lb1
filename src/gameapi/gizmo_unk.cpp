// gameapi/gizmo_unk.cpp: the gizmo system: types, registration, lookup and
// progress (saga legoapi/gizmo/base/gizmo.cpp; file name unproven).

#include "gizmo_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <stdio.h>
#include <string.h>
struct BOLT_s;
// GLOBAL: LEGOBATMAN 0x00960114
i32 gizmoerrorlogsize = 2048;
// GLOBAL: LEGOBATMAN 0x00960240
extern i32 GizmoInfoVersion;
// GLOBAL: LEGOBATMAN 0x00ac744c
struct bolt_s;
struct NUGSCN_s;
static i32 DefaultGizmo_GetNumOutputs(GIZMO_s *gizmo);
static i32 DefaultGizmo_GetOutput(GIZMO_s *gizmo, i32 a, i32 b);
static char *DefaultGizmo_GetOutputName(GIZMO_s *gizmo, i32 output);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005bba70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct MISSIONDATA_s MISSIONDATA;
MISSIONDATA *Mission_Active(MISSIONSYS *ms);

// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;
// GLOBAL: LEGOBATMAN 0x00ab084c
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;

extern "C" char EdFileReadChar(void);

extern "C" void EdFileRead(void *buf, i32 len);

// Empty debug hooks (0x5bba50 and 0x5bba60 are lone `ret`s); the Mac has
// _NuError and _NuDebugMsg at this spot.
static void NuErrorUnk005bba50(...) {}
static void NuDebugMsgUnk005bba60(...) {}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bba90
i32 GizmoFileReadName(char *name) {
  i32 name_length = EdFileReadChar();
  if (name_length != 0) {
    EdFileRead(name, name_length);
    return 1;
  }
  return 0;
}

struct GIZMO_s;

// Default_ADDGIZMOTYPE's output callbacks.
// FUNCTION: LEGOBATMAN 0x005bbac0
static i32 DefaultGizmo_GetOutput(GIZMO_s *gizmo, i32 a, i32 b) { return 0; }

// FUNCTION: LEGOBATMAN 0x005bbad0
static char *DefaultGizmo_GetOutputName(GIZMO_s *gizmo, i32 output) {
  return "default";
}

// FUNCTION: LEGOBATMAN 0x005bbae0
static i32 DefaultGizmo_GetNumOutputs(GIZMO_s *gizmo) { return 1; }
// GLOBAL: LEGOBATMAN 0x00960118
ADDGIZMOTYPE Default_ADDGIZMOTYPE = {
    NULL,
    NULL,
    -1,
    {NULL, NULL, NULL, NULL, NULL, NULL, NULL, DefaultGizmo_GetOutput,
     DefaultGizmo_GetOutputName, DefaultGizmo_GetNumOutputs}};
// GLOBAL: LEGOBATMAN 0x00960240
i32 GizmoInfoVersion = 4;

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bbaf0
void *GizmoBufferAlloc(variptr_u *buffer, variptr_u *buffer_end, i32 size) {
  void *ptr = NULL;
  if (buffer != NULL && buffer_end != NULL) {
    if (buffer->addr + size < buffer_end->addr) {
      ptr = (void *)((buffer->addr + 15) & ~15);
      buffer->addr = ((buffer->addr + 15) & ~15) + size;
      memset(ptr, 0, size);
    } else {
      NuErrorUnk005bba50();
    }
  } else {
    NuErrorUnk005bba50();
  }
  return ptr;
}

// GLOBAL: LEGOBATMAN 0x00ab07f4
extern GIZMOTYPES *gizmotypes;

typedef ADDGIZMOTYPE *(*REGISTERGIZMOTYPEFN)(i32 type_id);

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bbb40
void RegisterGizmoTypes(variptr_u *buffer, variptr_u *buffer_end,
                        REGISTERGIZMOTYPEFN *register_gizmo_type_fns,
                        i32 unknown) {
  i32 ntypes = 0;
  if (gizmotypes != NULL) {
    NuErrorUnk005bba50();
    return;
  }
  if (register_gizmo_type_fns == NULL || *register_gizmo_type_fns == NULL)
    return;
  while (register_gizmo_type_fns[ntypes] != NULL)
    ntypes++;
  if (ntypes == 0)
    return;
  gizmotypes =
      (GIZMOTYPES *)GizmoBufferAlloc(buffer, buffer_end, sizeof(GIZMOTYPES));
  if (gizmotypes == NULL)
    return;
  gizmotypes->unk4 = unknown;
  gizmotypes->types = (GIZMOTYPE *)GizmoBufferAlloc(buffer, buffer_end,
                                                    ntypes * sizeof(GIZMOTYPE));
  if (gizmotypes->types == NULL)
    return;
  gizmotypes->count = ntypes;
  GIZMOTYPE *gizmo = gizmotypes->types;
  for (i32 n = 0; n < gizmotypes->count; n++, gizmo++) {
    ADDGIZMOTYPE *addgizmo = register_gizmo_type_fns[n](n);
    if (*addgizmo->prefix != '\0' && n > 0) {
      for (i32 i = 0; i < n; i++) {
        GIZMOTYPE *other = &gizmotypes->types[i];
        if (other->prefix[0] != '\0' &&
            NuStrICmp(addgizmo->prefix, other->prefix) == 0)
          NuErrorUnk005bba50(addgizmo->name, other->name);
      }
    }
    NuStrCpy(gizmo->name, addgizmo->name);
    NuStrNCpy(gizmo->prefix, addgizmo->prefix, sizeof(gizmo->prefix));
    gizmo->progress_size = addgizmo->progress_size;
    gizmo->fns.get_max_gizmos_fn = addgizmo->fns.get_max_gizmos_fn;
    gizmo->fns.add_gizmos_fn = addgizmo->fns.add_gizmos_fn;
    gizmo->fns.early_update_fn = addgizmo->fns.early_update_fn;
    gizmo->fns.late_update_fn = addgizmo->fns.late_update_fn;
    gizmo->fns.draw_fn = addgizmo->fns.draw_fn;
    gizmo->fns.panel_draw_fn = addgizmo->fns.panel_draw_fn;
    gizmo->fns.get_gizmo_name_fn = addgizmo->fns.get_gizmo_name_fn;
    gizmo->fns.get_output_fn = addgizmo->fns.get_output_fn;
    gizmo->fns.get_output_name_fn = addgizmo->fns.get_output_name_fn;
    gizmo->fns.get_num_outputs_fn = addgizmo->fns.get_num_outputs_fn;
    gizmo->fns.activate_fn = addgizmo->fns.activate_fn;
    gizmo->fns.activate_rev_fn = addgizmo->fns.activate_rev_fn;
    gizmo->fns.set_visibility_fn = addgizmo->fns.set_visibility_fn;
    gizmo->fns.get_visibility_fn = addgizmo->fns.get_visibility_fn;
    gizmo->fns.get_pos_fn = addgizmo->fns.get_pos_fn;
    gizmo->fns.using_special_fn = addgizmo->fns.using_special_fn;
    gizmo->fns.bolt_hit_plat_fn = addgizmo->fns.bolt_hit_plat_fn;
    gizmo->fns.get_best_bolt_target_fn = addgizmo->fns.get_best_bolt_target_fn;
    gizmo->fns.bolt_hit_fn = addgizmo->fns.bolt_hit_fn;
    gizmo->fns.allocate_progress_data_fn =
        addgizmo->fns.allocate_progress_data_fn;
    gizmo->fns.clear_progress_fn = addgizmo->fns.clear_progress_fn;
    gizmo->fns.store_progress_fn = addgizmo->fns.store_progress_fn;
    gizmo->fns.reset_fn = addgizmo->fns.reset_fn;
    gizmo->fns.reserve_buffer_space_fn = addgizmo->fns.reserve_buffer_space_fn;
    gizmo->fns.load_fn = addgizmo->fns.load_fn;
    gizmo->fns.pre_load_fn = addgizmo->fns.pre_load_fn;
    gizmo->fns.post_load_fn = addgizmo->fns.post_load_fn;
    gizmo->fns.add_level_sfx_fn = addgizmo->fns.add_level_sfx_fn;
    if (gizmo->fns.allocate_progress_data_fn != NULL && gizmotypes->unk4 != 0) {
      gizmo->buffer =
          (void **)GizmoBufferAlloc(buffer, buffer_end, gizmotypes->unk4 * 4);
      if (gizmo->buffer != NULL) {
        for (i32 i = 0; i < gizmotypes->unk4; i++)
          gizmo->buffer[i] =
              gizmo->fns.allocate_progress_data_fn(buffer, buffer_end);
      }
    }
  }
}

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bbdd0
GIZMOSYS_s *CreateGizmoSys(void *world, variptr_u *buf, variptr_u *buf_end) {
  GIZMOSYS_s *gizmo_sys = NULL;
  if (gizmotypes != NULL) {
    gizmo_sys =
        (GIZMOSYS_s *)GizmoBufferAlloc(buf, buf_end, sizeof(GIZMOSYS_s));
    if (gizmo_sys != NULL) {
      gizmo_sys->sets = (GIZMOSET *)GizmoBufferAlloc(
          buf, buf_end, gizmotypes->count * sizeof(GIZMOSET));
      if (gizmo_sys->sets != NULL) {
        GIZMOTYPE *type = gizmotypes->types;
        GIZMOSET *set = gizmo_sys->sets;
        for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
          set->type = type;
          if (type->fns.get_max_gizmos_fn != NULL)
            set->max_count = type->fns.get_max_gizmos_fn(world);
          if (set->max_count != 0)
            set->gizmos = (GIZMO *)GizmoBufferAlloc(
                buf, buf_end, set->max_count * sizeof(GIZMO));
          if (type->fns.reserve_buffer_space_fn != NULL)
            set->data = type->fns.reserve_buffer_space_fn(world);
        }
      }
      if (gizmoerrorlogsize != 0)
        gizmo_sys->error_log =
            (char *)GizmoBufferAlloc(buf, buf_end, gizmoerrorlogsize);
    }
  }
  return gizmo_sys;
}

// FUNCTION: LEGOBATMAN 0x005bbf00
i32 Unk_005bbf00(void) { return 0; }

// Register-convention statics (sys in edx), only called by LoadGizmoSys.
// FUNCTION: LEGOBATMAN 0x005bbf10
static void GizmoSysUnk005bbf10(GIZMOSYS_s *gizmo_sys, void *world) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.pre_load_fn != NULL)
      type->fns.pre_load_fn(world, set->data);
  }
}

// FUNCTION: LEGOBATMAN 0x005bbf70
static void GizmoSysPostLoadUnk005bbf70(GIZMOSYS_s *gizmo_sys, void *world) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.post_load_fn != NULL)
      type->fns.post_load_fn(world, set->data);
  }
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005bbfd0
void AddLevelSfxGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, i32 *sfx_ids,
                         i32 *sfx_count, i32 max_sfx_count) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.add_level_sfx_fn != NULL)
      type->fns.add_level_sfx_fn(world, set->data, sfx_ids, sfx_count,
                                 max_sfx_count);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc040
void GizmoSysClearLevelProgress(void *world, i32 progress_index) {
  if (gizmotypes == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  for (i32 i = 0; i < gizmotypes->count; i++, type++) {
    if (type->fns.clear_progress_fn != NULL)
      type->fns.clear_progress_fn(world,
                                  type->buffer != NULL && progress_index >= 0 &&
                                          progress_index < gizmotypes->unk4
                                      ? type->buffer[progress_index]
                                      : NULL);
  }
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bc0a0
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                           i32 progress_index) {
  GizmoSysClearLevelProgress(world, progress_index);
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.store_progress_fn != NULL) {
      if (type->buffer != NULL && progress_index >= 0)
        type->fns.store_progress_fn(world, set->data,
                                    type->buffer[progress_index]);
      else
        type->fns.store_progress_fn(world, set->data, NULL);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005bc130
void GizmoSysReset(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.reset_fn != NULL) {
      if (type->buffer != NULL && progress_index >= 0)
        type->fns.reset_fn(world, set->data, type->buffer[progress_index]);
      else
        type->fns.reset_fn(world, set->data, NULL);
    }
  }
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc1b0
void GizmoSysEarlyUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.early_update_fn != NULL)
      type->fns.early_update_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc220
void GizmoSysLateUpdate(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.late_update_fn != NULL)
      type->fns.late_update_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc290
void GizmoSysDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.draw_fn != NULL)
      type->fns.draw_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc300
void GizmoSysPanelDraw(GIZMOSYS_s *gizmo_sys, void *world, f32 delta_time) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return;
  GIZMOTYPE *type = gizmotypes->types;
  GIZMOSET *set = gizmo_sys->sets;
  for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
    if (type->fns.panel_draw_fn != NULL)
      type->fns.panel_draw_fn(world, set->data, delta_time);
  }
}

// FUNCTION: LEGOBATMAN 0x005bc370
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name) {
  if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
    for (i32 i = 0; i < gizmotypes->count; i++) {
      if (NuStrCmp(gizmotypes->types[i].name, name) == 0) {
        return i;
      }
    }
  }

  return -1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc3d0
i32 ResetGizmoType(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id != -1) {
    GIZMOSET *set = &gizmo_sys->sets[type_id];
    set->count = 0;
    memset(set->gizmos, 0, set->max_count * sizeof(GIZMO));
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bc430
GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object) {
  if (gizmotypes == NULL || gizmo_sys == NULL)
    return NULL;
  if (name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id >= 0 && type_id < gizmotypes->count) {
    GIZMOSET *set = &gizmo_sys->sets[type_id];
    if (set->count < set->max_count) {
      GIZMO *gizmo = &set->gizmos[set->count];
      if (gizmo != NULL) {
        if (object != NULL)
          gizmo->object = object;
        gizmo->user_index = 0;
        gizmo->type_id = (u8)type_id;
        set->count++;
        return gizmo;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc4a0
GIZMO *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data) {
  if (gizmotypes != NULL && gizmo_sys != NULL && data != NULL) {
    if (type_id >= 0 && type_id <= gizmotypes->count) {
      GIZMOTYPE &type = gizmotypes->types[type_id];
      GIZMOSET &set = gizmo_sys->sets[type_id];
      if (type.fns.get_gizmo_name_fn != NULL) {
        GIZMO *gizmo = set.gizmos;
        for (i32 i = 0; i < set.count; ++i, ++gizmo) {
          if (gizmo->object == data)
            return gizmo;
        }
        return NULL;
      }
    } else {
      GIZMOTYPE *type = gizmotypes->types;
      GIZMOSET *set = gizmo_sys->sets;
      for (i32 type_index = 0; type_index < gizmotypes->count;
           ++type_index, ++type, ++set) {
        if (type->fns.get_gizmo_name_fn != NULL) {
          GIZMO *gizmo = set->gizmos;
          for (i32 i = 0; i < set->count; ++i, ++gizmo) {
            if (gizmo->object == data)
              return gizmo;
          }
        }
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc570
GIZMO *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name) {
  if (gizmotypes != 0 && gizmo_sys != 0 && name != 0) {
    if (type_id >= 0 && type_id <= gizmotypes->count) {
      GIZMOTYPE &type = gizmotypes->types[type_id];
      GIZMOSET &set = gizmo_sys->sets[type_id];
      if (type.fns.get_gizmo_name_fn != 0) {
        GIZMO *gizmo = set.gizmos;
        for (i32 i = 0; i < set.count; ++i, ++gizmo) {
          char *gizmo_name = type.fns.get_gizmo_name_fn(gizmo);
          if (NuStrICmp(gizmo_name, name) == 0) {
            return gizmo;
          }
        }
      }
    } else {
      GIZMOTYPE *type = gizmotypes->types;
      GIZMOSET *set = gizmo_sys->sets;
      for (i32 type_index = 0; type_index < gizmotypes->count;
           ++type_index, ++type, ++set) {
        if (type->fns.get_gizmo_name_fn != 0) {
          GIZMO *gizmo = set->gizmos;
          for (i32 gizmo_index = 0; gizmo_index < set->count;
               ++gizmo_index, ++gizmo) {
            char *gizmo_name = type->fns.get_gizmo_name_fn(gizmo);
            if (NuStrICmp(gizmo_name, name) == 0) {
              return gizmo;
            }
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bc670
char *GizmoGetName(GIZMO *gizmo) {
  GIZMOTYPES *types = gizmotypes;
  if (types != NULL && gizmo != NULL && gizmo->type_id < types->count) {
    GIZMOGETGIZMONAMEFN get_name =
        types->types[gizmo->type_id].fns.get_gizmo_name_fn;
    if (get_name != NULL)
      return get_name(gizmo);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc6b0
i32 GizmoGetNumOutputs(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return 0;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn == NULL)
    return 1;
  return gizmotypes->types[gizmo->type_id].fns.get_num_outputs_fn(gizmo);
}

// FUNCTION: LEGOBATMAN 0x005bc700
i32 GizmoGetOutput(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 a, i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return 0;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_output_fn == NULL)
    return 0;
  return gizmotypes->types[gizmo->type_id].fns.get_output_fn(gizmo, a, b);
}

// FUNCTION: LEGOBATMAN 0x005bc750
char *GizmoGetOutputName(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 output) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL)
    return NULL;
  if (gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_output_name_fn == NULL)
    return "default";
  return gizmotypes->types[gizmo->type_id].fns.get_output_name_fn(gizmo,
                                                                  output);
}

// FUNCTION: LEGOBATMAN 0x005bc7a0
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 active, i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count)
    return;
  if (gizmotypes->types[gizmo->type_id].fns.activate_fn == NULL)
    return;
  GIZMOTYPE *type = &gizmotypes->types[gizmo->type_id];
  if (active != 0 && type->fns.set_visibility_fn != NULL)
    type->fns.set_visibility_fn(gizmo, 1);
  type->fns.activate_fn(gizmo, active);
}

// FUNCTION: LEGOBATMAN 0x005bc800
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 visible,
                        i32 b) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.set_visibility_fn == NULL)
    return;
  if (visible == 0 && gizmotypes->types[gizmo->type_id].fns.activate_fn != NULL)
    gizmotypes->types[gizmo->type_id].fns.activate_fn(gizmo, visible);
  gizmotypes->types[gizmo->type_id].fns.set_visibility_fn(gizmo, visible);
}

// FUNCTION: LEGOBATMAN 0x005bc870
i32 GizmoGetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes == NULL || gizmo_sys == NULL || gizmo == NULL ||
      gizmo->type_id >= gizmotypes->count ||
      gizmotypes->types[gizmo->type_id].fns.get_visibility_fn == NULL)
    return 0;
  return gizmotypes->types[gizmo->type_id].fns.get_visibility_fn(gizmo);
}

// FUNCTION: LEGOBATMAN 0x005bc8b0
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) {
  if (gizmotypes != NULL && gizmo != NULL) {
    GIZMOGETPOSFN get_pos = gizmotypes->types[gizmo->type_id].fns.get_pos_fn;
    if (get_pos != NULL)
      return get_pos(gizmo);
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bc8f0
i32 GizmoGetGizmosUsingSpecial(GIZMOSYS_s *gizmo_sys, void *world,
                               GIZMO **result, i32 capacity, char *name) {
  i32 count = 0;
  if (gizmo_sys != NULL && gizmotypes != NULL && result != NULL) {
    for (i32 i = 0; i < gizmotypes->count && count < capacity; i++) {
      i32 (*using_special)(void *, void *, i32, char *) =
          gizmotypes->types[i].fns.using_special_fn;
      if (using_special != NULL) {
        i32 added =
            using_special(result + count, world, capacity - count, name);
        if (added == -1) {
          count = capacity;
        } else {
          count += added;
          if (count > capacity) {
            NuErrorUnk005bba50();
            return capacity;
          }
        }
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x005bc980
i32 GizmoGetGuid(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo) { return -1; }

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileWrite(void *data, i32 len);
extern "C" void EdFileWriteInt(i32 value);
extern "C" void EdFileWriteChar(char value);
extern "C" i32 EdFileClose(void);
i32 NuFileExists(char *name);
i32 NuFileCopy(char *dst, char *src);
struct RiaScene;
struct PortalRefOut {
  RiaScene *scene;
  char *a;
  char *b;
};
i32 NuGScnNumSpecials(NUGSCN_s *scene_);
void NuGScnGetSpecial(nuhspecial_s *out_, NUGSCN_s *scene_, i32 idx);
char *NuSpecialGetName(nuhspecial_s *sp);
struct GIZACTIONDEFN_s {
  char *name; // 0x00
  u8 pad4[8];
};
// GLOBAL: LEGOBATMAN 0x00ad1bcc
extern "C" GIZACTIONDEFN_s *gizactiondefs;
// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

// from saga-pc legoapi/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bc990
i32 GizmoSysWriteInfo(GIZMOSYS_s *gizmo_sys, char *path, nugscn_s *scene) {
  nuhspecial_s special;
  char backup[256];
  GIZMOTYPE *type;
  GIZMOSET *set;
  GIZMO *entry;
  GIZACTIONDEFN_s *definition;
  char *name;
  i32 type_index;
  i32 gizmo_index;
  i32 output_index;
  i32 length;
  i32 outputs;
  i32 count;
  if (gizmotypes != NULL) {
    if (NuFileExists(path)) {
      sprintf(backup, "%s.bak", path);
      NuFileCopy(backup, path);
    }
    EdFileSetMedia(1);
    if (EdFileOpen(path, 1)) {
      EdFileWriteInt(GizmoInfoVersion);
      EdFileWriteInt(gizmotypes->count);
      if (gizmotypes->count != 0) {
        type = gizmotypes->types;
        set = gizmo_sys->sets;
        for (type_index = 0; type_index < gizmotypes->count;
             ++type_index, ++type, ++set) {
          length = strlen(type->name) + 1;
          EdFileWriteInt(length);
          if (length != 0) {
            EdFileWrite(type->name, length);
          }
          if (GizmoInfoVersion >= 4) {
            length = NuStrLen(type->prefix) + 1;
            EdFileWriteChar((char)length);
            if (length != 0) {
              EdFileWrite(type->prefix, length);
            }
          }
          EdFileWriteInt(set->count);
          entry = set->gizmos;
          for (gizmo_index = 0; gizmo_index < set->count;
               ++gizmo_index, ++entry) {
            name = GizmoGetName(entry);
            length = name != NULL ? strlen(name) + 1 : 0;
            EdFileWriteInt(length);
            if (length != 0) {
              EdFileWrite(name, length);
            }
            outputs = GizmoGetNumOutputs(gizmo_sys, entry);
            EdFileWriteInt(outputs);
            for (output_index = 0; output_index < outputs; ++output_index) {
              name = GizmoGetOutputName(gizmo_sys, entry, output_index);
              length = name != NULL ? strlen(name) + 1 : 0;
              EdFileWriteInt(length);
              if (length != 0) {
                EdFileWrite(name, length);
              }
            }
          }
        }
      }
      if (GizmoInfoVersion == 1) {
        if (gizactiondefs != NULL) {
          definition = gizactiondefs;
          while (definition->name != NULL) {
            GIZACTIONDEFN_s *cursor;
            count = 0;
            for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
              ++count;
            }
            EdFileWriteInt(count);
            for (cursor = gizactiondefs; cursor->name != NULL; ++cursor) {
              length = strlen(cursor->name) + 1;
              EdFileWriteInt(length);
              if (length != 0) {
                EdFileWrite(cursor->name, length);
              }
            }
          }
        }
      }
      if (GizmoInfoVersion >= 3) {
        if (GizmoInfoVersion >= 4 && gizspecial_gizmotype_id != -1) {
          GIZMO gizmo;
          type = &gizmotypes->types[gizspecial_gizmotype_id];
          length = NuStrLen(type->prefix) + 1;
          EdFileWriteChar((char)length);
          if (length != 0) {
            EdFileWrite(type->prefix, length);
          }
          gizmo.type_id = (u8)gizspecial_gizmotype_id;
          outputs = GizmoGetNumOutputs(gizmo_sys, &gizmo);
          EdFileWriteChar((char)outputs);
          for (output_index = 0; output_index < outputs; ++output_index) {
            name = GizmoGetOutputName(gizmo_sys, &gizmo, output_index);
            length = name != NULL ? NuStrLen(name) + 1 : 0;
            EdFileWriteInt(length);
            if (length != 0) {
              EdFileWrite(name, length);
            }
          }
        }
        count = NuGScnNumSpecials((NUGSCN_s *)scene);
        EdFileWriteInt(count);
        for (output_index = 0; output_index < count; ++output_index) {
          NuGScnGetSpecial((nuhspecial_s *)&special, (NUGSCN_s *)scene,
                           output_index);
          name = NuSpecialGetName(&special);
          length = strlen(name) + 1;
          EdFileWriteInt(length);
          EdFileWrite(name, length);
        }
      }
      EdFileClose();
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bced0
i32 GizmoIsNameUnique(GIZMOSYS_s *gizmo_sys, char *name) {
  if (gizmo_sys != NULL && name != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 type_index = 0; type_index < gizmotypes->count;
         ++type_index, ++type, ++set) {
      if (type->fns.get_gizmo_name_fn == NULL)
        continue;
      GIZMO *gizmo = set->gizmos;
      for (i32 gizmo_index = 0; gizmo_index < set->count;
           ++gizmo_index, ++gizmo) {
        if (NuStrICmp(name, type->fns.get_gizmo_name_fn(gizmo)) == 0)
          return 0;
      }
    }
  }
  return 1;
}

unsigned char NuToUpper(unsigned char c);

// FUNCTION: LEGOBATMAN 0x005bcf60
i32 GizmoNameUsesPrefix(char *name, char *prefix) {
  if (name == NULL || prefix == NULL)
    return 0;
  while (*name != '\0') {
    if (NuToUpper(*name) != NuToUpper(*prefix))
      return 0;
    ++prefix;
    ++name;
  }
  return 1;
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bcfc0
i32 GizmoGetUniqueName(GIZMOSYS_s *gizmo_sys, char *prefix, char *name,
                       char *result, i32 result_size) {
  i32 suffix_number = 1;
  if (gizmo_sys != NULL && name != NULL && result != NULL) {
    for (i32 type_index = 0; type_index < gizmotypes->count; ++type_index) {
      if (NuStrICmp(prefix, gizmotypes->types[type_index].prefix) != 0 &&
          GizmoNameUsesPrefix(name, gizmotypes->types[type_index].prefix))
        return 0;
    }
    char suffix[16];
    char shortened_name[64];
    i32 name_length = NuStrLen(name);
    for (; suffix_number < 999; ++suffix_number) {
      sprintf(suffix, "%d", suffix_number);
      i32 suffix_length = NuStrLen(suffix);
      if (name_length + suffix_length >= result_size) {
        name_length = result_size - suffix_length;
        if (name_length <= 0)
          return 0;
        NuStrNCpy(shortened_name, name, name_length);
        name = shortened_name;
      }
      sprintf(result, "%s%s", name, suffix);
      if (GizmoIsNameUnique(gizmo_sys, result))
        return 1;
    }
  }
  return 0;
}

struct BOLT_s;

// FUNCTION: LEGOBATMAN 0x005bd130
i32 GizmoSys_BoltHitPlat(GIZMOSYS_s *gizmo_sys, void *world, bolt_s *bolt_,
                         unsigned char *hit) {
  BOLT_s *bolt = (BOLT_s *)bolt_;
  if (gizmotypes != NULL && gizmo_sys != NULL && bolt != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 i = 0; i < gizmotypes->count; i++, set++, type++) {
      if (type->fns.bolt_hit_plat_fn != NULL &&
          type->fns.bolt_hit_plat_fn(world, set->data, bolt, hit) != 0)
        return 1;
    }
  }
  return 0;
}

// Register-convention static (sys in esi), inlined into LoadGizmoSys.
// FUNCTION: LEGOBATMAN 0x005bd1b0
static void GizmoSysUnk005bd1b0(GIZMOSYS_s *gizmo_sys) {
  if (gizmo_sys != NULL && gizmo_sys->error_log != NULL)
    memset(gizmo_sys->error_log, 0, gizmoerrorlogsize);
  gizmo_sys->flags &= ~3;
}

int NuStrNCat(char *dst, const char *src, int n);

// Register-convention static: text in edi, gizmo_sys on the stack (ebx is
// never a parameter register, see common.h). The two length locals put
// gizmo_sys in ebx instead of esi.
// FUNCTION: LEGOBATMAN 0x005bd1e0
static void GizmoSys_WriteToErrorLog(GIZMOSYS_s *gizmo_sys, char *text) {
  if (gizmo_sys == NULL || gizmo_sys->error_log == NULL || text == NULL)
    return;
  i32 log_len = NuStrLen(gizmo_sys->error_log);
  i32 text_len = NuStrLen(text);
  if (log_len + text_len < gizmoerrorlogsize)
    NuStrNCat(gizmo_sys->error_log, text, gizmoerrorlogsize);
  else
    gizmo_sys->flags |= 1;
}

struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bd230
i32 Gizmo_FindNuSpecial(nugscn_s *scene, nuhspecial_s *special, char *name,
                        i32 flags, GIZMOSYS_s *gizmo_sys, char *prefix,
                        char *suffix) {
  if (NuSpecialFind(scene, special, name, flags) != 0)
    return 1;
  if (gizmo_sys == NULL || gizmo_sys->error_log == NULL ||
      (gizmo_sys->flags & 4) == 0)
    return 0;
  GizmoSys_WriteToErrorLog(gizmo_sys, name);
  if (prefix != NULL) {
    GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
    GizmoSys_WriteToErrorLog(gizmo_sys, prefix);
  }
  if (suffix != NULL) {
    GizmoSys_WriteToErrorLog(gizmo_sys, "\t\t");
    GizmoSys_WriteToErrorLog(gizmo_sys, suffix);
  }
  GizmoSys_WriteToErrorLog(gizmo_sys, "\n");
  return 0;
}

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileReadInt(void);
extern "C" i32 EdFileClose(void);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bd2d0
void LoadGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, char *config_file) {
  char gizmo_name[32];
  char path[256];
  if (gizmo_sys == NULL)
    return;
  GizmoSysUnk005bbf10(gizmo_sys, world);
  gizmo_sys->flags |= 4;
  GizmoSysUnk005bd1b0(gizmo_sys);
  if (gizmotypes != NULL) {
    sprintf(path, "%s.giz", config_file);
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0) != 0) {
      EdFileReadInt();
      i32 name_length = EdFileReadInt();
      while (name_length != 0) {
        if (name_length > 31)
          NuErrorUnk005bba50();
        memset(gizmo_name, 0, sizeof(gizmo_name));
        EdFileRead(gizmo_name, name_length);
        NuDebugMsgUnk005bba60(gizmo_name);
        i32 data_length = EdFileReadInt();
        i32 type_id = GizmoGetTypeIDByName(gizmo_sys, gizmo_name);
        if (type_id >= 0 && data_length > 0 && type_id < gizmotypes->count &&
            gizmotypes->types[type_id].fns.load_fn != NULL) {
          GIZMOSET *set = &gizmo_sys->sets[type_id];
          if (gizmotypes->types[type_id].fns.load_fn(world, set->data) != 0) {
            NuDebugMsgUnk005bba60(gizmo_name);
            name_length = EdFileReadInt();
            continue;
          }
        }
        NuDebugMsgUnk005bba60(gizmo_name);
        while (data_length != 0) {
          EdFileReadChar();
          data_length--;
        }
        name_length = EdFileReadInt();
      }
      EdFileClose();
    }
  }
  GizmoSysPostLoadUnk005bbf70(gizmo_sys, world);
  gizmo_sys->flags &= ~4;
}

struct GIZFLOW_s {
  u8 pad0[0xd];
  u8 pointers_need_reset; // 0x0d
};

void ResetGizFlowPointers(struct GIZFLOW *system);

// from saga legoapi/gizmo/base/gizmo_sys.cpp
// FUNCTION: LEGOBATMAN 0x005bd480
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow,
                       WORLDINFO_s *world) {
  if (gizmotypes != NULL && gizmo_sys != NULL) {
    GIZMOTYPE *type = gizmotypes->types;
    GIZMOSET *set = gizmo_sys->sets;
    for (i32 type_id = 0; type_id < gizmotypes->count;
         ++type_id, ++set, ++type) {
      ResetGizmoType(gizmo_sys, type_id, NULL);
      if (type->fns.add_gizmos_fn != NULL)
        type->fns.add_gizmos_fn(gizmo_sys, type_id, world, set->data);
    }
  }
  if (giz_flow != NULL && giz_flow->pointers_need_reset != 0)
    ResetGizFlowPointers((struct GIZFLOW *)giz_flow);
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bd530
i32 GizmoTypeGetProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index,
                         i32 type_id, char *name, void **result) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id == -1)
    return 0;
  GIZMOTYPE *type = &gizmotypes->types[type_id];
  if (type->buffer != NULL && progress_index >= 0 &&
      progress_index < gizmotypes->unk4)
    *result = type->buffer[progress_index];
  else
    *result = NULL;
  if (type->progress_size == -1) {
    NuErrorUnk005bba50();
    return 0;
  }
  return type->progress_size;
}

// from saga legoapi/gizmo/base/gizflow.cpp
// FUNCTION: LEGOBATMAN 0x005bd5b0
void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                            i32 progress_index, i32 type_id, char *name) {
  if (type_id == -1 && name != NULL)
    type_id = GizmoGetTypeIDByName(gizmo_sys, name);
  if (type_id == -1)
    return;
  GIZMOTYPE *type = &gizmotypes->types[type_id];
  GIZMOSET *set = &gizmo_sys->sets[type_id];
  void *progress;
  if (type->buffer != NULL && progress_index >= 0 &&
      progress_index < gizmotypes->unk4)
    progress = type->buffer[progress_index];
  else
    progress = NULL;
  if (type->fns.clear_progress_fn != NULL)
    type->fns.clear_progress_fn(world, progress);
  if (type->fns.store_progress_fn != NULL)
    type->fns.store_progress_fn(world, set->data, progress);
}

// from saga legoapi/gizmo/base/gizmo.cpp
// FUNCTION: LEGOBATMAN 0x005bd640
void GizmoActivateReverse(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo, i32 reverse,
                          i32 visibility, i32 c) {
  i32 command = 2;
  if (visibility != 0)
    command = 6;
  if (gizmo == NULL || gizmotypes == NULL ||
      gizmotypes->types[gizmo->type_id].fns.activate_rev_fn == NULL)
    return;
  command |= 1;
  if (gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse,
                                                            command) == 0)
    return;
  command &= ~1;
  gizmotypes->types[gizmo->type_id].fns.activate_rev_fn(gizmo, reverse,
                                                        command);
  if (visibility != 0)
    GizmoSetVisibility(gizmo_sys, gizmo, reverse == 0, 1);
}
