// batman/unk_00481b80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include <string.h>

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/gameanim_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x00481b80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct UnkBitWorld;
i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear);
i32 NuAToI(const char *s);
struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
// GLOBAL: LEGOBATMAN 0x009f7808
extern char g_credits_flags[0x80];

// FUNCTION: LEGOBATMAN 0x00481bb0
static void GizAction_ActivateEffect(void *flow, void *box, char **params,
                                     i32 count) {
  i32 visible = 1;
  i32 id = -1;
  for (i32 i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "switch_id");
    if (value != NULL) {
      value += NuStrLen("switch_id") + 1;
      id = NuAToI(value);
      if (id < 0 || id >= 0x80) {
        id = -1;
      }
    } else if (NuStrICmp(params[i], "FALSE") == 0) {
      visible = 0;
    }
  }
  if (id != -1) {
    g_credits_flags[id] = visible;
    Unk_SetWorldFlagBit(
        *(UnkBitWorld **)((char *)WorldInfo_CurrentlyActive() + 0x134), id,
        visible);
  }
}

// FUNCTION: LEGOBATMAN 0x00481c90
static void GizAction_ActivatePartEffect(void *flow, void *box, char **params,
                                         i32 count) {
  i32 visible = 1;
  i32 id = -1;
  for (i32 i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "part_effect_id");
    if (value != NULL) {
      value += NuStrLen("part_effect_id") + 1;
      id = NuAToI(value);
      if (id < 0 || id >= 0x80) {
        id = -1;
      }
    } else if (NuStrICmp(params[i], "FALSE") == 0) {
      visible = 0;
    }
  }
  if (id != -1) {
    g_credits_flags[id] = visible;
    Unk_SetWorldFlagBit(
        *(UnkBitWorld **)((char *)WorldInfo_CurrentlyActive() + 0x134), id,
        visible);
  }
}

struct Special00481d70 {
  int a, b, c;
};
struct World00481d70 {
  char pad0[0x140];
  void *scn140;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(Special00481d70 *special, i32 visible);

// FUNCTION: LEGOBATMAN 0x00481d70
static void GizAction_SetVisibility(void *a, void *b, char **args, i32 count) {
  i32 visible = 1;
  Special00481d70 special;
  memset(&special, 0, sizeof(special));
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      s += NuStrLen("name=");
      NuSpecialFind((nugscn_s *)((World00481d70 *)WORLD)->scn140,
                    (nuhspecial_s *)&special, s, 1);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      visible = 0;
    }
  }
  if (NuSpecialExistsFn((nuhspecial_s *)&special) != 0)
    NuSpecialSetVisibility(&special, visible);
}

struct GIZMOSYS_s;
i32 GizmoGetTypeIDByName(GIZMOSYS_s *gizmo_sys, char *name);
struct GIZMO_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible,
                        i32 a);

// FUNCTION: LEGOBATMAN 0x00481e60
static void GizAction_SetGizmoVisibility(void **sys, void *b, char **args,
                                         i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 visible = 1;
  i32 type_id = -1;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
      s += NuStrLen("name=");
      type_id = GizmoGetTypeIDByName((GIZMOSYS_s *)(*sys), s);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      visible = 0;
    }
  }
  if (name != 0) {
    void *gizmo = GizmoFindByName((GIZMOSYS_s *)(*sys), type_id, name);
    if (gizmo != 0)
      GizmoSetVisibility((GIZMOSYS_s *)(*sys), (GIZMO_s *)gizmo, visible, 1);
  }
}

void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);

struct Entry00482180 {
  char pad0[0xa];
  u16 bit0 : 1;
  u16 bit1 : 1;
  u16 pad1 : 6;
  u16 bit8 : 1;
  u16 pad2 : 7;
  char pad3[0x1c - 0xc];
  char *name;
};
struct List00482180 {
  int a;
  int count;
  char *entries;
};

struct Entry00481fa0 {
  char pad0[0x17];
  u8 id;
  u16 f0 : 1;
  u16 f1 : 1;
  u16 f2 : 1;
  u16 f3 : 1;
  u16 f4 : 3;
  u16 f7 : 1;
  char pad1a[0x2c - 0x1a];
};
struct List00481fa0 {
  Entry00481fa0 *first;
  int b;
  int count;
};
struct World00481fa0 {
  char pad0[0x5220];
  List00481fa0 *list;
};
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name);
i32 NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00481fa0
static void GizAction_SetPickupVisibility(void *flow, void *box, char **params,
                                          i32 count) {
  i32 i;
  i32 id = -1;
  i32 visible = 1;
  Entry00481fa0 *pickup = NULL;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != NULL) {
      value += NuStrLen("name=");
      pickup =
          (Entry00481fa0 *)GizmoPickup_FindByName((WORLDINFO_s *)WORLD, value);
    } else if ((value = NuStrIStr(params[i], "id=")) != NULL) {
      value += NuStrLen("id") + 1;
      id = NuAToI(value);
    } else if (NuStrIStr(params[i], "FALSE") != NULL) {
      visible = 0;
    }
  }
  if (pickup != NULL) {
    pickup->f1 = visible;
    pickup->f2 = visible;
    pickup->f7 = visible;
    return;
  }
  if (id < 0) {
    return;
  }
  pickup = ((World00481fa0 *)WORLD)->list->first;
  for (i = 0; pickup != NULL && i < ((World00481fa0 *)WORLD)->list->count;
       ++i, ++pickup) {
    if (pickup->f3 == 0 && pickup->id == id) {
      pickup->f1 = visible;
      pickup->f2 = visible;
      pickup->f7 = visible;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00482180
static void GizAction_TurnOnFlowBox(List00482180 *list, void *b, char **args,
                                    i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 flag = 1;
  i32 complete = 0;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name") + 1;
    } else if (NuStrICmp(args[i], "FALSE") == 0) {
      flag = 0;
    } else if (NuStrICmp(args[i], "Complete") == 0) {
      complete = 1;
    }
  }
  if (list != 0 && name != 0) {
    for (i32 j = 0; j < list->count; j++) {
      i32 off = j * 0x20;
      char *n = *(char **)(list->entries + off + 0x1c);
      if (n != 0 && NuStrICmp(n, name) == 0) {
        ((Entry00482180 *)(list->entries + off))->bit0 = flag;
        if (flag == 0) {
          ((Entry00482180 *)(list->entries + off))->bit8 = 0;
        } else if (complete != 0) {
          ((Entry00482180 *)(list->entries + off))->bit1 = 1;
          ((Entry00482180 *)(list->entries + off))->bit0 = 0;
        }
      }
    }
  }
}

