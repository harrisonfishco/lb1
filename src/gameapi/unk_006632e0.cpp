// gameapi/unk_006632e0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "ai/aisys_alloc.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "gamecamera_unk.h"
#include "gizmo_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct GIZAIMESSAGE_s;
// GLOBAL: LEGOBATMAN 0x00967b94
i32 gizaimessage_gizmotype_id = -1;
// GLOBAL: LEGOBATMAN 0x00ad210c
GIZAIMESSAGESYS_s *gizaimessagesys = 0;

// GLOBAL: LEGOBATMAN 0x00ad2110
GIZAIMESSAGE_s *g_unk00ad2110 = 0;

// FUNCTION: LEGOBATMAN 0x006632e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk663300Item {
  char data[0x38];
};
struct Unk663300Pool {
  i32 count;
  Unk663300Item *items;
  NULISTHDR list;
  NULISTHDR active;
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// FUNCTION: LEGOBATMAN 0x00663300
void ResetGizAIMessageSys(struct gizaimessagesys_s *sys) {
  Unk663300Pool *p = (Unk663300Pool *)sys;
  i32 i;
  if (p != 0) {
    memset(&p->list, 0, sizeof(p->list));
    memset(&p->active, 0, sizeof(p->active));
    memset(p->items, 0, p->count * sizeof(Unk663300Item));
    for (i = 0; i < p->count; i++) {
      NuListAppend(&p->list, (NULISTLNK *)&p->items[i]);
    }
  }
  g_unk00ad2110 = 0;
}

// FUNCTION: LEGOBATMAN 0x00663380
void Unk_ClearListF28(char *obj) {
  if (obj) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0x10);
    NULISTLNK *n = NuListGetHead(list);
    while (n) {
      *(f32 *)((char *)n + 0x28) = 0.0f;
      n = NuListGetNext(list, n);
    }
  }
}

struct GIZAIMESSAGE_s {
  NULISTLNK links;     // 0x00
  char name[0x20];     // 0x08
  f32 value;           // 0x28
  i8 output_values[8]; // 0x2c
  i8 output_count;     // 0x34
  u8 field_0x35;
  u16 flags; // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};
struct GIZAIMESSAGESYS_s {
  i32 count;                // 0x00
  GIZAIMESSAGE_s *messages; // 0x04
  NULISTHDR free_list;      // 0x08
  NULISTHDR active_list;    // 0x10
};

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
extern "C" int sprintf(char *buf, const char *fmt, ...);

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
i32 NuStrNICmp(const char *a, const char *b, i32 n);
int sprintf(char *buf, const char *fmt, ...);
// GLOBAL: LEGOBATMAN 0x00967b98
static char gizaimessage_prefix[5] = "msg_";

// from saga legoapi/gizmo/base/gizmessage.cpp
// FUNCTION: LEGOBATMAN 0x006633c0
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message) {
  char local[32];
  NULISTLNK *node = NULL;
  if (sys != NULL) {
    if (message != NULL) {
      node = &message->links;
    } else if (name != NULL) {
      if (NuStrIStr((char *)name, gizaimessage_prefix) != NULL) {
        sprintf(local, "%s", name);
      } else {
        if (NuStrLen(name) + NuStrLen(gizaimessage_prefix) + 1 >=
            (i32)sizeof(local)) {
          return NULL;
        }
        sprintf(local, "%s%s", gizaimessage_prefix, name);
      }

      for (node = NuListGetHead(&sys->active_list); node != NULL;
           node = NuListGetNext(&sys->active_list, node)) {
        if (NuStrNICmp(local, ((GIZAIMESSAGE_s *)node)->name, sizeof(local)) ==
            0) {
          break;
        }
      }

      if (node == NULL) {
        node = NuListGetHead(&sys->free_list);
        if (node != NULL) {
          NuListRemove(&sys->free_list, node);
          NuListAppend(&sys->active_list, node);
          NuStrNCpy(((GIZAIMESSAGE_s *)node)->name, local, sizeof(local));
        }
      }
    }
  }
  return (GIZAIMESSAGE_s *)node;
}

// FUNCTION: LEGOBATMAN 0x00663510
NULISTLNK *QueryGizAIMessage(GIZAIMESSAGESYS_s *sys, GIZAIMESSAGE_s *message) {
  if (message == NULL) {
    return NuListGetHead(&sys->active_list);
  }
  return NuListGetNext(&sys->active_list, &message->links);
}

typedef struct GIZMOSYS_s GIZMOSYS;

// FUNCTION: LEGOBATMAN 0x00663540
i32 GizAIMessage_GetMaxGizmos(void *world) { return 0x40; }

