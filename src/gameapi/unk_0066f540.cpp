// gameapi/unk_0066f540.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "area_unk.h"
#include "edgizshadow_unk.h"
#include "emptystring_unk.h"
#include "gizmo_unk.h"
// The rest of this TU is the Mac's edGizShadow file (saga
// legoapi/gizmos/fx/edgizshadowmachine.cpp, edGizShadow_GetMaxGizmos ..
// EdGizShadowMachine_RegisterGizmo 0x66f960); Batman's version has a preset
// switch and a longer version history than saga's.

#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

static char *edGizShadow_Name = "ShadowDirection";
static char *edGizShadow_OutputName = "Dont Use Me!";
i32 edGizShadow_gizmotype_id = 0;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
extern "C" char EdFileReadChar(void);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 edGizShadow_GetMaxGizmos(void *world) { return 1; }

void edGizShadow_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                           void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  AddGizmo(gizmo_sys, type_id, NULL, &world->shadow_editor);
}

char *edGizShadow_GetGizmoName(GIZMO *gizmo) { return edGizShadow_Name; }

i32 edGizShadow_GetOutput(GIZMO *gizmo, i32 a, i32 b) { return 0; }

char *edGizShadow_GetOutputName(GIZMO *gizmo, i32 output_index) {
  return edGizShadow_OutputName;
}

i32 edGizShadow_GetNumOutputs(GIZMO *gizmo) { return 1; }

static __declspec(noinline) void edGizShadow_SetPreset(EDGIZSHADOW *shadow,
                                                       i32 preset) {
  switch (preset) {
  case 0:
    shadow->preset = 0;
    break;
  case 1:
    shadow->spread = 2.0f;
    shadow->falloff = 0.5f;
    shadow->bias = 0.0001f;
    shadow->softness = 0.0005f;
    shadow->distance20 = 7.0f;
    shadow->distance24 = 5.0f;
    shadow->coefficients[0] = 1.2f;
    shadow->coefficients[1] = 0.48f;
    shadow->coefficients[2] = 0.0f;
    shadow->height_offset = -0.5f;
    shadow->secondary_strength = 0.4f;
    shadow->preset = 1;
    break;
  case 2:
    shadow->spread = 2.0f;
    shadow->falloff = 0.1f;
    shadow->bias = 0.0005f;
    shadow->softness = 0.01f;
    shadow->distance20 = 25.0f;
    shadow->distance24 = 15.0f;
    shadow->coefficients[0] = 0.5f;
    shadow->coefficients[1] = 0.0f;
    shadow->coefficients[2] = 0.5f;
    shadow->height_offset = -15.0f;
    shadow->secondary_strength = 0.4f;
    shadow->preset = 2;
    break;
  }
}

i32 edGizShadow_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || world->shadow_editor == NULL)
    return 0;
  EDGIZSHADOW *shadow = world->shadow_editor;
  i32 version = EdFileReadChar();
  i32 count = EdFileReadChar();
  for (i32 i = 0; i < count; i++) {
    EdFileReadNuVec(&shadow->direction);
    shadow->secondary_strength = EdFileReadFloat();
    if (version >= 2) {
      shadow->spread = EdFileReadFloat();
      shadow->falloff = EdFileReadFloat();
    } else {
      shadow->spread = 2.0f;
      shadow->falloff = 0.5f;
    }
    if (version >= 3) {
      shadow->bias = EdFileReadFloat();
      shadow->softness = EdFileReadFloat();
    } else {
      shadow->bias = 0.0005f;
      shadow->softness = 0.01f;
    }
    if (version >= 4)
      shadow->distance20 = EdFileReadFloat();
    else
      shadow->distance20 = 22.0f;
    if (version >= 5) {
      EdFileReadFloat();
      EdFileReadFloat();
    }
    if (version >= 6) {
      shadow->coefficients[0] = EdFileReadFloat();
      shadow->coefficients[1] = EdFileReadFloat();
      shadow->coefficients[2] = EdFileReadFloat();
    }
    if (version >= 7)
      shadow->height_offset = EdFileReadFloat();
    if (version >= 8)
      shadow->preset = EdFileReadInt();
    if (version >= 9) {
      shadow->distance24 = EdFileReadFloat();
      if (version == 9) {
        shadow->distance24 = 0.9f;
        edGizShadow_SetPreset(shadow, version - 8);
        goto apply;
      }
    } else {
      shadow->distance24 = 0.9f;
    }
    if (version < 8) {
      if (world->area != NULL)
        shadow->preset = (*(u8 *)&world->area->flags & 1) ? 2 : 1;
    } else if (version < 9) {
      shadow->secondary_strength = 0.4f;
      edGizShadow_SetPreset(shadow, 1);
      shadow->preset = 0;
    } else if (version < 11) {
      edGizShadow_SetPreset(shadow, 1);
    } else if (version < 12) {
      if (shadow->secondary_strength < (f64)0.05f)
        shadow->secondary_strength = 0.4f;
    }
  apply:
    edGizShadow_SetPreset(shadow, shadow->preset);
  }
  return 1;
}

void *edGizShadow_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
  world->shadow_editor = (EDGIZSHADOW *)world->buffer_ptr.void_ptr;
  world->buffer_ptr.addr += sizeof(EDGIZSHADOW);
  memset(world->shadow_editor, 0, sizeof(EDGIZSHADOW));
  world->shadow_editor->direction.x = -2.0f;
  world->shadow_editor->direction.y = -10.0f;
  world->shadow_editor->direction.z = -2.0f;
  // Preset 1 of edGizShadow_SetPreset.
  EDGIZSHADOW *shadow = world->shadow_editor;
  shadow->spread = 2.0f;
  shadow->falloff = 0.5f;
  shadow->bias = 0.0001f;
  shadow->softness = 0.0005f;
  shadow->distance20 = 7.0f;
  shadow->distance24 = 5.0f;
  shadow->coefficients[0] = 1.2f;
  shadow->coefficients[1] = 0.48f;
  shadow->coefficients[2] = 0.0f;
  shadow->height_offset = -0.5f;
  shadow->secondary_strength = 0.4f;
  shadow->preset = 1;
  world->shadow_editor->preset = 0;
  return world->shadow_editor;
}

ADDGIZMOTYPE *EdGizShadowMachine_RegisterGizmo(i32 type_id) {
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "ShadowEditor";
  addtype.prefix = "";
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = edGizShadow_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = edGizShadow_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = edGizShadow_GetGizmoName;
  addtype.fns.get_output_fn = edGizShadow_GetOutput;
  addtype.fns.get_output_name_fn = edGizShadow_GetOutputName;
  addtype.fns.get_num_outputs_fn = edGizShadow_GetNumOutputs;
  addtype.fns.activate_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = NULL;
  addtype.fns.clear_progress_fn = NULL;
  addtype.fns.store_progress_fn = NULL;
  addtype.fns.reset_fn = NULL;
  addtype.fns.reserve_buffer_space_fn = edGizShadow_ReserveBufferSpace;
  addtype.fns.load_fn = edGizShadow_Load;
  edGizShadow_gizmotype_id = type_id;
  return &addtype;
}

void Unk_0066fa50(void) {}