struct FlowBox00482300 {
  char pad0[8];
  u8 state;
  char pad9[0x1c - 9];
  char *name;
};
struct Flow00482300 {
  int a;
  int count;
  FlowBox00482300 *boxes;
};

// FUNCTION: LEGOBATMAN 0x00482300
static void GizAction_ForceBoxReProcess(Flow00482300 *flow, void *box,
                                        char **params, i32 count) {
  char *name = NULL;
  for (i32 i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != NULL) {
      name = value + NuStrLen("name") + 1;
    }
  }
  if (flow != NULL && name != NULL) {
    for (i32 j = 0; j < flow->count; ++j) {
      if (flow->boxes[j].name != NULL &&
          NuStrICmp(flow->boxes[j].name, name) == 0) {
        flow->boxes[j].state -= 10;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004823d0
static void GizAction_ActivateGizmo(void **sys, void *b, char **args,
                                    i32 count) {
  i32 i = 0;
  char *name = 0;
  i32 active = 1;
  i32 type_id = -1;
  for (; i < count; i++) {
    char *s = NuStrIStr(args[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    } else if ((s = NuStrIStr(args[i], "type=")) != 0) {
      s += NuStrLen("type=");
      type_id = GizmoGetTypeIDByName((GIZMOSYS_s *)(*sys), s);
    } else if (NuStrIStr(args[i], "FALSE") != 0) {
      active = 0;
    }
  }
  if (name != 0) {
    void *gizmo = GizmoFindByName((GIZMOSYS_s *)(*sys), type_id, name);
    if (gizmo != 0)
      GizmoActivate((GIZMOSYS_s *)(*sys), (GIZMO_s *)gizmo, active, 1);
  }
}

extern i32 buildit_gizmotype_id;
extern i32 dig_gizmotype_id;
struct GameObject_s;
extern GameObject_s *Player[8];
void *ActivateCharacter(char *name, void *pos, i32 has_roty, i32 roty);
void DeactivateCharacter(char *name);
struct GameObject_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void GizBuildIt_KillParts(struct GIZBUILDIT_s *buildit);
i32 FUN_0073c990(f32 v);
i32 NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00482510
static void GizAction_ActivateChar(void **flow, void *b, char **params,
                                   i32 count) {
  char *name = 0;
  i32 activate = 1;
  i32 has_roty = 0;
  char *buildit = 0;
  char *mechanic = 0;
  char *world = (char *)WorldInfo_CurrentlyActive();
  i32 roty = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[i], "TRUE") == 0) {
      activate = 1;
    } else if (NuStrICmp(params[i], "FALSE") == 0) {
      activate = 0;
    } else if ((value = NuStrIStr(params[i], "buildit=")) != 0) {
      value += NuStrLen("buildit=");
      void **gizmo = (void **)GizmoFindByName((GIZMOSYS_s *)(*flow),
                                              buildit_gizmotype_id, value);
      if (gizmo != 0 && *gizmo != 0)
        buildit = (char *)*gizmo;
    } else if ((value = NuStrIStr(params[i], "mechanic=")) != 0) {
      value += NuStrLen("mechanic=");
      void **gizmo = (void **)GizmoFindByName((GIZMOSYS_s *)(*flow),
                                              dig_gizmotype_id, value);
      if (gizmo != 0 && *gizmo != 0)
        mechanic = (char *)*gizmo;
    } else if ((value = NuStrIStr(params[i], "roty=")) != 0) {
      value += NuStrLen("roty=");
      roty = (i32)(NuAToI(value) * 182.04444885253906);
      has_roty = 1;
    }
  }
  if (activate != 0) {
    if (name != 0) {
      char *pos = 0;
      if (buildit != 0) {
        pos = buildit + 0x34;
        if (has_roty == 0) {
          roty = *(u16 *)(buildit + 0x78);
          has_roty = 1;
        }
      }
      if (mechanic != 0)
        pos = mechanic + 0x10;
      if (ActivateCharacter(name, pos, has_roty, roty) == 0 && buildit != 0)
        GizBuildIt_KillParts((struct GIZBUILDIT_s *)buildit);
    }
  } else if (name != 0) {
    if (((char *)Player[0]) != 0 &&
        (*(u32 *)(((char *)Player[0]) + 0x1fc) & 0x1000) &&
        *(u8 *)(((char *)Player[0]) + 0x257) == 0 &&
        *(u8 *)(((char *)Player[0]) + 0x3c8) != 0xff) {
      char *c = (char *)(*(char **)(*(char **)(world + 0x2bf8) + 0x224)) +
                *(u8 *)(((char *)Player[0]) + 0x3c8) * 0xa8;
      if (c != 0 && NuStrICmp(c, name) == 0)
        ReleaseTakeOver((GameObject_s *)Player[0], 0);
    }
    if (((char *)Player[1]) != 0 &&
        (*(u32 *)(((char *)Player[1]) + 0x1fc) & 0x1000) &&
        *(u8 *)(((char *)Player[1]) + 0x257) == 0 &&
        *(u8 *)(((char *)Player[1]) + 0x3c8) != 0xff) {
      char *c = (char *)(*(char **)(*(char **)(world + 0x2bf8) + 0x224)) +
                *(u8 *)(((char *)Player[0]) + 0x3c8) * 0xa8;
      if (c != 0 && NuStrICmp(c, name) == 0)
        ReleaseTakeOver((GameObject_s *)Player[1], 0);
    }
    DeactivateCharacter(name);
  }
}

struct Techno00482aa0 {
  u8 pad0[0x82];
  u8 movement;    // 0x82
  u8 target_mode; // 0x83
  u8 pad84[0x8b - 0x84];
  u8 f8b_0 : 3;
  u8 complete : 1;
  u8 f8b_4 : 4;
  char target_name[0x10]; // 0x8c
  u8 pad9c[0xb8 - 0x9c];
  void *controlled; // 0xb8
};
struct Operator00482aa0 {
  u8 pad0[0x9db];
  u8 character_context; // 0x9db
};
struct GizWorld00482aa0 {
  u8 pad0[0x2b0c];
  void *gizmo_sys; // 0x2b0c
};
struct GameObject_s;
struct GAMEPAD_s;
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;

// from saga-pc legogame/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x004828d0
static void GizActions_ChangeObstTriggerType(void **flow, void *box,
                                             char **params, i32 count) {
  i32 i;
  i32 mode = -1;
  char *name = NULL;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != NULL) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[i], "AUTOSTART") == 0) {
      mode = 0;
    } else if (NuStrICmp(params[i], "PROXIMITY") == 0) {
      mode = 1;
    } else if (NuStrICmp(params[i], "PROXIMITYGROUND") == 0) {
      mode = 2;
    } else if (NuStrICmp(params[i], "NOTRIGGER") == 0) {
      mode = 3;
    } else if (NuStrICmp(params[i], "TECHNOONLY") == 0) {
      mode = 4;
    } else if (NuStrICmp(params[i], "INBOXANDGROUND") == 0) {
      mode = 6;
    } else if (NuStrICmp(params[i], "INBOX") == 0) {
      mode = 5;
    } else if (NuStrICmp(params[i], "PUSHONLY") == 0) {
      mode = 7;
    }
  }
  if (name == NULL || mode == -1) {
    return;
  }
  void **gizmo = (void **)GizmoFindByName((GIZMOSYS_s *)(*flow),
                                          obstacle_gizmotype_id, name);
  if (gizmo != NULL && *gizmo != NULL) {
    ((u8 *)*gizmo)[0xc5] = (u8)mode;
  }
}