// FUNCTION: LEGOBATMAN 0x00663550
void GizAIMessage_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world,
                            void *unused) {
  if (gizaimessagesys == NULL)
    return;
  GIZAIMESSAGE_s *message =
      (GIZAIMESSAGE_s *)NuListGetHead(&gizaimessagesys->active_list);
  while (message != NULL) {
    if ((message->flags & 1) != 0) {
      AddGizmo(gizmo_sys, gizaimessage_gizmotype_id, NULL, message);
      message->flags |= 2;
    }
    message = (GIZAIMESSAGE_s *)NuListGetNext(&gizaimessagesys->active_list,
                                              &message->links);
  }
}

// FUNCTION: LEGOBATMAN 0x006635b0
char *GizAIMessage_GetName(GIZAIMESSAGE_s *message) {
  return message != NULL ? message->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x006635c0
char *GizAIMessage_GetGizmoName(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return NULL;
  return ((GIZAIMESSAGE_s *)gizmo->object)->name;
}

// FUNCTION: LEGOBATMAN 0x006635e0
i32 GizAIMessage_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo == NULL || gizmo->object == NULL || (u32)output_index > 7)
    return 0;
  GIZAIMESSAGE_s *message = (GIZAIMESSAGE_s *)gizmo->object;
  return message->value == (f32)message->output_values[output_index];
}

// FUNCTION: LEGOBATMAN 0x00663620
char *GizAIMessage_GetOutputName(GIZMO *gizmo, i32 output_index) {
  // GLOBAL: LEGOBATMAN 0x00ad2114
  static char returnstr[4];
  if (gizmo == NULL || gizmo->object == NULL || (u32)output_index > 7)
    return NULL;
  GIZAIMESSAGE_s *message = (GIZAIMESSAGE_s *)gizmo->object;
  sprintf(returnstr, "%d", (i32)message->output_values[output_index]);
  return returnstr;
}

// FUNCTION: LEGOBATMAN 0x00663660
i32 GizAIMessage_GetNumOutputs(GIZMO *gizmo) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  return ((GIZAIMESSAGE_s *)gizmo->object)->output_count;
}

// FUNCTION: LEGOBATMAN 0x00663680
ADDGIZMOTYPE *GizAIMessage_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2118
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = "Message";
  addtype.prefix = gizaimessage_prefix;
  addtype.progress_size = 0;
  addtype.fns.get_max_gizmos_fn = GizAIMessage_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizAIMessage_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.draw_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = GizAIMessage_GetGizmoName;
  addtype.fns.get_output_fn = GizAIMessage_GetOutput;
  addtype.fns.get_output_name_fn = GizAIMessage_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizAIMessage_GetNumOutputs;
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
  addtype.fns.reserve_buffer_space_fn = NULL;
  addtype.fns.load_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  gizaimessage_gizmotype_id = type_id;
  return &addtype;
}

// TCS layout, from saga-pc legoapi/gizmo/base/gizmessage.h
typedef struct gizaimessage_s { // size 0x38
  NULISTLNK links;              // 0x00
  char name[32];                // 0x08
  f32 value;                    // 0x28
  i8 output_values[8];          // 0x2c
  i8 output_count;              // 0x34
  u8 unknown_35;                // 0x35
  u16 flags;                    // 0x36
} GIZAIMESSAGE;

// TCS layout, from saga-pc legoapi/gizmo/base/gizmessage.h
typedef struct gizaimessagesys_s { // size 0x18
  i32 count;                       // 0x00
  GIZAIMESSAGE *messages;          // 0x04
  NULISTHDR free_list;             // 0x08
  NULISTHDR active_list;           // 0x10
} GIZAIMESSAGESYS;

void ResetGizAIMessageSys(GIZAIMESSAGESYS *sys);

// from saga-pc legoapi/gizmessage.cpp
// FUNCTION: LEGOBATMAN 0x00663770
GIZAIMESSAGESYS *CreateGizAIMessageSys(VARIPTR *buffer, VARIPTR *buffer_end,
                                       i32 count) {
  GIZAIMESSAGESYS *sys = (GIZAIMESSAGESYS *)AISysBufferAlloc(
      buffer, buffer_end, sizeof(GIZAIMESSAGESYS));
  if (sys != NULL) {
    memset(sys, 0, sizeof(GIZAIMESSAGESYS));
    sys->messages = (GIZAIMESSAGE *)AISysBufferAlloc(
        buffer, buffer_end, (u32)count * sizeof(GIZAIMESSAGE));
    if (sys->messages != NULL) {
      sys->count = count;
      ResetGizAIMessageSys(sys);
    }
  }
  return sys;
}

// FUNCTION: LEGOBATMAN 0x006637e0
f32 GetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name,
                         GIZAIMESSAGE_s *out) {
  GIZAIMESSAGE_s *msg = CheckGizAIMessage(sys, name, out);
  if (msg != 0) {
    return msg->value;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00663810
void SetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name, f32 value,
                          GIZAIMESSAGE_s *out) {
  GIZAIMESSAGE_s *msg = CheckGizAIMessage(sys, name, out);
  if (msg != 0) {
    msg->value = value;
  }
}
