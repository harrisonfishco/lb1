// gameapi/, file unknown (between rtleditor.cpp and listman_gen.cpp by link
// order).

#include "../batman/pcsettings_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "area_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gizmoblowup_unk.h"
#include "gizmoblowuptype_unk.h"
#include "playeritem_unk.h"
#include "shadowmtl_unk.h"
#include "timer_unk.h"
struct TECHNO_s;
struct Unk0062c310Entry {
  i32 a;
  i32 b;
  char *name;
};

f32 ForceGlowTime = 0.1f;
f32 ForceGlowHoldDuration = 0.1f;
Unk0062c310Entry g_unk0062c310Table[39] = {
    {5, 0x0, "GLOW_FORCE_FORCEOBJECT"},
    {5, 0x0, "GLOW_FORCE_GAMEOBJECT"},
    {1, 0x1, "GLOW_FORCE_PART"},
    {4, 0x0, "GLOW_FORCE_GIZMOBLOWUP"},
    {2, 0x0, "GLOW_FORCE_GIZMOOBSTACLE"},
    {6, 0x0, "GLOW_CABLE_GAMEOBJECT"},
    {1, 0x10, "GLOW_CABLE_OBSTACLE"},
    {6, 0x10, "GLOW_THROW_OBJ"},
    {1, 0x1, "GLOW_THROW_BLOWUP"},
    {2, 0x1, "GLOW_THROW_PLUG"},
    {3, 0x1, "GLOW_THROW_NO_TGT"},
    {0, 0x4, "GLOW_PICKUP_BLOWUP"},
    {2, 0x2, "GLOW_PICKUP_PART"},
    {4, 0x2, "GLOW_PLUG_PLAYERITEM"},
    {3, 0x2, "GLOW_PLUG_SUPERCARRY"},
    {3, 0x2, "GLOW_WHIPPICKUP_PLAYERITEM"},
    {2, 0xa, "GLOW_WHIPPICKUP_SUPERCARRY"},
    {2, 0x2, "GLOW_WHIPPICKUP_PART"},
    {4, 0xa, "GLOW_WHIPPER"},
    {7, 0x4, "GLOW_WHIPOBJ_NEAR"},
    {1, 0x4, "GLOW_WHIPOBJ_MID"},
    {1, 0x4, "GLOW_WHIPOBJRUN_FAR"},
    {1, 0x4, "GLOW_WHIPBLOWUP_NEAR"},
    {2, 0xc, "GLOW_WHIPBLOWUP_MID"},
    {2, 0xc, "GLOW_WHIPBLOWUPRUN_FAR"},
    {2, 0xc, "GLOW_WHIP_AIRCRACK"},
    {0, 0x4, "GLOW_WHIPOBJ_SPECIAL"},
    {1, 0x4, "GLOW_BUILDIT"},
    {8, 0x4, "GLOW_LEVER"},
    {9, 0x4, "GLOW_DIG"},
    {10, 0x4, "GLOW_PUZZLE"},
    {11, 0x4, "GLOW_TECHNO"},
    {12, 0x4, "GLOW_ITEM_IN_OUT"},
    {0, 0x4, "GLOW_RAILS_BLOWUP"},
    {2, 0x1, "GLOW_TELEPORT"},
    {13, 0x4, "GLOW_TRANSFORM_OBST"},
    {6, 0x0, "GLOW_TRANSFORM_BLOW"},
    {2, 0x0, "GLOW_GRABTHROW"},
    {2, 0x2, 0}};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk0062bf20 {
  unsigned char pad[0xb68];
  int field_b68;
};

struct Unk0062bef0 {
  char pad0[0xc];
  i32 c;
  i32 d;
  f32 f14;
  f32 f18;
  f32 f1c;
  char pad20[4];
  f32 f24;
};

void Unk0062bef0_Init(Unk0062bef0 *p) {
  p->f14 = 0.0f;
  p->f18 = 0.0f;
  p->c = 0;
  p->f24 = 0.0f;
  p->d = 0;
  p->f1c = 0.2f;
}