struct GAMECAMERA_s;
struct TechnoTarget_s;
i32 Techno_FindOperator(void *target, GAMEPAD_s **pad,
                        GameObject_s **operator_object);
void *Technos_FindTgt(TechnoTarget_s *techno);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);

// FUNCTION: LEGOBATMAN 0x00482aa0
void GizAction_ChangeTechnoTgt(void *flow, void *box, char **params,
                               i32 count) {
  char *techno_name = 0;
  char *target_name = 0;
  char old_name[16] = {0};
  i32 target_kind = 0;
  Operator00482aa0 *operator_object = 0;
  u8 movement = 0xff;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "techno=");
    if (value != 0) {
      techno_name = value + NuStrLen("techno=");
    } else if ((value = NuStrIStr(params[index], "target=")) != 0) {
      target_name = value + NuStrLen("target=");
    } else if (NuStrICmp(value, "Move_Waggle") == 0) {
      movement = 1;
    } else if (NuStrICmp(value, "Move_Spin") == 0) {
      movement = 2;
    } else if (NuStrICmp(value, "Move_Horizontal") == 0) {
      movement = 4;
    } else if (NuStrICmp(value, "Move_Vertical") == 0) {
      movement = 3;
    } else if (NuStrICmp(value, "Move_Hold") == 0) {
      movement = 0;
    } else if (NuStrICmp(params[index], "GIZMO") == 0) {
      target_kind = 3;
    } else if (NuStrICmp(params[index], "HSPECIAL") == 0) {
      target_kind = 2;
    } else if (NuStrICmp(params[index], "CREATURE") == 0) {
      target_kind = 1;
    } else if (NuStrICmp(params[index], "NO_TARGET") == 0) {
      target_kind = -1;
    }
  }
  if (techno_name == 0 || (target_name == 0 && target_kind != -1)) {
    return;
  }
  void **gizmo = (void **)GizmoFindByName(
      (GIZMOSYS_s *)(((GizWorld00482aa0 *)WORLD)->gizmo_sys),
      GizmoGetTypeIDByName(
          (GIZMOSYS_s *)(((GizWorld00482aa0 *)WORLD)->gizmo_sys), "Techno"),
      techno_name);
  Techno00482aa0 *techno = (Techno00482aa0 *)(gizmo != 0 ? *gizmo : 0);
  if (techno == 0) {
    return;
  }
  if (movement != 0xff) {
    techno->movement = movement;
  }
  if (target_kind == -1) {
    Techno_FindOperator(techno->controlled, 0,
                        (GameObject_s **)&operator_object);
    techno->controlled = 0;
    NuStrCpy(techno->target_name, "");
    techno->complete = 0;
    techno->target_mode = 0;
    if (operator_object != 0) {
      operator_object->character_context = 0xff;
    }
  }
  void *old_controlled = techno->controlled;
  NuStrCpy(old_name, techno->target_name);
  i32 old_complete = techno->complete;
  techno->controlled = 0;
  NuStrNCpy(techno->target_name, target_name, sizeof(techno->target_name));
  techno->target_mode = (u8)target_kind;
  techno->complete = 0;
  GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
  if (Technos_FindTgt((TechnoTarget_s *)techno) == 0) {
    techno->target_mode = 0;
    if (Technos_FindTgt((TechnoTarget_s *)techno) == 0) {
      NuStrCpy(techno->target_name, old_name);
      techno->complete = old_complete;
      techno->target_mode = (u8)target_kind;
      techno->controlled = old_controlled;
    }
  }
}

struct GIZFLOW_s;
struct FLOWBOX_s;
struct GIZAIMESSAGESYS_s;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, const char *name,
                                  GIZAIMESSAGE_s *def);

// FUNCTION: LEGOBATMAN 0x00482ed0
static void GizAction_SetAIMessage(GIZFLOW_s *flow, FLOWBOX_s *box,
                                   char **params, int count) {
  f32 value = 0.0f;
  i32 mode = 0;
  char *name = 0;
  for (i32 index = 0; index < count; index++) {
    char *argument = NuStrIStr(params[index], "Name");
    if (argument != 0)
      name = argument + NuStrLen("Name") + 1;
    else if ((argument = NuStrIStr(params[index], "Val")) != 0) {
      argument += NuStrLen("Val") + 1;
      value = NuAToF(argument);
    } else if ((argument = NuStrIStr(params[index], "increment=")) != 0) {
      argument += NuStrLen("increment=");
      value = NuAToF(argument);
      mode = 1;
    } else if ((argument = NuStrIStr(params[index], "decrement=")) != 0) {
      argument += NuStrLen("decrement=");
      value = NuAToF(argument);
      mode = -1;
    }
  }
  GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, name, 0);
  switch (mode) {
  case 0:
    message->value = value;
    break;
  case 1:
    message->value = message->value + value;
    break;
  case -1:
    message->value = message->value - value;
    break;
  }
}

struct GIZFLOW_s;

struct GIZFLOW_s {
  GIZMOSYS_s *gizmo_sys; // 0x00
};

// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;

GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
void GizObstacle_JumpToEnd(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE_s *obstacle);

extern nuvec_s v000;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
AISTATE *AIStateFind(char *name, AISCRIPT *script);
i32 CharIDFromName(char *name);

