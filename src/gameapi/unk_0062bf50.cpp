// gameapi/, file unknown (between rtleditor.cpp and listman_gen.cpp by link
// order).

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "timer_unk.h"
struct SHADOWMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 1;
  u32 attrib20 : 3;
  u32 attrib23 : 9;
  u8 pad44[0x54 - 0x44];
  f32 f54; // 0x54
  f32 f58; // 0x58
  f32 f5c; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u16 w76; // 0x76
  u8 pad78[0x270 - 0x78];
  u32 flags270; // 0x270
};
struct Unk0062c340Entry {
  i32 a;
  i32 b;
  char *name;
};

// GLOBAL: LEGOBATMAN 0x00964bc4
f32 ForceGlowTime = 0.1f;
// GLOBAL: LEGOBATMAN 0x00964bc8
f32 ForceGlowHoldDuration = 0.1f;
// GLOBAL: LEGOBATMAN 0x00964bd4
Unk0062c340Entry g_unk0062c340Table[39] = {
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
// GLOBAL: LEGOBATMAN 0x00acd7fc
u8 *g_unk00acd7fc = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0062be60
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0062bf00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk0062bf50 {
  unsigned char pad[0xb68];
  int field_b68;
};

struct Unk0062bf20 {
  char pad0[0xc];
  i32 c;
  i32 d;
  f32 f14;
  f32 f18;
  f32 f1c;
  char pad20[4];
  f32 f24;
};

// FUNCTION: LEGOBATMAN 0x0062bf20
void Unk0062bf20_Init(Unk0062bf20 *p) {
  p->f14 = 0.0f;
  p->f18 = 0.0f;
  p->c = 0;
  p->f24 = 0.0f;
  p->d = 0;
  p->f1c = 0.2f;
}

// FUNCTION: LEGOBATMAN 0x0062bf50
bool IsUnk0062bf50Clear(Unk0062bf50 *p, i32 item) { return p->field_b68 == 0; }

struct TIMER_s;
void ResetTimer(TIMER_s *timer, float time);

numtl_s *NuMtlCreate3D(i32 count);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
void NuMtlUpdate(numtl_s *mtl);

struct Unk_0062c5b0Entry {
  i32 v[3];
};
struct Unk0062c340Entry;

struct Unk0062c0f0Target {
  char pad0[0x148];
  u32 flags;
};
struct Unk0062c0f0Obj {
  char pad0[0xb64];
  Unk0062c0f0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c070Inner {
  char pad0[0x18];
  i32 v18;
};
struct Unk0062c070Target {
  char pad0[0x34];
  Unk0062c070Inner *inner;
  char pad38[0xc8 - 0x38];
  u32 flags;
};
struct Unk0062c070Obj {
  char pad0[0xb64];
  Unk0062c070Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062bff0Target {
  char pad0[0xa0];
  u32 flags;
};
struct Unk0062bff0Obj {
  char pad0[0xb64];
  Unk0062bff0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062bf60Target {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x257 - 0x200];
  u8 b257;
  char pad258[0x1544 - 0x258];
  f32 f1544;
};
struct Unk0062bf60Obj {
  char pad0[0xb64];
  Unk0062bf60Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

// FUNCTION: LEGOBATMAN 0x0062bf60
struct MoveGlowTarget *FUN_0062bf60(struct MoveObj *object) {
  Unk0062bf60Obj *o = (Unk0062bf60Obj *)object;
  Unk0062bf60Target *t = o->target;
  if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 1) {
    if ((t->flags & 1) && (t->flags & 0x1000) && t->b257 == 0 &&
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

// FUNCTION: LEGOBATMAN 0x0062bff0
Unk0062bff0Target *FUN_0062bff0(Unk0062bff0Obj *o) {
  Unk0062bff0Target *t = o->target;
  if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 2) {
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

// FUNCTION: LEGOBATMAN 0x0062c070
Unk0062c070Target *FUN_0062c070(Unk0062c070Obj *o) {
  Unk0062c070Target *t = o->target;
  if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 6) {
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

// FUNCTION: LEGOBATMAN 0x0062c0f0
Unk0062c0f0Target *FUN_0062c0f0(Unk0062c0f0Obj *o) {
  Unk0062c0f0Target *t = o->target;
  if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 4) {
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

struct Unk0062c160Target {
  char pad0[0x26];
  u8 flags;
  char pad27[5];
  u16 f2c;
};
struct Unk0062c160Obj {
  char pad0[0xb64];
  Unk0062c160Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

// FUNCTION: LEGOBATMAN 0x0062c160
Unk0062c160Target *FUN_0062c160(Unk0062c160Obj *o) {
  Unk0062c160Target *t = o->target;
  if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 3) {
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

struct Unk0062c540Target {
  char pad0[0xb0];
  u8 flags;
};
struct Unk0062c540Obj {
  char pad0[0xb64];
  Unk0062c540Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c1d0Target {
  char pad0[0x6f];
  u8 flags;
};
struct Unk0062c1d0Obj {
  char pad0[0xb64];
  Unk0062c1d0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

// FUNCTION: LEGOBATMAN 0x0062c1d0
Unk0062c1d0Target *FUN_0062c1d0(Unk0062c1d0Obj *o) {
  Unk0062c1d0Target *t = o->target;
  if (t != 0 && ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 7) {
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

struct Unk0062c450Target {
  char pad0[0x54];
  u16 flags;
};
struct Unk0062c450Obj {
  char pad0[0xb64];
  Unk0062c450Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};

struct Unk0062c340Target {
  char pad0[0x78];
  f32 f78;
  char pad7c[0x18];
  u16 flags;
};

struct Unk0062c340 {
  char pad0[0xb64];
  Unk0062c340Target *target;
  i32 f68;
  f32 f6c;
  f32 f70;
  f32 f74;
  f32 f78;
  f32 f7c;
  char pad80[2];
  u8 idx;
};

struct Unk0062c240Target {
  char pad0[0x71];
  u8 f71;
  char pad72[0xc];
  u16 flags;
};
struct Unk0062c240Obj {
  char pad0[0xb64];
  Unk0062c240Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};
struct Unk0062c240Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x57];
  u8 b257;
  char pad258[0x764];
  Unk0062c240Target *p9bc;
  char pad9c0[0x1b];
  i8 b9db;
  char pad9dc[0xb68];
  f32 f1544;
};
extern i32 g_unk009604c8;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x0062c240
struct GIZBUILDIT_s *FUN_0062c240(Unk0062c240Obj *o) {
  if (o->target &&
      ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 8) {
    Unk0062c240Target *r = o->target;
    if ((r->flags & 1) && (r->flags & 2) && r->f71 == 0) {
      i32 b = g_unk009604c8;
      if (b != -1) {
        i32 n = g_unk00ab3988;
        for (i32 i = 0; i < n; i++) {
          Unk0062c240Player *p = (Unk0062c240Player *)Player[i];
          if (p != 0 && (p->flags & 1) && (p->flags & 0x1000) && p->b257 == 0 &&
              !(p->f1544 > 0.0f) && p->b9db == b && p->p9bc == r) {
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

// FUNCTION: LEGOBATMAN 0x0062c340
struct LEVER_s *Unk0062c340_Func(Unk0062c340 *p) {
  Unk0062c340Target *t = p->target;
  f32 zero = 0.0f;
  if (t != 0 && g_unk0062c340Table[p->idx].a == 9) {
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

struct Unk0062c3c0Target {
  char pad0[0x3c];
  i32 f3c;
  i32 f40;
  char pad44[0x2c];
  u16 f70;
  char pad72[0x2a];
  u32 flags;
};

struct Unk0062c3c0Obj {
  char pad0[0xb64];
  Unk0062c3c0Target *target;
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

// FUNCTION: LEGOBATMAN 0x0062c3c0
Unk0062c3c0Target *FUN_0062c3c0(Unk0062c3c0Obj *o) {
  Unk0062c3c0Target *t = o->target;
  if (t != 0 &&
      ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0xa) {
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

// FUNCTION: LEGOBATMAN 0x0062c450
Unk0062c450Target *FUN_0062c450(Unk0062c450Obj *o) {
  Unk0062c450Target *t = o->target;
  if (t != 0 &&
      ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0xb) {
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

struct Unk0062c4c0Target {
  char pad0[0x8b];
  u8 flags;
};
struct Unk0062c4c0Obj {
  char pad0[0xb64];
  Unk0062c4c0Target *target;
  i32 fb68;
  f32 fb6c;
  f32 fb70;
  f32 fb74;
  char padb78[4];
  f32 fb7c;
  char padb80[2];
  u8 index;
};
i32 Unk5a7b30(struct Unk5a7b30Obj *obj);

// FUNCTION: LEGOBATMAN 0x0062c4c0
Unk0062c4c0Target *FUN_0062c4c0(Unk0062c4c0Obj *o) {
  Unk0062c4c0Target *t = o->target;
  if (t != 0 &&
      ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0xc) {
    u8 f = t->flags;
    if ((f & 1) == 0 || (f & 2) == 0 ||
        Unk5a7b30((struct Unk5a7b30Obj *)t) == 0) {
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

// FUNCTION: LEGOBATMAN 0x0062c540
Unk0062c540Target *FUN_0062c540(Unk0062c540Obj *o) {
  Unk0062c540Target *t = o->target;
  if (t != 0 &&
      ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0] == 0xd) {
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

// FUNCTION: LEGOBATMAN 0x0062c5b0
i32 Unk_0062c5b0(char *obj) {
  if (*(i32 *)(obj + 0xb64) != 0 &&
      ((Unk_0062c5b0Entry *)g_unk0062c340Table)[*(u8 *)(obj + 0xb82)].v[0] ==
          0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c5e0
static char *FUN_0062c5e0(char *obj) {
  if (*(i32 *)(obj + 0xb64) != 0) {
    switch (
        ((Unk_0062c5b0Entry *)g_unk0062c340Table)[*(u8 *)(obj + 0xb82)].v[0]) {
    case 1: {
      char *t = (char *)FUN_0062bf60((struct MoveObj *)obj);
      if (t != 0)
        return t + 0x80;
      break;
    }
    case 2: {
      char *t = (char *)FUN_0062bff0((Unk0062bff0Obj *)obj);
      if (t != 0) {
        if (*(u8 *)(t + 0xa8) & 8)
          return t + 0x40;
        return t + 0x58;
      }
      break;
    }
    case 3: {
      char *t = (char *)FUN_0062c160((Unk0062c160Obj *)obj);
      if (t != 0)
        return t + 0x10;
      break;
    }
    case 4: {
      char *t = (char *)FUN_0062c0f0((Unk0062c0f0Obj *)obj);
      if (t != 0)
        return t + 0x30;
      break;
    }
    case 6: {
      char *t = (char *)FUN_0062c070((Unk0062c070Obj *)obj);
      if (t != 0)
        return t + 0x28;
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

// FUNCTION: LEGOBATMAN 0x0062c690
static int FUN_0062c690(int target, int idx, char *obj) {
  f32 scale = 1.0f;
  i32 plat = -1;
  char *t = (char *)target;
  nuvec_s *p = 0;
  switch (((Unk_0062c5b0Entry *)g_unk0062c340Table)[idx].v[0]) {
  case 1:
    if (t == 0)
      return 1;
    p = (nuvec_s *)(t + 0x80);
    break;
  case 2:
    if (t == 0)
      return 1;
    if (*(u8 *)(t + 0x123) & 1)
      return 1;
    plat = *(i16 *)(t + 0x10e);
    p = (nuvec_s *)(t + 0x58);
    {
      char *item = *(char **)(t + 0xb0);
      if (item != 0) {
        u8 ix = *(u8 *)(item + 0x106);
        if (ix != 0xff) {
          char *type = (char *)PlayerItemType_FindFromIx((i8)ix);
          if (type != 0 && (*(u64 *)(type + 0x30) & 0x80))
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
    p = (nuvec_s *)(t + 0x30);
    break;
  default:
    return 1;
  }
  if (p == 0)
    return 1;
  nuvec_s a;
  nuvec_s d;
  a.x = *(f32 *)(obj + 0x80);
  a.y = (*(f32 *)(obj + 0x194) + *(f32 *)(obj + 0x84)) * 0.5;
  a.z = *(f32 *)(obj + 0x88);
  NuVecSub(&d, p, &a);
  if (scale < 1.0f)
    NuVecScale(&d, &d, scale);
  if (NewRayCastScaleYMask(&a, &d, 0.0f, 1.0f, 0, 0x1f) == 0)
    return 1;
  if (plat == -1 || TerrainPlatId() != plat)
    return 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0062c810
int FUN_0062c810(Unk0062bf60Obj *o) {
  if (o->target != 0) {
    switch (((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->index].v[0]) {
    case 1:
      if (FUN_0062bf60((struct MoveObj *)o))
        return 1;
      break;
    case 2:
      if (FUN_0062bff0((Unk0062bff0Obj *)o))
        return 1;
      break;
    case 3:
      if (FUN_0062c160((Unk0062c160Obj *)o))
        return 1;
      break;
    case 4:
      if (FUN_0062c0f0((Unk0062c0f0Obj *)o))
        return 1;
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0062c880
void FUN_0062c880(char *obj, int a, int b) {
  if (a != 0 && *(int *)(obj + 0xb68) == 0) {
    if ((((Unk_0062c5b0Entry *)g_unk0062c340Table)[b].v[1] & 8) &&
        *(unsigned char *)(obj + 0x24c) != 0xff) {
      if (FUN_0062c690(a, b, obj) == 0)
        return;
    }
    *(int *)(obj + 0xb68) = a;
    *(char *)(obj + 0xb83) = (char)b;
  }
}

struct Unk62c8e0Obj {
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

struct Unk62c8e0Msg {
  char pad0[0xf4];
  u8 fF4;
  u8 fF5;
  u8 fF6;
  u8 fF7;
  char padf8[0x100 - 0xf8];
  u8 f100;
  char pad101[0x110 - 0x101];
  void (*fn110)(void *);
};

struct Unk62c8e0Cam {
  char pad0[0xb8];
  f32 fb8;
};

struct Unk62c8e0World {
  char pad0[0x130];
  Unk62c8e0Cam *cam;
};

struct Unk62c8e0Rgb {
  u8 r;
  u8 g;
  u8 b;
};

void *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                     nuvec_s *target_position, f32 target_scale, u8 red,
                     u8 green, u8 blue, u32 flags, f32 duration);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *msg);
void FUN_005f25e0(struct Unk005f25e0Msg *message, nuvec_s *position, f32 scale);
void FUN_005d4220(struct FancyView_005d4480 *v, nuvec_s *pos, f32 scale);
extern i32 MiniCutCam;

extern ADDGAMEMSG AddGameMsg_Default;
Unk62c8e0Rgb g_unk00960694[2] = {{0, 127, 255}, {0, 255}};
extern f32 g_unk00960c94;
extern f32 AreaPickupScale;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x0062c8e0
void FUN_0062c8e0(char *arg) {
  Unk62c8e0Obj *o = (Unk62c8e0Obj *)arg;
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
  if (o->fb64 != 0 &&
      (((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->fb82].v[1] & 4)) {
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
    Unk0062bf20_Init((Unk0062bf20 *)(arg + 0xb58));
  }
  if (!(o->f1fc & 0x80)) {
    return;
  }
  if (o->fb6c > 0.0f && o->fb64 != 0 && MiniCutCam == 0 &&
      (((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->fb82].v[1] & 0x13) &&
      (pos = FUN_0062c5e0(arg)) != 0) {
    i32 f = ((Unk_0062c5b0Entry *)g_unk0062c340Table)[o->fb82].v[1];
    if (f & 1) {
      Unk62c8e0Msg *m = (Unk62c8e0Msg *)AddGameMessage(
          "X", (nuvec_s *)pos, 2.0f, 0, 0.0f, 0xff, 0xff, 0xff, 0x10c7, 0.0f);
      if (m != 0) {
        m->fn110 = ((void (*)(void *))FUN_005f25e0);
        if (o->f24c == 0 || o->f24c == 1) {
          m->fF4 = g_unk00960694[o->f24c].r;
          m->fF5 = g_unk00960694[o->f24c].g;
          m->fF6 = g_unk00960694[o->f24c].b;
          if (((char **)Player)[0] != 0 &&
              (((char **)Player)[0][0x1fc] & 0x80) &&
              ((char **)Player)[1] != 0 &&
              (((char **)Player)[1][0x1fc] & 0x80)) {
            m->f100 |= o->f24c ? 1 : 4;
          }
        }
        m->fF7 =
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
          msg.text = g_unk00a95800 ? g_unk00a95800 : txt_UNKNOWN;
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
          msg.red = g_unk00960694[o->f24c].r;
          msg.green = g_unk00960694[o->f24c].g;
          msg.blue = g_unk00960694[o->f24c].b;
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
          Unk62c8e0Msg *m = (Unk62c8e0Msg *)AddGameMessage(
              "X", (nuvec_s *)pos,
              (((Unk62c8e0World *)WORLD)->cam != 0
                   ? ((Unk62c8e0World *)WORLD)->cam->fb8
                   : AreaPickupScale) *
                  g_unk00960c94,
              0, 0.0f, 0xff, 0xbf, 0, 0x10c7, 0.0f);
          if (m != 0) {
            m->fn110 = ((void (*)(void *))FUN_005d4220);
            if (((char **)Player)[0] != 0 &&
                (((char **)Player)[0][0x1fc] & 0x80) &&
                ((char **)Player)[1] != 0 &&
                (((char **)Player)[1][0x1fc] & 0x80)) {
              m->f100 |= o->f24c ? 1 : 4;
            }
            m->fF4 = g_unk00960694[o->f24c].r;
            m->fF5 = g_unk00960694[o->f24c].g;
            m->fF6 = g_unk00960694[o->f24c].b;
            m->fF7 = (u8)(o->fb6c / ForceGlowTime * 128.0);
          }
        }
      }
    }
  }
}