bool IsUnk0062bf20Clear(Unk0062bf20 *p, i32 item) { return p->field_b68 == 0; }

struct TIMER_s;
void ResetTimer(TIMER_s *timer, float time);

numtl_s *NuMtlCreate3D(i32 count);
int NuTexRead(char *path, struct Unk6e6030Tex **cursor, void *buf_end);
void NuMtlUpdate(numtl_s *mtl);

struct Unk0062c310Entry;

struct Unk0062c0c0Target {
  char pad0[0x148];
  u32 flags;
};
struct Unk0062c0c0Obj {
  char pad0[0xb64];
  Unk0062c0c0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c040Inner {
  char pad0[0x18];
  i32 v18;
};
struct Unk0062c040Target {
  char pad0[0x34];
  Unk0062c040Inner *inner;
  char pad38[0xc8 - 0x38];
  u32 flags;
};
struct Unk0062c040Obj {
  char pad0[0xb64];
  Unk0062c040Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062bfc0Target {
  char pad0[0xa0];
  u32 flags;
};
struct Unk0062bfc0Obj {
  char pad0[0xb64];
  Unk0062bfc0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062bf30Obj {
  char pad0[0xb64];
  GameObject_s *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct MoveGlowTarget *FUN_0062bf30(struct GameObject_s *object) {
  Unk0062bf30Obj *o = (Unk0062bf30Obj *)object;
  GameObject_s *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 1) {
    if ((t->flags1fc & 1) && (t->flags1fc & 0x1000) && t->b257 == 0 &&
        !(t->f1544 > 0.0f)) {
      return (struct MoveGlowTarget *)t;
    }
    o->fb6c = 0.0f;
    o->target = 0;
    o->fb70 = 0.0f;
    o->fb68 = 0;
    o->fb7c = 0.0f;
    o->fb74 = 0.2f;
  }
  return 0;
}

Unk0062bfc0Target *FUN_0062bfc0(Unk0062bfc0Obj *o) {
  Unk0062bfc0Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 2) {
    u32 f = t->flags;
    if ((f & 1) != 0 || (f & 0x4000) == 0 || (f & 0x800000) == 0 ||
        (f & 0x20000000) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

Unk0062c040Target *FUN_0062c040(Unk0062c040Obj *o) {
  Unk0062c040Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 6) {
    u32 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || t->inner->v18 == 2) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

Unk0062c0c0Target *FUN_0062c0c0(Unk0062c0c0Obj *o) {
  Unk0062c0c0Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 4) {
    u32 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c130Target {
  char pad0[0x26];
  u8 flags;
  char pad27[5];
  u16 f2c;
};
struct Unk0062c130Obj {
  char pad0[0xb64];
  Unk0062c130Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

Unk0062c130Target *FUN_0062c130(Unk0062c130Obj *o) {
  Unk0062c130Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 3) {
    u8 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || t->f2c != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c510Target {
  char pad0[0xb0];
  u8 flags;
};
struct Unk0062c510Obj {
  char pad0[0xb64];
  Unk0062c510Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c1a0Target {
  char pad0[0x6f];
  u8 flags;
};
struct Unk0062c1a0Obj {
  char pad0[0xb64];
  Unk0062c1a0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

Unk0062c1a0Target *FUN_0062c1a0(Unk0062c1a0Obj *o) {
  Unk0062c1a0Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 7) {
    u8 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || (f & 0xc) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c420Target {
  char pad0[0x54];
  u16 flags;
};
struct Unk0062c420Obj {
  char pad0[0xb64];
  Unk0062c420Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c310Target {
  char pad0[0x78];
  f32 f78;
  char pad7c[0x18];
  u16 flags;
};

struct Unk0062c310 {
  char pad0[0xb64];
  Unk0062c310Target *target;
  i32 f68;
  f32 f6c;
  f32 f70;
  f32 f74;
  f32 f78;
  f32 f7c;
  char pad80[2];
  u8 idx;
};

struct Unk0062c210Target {
  char pad0[0x71];
  u8 f71;
  char pad72[0xc];
  u16 flags;
};
struct Unk0062c210Obj {
  char pad0[0xb64];
  Unk0062c210Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};
extern i32 g_unk0095f4c8;
struct GameObject_s;
extern GameObject_s *Player[8];

struct GIZBUILDIT_s *FUN_0062c210(Unk0062c210Obj *o) {
  if (o->target && g_unk0062c310Table[o->index].a == 8) {
    Unk0062c210Target *r = o->target;
    if ((r->flags & 1) && (r->flags & 2) && r->f71 == 0) {
      i32 b = g_unk0095f4c8;
      if (b != -1) {
        i32 n = g_unk00ab2988;
        for (i32 i = 0; i < n; i++) {
          GameObject_s *p = Player[i];
          if (p != 0 && (p->flags1fc & 1) && (p->flags1fc & 0x1000) &&
              p->b257 == 0 && !(p->f1544 > 0.0f) && p->character_context == b &&
              (Unk0062c210Target *)p->context_object == r) {
            r = 0;
            break;
          }
        }
      }
      return (struct GIZBUILDIT_s *)r;
    }
    o->target = 0;
    o->fb6c = 0.0f;
    o->fb68 = 0;
    o->fb70 = 0.0f;
    o->fb7c = 0.0f;
    o->fb74 = 0.2f;
  }
  return 0;
}

struct LEVER_s *Unk0062c310_Func(Unk0062c310 *p) {
  Unk0062c310Target *t = p->target;
  f32 zero = 0.0f;
  if (t != 0 && g_unk0062c310Table[p->idx].a == 9) {
    u16 fl = t->flags;
    if ((fl & 0x80) && (fl & 0x10) != 0 && (fl & 3) == 0 && t->f78 == zero) {
      return (struct LEVER_s *)t;
    }
    p->f6c = zero;
    p->target = 0;
    p->f70 = zero;
    p->f68 = 0;
    p->f7c = zero;
    p->f74 = 0.2f;
  }
  return 0;
}

struct Unk0062c390Target {
  char pad0[0x3c];
  i32 f3c;
  i32 f40;
  char pad44[0x2c];
  u16 f70;
  char pad72[0x2a];
  u32 flags;
};

struct Unk0062c390Obj {
  char pad0[0xb64];
  Unk0062c390Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  f32 fb78;
  f32 fb7c;
  char pad80[2];
  u8 index;
};

i32 GizDig_ObjAnimComplete(struct DigUserView_s *obj);

Unk0062c390Target *FUN_0062c390(Unk0062c390Obj *o) {
  Unk0062c390Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 0xa) {
    u32 f = t->flags;
    if ((f & 1) && (f & 2) && t->f70 == 0 && t->f3c == 0 && t->f40 == 0 &&
        GizDig_ObjAnimComplete((struct DigUserView_s *)t) == 0) {
      return t;
    }
    o->target = 0;
    o->fb6c = 0.0f;
    o->fb68 = 0;
    o->fb70 = 0.0f;
    o->fb7c = 0.0f;
    o->fb74 = 0.2f;
  }
  return 0;
}

Unk0062c420Target *FUN_0062c420(Unk0062c420Obj *o) {
  Unk0062c420Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 0xb) {
    u16 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || (f & 4) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

struct Unk0062c490Target {
  char pad0[0x8b];
  u8 flags;
};
struct Unk0062c490Obj {
  char pad0[0xb64];
  Unk0062c490Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};
i32 Unk5a7b10(TECHNO_s *obj);

Unk0062c490Target *FUN_0062c490(Unk0062c490Obj *o) {
  Unk0062c490Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 0xc) {
    u8 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 || Unk5a7b10((TECHNO_s *)t) == 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

Unk0062c510Target *FUN_0062c510(Unk0062c510Obj *o) {
  Unk0062c510Target *t = o->target;
  if (t != 0 && g_unk0062c310Table[o->index].a == 0xd) {
    u8 f = t->flags;
    if ((f & 2) == 0 || (f & 4) != 0) {
      o->target = 0;
      o->fb6c = 0.0f;
      o->fb68 = 0;
      o->fb70 = 0.0f;
      o->fb7c = 0.0f;
      o->fb74 = 0.2f;
      return 0;
    }
    return t;
  }
  return 0;
}

i32 Unk_0062c580(GameObject_s *obj) {
  if (obj->glow_object != 0 && g_unk0062c310Table[obj->glow_kind].a == 0) {
    return 1;
  }
  return 0;
}

static char *FUN_0062c5b0(GameObject_s *obj) {
  if (obj->glow_object != 0) {
    switch (g_unk0062c310Table[obj->glow_kind].a) {
    case 1: {
      GameObject_s *t = (GameObject_s *)FUN_0062bf30(obj);
      if (t != 0)
        return (char *)t + 0x80;
      break;
    }
    case 2: {
      GameObject_s *t = (GameObject_s *)FUN_0062bfc0((Unk0062bfc0Obj *)obj);
      if (t != 0) {
        if (*(u8 *)&t->scale & 8)
          return (char *)t + 0x40;
        return (char *)t + 0x58;
      }
      break;
    }
    case 3: {
      GameObject_s *t = (GameObject_s *)FUN_0062c130((Unk0062c130Obj *)obj);
      if (t != 0)
        return (char *)t + 0x10;
      break;
    }
    case 4: {
      GameObject_s *t = (GameObject_s *)FUN_0062c0c0((Unk0062c0c0Obj *)obj);
      if (t != 0)
        return (char *)t + 0x30;
      break;
    }
    case 6: {
      GameObject_s *t = (GameObject_s *)FUN_0062c040((Unk0062c040Obj *)obj);
      if (t != 0)
        return (char *)t + 0x28;
      break;
    }
    }
  }
  return 0;
}
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 x, f32 y, i32 z,
                                    u32 mask);
extern "C" i32 TerrainPlatId(void);

static int FUN_0062c660(int target, int idx, GameObject_s *obj) {
  f32 scale = 1.0f;
  i32 plat = -1;
  char *t = (char *)target;
  nuvec_s *p = 0;
  switch (g_unk0062c310Table[idx].a) {
  case 1:
    if (t == 0)
      return 1;
    p = &((GameObject_s *)t)->collision_position;
    break;
  case 2:
    if (t == 0)
      return 1;
    if (((GIZMOBLOWUP_s *)t)->b122_8)
      return 1;
    plat = ((GIZMOBLOWUP_s *)t)->platform_id;
    p = &((GIZMOBLOWUP_s *)t)->mid_position;
    {
      GIZMOBLOWUPTYPE_s *item = ((GIZMOBLOWUP_s *)t)->type;
      if (item != 0) {
        u8 ix = item->b106;
        if (ix != 0xff) {
          PLAYERITEMTYPE_s *type = PlayerItemType_FindFromIx((i8)ix);
          if (type != 0 && (type->flags & 0x80))
            scale = 0.8f;
        }
      }
    }
    break;
  case 3:
    if (t == 0)
      return 1;
    p = (nuvec_s *)(t + 0x10);
    break;
  case 4:
    if (t == 0)
      return 1;
    p = &((PART_s *)t)->position;
    break;
  default:
    return 1;
  }
  if (p == 0)
    return 1;
  nuvec_s a;
  nuvec_s d;
  a.x = obj->collision_position.x;
  a.y = (obj->upper_position.y + obj->collision_position.y) * 0.5;
  a.z = obj->collision_position.z;
  NuVecSub(&d, p, &a);
  if (scale < 1.0f)
    NuVecScale(&d, &d, scale);
  if (NewRayCastScaleYMask(&a, &d, 0.0f, 1.0f, 0, 0x1f) == 0)
    return 1;
  if (plat == -1 || TerrainPlatId() != plat)
    return 0;
  return 1;
}

int FUN_0062c7e0(Unk0062bf30Obj *o) {
  if (o->target != 0) {
    switch (g_unk0062c310Table[o->index].a) {
    case 1:
      if (FUN_0062bf30((GameObject_s *)o))
        return 1;
      break;
    case 2:
      if (FUN_0062bfc0((Unk0062bfc0Obj *)o))
        return 1;
      break;
    case 3:
      if (FUN_0062c130((Unk0062c130Obj *)o))
        return 1;
      break;
    case 4:
      if (FUN_0062c0c0((Unk0062c0c0Obj *)o))
        return 1;
      break;
    }
  }
  return 0;
}

void FUN_0062c850(GameObject_s *obj, int a, int b) {
  if (a != 0 && obj->glow_pending == 0) {
    if ((g_unk0062c310Table[b].b & 8) && (unsigned char)obj->b24c != 0xff) {
      if (FUN_0062c660(a, b, obj) == 0)
        return;
    }
    obj->glow_pending = (void *)a;
    obj->glow_pending_kind = (char)b;
  }
}

struct Unk62c8b0Obj {
  char pad0[0x1fc];
  u8 f1fc;
  char pad1fd[0x24c - 0x1fd];
  i8 f24c;
  char pad24d[0x257 - 0x24d];
  u8 f257;
  char pad258[0xb64 - 0x258];
  i32 fb64;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 fb82;
  u8 fb83;
};

struct Unk62c8b0Rgb {
  u8 r;
  u8 g;
  u8 b;
};

struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                                     nuvec_s *target_position, f32 target_scale,
                                     u8 red, u8 green, u8 blue, u32 flags,
                                     f32 duration);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *msg);
void FUN_005f25b0(struct GAMEMESSAGE_s *message, nuvec_s *position, f32 scale);
void FUN_005d4200(struct GAMEMESSAGE_s *v, nuvec_s *pos, f32 scale);
extern i32 MiniCutCam;

extern ADDGAMEMSG AddGameMsg_Default;
Unk62c8b0Rgb g_unk0095f694[2] = {{0, 127, 255}, {0, 255}};
extern f32 g_unk0095fc94;
extern f32 AreaPickupScale;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern char *g_unk00a94800;
extern char *txt_UNKNOWN;
extern f32 FRAMETIME;

void FUN_0062c8b0(GameObject_s *arg) {
  Unk62c8b0Obj *o = (Unk62c8b0Obj *)arg;
  f32 t;
  f32 prev;
  i32 cur;
  char *pos;
  if (o->f257 != 0 || FadeSys.fade != 0.0f) {
    o->fb6c = 0.0f;
    o->fb70 = 0.0f;
    o->fb64 = 0;
    o->fb7c = 0.0f;
    o->fb68 = 0;
    o->fb74 = 0.2f;
    return;
  }
  if (o->fb74 > 0.0f) {
    o->fb74 = o->fb74 - FRAMETIME;
    return;
  }
  if (o->fb64 != 0 && (g_unk0062c310Table[o->fb82].b & 4)) {
    o->fb6c = 0.0f;
  }
  if (o->fb6c == 0.0f) {
    o->fb64 = o->fb68;
    o->fb82 = o->fb83;
  }
  cur = o->fb64;
  if (cur != 0 && cur == o->fb68) {
    t = ForceGlowTime;
  } else if (o->fb6c == ForceGlowTime && o->fb7c > 0.0f) {
    o->fb7c = o->fb7c - FRAMETIME;
    t = ForceGlowTime;
  } else {
    t = 0.0f;
  }
  if (o->fb6c == o->fb70) {
    o->fb70 = t;
  } else {
    prev = o->fb6c;
    if (o->fb70 < o->fb6c) {
      t = o->fb6c - FRAMETIME * 0.5;
      o->fb6c = t;
      if (t < 0.0f) {
        o->fb6c = 0.0f;
      }
    } else {
      t = FRAMETIME;
      t = t + o->fb6c;
      o->fb6c = t;
      if (o->fb70 < t) {
        o->fb6c = o->fb70;
      }
    }
    if (o->fb6c == ForceGlowTime && prev != ForceGlowTime) {
      o->fb7c = ForceGlowHoldDuration;
    }
  }
  if (o->fb6c > 0.0f && cur == 0) {
    Unk0062bef0_Init((Unk0062bef0 *)&arg->glow_position.x);
  }
  if (!(o->f1fc & 0x80)) {
    return;
  }
  if (o->fb6c > 0.0f && o->fb64 != 0 && MiniCutCam == 0 &&
      (g_unk0062c310Table[o->fb82].b & 0x13) &&
      (pos = FUN_0062c5b0(arg)) != 0) {
    i32 f = g_unk0062c310Table[o->fb82].b;
    if (f & 1) {
      GAMEMESSAGE_s *m = AddGameMessage("X", (nuvec_s *)pos, 2.0f, 0, 0.0f,
                                        0xff, 0xff, 0xff, 0x10c7, 0.0f);
      if (m != 0) {
        m->draw_fn = FUN_005f25b0;
        if (o->f24c == 0 || o->f24c == 1) {
          m->red = g_unk0095f694[o->f24c].r;
          m->green = g_unk0095f694[o->f24c].g;
          m->blue = g_unk0095f694[o->f24c].b;
          if (((char **)Player)[0] != 0 &&
              (((char **)Player)[0][0x1fc] & 0x80) &&
              ((char **)Player)[1] != 0 &&
              (((char **)Player)[1][0x1fc] & 0x80)) {
            m->alignment |= o->f24c ? 1 : 4;
          }
        }
        m->alpha =
            (u8)((f32)(u8)(NuSinApprox(
                               (u16)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                            0.5f) *
                                     2.0f * 65536.0)) *
                               48.0 +
                           80.0) *
                 (o->fb6c / ForceGlowTime));
      }
    } else if (f & 2) {
      if (o->f1fc & 0x80) {
        if (o->f24c == 0 || o->f24c == 1) {
          ADDGAMEMSG msg = AddGameMsg_Default;
          msg.text = g_unk00a94800 ? g_unk00a94800 : txt_UNKNOWN;
          msg.position = (nuvec_s *)pos;
          msg.scale = 2.5f;
          msg.flags = 0x87;
          msg.b4f = 4;
          if (((char **)Player)[0] != 0 &&
              (((char **)Player)[0][0x1fc] & 0x80) &&
              ((char **)Player)[1] != 0 &&
              (((char **)Player)[1][0x1fc] & 0x80)) {
            msg.b4f = (o->f24c ? 2 : 8) | 4;
          }
          msg.red = g_unk0095f694[o->f24c].r;
          msg.green = g_unk0095f694[o->f24c].g;
          msg.blue = g_unk0095f694[o->f24c].b;
          msg.alpha =
              (u8)((f32)(u8)(NuSinApprox((
                                 u16)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                             0.5f) *
                                      2.0f * 65536.0)) *
                                 48.0 +
                             80.0) *
                   (o->fb6c / ForceGlowTime));
          AddGameMsg(&msg);
        }
      }
    } else if (f & 0x10) {
      if (o->f1fc & 0x80) {
        if (o->f24c == 0 || o->f24c == 1) {
          GAMEMESSAGE_s *m = AddGameMessage(
              "X", (nuvec_s *)pos,
              (WORLD->area != 0 ? WORLD->area->icon_scale : AreaPickupScale) *
                  g_unk0095fc94,
              0, 0.0f, 0xff, 0xbf, 0, 0x10c7, 0.0f);
          if (m != 0) {
            m->draw_fn = FUN_005d4200;
            if (((char **)Player)[0] != 0 &&
                (((char **)Player)[0][0x1fc] & 0x80) &&
                ((char **)Player)[1] != 0 &&
                (((char **)Player)[1][0x1fc] & 0x80)) {
              m->alignment |= o->f24c ? 1 : 4;
            }
            m->red = g_unk0095f694[o->f24c].r;
            m->green = g_unk0095f694[o->f24c].g;
            m->blue = g_unk0095f694[o->f24c].b;
            m->alpha = (u8)(o->fb6c / ForceGlowTime * 128.0);
          }
        }
      }
    }
  }
}