// from saga-pc legogame/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00483070
static void GizAction_SetAIState(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                                 char **params, int count) {
  i32 index;
  i32 object_index;
  f32 range_squared = 0.0f;
  i32 type_count = 0;
  i32 matching_type = 0;
  nuvec_s origin = v000;
  GameObject_s *named_object = NULL;
  char *state_name = NULL;
  i32 types[10];
  for (index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Character");
    if (value != NULL) {
      named_object = GetNamedGameObject(WORLD->aiSys2bf8, value + 10);
    }
    if ((value = NuStrIStr(params[index], "range")) != NULL) {
      value += NuStrLen("range") + 1;
      range_squared = NuAToF(value);
      range_squared *= range_squared;
    } else if ((value = NuStrIStr(params[index], "type")) != NULL) {
      value += NuStrLen("type") + 1;
      i32 global_type = CharIDFromName(value);
      if (global_type != -1) {
        types[type_count++] = global_type;
      }
    } else if ((value = NuStrIStr(params[index], "State")) != NULL) {
      state_name = value + NuStrLen("State") + 1;
    }
  }

  if (state_name == NULL || (type_count <= 0 && !(range_squared > 0.0f))) {
    if (named_object != NULL) {
      ((AISCRIPTPROCESS_s *)named_object->process290)->next_state = AIStateFind(
          state_name, ((AISCRIPTPROCESS_s *)named_object->process290)->script);
    }
    return;
  }
  if (named_object != NULL) {
    origin = named_object->v80;
  }
  for (object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index) {
    nuvec_s difference;
    f32 distance_squared;
    i32 type_index;
    GameObject_s *object;
    if ((Obj[object_index].flags1fc & 1) == 0 ||
        (Obj[object_index].flags1fc & 0x1000) == 0 ||
        (Obj[object_index].flags1f8 & 0x400) == 0) {
      continue;
    }
    object = &Obj[object_index];
    NuVecSub(&difference, &origin, &object->position);
    distance_squared = difference.x * difference.x +
                       difference.y * difference.y +
                       difference.z * difference.z;
    if (type_count != 0) {
      for (type_index = 0; type_index < type_count; ++type_index) {
        if (object->character_id == types[type_index]) {
          matching_type = 1;
        }
      }
      if (matching_type != 0 && range_squared > distance_squared) {
        ((AISCRIPTPROCESS_s *)object->process290)->next_state =
            AIStateFind(state_name, ((AISCRIPTPROCESS_s *)object->p4)->script);
      }
    } else if (range_squared > distance_squared) {
      ((AISCRIPTPROCESS_s *)object->process290)->next_state = AIStateFind(
          state_name, ((AISCRIPTPROCESS_s *)object->process290)->script);
    }
  }
}

struct LEVELDATA_s483510 {
  char pad0[0x62];
  i16 idx;
};
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
void *NewCutScene(void *info, struct cutsys_s *system, char *name);
void GoToNewLevel(i32 idx);
void CompleteLevel(WORLDINFO_s *world);
extern i32 FreePlay;

// FUNCTION: LEGOBATMAN 0x004833e0
static void GizActions_CompleteLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                                     char **params, int count) {
  char *cutscene = 0;
  LEVELDATA_s483510 *level = 0;
  if (netclient != 0)
    return;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "cutscene=");
    if (value != 0) {
      cutscene = value + NuStrLen("cutscene=");
    } else if ((value = NuStrIStr(params[index], "newlevel=")) != 0) {
      value += NuStrLen("newlevel=");
      level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
    }
  }
  if (FreePlay == 0 && cutscene != 0 &&
      ((void *(*)(void *, void *, char *, i32))NewCutScene)(
          0, WORLD->cutscene_sys, cutscene, 1) != 0)
    return;
  if (FreePlay == 0 && level != 0) {
    GoToNewLevel(level->idx);
  } else {
    CompleteLevel(WORLD);
  }
}

// FUNCTION: LEGOBATMAN 0x00483510
static void GizActions_GoToNewLevel(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                                    char **params, int count) {
  LEVELDATA_s483510 *level = 0;
  LEVELDATA_s483510 *freeplay_level = 0;
  char *cutscene = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "freeplay_level=");
    if (value != 0) {
      value += NuStrLen("freeplay_level=");
      freeplay_level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
    } else if ((value = NuStrIStr(params[index], "level=")) != 0) {
      value += NuStrLen("level=");
      level = (LEVELDATA_s483510 *)Level_FindByName(value, 0);
    } else if ((value = NuStrIStr(params[index], "cutscene=")) != 0) {
      cutscene = value + NuStrLen("cutscene=");
    }
  }
  if (FreePlay == 0 && cutscene != 0 &&
      ((void *(*)(void *, void *, char *, i32))NewCutScene)(
          0, *(void **)((u8 *)WORLD + 0x2af0), cutscene, 0) != 0)
    return;
  if (netclient == 0) {
    if (FreePlay != 0 && freeplay_level != 0) {
      GoToNewLevel(freeplay_level->idx);
      return;
    }
    if (level != 0)
      GoToNewLevel(level->idx);
  }
}

struct DOOR_s;
DOOR_s *Door_FindByName(WORLDINFO_s *world, char *name);
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object,
                  i32 mode);

// FUNCTION: LEGOBATMAN 0x004836a0
static void GizActions_GoThroughDoor(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                                     char **params, int param_count) {
  i32 param_index;
  char *door_name = NULL;

  for (param_index = 0; param_index < param_count; ++param_index) {
    char *value = NuStrIStr(params[param_index], "Name");
    if (value != NULL) {
      door_name = value + NuStrLen("Name=");
    }
  }

  if (door_name != NULL) {
    DOOR_s *door = Door_FindByName(WORLD, door_name);
    if (door != NULL) {
      FUN_006158f0(WORLD, door, NULL, 1);
    }
  }
}

// from saga legoapi/gizmo/gizmos/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00483750
static void GizActions_PlayObstacle(GIZFLOW_s *flow, FLOWBOX_s *box,
                                    char **params, int count) {
  i32 forwards = 1;
  i32 snap = 0;
  i32 stay_open = 0;
  char *name = 0;
  i32 stay_shut = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Name");
    if (value != 0) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[index], "BACKWARD") == 0) {
      forwards = 0;
    } else if (NuStrICmp(params[index], "FORWARD") == 0) {
      forwards = 1;
    } else if (NuStrICmp(params[index], "SNAP") == 0) {
      snap = 1;
    } else if (NuStrICmp(params[index], "STAYOPEN") == 0) {
      stay_open = 1;
    } else if (NuStrICmp(params[index], "STAYSHUT") == 0) {
      stay_shut = 1;
    }
  }
  if (name == 0)
    return;
  GIZMO_s *gizmo =
      GizmoFindByName(flow->gizmo_sys, obstacle_gizmotype_id, name);
  GIZOBSTACLE_s *obstacle = gizmo != 0 ? (GIZOBSTACLE_s *)gizmo->object : 0;
  if (obstacle == 0)
    return;
  if (forwards != 0) {
    if (snap != 0)
      GizObstacle_JumpToEnd(obstacle);
    else
      GizObstacle_PlayForwards(obstacle);
  } else if (snap != 0) {
    GizObstacle_JumpToStart(obstacle);
  } else {
    GizObstacle_PlayBackwards(obstacle);
  }
  obstacle->stay_open = stay_open;
  obstacle->stay_shut = stay_shut;
}

void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 looping);

// FUNCTION: LEGOBATMAN 0x00483940
static void GizActions_SetObstacleLooping(GIZFLOW_s *flow, FLOWBOX_s *box,
                                          char **params, int count) {
  i32 looping = 1;
  char *name = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "Name");
    if (value != 0) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[index], "TRUE") == 0) {
      looping = 0;
    } else if (NuStrICmp(params[index], "FALSE") == 0) {
      looping = 1;
    }
  }
  if (name != 0) {
    GIZMO_s *gizmo =
        GizmoFindByName(flow->gizmo_sys, obstacle_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizObstacle_StopLooping((GIZOBSTACLE_s *)gizmo->object, looping);
  }
}

// FUNCTION: LEGOBATMAN 0x00483a40
static void GizActions_PlayOverlay(GIZFLOW_s *flow, FLOWBOX_s *box,
                                   char **params, i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name");
    if (value != 0) {
      name = value + NuStrLen("name") + 1;
    }
  }
  if (name != 0) {
    i32 handle = music_man.GetTrackHandle(8, name);
    if (handle != -1) {
      music_man.SelectTrackByHandle(8, handle);
      music_man.PlayTrack(8);
    }
  }
}

void PlayRadio(char *special, char *blowup, i32 loop);

struct GAMEANIMSET_s;
struct GIZSPECIAL_s {
  u8 pad0[0x20];
  GAMEANIMSET_s *anim_set; // 0x20
};
extern i32 gizspecial_gizmotype_id;
i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *set);
i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);
i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 a);
i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);

// FUNCTION: LEGOBATMAN 0x00483ae0
// from saga-pc legogame/gizactions.cpp
static void GizActions_PlaySpecial(GIZFLOW_s *flow, FLOWBOX_s *unused,
                                   char **params, i32 count) {
  i32 i;
  char *name = NULL;
  i32 forward = 1;
  i32 snap = 0;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "Name");
    if (value != NULL) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
      forward = 0;
    } else if (NuStrICmp(params[i], "FORWARD") == 0) {
      forward = 1;
    } else if (NuStrICmp(params[i], "SNAP") == 0) {
      snap = 1;
    }
  }
  if (name != NULL) {
    GIZMO_s *gizmo =
        GizmoFindByName(flow->gizmo_sys, gizspecial_gizmotype_id, name);
    if (gizmo != NULL) {
      GIZSPECIAL_s *special = (GIZSPECIAL_s *)gizmo->object;
      if (special != NULL) {
        if (forward != 0) {
          if (snap != 0) {
            GameAnimSet_JumpToEnd(special->anim_set);
          } else {
            GameAnimSet_Play(special->anim_set, 1.0f, 0);
          }
        } else if (snap != 0) {
          GameAnimSet_JumpToStart(special->anim_set);
        } else {
          GameAnimSet_Play(special->anim_set, -1.0f, 0);
        }
      }
    }
  }
}

extern i32 force_gizmotype_id;
struct GIZFORCE_s;
struct GIZFORCEV {
  u8 pad0[0x28];
  GAMEANIMSET_s *anim_set;
  u8 pad2c[0xa0 - 0x2c];
  u32 runtime_flags;
};
__declspec(noinline) void GizForce_PlayForwards(GIZFORCE_s *force);
__declspec(noinline) void GizForce_PlayBackwards(GIZFORCE_s *force);

// FUNCTION: LEGOBATMAN 0x00483c90
static void GizActions_PlayForce(GIZFLOW_s *flow, FLOWBOX_s *unused,
                                 char **params, i32 count) {
  i32 i;
  char *name = NULL;
  i32 forward = 1;
  i32 snap = 0;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "Name");
    if (value != NULL) {
      name = value + NuStrLen("Name") + 1;
    } else if (NuStrICmp(params[i], "BACKWARD") == 0) {
      forward = 0;
    } else if (NuStrICmp(params[i], "FORWARD") == 0) {
      forward = 1;
    } else if (NuStrICmp(params[i], "SNAP") == 0) {
      snap = 1;
    }
  }
  if (name != NULL) {
    GIZMO_s *gizmo = GizmoFindByName(flow->gizmo_sys, force_gizmotype_id, name);
    if (gizmo != NULL) {
      GIZFORCEV *force;
      force = (GIZFORCEV *)gizmo->object;
      if (force != NULL) {
        if (forward != 0) {
          if (snap != 0) {
            force->runtime_flags |= 0x8000;
            GameAnimSet_JumpToEnd(force->anim_set);
          } else {
            GizForce_PlayForwards((GIZFORCE_s *)force);
          }
        } else if (snap != 0) {
          GameAnimSet_JumpToStart(force->anim_set);
        } else {
          GizForce_PlayBackwards((GIZFORCE_s *)force);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00483e20
static void GizActions_PlayRadio(GIZFLOW_s *flow, FLOWBOX_s *box, char **args,
                                 int argc) {
  i32 loop = 1;
  char *special = 0;
  char *blowup = 0;
  char *s;
  i32 i;
  for (i = 0; i < argc; i++) {
    if ((s = NuStrIStr(args[i], "BlowUp=")))
      blowup = s + NuStrLen("BlowUp=");
    else if ((s = NuStrIStr(args[i], "Special=")))
      special = s + NuStrLen("Special=");
    else if (!NuStrICmp(args[i], "FALSE"))
      loop = 0;
  }
  if (special || blowup)
    PlayRadio(special, blowup, loop);
}

struct GIZACTIONDEFN_s {
  char *name;
  void *action;
  void *load;
};
void SetGizActionDefs(GIZACTIONDEFN_s *defs);
extern GIZACTIONDEFN_s g_gizActionDefs[];

struct Unk00487280Player;
struct Unk483f20ItemTable {
  char pad0[4];
  i32 count;
};
struct SuitRouteList;
// GLOBAL: LEGOBATMAN 0x00965a14
extern SuitRouteList *g_itemTable;
char *FindPickupByName(struct PickupHolder_s *w, char *name);
i32 Unk_ItemMaskTest(char *item);
char *Unk_NextItem(char *obj);

// FUNCTION: LEGOBATMAN 0x00483f20
static void GizActions_GetNextSignalSuit(void *flow, void *box, char **params,
                                         i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(params[i], "name=");
    if (s != 0) {
      name = s + NuStrLen("name=");
    }
  }
  char *obj = FindPickupByName((struct PickupHolder_s *)WORLD, name);
  if (obj != 0) {
    char *pp[2];
    pp[0] = ((Unk00487280Player *)Player[0])
                ? *(char **)((char *)((Unk00487280Player *)Player[0]) + 0x1144)
                : 0;
    pp[1] = ((Unk00487280Player *)Player[1])
                ? *(char **)((char *)((Unk00487280Player *)Player[1]) + 0x1144)
                : 0;
    *(char **)(obj + 0x8c) = Unk_NextItem(*(char **)(obj + 0x8c));
    i32 n = ((Unk483f20ItemTable *)g_itemTable)->count;
    for (i32 k = 1; k < n; k++) {
      i32 mask = Unk_ItemMaskTest(*(char **)(obj + 0x8c));
      char *item = *(char **)(obj + 0x8c);
      i32 isp = item && (item == pp[0] || item == pp[1]);
      u16 w = *(u16 *)(obj + 0xae);
      if ((w == *(u16 *)(item + 0x48) || w == *(u16 *)(item + 0x4a)) && mask &&
          !isp) {
        break;
      }
      *(char **)(obj + 0x8c) = Unk_NextItem(item);
    }
  }
}

struct HUBEPISODEINFO_s;
struct Hub4988f0Obj;
HUBEPISODEINFO_s *HubEpisodeInfo_FindFromEpisodeIndex(i32 index);
void Unk_004988f0(Hub4988f0Obj *obj);

// FUNCTION: LEGOBATMAN 0x00484090
static void GizActions_ActivateEpisodeLevelSelect(GIZFLOW_s *flow,
                                                  FLOWBOX_s *box, char **params,
                                                  i32 count) {
  i32 episode = -1;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "episodeId=");
    if (value != 0) {
      value += NuStrLen("episodeId=");
      episode = NuAToI(value);
    }
  }
  Unk_004988f0((Hub4988f0Obj *)HubEpisodeInfo_FindFromEpisodeIndex(episode));
}

enum HubSwitchMode {};
void Hub_SignalSwitchHeroVillain(HubSwitchMode mode);

// FUNCTION: LEGOBATMAN 0x00484110
static void GizActions_HubSwitchHeroVillain(GIZFLOW_s *flow, FLOWBOX_s *box,
                                            char **params, i32 count) {
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "dest=");
    if (value != 0) {
      value += NuStrLen("dest=");
      if (NuStrICmp(value, "hero") == 0) {
        Hub_SignalSwitchHeroVillain((HubSwitchMode)1);
      } else if (NuStrICmp(value, "villain") == 0) {
        Hub_SignalSwitchHeroVillain((HubSwitchMode)2);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004841a0
static void GizActions_PlayCutscene(GIZFLOW_s *flow, FLOWBOX_s *box,
                                    char **params, i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    }
  }
  ((void *(*)(void *, void *, char *, i32))NewCutScene)(
      0, WorldInfo_CurrentlyActive()->cutscene_sys, name, 0);
}

typedef struct cutsys_s CUTSYS;
struct CUTINFO_s;
struct CutsceneHolder_unk;
CUTINFO_s *CutScene_Find(CUTSYS *system, char *name);
void FUN_0061b540(CutsceneHolder_unk *h);

// FUNCTION: LEGOBATMAN 0x00484220
static void GizActions_StopCutscene(GIZFLOW_s *flow, FLOWBOX_s *box,
                                    char **params, i32 count) {
  char *name = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    }
  }
  if (name != 0) {
    CUTINFO_s *cutscene = CutScene_Find((CUTSYS *)WORLD->cutscene_sys, name);
    if (cutscene != 0) {
      FUN_0061b540((CutsceneHolder_unk *)cutscene);
    }
  }
}

struct GIZTURRET_s;
struct GIZMOBLOWUP_s;

// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;

i32 GizTurrets_Hit(void *world, GIZTURRET_s *turret, nuvec_s *hit_position,
                   i32 player, i32 damage);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
f32 NuAToF(char *string);

// GLOBAL: LEGOBATMAN 0x00967e84
extern i32 teleport_gizmotype_id;
struct SUPERCOUNTER;
struct SUPERCOUNTERSAVE;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern SUPERCOUNTER *g_unk00ab096c;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, char *base,
                           char *mask, i32 count);

// FUNCTION: LEGOBATMAN 0x004842b0
static void GizActions_SetSuperCounter(GIZFLOW_s *flow, FLOWBOX_s *box,
                                       char **params, int count) {
  i32 char_id = -1;
  i32 teleport_index = -1;
  char *char_name = 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  GIZMOBLOWUP_s *blowup = 0;
  char *obstacle = 0;
  char *teleport = 0;
  char *out = 0;
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "char_name=");
    if (value != 0) {
      char_name = value + NuStrLen("char_name") + 1;
    } else if ((value = NuStrIStr(params[i], "blowup=")) != 0) {
      value += NuStrLen("blowup") + 1;
      blowup = GizmoBlowUp_FindByName(world, value);
    } else if ((value = NuStrIStr(params[i], "obstacle=")) != 0) {
      value += NuStrLen("obstacle") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(world->gizmoSys2b0c, obstacle_gizmotype_id, value);
      if (gizmo != 0 && gizmo->object != 0)
        obstacle = (char *)gizmo->object;
    } else if ((value = NuStrIStr(params[i], "teleport0=")) != 0) {
      value += NuStrLen("teleport0") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(world->gizmoSys2b0c, teleport_gizmotype_id, value);
      if (gizmo != 0 && gizmo->object != 0) {
        teleport_index = 1;
        teleport = (char *)gizmo->object;
      }
    } else if ((value = NuStrIStr(params[i], "teleport1=")) != 0) {
      value += NuStrLen("teleport1") + 1;
      GIZMO_s *gizmo =
          GizmoFindByName(world->gizmoSys2b0c, teleport_gizmotype_id, value);
      if (gizmo != 0 && gizmo->object != 0) {
        teleport_index = 3;
        teleport = (char *)gizmo->object;
      }
    }
  }
  if (char_name != 0)
    char_id = CharIDFromName(char_name);
  if (blowup != 0)
    out = (char *)blowup + 0x58;
  else if (obstacle != 0)
    out = obstacle + 0x10;
  else if (teleport != 0 && teleport_index != -1)
    out = teleport + 0x40 + teleport_index * 12;
  if (char_id != -1 && out != 0)
    SuperCounter_CharCheck(char_id, (nuvec_s *)out, WORLD->level_idx,
                           (char *)g_unk00ab096c,
                           (char *)((char *)Game_ + 0x7e10), 1);
}

// from saga legoapi/gizmo/gizmos/gizactions.cpp
// FUNCTION: LEGOBATMAN 0x00484590
static void GizActions_HitBlowup(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                                 int count) {
  i8 gizmo_type = 0;
  i32 damage = 0;
  char *name = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "name=");
    if (value != 0) {
      name = value + NuStrLen("name=");
    } else if (NuStrICmp(params[index], "BLOWUP") == 0) {
      gizmo_type = 0;
    } else if (NuStrICmp(params[index], "TURRET") == 0) {
      gizmo_type = 1;
    } else if ((value = NuStrIStr(params[index], "damage=")) != 0) {
      value += NuStrLen("damage=");
      damage = (i32)NuAToF(value);
    }
  }
  if (name == 0 || damage == 0)
    return;
  switch (gizmo_type) {
  case 0: {
    GIZMO_s *gizmo =
        GizmoFindByName(WORLD->gizmoSys2b0c, blowup_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)gizmo->object, 1, -1, damage, 0, 1);
    break;
  }
  case 1: {
    GIZMO_s *gizmo =
        GizmoFindByName(WORLD->gizmoSys2b0c, turret_gizmotype_id, name);
    if (gizmo != 0 && gizmo->object != 0)
      GizTurrets_Hit(WORLD, (GIZTURRET_s *)gizmo->object, 0, -1, damage);
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x00484760
static void GizActions_ActivateBelt(GIZFLOW_s *flow, FLOWBOX_s *box,
                                    char **params, int count) {
  i8 active = 1;
  for (i32 index = 0; index < count; ++index) {
    if (NuStrICmp(params[index], "FALSE") == 0) {
      active = 0;
    } else if (NuStrICmp(params[index], "TRUE") == 0) {
      active = 1;
    }
  }
  *(i32 *)((u8 *)WorldInfo_CurrentlyActive() + 0x5304) = active;
}

SOCK_s *FindSock(SOCKSYS_s *sys, char *name);
void SockOn(SOCKSYS_s *sys, i32 index);
void SockOff(SOCKSYS_s *sys, i32 index);

// FUNCTION: LEGOBATMAN 0x004847e0
static void GizActions_EnableSock(GIZFLOW_s *unused0, FLOWBOX_s *unused1,
                                  char **params, i32 count) {
  i32 i;
  i32 enabled = 1;
  i32 index = -1;
  for (i = 0; i < count; ++i) {
    char *value = NuStrIStr(params[i], "ix=");
    if (value != 0) {
      index = (i32)NuAToF(value + 3);
    } else {
      value = NuStrIStr(params[i], "name=");
      if (value != 0) {
        SOCK_s *sock = FindSock(WORLD->sock_sys, value + 5);
        if (sock != 0) {
          index = sock - WORLD->sock_sys->socks;
        }
      } else if (NuStrIStr(params[i], "FALSE") != 0) {
        enabled = 0;
      }
    }
  }
  if (enabled != 0) {
    SockOn(WORLD->sock_sys, index);
  } else {
    SockOff(WORLD->sock_sys, index);
  }
}

struct GRABBERSYS_s {
  u8 pad0[0x692];
  u8 active;  // 0x692
  u8 visible; // 0x693
};

// FUNCTION: LEGOBATMAN 0x00484920
static void GizActions_ActivateGrabber(GIZFLOW_s *flow, FLOWBOX_s *box,
                                       char **params, int count) {
  if (WORLD->grabber_sys != 0) {
    for (i32 index = 0; index < count; ++index) {
      if (NuStrICmp(params[index], "TRUE") == 0)
        WORLD->grabber_sys->active = 1;
      if (NuStrICmp(params[index], "FALSE") == 0)
        WORLD->grabber_sys->active = 0;
      if (NuStrICmp(params[index], "GrabberVisible") == 0)
        WORLD->grabber_sys->visible = 1;
      if (NuStrICmp(params[index], "GrabberInvisible") == 0)
        WORLD->grabber_sys->visible = 1;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009c9f68
extern i32 g_unk009c9f68;

// FUNCTION: LEGOBATMAN 0x00484a40
static void GizActions_CanReleaseTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box,
                                          char **params, int count) {
  for (i32 index = 0; index < count; ++index) {
    if (NuStrICmp(params[index], "TRUE") == 0)
      g_unk009c9f68 = 0;
    if (NuStrICmp(params[index], "FALSE") == 0)
      g_unk009c9f68 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x00484ab0
static void GizActions_CanTakeOver(GIZFLOW_s *flow, FLOWBOX_s *box,
                                   char **params, int count) {
  i32 can_take_over = 1;
  i32 disable = 0;
  GameObject_s *obj = 0;
  for (i32 index = 0; index < count; ++index) {
    char *value = NuStrIStr(params[index], "name");
    if (value != 0)
      obj = GetNamedGameObject(WORLD->aiSys2bf8, value + 5);
    if (NuStrICmp(params[index], "TRUE") == 0)
      can_take_over = 1;
    if (NuStrICmp(params[index], "FALSE") == 0)
      can_take_over = 0;
    if (NuStrICmp(params[index], "Disable") == 0)
      disable = 1;
  }
  if (obj != 0) {
    if (disable != 0 && *(i32 *)((char *)obj + 0x1158) != 0)
      ReleaseTakeOver(obj, 0);
    if (can_take_over == 0) {
      if (WORLD->grabber_sys != 0)
        WORLD->grabber_sys->active = 0;
    } else {
      if (WORLD->grabber_sys != 0)
        WORLD->grabber_sys->active = 1;
    }
  }
}

int NuSpecialExistsFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void Rail_SetRailSpecial(struct EntryList00632630 *list, i32 index, u32 *pos);
void Rail_SetJump(struct List006326a0 *list, i32 index, i32 on);

// FUNCTION: LEGOBATMAN 0x00484c00
static void GizActions_SetRailSpecial(void *flow, void *box, char **params,
                                      i32 count) {
  char *name = 0;
  i32 player_id = -1;
  char *world = (char *)WorldInfo_CurrentlyActive();
  char jump = 0;
  nuhspecial_s special;
  for (i32 i = 0; i < count; i++) {
    char *s = NuStrIStr(params[i], "playerid");
    if (s != 0) {
      s += NuStrLen("playerid") + 1;
      player_id = NuAToI(s);
    } else if ((s = NuStrIStr(params[i], "special")) != 0) {
      i32 len = NuStrLen("special");
      name = s + len + 1;
      void *scene = *(void **)(world + 0x140);
      NuSpecialFind((nugscn_s *)scene, &special, name, 0);
    } else if (NuStrICmp(params[i], "jump") == 0) {
      jump = 1;
    }
  }
  if (player_id != -1) {
    if (name != 0) {
      if (NuSpecialExistsFn(&special)) {
        *(f32 *)((char *)NuSpecialGetInstAnim(&special) + 0x4c) = 1.0f;
        Rail_SetRailSpecial(
            (struct EntryList00632630 *)(*(void **)(world + 0x528c)), player_id,
            (u32 *)&special);
      } else {
        Rail_SetRailSpecial(
            (struct EntryList00632630 *)(*(void **)(world + 0x528c)), player_id,
            0);
      }
    }
    Rail_SetJump((struct List006326a0 *)(*(void **)(world + 0x528c)), player_id,
                 jump);
  }
}

// FUNCTION: LEGOBATMAN 0x00484db0
static void GizActions_PlaySfxInit(GIZFLOW_s *flow, FLOWBOX_s *box,
                                   char **params, i32 count) {
  char *name = 0;
  char *world = (char *)WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name");
    if (value != 0) {
      name = value + NuStrLen("name") + 1;
    }
  }
  if (name != 0) {
    i32 id = GetSfxId(name);
    if (id != -1) {
      ((u16 *)(world + 0x2b20))[id / 16] |= 1 << (id % 16);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00484e70
static void GizActions_PlaySfx(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                               i32 count) {
  char *name = 0;
  WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < count; i++) {
    char *value = NuStrIStr(params[i], "name");
    if (value != 0) {
      name = value + NuStrLen("name") + 1;
    }
  }
  if (name != 0) {
    i32 id = GetSfxId(name);
    if (id != -1) {
      GameAudio_PlaySfxById(id, 0, 0, 0);
    }
  }
}

char *RtlFindEntryByUserId(u32 user_id);
void FUN_0063fc80(struct Unk_0063fc80Owner *o, struct Unk_0063fc80Src *s,
                  i32 id);
void Unk_0063fc20(struct Unk_0063fc20Obj *o, struct Unk_0063fc20Vec *v);
void Light_SetBit0(struct LightView_0063fc00 *l, i32 on);

static void Unk_00485140(void);

// FUNCTION: LEGOBATMAN 0x00484f20
static void GizActions_SetRTL(void *flow, void *box, char **params, i32 count) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_00485140();
  }
  nuvec_s color;
  i32 id = -1;
  i32 on = 0;
  i32 have_color = 0;
  char *s;
  for (i32 i = 0; i < count; i++) {
    s = NuStrIStr(params[i], "rtl_id");
    if (s != 0) {
      s += NuStrLen("rtl_id") + 1;
      id = NuAToI(s);
    } else if ((s = NuStrIStr(params[i], "r=")) != 0) {
      s += NuStrLen("r") + 1;
      color.x = NuAToF(s);
      have_color = 1;
    } else if ((s = NuStrIStr(params[i], "g=")) != 0) {
      s += NuStrLen("g") + 1;
      color.y = NuAToF(s);
      have_color = 1;
    } else if ((s = NuStrIStr(params[i], "b=")) != 0) {
      s += NuStrLen("b") + 1;
      color.z = NuAToF(s);
      have_color = 1;
    } else if (NuStrIStr(params[i], "TRUE") != 0) {
      on = 0;
    } else if (NuStrIStr(params[i], "FALSE") != 0) {
      on = 1;
    }
  }
  if (id != -1) {
    char *e = RtlFindEntryByUserId(id);
    if (e != 0) {
      FUN_0063fc80((struct Unk_0063fc80Owner *)WORLD,
                   (struct Unk_0063fc80Src *)e, id);
      if (have_color) {
        Unk_0063fc20((struct Unk_0063fc20Obj *)e,
                     (struct Unk_0063fc20Vec *)&color);
      }
      Light_SetBit0((struct LightView_0063fc00 *)e, on);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0093dd78
GIZACTIONDEFN_s g_gizActionDefs[38] = {
    {"SetVisibility", (void *)GizAction_SetVisibility, 0},
    {"SetGizmoVisibility", (void *)GizAction_SetGizmoVisibility, 0},
    {"SetPickupVisibility", (void *)GizAction_SetPickupVisibility, 0},
    {"ActivateGizmo", (void *)GizAction_ActivateGizmo, 0},
    {"ActivateChar", (void *)GizAction_ActivateChar, 0},
    {"TurnOnFlowBox", (void *)GizAction_TurnOnFlowBox, 0},
    {"ActivateEffect", (void *)GizAction_ActivateEffect, 0},
    {"ActivatePartEffect", (void *)GizAction_ActivatePartEffect, 0},
    {"ChangeTechnoTarget", (void *)GizAction_ChangeTechnoTgt, 0},
    {"SetAIMessage", (void *)GizAction_SetAIMessage, 0},
    {"SetAIState", (void *)GizAction_SetAIState, 0},
    {"CompleteLevel", (void *)GizActions_CompleteLevel, 0},
    {"GoToNewLevel", (void *)GizActions_GoToNewLevel, 0},
    {"GoThroughDoor", (void *)GizActions_GoThroughDoor, 0},
    {"PlayObstacle", (void *)GizActions_PlayObstacle, 0},
    {"PlaySpecial", (void *)GizActions_PlaySpecial, 0},
    {"PlayForce", (void *)GizActions_PlayForce, 0},
    {"ChangeObstTriggerType", (void *)GizActions_ChangeObstTriggerType, 0},
    {"PlayRadio", (void *)GizActions_PlayRadio, 0},
    {"PlayCutscene", (void *)GizActions_PlayCutscene, 0},
    {"StopCutscene", (void *)GizActions_StopCutscene, 0},
    {"HitBlowup", (void *)GizActions_HitBlowup, 0},
    {"ActivateBelt", (void *)GizActions_ActivateBelt, 0},
    {"EnableSock", (void *)GizActions_EnableSock, 0},
    {"ActivateGrabber", (void *)GizActions_ActivateGrabber, 0},
    {"canTakeOver", (void *)GizActions_CanTakeOver, 0},
    {"canReleaseTakeOver", (void *)GizActions_CanReleaseTakeOver, 0},
    {"SetRailSpecial", (void *)GizActions_SetRailSpecial, 0},
    {"PlaySfx", (void *)GizActions_PlaySfx, (void *)GizActions_PlaySfxInit},
    {"SetObstacleLooping", (void *)GizActions_SetObstacleLooping, 0},
    {"PlayOverlay", (void *)GizActions_PlayOverlay, 0},
    {"SetSuperCounter", (void *)GizActions_SetSuperCounter, 0},
    {"GetNextSignalSuit", (void *)GizActions_GetNextSignalSuit, 0},
    {"ActivateEpisodeLevelSelect",
     (void *)GizActions_ActivateEpisodeLevelSelect, 0},
    {"HubSwitchHeroVillain", (void *)GizActions_HubSwitchHeroVillain, 0},
    {"SetRTL", (void *)GizActions_SetRTL, 0},
    {"ForceBoxReProcess", (void *)GizAction_ForceBoxReProcess, 0}};

// FUNCTION: LEGOBATMAN 0x00485130
void SetGizActionDefsDefault(void) { SetGizActionDefs(g_gizActionDefs); }

// FUNCTION: LEGOBATMAN 0x00485140
static void Unk_00485140(void) {}
