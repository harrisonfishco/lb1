// gameapi/techno_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include <stdio.h>
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x005a7c80
char *Unk_005a7c80(char *obj) {
  if (LEGOCONTEXT_TECHNO != -1 && obj) {
    char *o = *(char **)(obj + 0x70);
    if (o && *(signed char *)(o + 0x9db) == LEGOCONTEXT_TECHNO &&
        *(char **)(o + 0x9bc) == obj)
      return o;
  }
  return 0;
}

struct nupad_s;
struct nuvec_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void Unk_005d52f0(i32 id);
extern i32 g_unk00960df8;

struct ViewA_005a7d20 {
  char pad0[0x78];
  char *p78;
  char pad1[0x8b - 0x7c];
  u8 f8b;
};

struct ViewB_005a7d20 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad1[0x112c - 0x200];
  nupad_s **pad112c;
};

struct TechnoSteerView {
  char pad0[0x5c];
  f32 x5c;
  char pad60[4];
  f32 x64;
  f32 x68, x6c, x70;
  char pad74[0x9bc - 0x74];
  TechnoSteerView *target; // 0x9bc
  char pad9c0[0x1440 - 0x9c0];
  f32 out0, out1, out2; // 0x1440
};

// FUNCTION: LEGOBATMAN 0x005a7cc0
i32 FUN_005a7cc0(TechnoSteerView *obj) {
  TechnoSteerView *t = obj->target;
  if (t != 0 && (*(u8 *)(*(char **)((char *)t + 0x78) + 0x12) & 0x80)) {
    obj->x70 = 0.0f;
    obj->x6c = 0.0f;
    obj->x68 = 0.0f;
    obj->out2 = 0.0f;
    obj->out1 = 0.0f;
    obj->out0 = 0.0f;
    return 0;
  }
  obj->out0 = (t->x5c - obj->x5c) * 5.0;
  obj->out2 = (t->x64 - obj->x64) * 5.0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7d20
void FUN_005a7d20(ViewA_005a7d20 *a, ViewB_005a7d20 *b) {
  a->f8b |= 0x10;
  NewBuzzFrames(*b->pad112c, 2, 0);
  PlaySfxById(*(short *)(a->p78 + 0x9c), (nuvec_s *)((char *)b + 0x80));
  if (b->flags1fc & 0x80) {
    Unk_005d52f0(g_unk00960df8);
  }
}

struct nuhspecial_s;
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo);
void FUN_005a65a0(char *obj);
struct TechnoWorldView {
  char pad0[0x2b0c];
  GIZMOSYS_s *gizmo_sys;
};
extern TechnoWorldView *WORLD;

// FUNCTION: LEGOBATMAN 0x005a7dd0
void *FUN_005a7dd0(char *obj) {
  if (obj == 0) {
    return 0;
  }
  if (*(void **)(obj + 0xb8) == 0) {
    FUN_005a65a0(obj);
  }
  switch (*(u8 *)(obj + 0x83)) {
  case 1:
    return *(char **)(obj + 0xb8) + 0x80;
  case 2:
    return NuSpecialGetPos(*(nuhspecial_s **)(obj + 0xb8));
  case 3:
    return GizmoGetPos(WORLD->gizmo_sys, *(GIZMO **)(obj + 0xb8));
  }
  return 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005a8e00
static f32 NuVecMagInline(f32 *v);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005a8c90
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005a8cb0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a8d50
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a8d60
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005a8d80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005a8da0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x005a8dc0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x005a8de0
static void NuVec4NormInline(f32 *out, f32 *v);

struct TECHNO_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0xb8 - 0x84];
  void *controlled_object; // 0xb8
};

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x005a7bd0
i32 Techno_FindOperator(void *target, Unk_GameObject112c **pad,
                        GameObject_s **operator_object) {
  if (LEGOCONTEXT_TECHNO == -1)
    return 0;
  for (i32 index = 0; index < 8; ++index) {
    if (Player[index] != 0 && Player[index]->b9db == LEGOCONTEXT_TECHNO &&
        Player[index]->techno != 0) {
      TECHNO_s *techno = Player[index]->techno;
      if ((techno->target_mode == 2 &&
           NuSpecialCompare((nuhspecial_s *)target,
                            (nuhspecial_s *)techno->controlled_object) != 0) ||
          Player[index]->techno->controlled_object == target) {
        if (pad != 0) {
          *pad = Player[index]->p112c;
        }
        if (operator_object != 0) {
          *operator_object = Player[index];
        }
        return 1;
      }
    }
  }
  return 0;
}

// Material view for the rope setup (bitfields as in menu_unk.cpp).
struct GRAPPLEMTL_s {
  u32 head; // 0x00
  u8 pad4[0x40 - 4];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
  u8 pad44[0x70 - 0x44];
  f32 f70; // 0x70
  u16 tid; // 0x74
};

// GLOBAL: LEGOBATMAN 0x00a984c0
extern GRAPPLEMTL_s *GrappleMtls[4];

GRAPPLEMTL_s *NuMtlCreate(i32 count);
void NuMtlUpdate(GRAPPLEMTL_s *mtl);
void Unk007280b0(GRAPPLEMTL_s *mtl);
i32 Unk006e6060(char *name, variptr_u *buffer, variptr_u buffer_end);

struct Unk5a9830Inner {
  char pad0[0xa0];
  u32 flags;
};
struct Unk5a9830Obj {
  char pad0[0x198];
  Unk5a9830Inner **pp;
};

extern i32 g_unk009604e0;
extern i32 g_unk009604e4;
extern i32 g_unk009604e8;
extern i32 HIGHGAMEOBJECT;
extern char *g_unk00ab364c;

// FUNCTION: LEGOBATMAN 0x005a9640
char *FindGameObjectByOwner(i32 a, char *skip, i32 c) {
  if (g_unk009604e0 == -1 || g_unk009604e4 == -1 || g_unk009604e8 == -1)
    return 0;
  char *obj = g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
    u32 fl = *(u32 *)(obj + 0x1fc);
    if ((fl & 1) && (fl & 0x1000) && skip != obj) {
      i8 id = *(i8 *)(obj + 0x9db);
      if (id != -1 &&
          (id == g_unk009604e0 || id == g_unk009604e4 || id == g_unk009604e8) &&
          *(i32 *)(obj + 0x9bc) == a)
        return obj;
      if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unk0096049c != -1 &&
          id == g_unk0096049c)
        return obj;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a9700
static i32 FindTwoGameObjects(char **out, i32 a, char *skip, i32 c) {
  if (g_unk009604e0 == -1 || g_unk009604e4 == -1 || g_unk009604e8 == -1)
    return 0;
  if (out != 0) {
    out[1] = 0;
    out[0] = 0;
  }
  i32 n = 0;
  char *obj = g_unk00ab364c;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, obj += 0x1648) {
    u32 fl = *(u32 *)(obj + 0x1fc);
    if ((fl & 1) && (fl & 0x1000) && skip != obj) {
      i8 id = *(i8 *)(obj + 0x9db);
      if (id != -1 &&
          (id == g_unk009604e0 || id == g_unk009604e4 || id == g_unk009604e8) &&
          *(i32 *)(obj + 0x9bc) == a) {
        if (out != 0)
          out[n] = obj;
        n++;
      }
      if (n < 2) {
        if (c != 0 && *(i32 *)(obj + 0x3ec) == c && g_unk0096049c != -1 &&
            *(i8 *)(obj + 0x9db) == g_unk0096049c) {
          if (out != 0)
            out[n] = obj;
          n++;
        }
      }
      if (n == 2) {
        if (c == 0 && out != 0) {
          char *p = out[1];
          char *q = out[0];
          if (*(f32 *)(p + 0x988) < *(f32 *)(q + 0x988)) {
            out[0] = p;
            out[1] = q;
          }
        }
        return 2;
      }
    }
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x005a9830
static Unk5a9830Inner *Unk5a9830(Unk5a9830Obj *o) {
  if (o->pp != 0) {
    Unk5a9830Inner *i = *o->pp;
    if (i != 0 && (i->flags & 0x4000) != 0 && (i->flags & 1) == 0)
      return i;
  }
  return 0;
}

extern f32 g_unk00851344;
extern const f64 g_unk00851018;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk5a9b80Ent {
  u8 pad0[0x24];
  f32 f24;
  f32 f28;
  f32 f2c;
  f32 f30;
  f32 f34;
  f32 f38;
  u8 pad3c[0x19c - 0x3c];
};
struct Unk5a9b80Obj {
  u8 pad0[0x51f4];
  Unk5a9b80Ent *ents;
  i32 count;
};

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GRAPPLEROPEPOINT_s {
  nuvec_s pos; // 0x00
  u8 padc[0x24 - 0xc];
} GRAPPLEROPEPOINT;

typedef struct GRAPPLE_s {
  char name[0x10];         // 0x00
  nuvec_s position;        // 0x10
  u8 has_terrain_platform; // 0x1c
  u8 pad1d;
  u16 active : 1;                  // 0x1e
  u16 visible : 1;                 // 0x1e bit 1
  u16 disabled : 1;                // 0x1e bit 2
  u16 reversed : 1;                // 0x1e bit 3
  u16 b4 : 1;                      // 0x1e bit 4
  u16 no_special : 1;              // 0x1e bit 5
  u16 b6 : 2;                      // 0x1e bits 6-7
  u16 b8 : 8;                      // 0x1f
  u16 y_rotation;                  // 0x20
  u16 x_rotation;                  // 0x22
  nuvec_s ground_position;         // 0x24
  nuvec_s hook_position;           // 0x30
  nuvec_s shadow_probe_position;   // 0x3c
  u16 ground_x_rotation;           // 0x48
  u16 ground_z_rotation;           // 0x4a
  f32 f4c;                         // 0x4c
  f32 rope_length;                 // 0x50
  void *attached_object;           // 0x54
  f32 f58;                         // 0x58
  GRAPPLEROPEPOINT rope_points[6]; // 0x5c
  nuvec_s target_rope_points[6];   // 0x134
  nuhspecial_s display_special;    // 0x17c
  char name2[0x10];                // 0x188
  struct GIZMO_s *gizmo;           // 0x198
} GRAPPLE;

extern const f64 g_unk008513a0;
extern u8 g_unk00a984b8[];
struct Unk5a9ab0Tech {
  u8 pad0[0x1dc];
  f32 f1dc;
  u8 pad1e0[0x24d - 0x1e0];
  u8 b24d;
};
extern const f64 g_unk008510a8;
struct Unk5a9860Ent {
  u8 pad0[0x1c];
  u8 b1c;
  u8 pad1d;
  u16 flags1e;
  u8 pad20[0x28 - 0x20];
  f32 f28;
  u8 pad2c[4];
  nuvec_s p30;
  u8 pad3c[4];
  f32 f40;
  u8 pad44[0x50 - 0x44];
  f32 f50;
  void *p54;
  u8 pad58[0x198 - 0x58];
  Unk5a9830Inner **pp198;
};
struct Unk5a9860Tech {
  u8 pad0[0x6c];
  f32 f6c;
  u8 pad70[0x84 - 0x70];
  f32 f84;
  u8 pad88[0x190 - 0x88];
  nuvec_s p190;
  u8 pad19c[0x1fc - 0x19c];
  u32 flags1fc;
  u8 pad200[0x24d - 0x200];
  u8 b24d;
  u8 pad24e[0x98c - 0x24e];
  f32 f98c;
  u8 pad990[0x9db - 0x990];
  i8 b9db;
  u8 pad9dc[0x1310 - 0x9dc];
  u32 flags1310;
};
extern GRAPPLE DynamicGrapple[4];
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// Stand-in for 0x005a9860 (lives in another file): gives FUN_005a9ab0 its
// register convention.
__declspec(noinline) static void FUN_005a9860(Unk5a9860Ent *e0, i32 count,
                                              nuvec_s *pos, Unk5a9860Tech *t,
                                              void **out, f32 *dist, i32 one);

// FUNCTION: LEGOBATMAN 0x005a9ab0
void *FUN_005a9ab0(Unk5a9b80Obj *obj, void *pos, Unk5a9ab0Tech *t,
                   f32 *out_dist, i32 one) {
  void *found;
  f32 d;
  if (obj->ents == 0) {
    return 0;
  }
  found = 0;
  if (t) {
    d = t->f1dc;
    if (!t->b24d && *(i32 *)g_unk00a984b8 == 0) {
      d = d + d;
    }
    d = d + g_unk008513a0;
    d = d * d;
  } else {
    d = g_unk00851344;
  }
  FUN_005a9860((Unk5a9860Ent *)obj->ents, obj->count, (nuvec_s *)pos,
               (Unk5a9860Tech *)t, &found, &d, one);
  if (t) {
    FUN_005a9860((Unk5a9860Ent *)&DynamicGrapple[0], 4, (nuvec_s *)pos,
                 (Unk5a9860Tech *)t, &found, &d, one);
  }
  if (out_dist) {
    *out_dist = d;
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005a9b80
Unk5a9b80Ent *FUN_005a9b80(Unk5a9b80Obj *obj, nuvec_s *pos) {
  nuvec_s center;
  Unk5a9b80Ent *found = 0;
  f32 best = g_unk00851344;
  Unk5a9b80Ent *e = obj->ents;
  i32 i;
  if (e == 0) {
    return 0;
  }
  for (i = 0; i < obj->count; i++, e++) {
    f32 d;
    f64 h = g_unk00851018;
    center.x = (e->f30 + e->f24) * h;
    center.y = (e->f34 + e->f28) * h;
    center.z = (e->f38 + e->f2c) * h;
    d = NuVecDistSqr(&center, pos, 0);
    if (d < best) {
      best = d;
      found = e;
    }
  }
  return found;
}

f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x00a984d0
extern i32 g_unk00a984d0;
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;

// Picks the two grapple anchor points for an object into out[0..5] (two
// nuvec_s) and returns how many are distinct: 1 or 2. Original takes obj in
// ecx, out in esi and target in a stack slot.
// STUB: LEGOBATMAN 0x005aa000
static __declspec(noinline) i32 Unk_005aa000(char *obj, nuvec_s *out,
                                             char *target) {
  i32 a = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x20a);
  if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + 0x14 + a * 4) != 0) {
    *out = *(nuvec_s *)(obj + 0xbc8 + a * 0x40);
    i32 b = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x20b);
    if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + 0x14 + b * 4) != 0) {
      nuvec_s *out2 = out + 1;
      *out2 = *(nuvec_s *)(obj + 0xbc8 + b * 0x40);
      if (g_unk00a984d0 != 0) {
        out->x = (out2->x + out->x) * g_unk00851018;
        out->y = (out2->y + out->y) * g_unk00851018;
        out->z = (out2->z + out->z) * g_unk00851018;
        return 1;
      }
      f64 d1 = NuVecDistSqr(out, (nuvec_s *)(target + 0x30), 0);
      if (NuVecDistSqr(out2, (nuvec_s *)(target + 0x30), 0) < d1) {
        nuvec_s t = *out;
        *out = *out2;
        *out2 = t;
      }
      return 2;
    }
    return 1;
  }
  if (*(u8 *)(*(char **)(obj + 0x9bc) + 0x1e) & 4) {
    *out = *(nuvec_s *)(obj + 0x80);
  } else {
    *out = *(nuvec_s *)(obj + 0x190);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005aa1f0
void InitGrappleMtls(variptr_u *buffer, variptr_u *buffer_end) {
  char name[0x20];
  if (GrappleMtls[0] != 0)
    GrappleMtls[0]->head = 0x04040404;
  for (i32 i = 0; i < 4; i++) {
    GRAPPLEMTL_s *mtl = NuMtlCreate(1);
    if (mtl != 0) {
      mtl->f70 = 1.0f;
      mtl->filter_mode = 1;
      mtl->alpha_mode = 1;
      mtl->attrib8 = 0;
      mtl->attrib10 = 0;
      mtl->attrib12 = 2;
      mtl->z_mode = 0;
      mtl->attrib16 = 2;
      sprintf(name, "stuff\\Rope%i", i + 1);
      buffer->addr = (buffer->addr + 0xf) & ~0xf;
      i32 tid = Unk006e6060(name, buffer, *buffer_end);
      if (tid == 0) {
        Unk007280b0(mtl);
      } else {
        mtl->tid = tid;
        GrappleMtls[i] = mtl;
        NuMtlUpdate(mtl);
      }
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_techno_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_techno_unk(f32 *v, f32 a, i32 i) {
  v[48] = NuVecMagInline(v);
}

// The Grapple gizmo callbacks (Mac Grapples_*), named by their
// RegisterGizmo 0x5ab830 slot.

typedef struct GRAPPLEPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} GRAPPLEPROGRESS;

void AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, void *a, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
i32 Grapple_OccupiedUnk005a9640(GRAPPLE *grapple, i32 a, i32 b);
void Grapples_Update(void *world, void *unused, f32 dt);
void Grapples_Draw(void *world, void *unused, f32 dt);

i32 EdFileReadInt();
int NuSpecialExistsFn(nuhspecial_s *sp);
u16 EdFileReadUnsignedShort();
f32 EdFileReadFloat();
char EdFileReadChar();
u8 EdFileReadUnsignedChar();
void EdFileRead(void *buf, i32 len);
void EdFileReadNuVec(nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x005a8e30
i32 Grapples_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char special_name[256];
  if (world->grapple_count == 0) {
    i32 version = EdFileReadInt();
    world->grapple_count = EdFileReadInt();
    for (i32 index = 0; index < world->grapple_count; index++) {
      EdFileRead(world->grapples[index].name, 16);
      EdFileReadNuVec(&world->grapples[index].position);
      if (version >= 2) {
        world->grapples[index].y_rotation = EdFileReadUnsignedShort();
      } else {
        EdFileReadUnsignedShort();
        world->grapples[index].y_rotation = EdFileReadUnsignedShort();
      }
      if (version >= 3)
        world->grapples[index].f4c = EdFileReadFloat();
      else
        world->grapples[index].f4c = 1.0f;
      if (version >= 4) {
        world->grapples[index].disabled = EdFileReadChar() != 0;
        world->grapples[index].rope_length = EdFileReadFloat();
      } else {
        world->grapples[index].disabled = 0;
        world->grapples[index].rope_length = 2.0f;
      }
      if (version >= 5)
        world->grapples[index].x_rotation = EdFileReadUnsignedShort();
      else
        world->grapples[index].x_rotation = 0;
      if (version >= 6)
        world->grapples[index].reversed = EdFileReadChar() != 0;
      else
        world->grapples[index].reversed = 0;
      memset(&world->grapples[index].display_special, 0, sizeof(nuhspecial_s));
      if (version >= 7) {
        i32 name_length = EdFileReadUnsignedChar();
        if (name_length > 0) {
          EdFileRead(special_name, name_length);
          special_name[name_length] = '\0';
          NuSpecialFind(world->scn140, &world->grapples[index].display_special,
                        special_name, 1);
        }
      }
      if (version >= 8)
        world->grapples[index].no_special = EdFileReadChar();
      else if (NuSpecialExistsFn(&world->grapples[index].display_special))
        world->grapples[index].no_special = 0;
      else
        world->grapples[index].no_special = 1;
      if (version >= 9)
        world->grapples[index].b6 = EdFileReadChar();
      else
        world->grapples[index].b6 = 0;
      if (version >= 10)
        EdFileRead(world->grapples[index].name2, 16);
      else
        world->grapples[index].name2[0] = '\0';
      if (version >= 11)
        world->grapples[index].b8 = EdFileReadChar();
      else
        world->grapples[index].b8 = 0x80;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a9160
void *Grapples_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->grapples = NULL;
  world->grapple_count = 0;
  if (world->current_level->max_grapples > 0) {
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->grapples = (GRAPPLE *)world->buf104.void_ptr;
    world->buf104.addr += world->current_level->max_grapples * sizeof(GRAPPLE);
  }
  return world->grapples;
}

// FUNCTION: LEGOBATMAN 0x005a91b0
static void Grapple_ResetRopePoints(GRAPPLE *grapple) {
  f32 segment_length = grapple->rope_length / 6.0f;
  for (i32 i = 0; i < 6; i++) {
    grapple->target_rope_points[i].x = grapple->hook_position.x;
    grapple->target_rope_points[i].y =
        grapple->hook_position.y - (segment_length * (f32)i + segment_length);
    grapple->target_rope_points[i].z = grapple->hook_position.z;
  }
}

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

// FUNCTION: LEGOBATMAN 0x005a92b0
static void Grapple_ResetShadow(GRAPPLE *grapple, nuvec_s *offset,
                                nuvec_s *position, i32 has_terrain_platform) {
  if (offset != NULL) {
    NuVecRotateX(&grapple->hook_position, offset, grapple->x_rotation);
    NuVecRotateY(&grapple->hook_position, &grapple->hook_position,
                 grapple->y_rotation);
    NuVecAdd(&grapple->hook_position, &grapple->hook_position, position);
  } else {
    grapple->hook_position = *position;
  }
  grapple->position = *position;
  grapple->shadow_probe_position.x = grapple->hook_position.x;
  grapple->shadow_probe_position.y = grapple->hook_position.y - 0.1f;
  grapple->shadow_probe_position.z = grapple->hook_position.z;
  grapple->ground_position.x = grapple->hook_position.x;
  grapple->ground_position.z = grapple->hook_position.z;
  if (!has_terrain_platform)
    NewTerrPlatformsOff();
  f32 ground = GameShadow(NULL, &grapple->hook_position, 0.0f, -1);
  grapple->ground_position.y = ground;
  if (ground != 2000000.0) {
    grapple->ground_position.y = ground + 0.005f;
    FindAnglesZX(&ShadNorm, &grapple->ground_x_rotation,
                 &grapple->ground_z_rotation);
  }
}

// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;

// FUNCTION: LEGOBATMAN 0x005a9390
static void Grapple_Reset(GRAPPLE *grapple, nuvec_s *offset) {
  Grapple_ResetShadow(grapple, offset, &grapple->position,
                      grapple->has_terrain_platform);
  if (grapple->ground_position.y != 2000000.0) {
    f32 available =
        grapple->hook_position.y - (grapple->ground_position.y + 0.1f);
    if (available < grapple->rope_length) {
      grapple->rope_length = available;
      if (grapple->rope_length < 0.7f)
        grapple->rope_length = 0.7f;
    }
  }
  Grapple_ResetRopePoints(grapple);
  for (i32 i = 0; i < 6; i++)
    grapple->rope_points[i].pos = grapple->target_rope_points[i];
  grapple->f58 = 0.0f;
  grapple->active = 1;
  grapple->visible = 1;
  grapple->has_terrain_platform = 0;
  if (grapple->name2[0] != '\0') {
    grapple->gizmo = GizmoFindByName(WorldInfo_CurrentlyActive()->gizmoSys2b0c,
                                     -1, grapple->name2);
    if (grapple->gizmo == NULL ||
        grapple->gizmo->type_id == blowup_gizmotype_id)
      return;
  }
  grapple->gizmo = NULL;
}

// GLOBAL: LEGOBATMAN 0x0095fc14
extern nuvec_s GrapplePointOffset;
// GLOBAL: LEGOBATMAN 0x00a97e48
extern GRAPPLE DynamicGrapple[4];
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern f32 g_unk00851344;

// STUB: LEGOBATMAN 0x005a9c40
GRAPPLE *DynamicGrapple_FindNearest(i32 unused, nuvec_s *pos) {
  f32 best = g_unk00851344;
  GRAPPLE *result = 0;
  GRAPPLE *g;
  i32 n;
  g = DynamicGrapple;
  n = 4;
  do {
    if (g->attached_object != 0) {
      f32 d = NuVecDistSqr(pos, &g->position, 0);
      if (d < best) {
        best = d;
        result = g;
      }
    }
    g++;
  } while (--n != 0);
  return result;
}

// FUNCTION: LEGOBATMAN 0x005a9cb0
GRAPPLE *DynamicGrapple_FindByName(char *name) {
  if (name == NULL)
    return NULL;
  GRAPPLE *g = DynamicGrapple;
  for (i32 i = 0; i < 4; i++, g++) {
    if (g->attached_object != NULL && NuStrICmp(g->name, name) != 0)
      return g;
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009631ec
extern i32 g_unk009631ec;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;
// GLOBAL: LEGOBATMAN 0x00869ef0
extern f32 g_unk00869ef0;
// GLOBAL: LEGOBATMAN 0x00869ef4
extern f32 g_unk00869ef4;
// GLOBAL: LEGOBATMAN 0x00859dc4
extern f32 g_unk00859dc4;
// GLOBAL: LEGOBATMAN 0x00851370
extern const f64 g_unk00851370;
// GLOBAL: LEGOBATMAN 0x0096274c
extern u32 g_unk0096274c[][7];
extern "C" f32 EShadY;
extern "C" i32 EShadowInfo(void);
struct nuvtx_tc1_s;
struct numtl_s;
extern const f64 g_unk00851338;
struct Unk5a73d0World;
void FloorTarget_Draw(Unk5a73d0World *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);
void DrawRopeCurvedDC(nuvtx_tc1_s *start, nuvtx_tc1_s *verts, i32 count,
                      i32 unused, numtl_s *material, f32 a, f32 b, u8 shade);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// Draws every dynamic grapple (register convention: world in edi, count in
// eax, first grapple in ecx).
// STUB: LEGOBATMAN 0x005a9d00
static __declspec(noinline) void Unk5a9d00(i32 count, GRAPPLE *g, char *world) {
  if (world != 0 && g != 0 && count > 0) {
    do {
      if (g->visible) {
        if (g->no_special && g_unk009631ec != -1 &&
            *(u8 *)(*(char **)(world + 0x2b04) + g_unk009631ec * 0x10 + 0xe) !=
                0) {
          numtx_s m;
          NuMtxSetRotationX(&m, g->x_rotation);
          NuMtxRotateY(&m, g->y_rotation);
          NuMtxTranslate(&m, &g->position);
          NuSpecialDrawAt((nuhspecial_s *)(*(char **)(world + 0x2b04) +
                                           g_unk009631ec * 0x10),
                          &m);
        }
        if (g->active) {
          if (g->disabled && FindGameObjectByOwner((i32)g, 0, 0) == 0) {
            nuvec_s start = g->hook_position;
            f32 a = g_unk00869ef4;
            if (g->b6 == 3) {
              a = g_unk00869ef0;
            }
            f32 b;
            if (Unk5a9830((Unk5a9830Obj *)g) == 0) {
              b = g->rope_length;
            } else {
              b = 0.0f;
            }
            DrawRopeCurvedDC((nuvtx_tc1_s *)&start,
                             (nuvtx_tc1_s *)g->rope_points, 6, 0,
                             (numtl_s *)GrappleMtls[g->b6], a, b, g->b8);
            nuvec_s pos = g->rope_points[5].pos;
            pos.y = GameShadow(0, &pos, 0.0f, -1);
            if (pos.y != g_unk00851338) {
              i32 layer = EShadowInfo();
              if (EShadY == g_unk00851338 || (u32)layer > 0x10 ||
                  (g_unk0096274c[layer][0] & 1) == 0) {
                pos.y = pos.y + g_unk00851370;
                u32 xr;
                u32 zr;
                FindAnglesZX(&ShadNorm, (u16 *)&xr, (u16 *)&zr);
                FloorTarget_Draw((Unk5a73d0World *)world, &pos, xr, zr, 1.0f,
                                 g_unk00859dc4, -1, -1);
              }
            }
          }
          if ((!g->disabled || g_unk009cabf4 != 0) &&
              (g->has_terrain_platform == 0 || g->b4)) {
            FloorTarget_Draw((Unk5a73d0World *)world, &g->ground_position,
                             g->ground_x_rotation, g->ground_z_rotation, 1.0f,
                             1.0f, -1, -1);
          }
        }
      }
      g++;
    } while (--count != 0);
  }
}

void Unk_Caller_005a9d00(char *world, i32 count, GRAPPLE *g) {
  Unk5a9d00(count, g, world);
}

// STUB: LEGOBATMAN 0x005a9520
// progress bit insert and the dynamic-grapple loop allocate differently.
void Grapples_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  GRAPPLE *grapple = world->grapples;
  if (grapple != NULL) {
    for (i32 index = 0; index < world->grapple_count; index++, grapple++) {
      Grapple_Reset(&world->grapples[index], &GrapplePointOffset);
      if (progress != NULL && index < 32) {
        i32 word = index / 32;
        grapple->visible = (progress->visible[word] & (1 << (index & 31))) != 0;
        grapple->active = (progress->active[word] & (1 << (index & 31))) != 0;
      }
    }
  }
  for (i32 i = 0; i < 4; i++) {
    NuSPrintf(DynamicGrapple[i].name, "dynamic%i", i + 1);
    DynamicGrapple[i].visible = 0;
    DynamicGrapple[i].y_rotation = 0;
    DynamicGrapple[i].attached_object = NULL;
    DynamicGrapple[i].active = 1;
    DynamicGrapple[i].has_terrain_platform = 1;
  }
}

struct Unk5aa2b0V {
  f32 x, y, z;
};
f32 *FUN_007163b0();
// FUNCTION: LEGOBATMAN 0x005aa2b0
void CameraFacingMtx(f32 *m, f32 *pos) {
  f32 *vp = (f32 *)FUN_007163b0();
  Unk5aa2b0V v;
  Unk5aa2b0V w;
  v.x = -vp[0];
  v.y = 0.0f;
  v.z = -vp[8];
  NuVecNorm((nuvec_s *)&v, (nuvec_s *)&v);
  m[0] = v.x;
  m[1] = v.y;
  m[2] = v.z;
  m[4] = 0.0f;
  m[5] = 1.0f;
  m[6] = 0.0f;
  w.x = -vp[2];
  w.y = 0.0f;
  w.z = -vp[10];
  NuVecNorm((nuvec_s *)&w, (nuvec_s *)&w);
  m[8] = w.x;
  m[9] = w.y;
  m[10] = w.z;
  m[11] = 0.0f;
  m[7] = 0.0f;
  m[3] = 0.0f;
  m[15] = 1.0f;
  m[12] = pos[0];
  m[13] = pos[1];
  m[14] = pos[2];
}

struct Pair_005aabd0 {
  i32 a, b;
};

struct Unk5aa370Vtx {
  nuvec_s pos;
  f32 nx, ny, nz;
  u32 color;
  f32 u, v;
};
struct Unk5aa370Hdl {
  char pad0[0x1e];
  u8 f1e;
  u8 f1f;
  u16 yrot;
};

// GLOBAL: LEGOBATMAN 0x0095fc2c
extern u32 g_unk0095fc2c;
// GLOBAL: LEGOBATMAN 0x0095fd00
extern f32 g_unk0095fd00;
// GLOBAL: LEGOBATMAN 0x00869edc
extern f32 g_unk00869edc;
// GLOBAL: LEGOBATMAN 0x00869f08
extern f32 g_unk00869f08;
// GLOBAL: LEGOBATMAN 0x008510d4
extern f32 g_unk008510d4;
// GLOBAL: LEGOBATMAN 0x008510a8
extern const f64 g_unk008510a8;
// GLOBAL: LEGOBATMAN 0x00851460
extern const f64 g_unk00851460;
// GLOBAL: LEGOBATMAN 0x00851380
extern const f64 g_unk00851380;
// GLOBAL: LEGOBATMAN 0x009631c0
extern i32 g_unk009631c0;
// GLOBAL: LEGOBATMAN 0x00ab05a8
extern void *g_unk00ab05a8;
// GLOBAL: LEGOBATMAN 0x00961974
extern u16 g_unk00961974;
i32 FUN_0073c990(f32 v);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);
void NuMtxSetRotationY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxRotateX(numtx_s *m, i32 a);
f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
i32 NuRndrLine3d(void *vertices, void *material, void *unused);

// Draws one grapple rope (and, with an attached object, the rope to it).
// STUB: LEGOBATMAN 0x005aa370
void FUN_005aa370(i32 a, i32 b) {
  char *obj = (char *)a;
  char *tgt = (char *)b;
  Unk5aa370Hdl *g = *(Unk5aa370Hdl **)(obj + 0x9bc);
  Unk5aa370Vtx vtx[11];
  nuvec_s out[2];
  nuvec_s out2[2];
  nuvec_s hook;
  nuvec_s start;
  nuvec_s d;
  nuvec_s p;
  nuvec_s sc;
  nuvec_s anchor;
  __declspec(align(16)) numtx_s m;
  i32 cnt;
  i32 n;
  f32 thick;
  f32 r;
  u16 xr, zr;
  i32 i, k;
  u16 id;

  if (!(g->f1e & 4) && (*(u32 *)(obj + 0x9e4) & 0x400000)) {
    if (*(i32 *)(*(char **)(*(char **)(obj + 0x50) + 0xc) +
                 *(i16 *)(obj + 0x9d0) * 4) != 0)
      return;
  }
  if (*(u8 *)(obj + 0x9d9) > 0 && *(i8 *)(obj + 0x9db) == g_unk009604e0)
    return;
  id = *(u16 *)(obj + 0x9d0);
  if (id == g_unk00961974 && g_unk00869edc > *(f32 *)(obj + 0x98c))
    return;
  for (i = 0; i < 11; i++)
    vtx[i].color = g_unk0095fc2c;
  if (id == g_unk00961974 && *(f32 *)(obj + 0x98c) > g_unk008510a8) {
    cnt = Unk_005aa000(obj, out, (char *)g);
    hook = *(nuvec_s *)((char *)g + 0x30);
    anchor = out[0];
    d.x = hook.x - out[0].x;
    d.y = hook.y - out[0].y;
    d.z = hook.z - out[0].z;
    f32 len = NuFsqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    NuVecNorm(&d, &d);
    r = (g_unk00851460 - *(f32 *)(obj + 0x98c)) * (d.y / g_unk0095fd00);
    sc.x = d.x * r;
    sc.y = d.y * r;
    sc.z = d.z * r;
    vtx[0].pos.x = sc.x + anchor.x;
    vtx[0].pos.y = sc.y + anchor.y;
    vtx[0].pos.z = sc.z + anchor.z;
    vtx[1].pos = out[0];
  } else {
    vtx[0].pos = *(nuvec_s *)((char *)g + 0x30);
    cnt = Unk_005aa000(obj, out, (char *)g);
    vtx[1].pos = out[0];
  }
  k = 2;
  if (cnt == 2) {
    vtx[2].pos = out[1];
    k = 3;
  }
  if (tgt != 0) {
    i32 c2 = Unk_005aa000(tgt, out2, *(char **)(tgt + 0x9bc));
    vtx[k++].pos = out2[0];
    if (c2 == 2)
      vtx[k++].pos = out2[1];
  }
  if (g->f1e & 4) {
    char *gp = (char *)g;
    for (i = 0; i < 6; i++)
      vtx[k + i].pos = *(nuvec_s *)(gp + 0x5c + i * 0x24);
    start = *(nuvec_s *)(gp + 0x30);
    k += 6;
    thick = g_unk00869ef4;
    if ((g->f1e & 0xc0) == 0xc0)
      thick = g_unk00869f08;
    DrawRopeCurvedDC((nuvtx_tc1_s *)&start, (nuvtx_tc1_s *)vtx, k, 0,
                     (numtl_s *)GrappleMtls[(g->f1e >> 6) & 3], thick,
                     *(f32 *)(gp + 0x50), g->f1f);
    p = *(nuvec_s *)(gp + 0x110);
    p.y = GameShadow(0, &p, 0.0f, -1);
    if (p.y != g_unk00851338) {
      p.y = p.y + g_unk00851370;
      FindAnglesZX(&ShadNorm, &xr, &zr);
      FloorTarget_Draw((Unk5a73d0World *)g_unk00960894, &p, xr, zr, 1.0f,
                       g_unk00859dc4, -1, -1);
    }
    if (g_unk00a984d0 != 0 && g_unk009631c0 != -1 &&
        *(u8 *)(*(char **)((char *)g_unk00960894 + 0x2b04) +
                g_unk009631c0 * 0x10 + 0xe) != 0) {
      p = vtx[0].pos;
      n = FUN_0073c990(*(f32 *)(gp + 0x50) * g_unk00851380);
      i = 0;
      while (n > 0) {
        NuVecSub(&d, &p, &vtx[i + 1].pos);
        NuVecRotateY(&d, &d, -(i32)g->yrot);
        FindAnglesZX(&d, &xr, &zr);
        NuMtxSetRotationY(&m, g->yrot);
        NuMtxRotateZ(&m, zr);
        NuMtxRotateX(&m, xr);
        NuMtxRotateY(&m, g->yrot);
        NuMtxTranslate(&m, &p);
        NuSpecialDrawAt(
            (nuhspecial_s *)(*(char **)((char *)g_unk00960894 + 0x2b04) +
                             g_unk009631c0 * 0x10),
            &m);
        r = g_unk008510d4;
        do {
          f32 dist = NuVecDist(&vtx[i + 1].pos, &p, &d);
          if (r <= dist) {
            NuVecNorm(&d, &d);
            NuVecScale(&d, &d, r);
            NuVecAdd(&p, &p, &d);
            break;
          }
          r = r - dist;
          i++;
          p = vtx[i].pos;
        } while (r > 0.0f);
        n--;
      }
    }
  } else {
    NuRndrLine3d(&vtx[0], g_unk00ab05a8, 0);
    if (cnt == 2) {
      vtx[0].pos = vtx[1].pos;
      vtx[1].pos = out[1];
      NuRndrLine3d(&vtx[0], g_unk00ab05a8, 0);
    }
    NuRndrLine3d(&vtx[0], g_unk00ab05a8, 0);
    if (cnt == 2) {
      vtx[0].pos = vtx[1].pos;
      vtx[1].pos = out[1];
      NuRndrLine3d(&vtx[0], g_unk00ab05a8, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005aabd0
void FUN_005aabd0(char *world) {
  char *e = *(char **)(world + 0x51f4);
  if (e != 0) {
    for (i32 i = 0; i < *(i32 *)(world + 0x51f8); i++) {
      u16 f = *(u16 *)(e + 0x1e);
      if ((f & 4) && (f & 1) && (f & 2)) {
        char *pair[2];
        if (FindTwoGameObjects(pair, (i32)e, 0, 0) > 0) {
          FUN_005aa370((i32)pair[0], (i32)pair[1]);
        }
      }
      e += 0x19c;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005aac40
void Grapple_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL) {
    GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
    grapple->active = active != 0;
    if (grapple->active)
      grapple->f58 = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x005aac70
void Grapple_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((GRAPPLE *)gizmo->object)->visible = visible != 0;
}

// FUNCTION: LEGOBATMAN 0x005aac90
i32 Grapples_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_grapples;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005aacb0
void Grapples_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->grapple_count; i++) {
    if (NuStrLen(world->grapples[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->grapples[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005aad20
char *Grapple_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GRAPPLE *)gizmo->object)->name : NULL;
}

// STUB: LEGOBATMAN 0x005aad30
// The original keeps two calls; case 2 pushes eax (known 0), so its
// arguments are some expression we have not guessed.
i32 Grapple_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  GRAPPLE *grapple = (GRAPPLE *)gizmo->object;
  if (grapple->visible && grapple->active) {
    switch (output) {
    case 1:
      if (!Grapple_OccupiedUnk005a9640(grapple, 0, 0))
        return 0;
      break;
    case 2:
      if (!Grapple_OccupiedUnk005a9640(grapple, 0, 0))
        return 0;
      break;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005aad80
char *Grapple_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 1:
    return "Occupied";
  case 2:
    return "Occupied By 2";
  }
  return "Active";
}

// FUNCTION: LEGOBATMAN 0x005aada0
i32 Grapple_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x005aadb0
void *Grapples_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GRAPPLEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005aadd0
void Grapples_ClearProgress(void *world, void *progress_ptr) {
  GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005aadf0
void Grapples_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  GRAPPLEPROGRESS *progress = (GRAPPLEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Grapples_ClearProgress(NULL, progress);
  if (world != NULL && world->grapples != NULL) {
    GRAPPLE *grapple = world->grapples;
    for (i32 i = 0; i < world->grapple_count; i++, grapple++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!grapple->visible)
        progress->visible[word] &= ~bit;
      if (!grapple->active)
        progress->active[word] &= ~bit;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095fc30
i32 grapple_gizmotype_id = -1;

struct Unk5aae80Plr {
  u8 pad0[0x80];
  u8 pos80[0x17c];
  u32 flags1fc;
  u8 pad200[0x257 - 0x200];
  u8 b257;
};
extern Unk5aae80Plr *g_unk00ab3960[8];
// FUNCTION: LEGOBATMAN 0x005aae80
i32 FUN_005aae80(void) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->grapple_count == 0) {
    return 0;
  }
  for (i32 pp = (i32)g_unk00ab3960; pp < (i32)&g_unk00ab3960[8]; pp += 4) {
    Unk5aae80Plr *p = *(Unk5aae80Plr **)pp;
    if (p && (p->flags1fc & 0x80) && (p->flags1fc & 0x1000) && !p->b257) {
      if (world->grapples) {
        void *found = 0;
        f32 dist = g_unk00851344;
        FUN_005a9860((Unk5a9860Ent *)world->grapples, world->grapple_count,
                     (nuvec_s *)p->pos80, 0, &found, &dist, 1);
        if (found && dist < 4.0f) {
          return 1;
        }
      }
    }
  }
  return 0;
}

static void FUN_005a9860(Unk5a9860Ent *e0, i32 count, nuvec_s *pos,
                         Unk5a9860Tech *t, void **out, f32 *dist, i32 one) {
  Unk5a9860Ent *e = e0;
  i32 n = count;
  for (; n > 0; n--, e++) {
    f32 d;
    if (t == 0 && one == 0) {
      d = NuVecDistSqr(pos, &e->p30, 0);
    } else {
      u16 fl = e->flags1e;
      if (!(fl & 2) || !(fl & 1))
        continue;
      if (t == 0) {
        d = NuVecDistSqr(pos, &e->p30, 0);
      } else {
        if (e->b1c != 0 && e->p54 == 0)
          continue;
        if (fl & 4) {
          if (FindTwoGameObjects(0, (i32)e, 0, 0) >= 2)
            continue;
          if (Unk5a9830((Unk5a9830Obj *)e) != 0)
            continue;
          if (t->flags1fc & 0x80) {
            if (t->b24d != 0 && !(t->flags1310 & 0x800000))
              continue;
            if (t->f6c > 0.0f && !(t->flags1310 & 0x800000))
              continue;
            if (t->b9db != -1) {
              if (g_unk0096049c == -1 || t->b9db != g_unk0096049c)
                continue;
              if (t->f98c < g_unk008510a8)
                continue;
            }
          }
        }
        u32 bit = (t->flags1310 >> 0x17) & 1;
        if (bit == 0) {
          if (!(e->f40 > t->p190.y))
            continue;
        } else {
          if (!(e->p30.y > t->p190.y))
            continue;
        }
        u32 c = (fl >> 2) & 1;
        if (c) {
          if (!((e->p30.y - (e->f50 + g_unk008510a8)) < t->p190.y))
            continue;
        } else {
          if (!(e->f28 < t->f84))
            continue;
        }
        nuvec_s v;
        NuVecSub(&v, &t->p190, &e->p30);
        NuVecRotateY(&v, &v, -*(i32 *)((u8 *)g_unk0095f624 + 0x1fc));
        u32 zb = *(u32 *)&v.z & 0x7fffffff;
        if (!(0.5f > *(f32 *)&zb))
          continue;
        d = v.x * v.x;
        if (!(*dist > d))
          continue;
        *dist = d;
        *out = e;
        continue;
      }
    }
    if (*dist > d) {
      *dist = d;
      *out = e;
    }
  }
}

extern f32 FRAMETIME;
extern f32 g_unk00a96020;
extern const f32 g_unk008510f4;
extern const f32 g_unk00869f48;
extern const f32 g_unk00869f38;
extern const f64 g_unk00851bb8;
extern const f64 g_unk00869f40;
extern const f64 g_unk00869f30;
extern const f64 g_unk008513d0;
extern const f64 g_unk00851408;
extern const f64 g_unk00851b68;
extern const f64 g_unk00858a78;
extern const f64 g_unk00869f28;
extern f32 g_unk0095fc38[6];
extern i32 g_unk009604c0;
extern const f64 g_unk008522a0;
f32 NuFmod(f32 a, f32 b);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 speed);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x005aaf40
void FUN_005aaf40(char *world) {
  GRAPPLE *g = *(GRAPPLE **)(world + 0x51f4);
  i32 ctr1 = 0;
  i32 ctr2 = 0;
  for (i32 idx = 0; idx < *(i32 *)(world + 0x51f8);
       idx++, g++, ctr1 += 0x2000, ctr2 += 0x2666) {
    if (!(g->active && g->visible)) {
      continue;
    }
    if (g->f58 > 0.0f) {
      g->f58 = g->f58 - FRAMETIME;
    }
    if (NuSpecialExistsFn(&g->display_special)) {
      nuvec_s *dp = NuSpecialGetDrawPos(&g->display_special);
      g->hook_position = *dp;
      g->position = *dp;
      g->shadow_probe_position.x = g->hook_position.x;
      g->shadow_probe_position.y = g->hook_position.y - g_unk008510a8;
      g->shadow_probe_position.z = g->hook_position.z;
      g->ground_position.x = g->hook_position.x;
      g->ground_position.z = g->hook_position.z;
      f32 ground = GameShadow(0, &g->hook_position, 0.0f, -1);
      g->ground_position.y = ground;
      if (ground != 2000000.0) {
        g->ground_position.y = ground + 0.005;
        FindAnglesZX(&ShadNorm, &g->ground_x_rotation, &g->ground_z_rotation);
      }
    }
    if (!g->b4) {
      continue;
    }
    nuvec_s *tp = g->target_rope_points;
    char **att = (char **)g->gizmo;
    if (att && *att && (*(u32 *)(*att + 0xa0) & 0x4000) &&
        !(*(u32 *)(*att + 0xa0) & 1)) {
      nuvec_s v;
      NuVecSub(&v, (nuvec_s *)(*att + 0x58), &g->hook_position);
      i32 c1 = 0;
      i32 c2 = 0;
      i32 a = 0;
      for (i32 i = 0; a < 0xc000;
           i++, a += 0x2000, c1 += 0x2666, c2 += 0x160b) {
        f32 t = (i + 1) / g_unk008522a0;
        tp[i].x = v.x * t + g->hook_position.x;
        tp[i].y = v.y * t + g->hook_position.y;
        tp[i].z = v.z * t + g->hook_position.z;
        if (i < 5) {
          f64 amp = t * g_unk00851b68;
          tp[i].x = NuSinApprox((u16)(NuFmod(g_unk00a96020, g_unk008510f4) /
                                      g_unk00851bb8 * g_unk008513d0) +
                                a) *
                        amp +
                    tp[i].x;
          tp[i].y = NuSinApprox((u16)(NuFmod(g_unk00a96020, g_unk00869f48) /
                                      g_unk00869f40 * g_unk008513d0) +
                                c2) *
                        amp +
                    tp[i].y;
          tp[i].z = NuSinApprox((u16)(NuFmod(g_unk00a96020, g_unk00869f38) /
                                      g_unk00869f30 * g_unk008513d0) +
                                c1) *
                        amp +
                    tp[i].z;
          f32 av = NuFabs(v.y);
          f64 ty = tp[i].y;
          tp[i].y =
              ty - NuSinApprox(FUN_0073c990(t * g_unk00851408)) * (av / 6.0);
        }
      }
    } else {
      char *pair[2];
      char *sel = 0;
      nuvec_s P;
      nuvec_s d;
      i32 cnt = FindTwoGameObjects(pair, (i32)g, 0, 0);
      if (cnt > 0) {
        nuvec_s out[2];
        sel = cnt == 1 ? pair[0] : pair[1];
        i32 n = Unk_005aa000(sel, out, (char *)g);
        P = n == 2 ? out[1] : out[0];
      } else {
        f32 a1 = g->rope_length * g_unk00858a78;
        P.x = NuSinApprox((u16)(NuFmod(g_unk00a96020, g_unk008510f4) /
                                g_unk00851bb8 * g_unk008513d0) +
                          ctr1) *
                  a1 +
              g->hook_position.x;
        P.y = g->hook_position.y - a1;
        P.z = NuSinApprox((u16)(NuFmod(g_unk00a96020, g_unk00869f38) /
                                g_unk00869f30 * g_unk008513d0) +
                          ctr2) *
                  a1 +
              g->hook_position.z;
      }
      f32 dist = NuVecDist(&P, &g->hook_position, &d);
      f32 slack, step;
      if (g->rope_length > dist) {
        f32 inv = 1.0f / dist;
        d.x *= inv;
        d.y *= inv;
        d.z *= inv;
        slack = g->rope_length - dist;
        step = slack / g_unk008522a0;
      } else {
        slack = 0.0f;
        step = 0.0f;
      }
      for (i32 j = 0; j < 6; j++) {
        f32 u = (j + 1) * step;
        tp[j].x = d.x * u + P.x;
        tp[j].y = d.y * u + P.y;
        tp[j].z = d.z * u + P.z;
        if (sel && slack > 0.0f) {
          f32 amp = slack * g_unk008510a8 * ((j + 1) / g_unk008522a0);
          tp[j].x = NuSinApprox((u16)(NuFmod(g_unk00a96020, g_unk008510f4) /
                                      g_unk00851bb8 * g_unk008513d0) +
                                ctr1) *
                        amp +
                    tp[j].x;
          tp[j].z = NuSinApprox((u16)(NuFmod(g_unk00a96020, g_unk00869f38) /
                                      g_unk00869f30 * g_unk008513d0) +
                                ctr2) *
                        amp +
                    tp[j].z;
        }
      }
    }
    for (i32 j = 0; j < 6; j++) {
      SeekVec(&g->rope_points[j].pos, &g->rope_points[j].pos, &tp[j],
              g_unk0095fc38[j]);
    }
  }
  for (i32 k = 0; k < 4; k++) {
    GRAPPLE *dg = &DynamicGrapple[k];
    if (dg->f58 > 0.0f) {
      dg->f58 = dg->f58 - FRAMETIME;
    }
    char *o = (char *)dg->attached_object;
    if (!o) {
      continue;
    }
    dg->b4 = 1;
    for (i32 p = 0; p < 2; p++) {
      char *pl = (char *)g_unk00ab3960[p];
      if (pl) {
        i32 id = *(i8 *)(pl + 0x9db);
        if ((id == g_unk009604e0 || id == g_unk009604e4 ||
             id == g_unk009604e8) &&
            *(GRAPPLE **)(pl + 0x9bc) == dg) {
          dg->b4 = 0;
        }
      }
    }
    if (dg->pad1d) {
      continue;
    }
    u32 fl = *(u32 *)(o + 0x1fc);
    if ((fl & 1) && (fl & 0x1000) && *(u8 *)(o + 0x257) == 0) {
      char *pl = *(char **)(o + 0x1158);
      if (pl && g_unk009604c0 != -1 && *(i8 *)(pl + 0x9db) == g_unk009604c0) {
        dg->position = *(nuvec_s *)(o + 0x19c);
        if (*(u32 *)(o + 0x1310) & 0x20) {
          i32 s = *(i8 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x20a);
          if (s != -1 && *(i32 *)(*(char **)(o + 0x50) + s * 4 + 0x14) != 0) {
            dg->position = *(nuvec_s *)(o + 0xbc8 + s * 0x40);
          }
        }
        dg->y_rotation = *(u16 *)(o + 0x246) + 0x8000;
        Grapple_Reset(dg, 0);
        dg->has_terrain_platform = 1;
        continue;
      }
    } else {
      dg->attached_object = 0;
    }
    dg->visible = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005ab830
ADDGIZMOTYPE *Grapples_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x0095fd04
  static char *name = "Grapple";
  // GLOBAL: LEGOBATMAN 0x00a984d8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(GRAPPLEPROGRESS);
  addtype.fns.get_max_gizmos_fn = Grapples_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Grapples_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Grapples_Update;
  addtype.fns.draw_fn = Grapples_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Grapple_GetGizmoName;
  addtype.fns.get_output_fn = Grapple_GetOutput;
  addtype.fns.get_output_name_fn = Grapple_GetOutputName;
  addtype.fns.get_num_outputs_fn = Grapple_GetNumOutputs;
  addtype.fns.activate_fn = Grapple_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Grapple_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Grapples_AllocateProgressData;
  addtype.fns.clear_progress_fn = Grapples_ClearProgress;
  addtype.fns.store_progress_fn = Grapples_StoreProgress;
  addtype.fns.reset_fn = Grapples_Reset;
  addtype.fns.reserve_buffer_space_fn = Grapples_ReserveBufferSpace;
  addtype.fns.load_fn = Grapples_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  grapple_gizmotype_id = type_id;
  return &addtype;
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_005a8d80(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_005a8de0(f32 *v) { NuVec4NormInline(v, v + 4); }

struct GrappleAngleObj {
  u8 pad[0x20];
  u16 angle; // 0x20
};

i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOBATMAN 0x005ab950
GRAPPLE *DynamicGrapple_Attach(void *object, u8 value) {
  for (i32 i = 0; i < 4; i++) {
    if (DynamicGrapple[i].attached_object == object)
      return &DynamicGrapple[i];
  }
  for (i32 i = 0; i < 4; i++) {
    if (DynamicGrapple[i].attached_object == NULL) {
      DynamicGrapple[i].visible = 1;
      DynamicGrapple[i].b4 = 1;
      DynamicGrapple[i].attached_object = object;
      DynamicGrapple[i].pad1d = value;
      return &DynamicGrapple[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005ab9d0
GRAPPLE *DynamicGrapple_Detach(void *object) {
  for (i32 i = 0; i < 4; i++) {
    if (DynamicGrapple[i].attached_object == object) {
      DynamicGrapple[i].visible = 0;
      DynamicGrapple[i].attached_object = NULL;
      return &DynamicGrapple[i];
    }
  }
  return NULL;
}

struct Unk5aba20Inner {
  u8 pad0[0x1e];
  u8 flags1e;
  u8 pad1f[0x28 - 0x1f];
  f32 f28;
  u8 pad2c[0x40 - 0x2c];
  f32 f40;
  u8 pad44[0x50 - 0x44];
  f32 f50;
};
struct Unk5aba20 {
  u8 pad0[0x17c];
  f32 f17c;
  u8 pad180[0x188 - 0x180];
  f32 f188;
  u8 pad18c[0x194 - 0x18c];
  f32 f194;
  u8 pad198[0x1a0 - 0x198];
  f32 f1a0;
  u8 pad1a4[0x9bc - 0x1a4];
  Unk5aba20Inner *p9bc;
  f32 Calc();
};

// GLOBAL: LEGOBATMAN 0x008510a8
extern const f64 g_unk008510a8;
// GLOBAL: LEGOBATMAN 0x00851338
extern const f64 g_unk00851338;
// GLOBAL: LEGOBATMAN 0x008522a0
extern const f64 g_unk008522a0;
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;

// FUNCTION: LEGOBATMAN 0x005aba20
f32 Unk5aba20::Calc() {
  f32 t = f188 - f17c + p9bc->f28 + g_unk008510a8;
  f32 r;
  if (p9bc->f28 != g_unk00851338) {
    r = p9bc->f40 - t;
    if (r < 0.0f) {
      r = 0.0f;
    }
  } else {
    r = g_unk008522a0 - t;
  }
  if (p9bc->flags1e & 4) {
    f32 v = p9bc->f50 - (g_unk008510a8 + (f194 - f1a0) * g_unk00851018);
    if (v < r) {
      r = v;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x005abae0
static u16 Grapple_QuantizeAngle(GrappleAngleObj *obj, u16 angle) {
  if (abs(RotDiff(angle, (u16)(obj->angle + 0x4000))) <= 0x4000) {
    return obj->angle + 0x4000;
  }
  return obj->angle - 0x4000;
}

void Unk_InlineUser_Grapple_005abae0(GrappleAngleObj *obj, u16 angle,
                                     u16 *out) {
  out[0] = Grapple_QuantizeAngle(obj, angle);
}

struct GrappleSelView {
  char pad0[0x9bc];
  struct GrappleSelA *a;
  char pad1[0x112c - 0x9c0];
  struct GrappleSelB *b;
};
struct GrappleSelA {
  char pad0[0x1e];
  u8 flags;
  char pad1;
  u16 target;
};
struct GrappleSelB {
  char pad0[0x26];
  u16 base;
};

struct Unk5abb10Inner {
  u8 pad0[0x28];
  f32 f28;
};
struct Unk5abb10 {
  u8 pad0[0x5a];
  u16 s5a;
  u8 pad5c[0x68 - 0x5c];
  f32 f68;
  u8 pad6c[0x70 - 0x6c];
  f32 f70;
  u8 pad74[0x9bc - 0x74];
  GrappleAngleObj *p9bc;
  u8 pad9c0[0x9ca - 0x9c0];
  u16 s9ca;
  u8 pad9cc[0x112c - 0x9cc];
  Unk5abb10Inner *p112c;
};
extern i32 g_unk0095fc20;

// FUNCTION: LEGOBATMAN 0x005abb10
static void Unk_005abb10(Unk5abb10 *obj) {
  if (obj->p112c->f28 > 0.0f || (obj->f68 == 0.0f && obj->f70 == 0.0f)) {
    obj->s9ca = obj->s5a;
  } else {
    obj->s9ca = NuAtan2D(obj->f68, obj->f70);
  }
  if (g_unk0095fc20 == 1) {
    obj->s9ca = Grapple_QuantizeAngle(obj->p9bc, obj->s9ca);
  }
}

// Keeps Unk_005abb10 alive and static until its callers (0x005ac180 ...) are
// in this file.
void Unk_InlineUser_005abb10(Unk5abb10 *a, Unk5abb10 *b) {
  Unk_005abb10(a);
  Unk_005abb10(b);
}

struct Unk5abbd0Inner2 {
  u8 padb0[0xb0];
  f32 fb0; // 0xb0
  u8 padb4[0xb8 - 0xb4];
  f32 fb8; // 0xb8
};
struct Unk5abbd0Inner1 {
  u8 pad0[0x24];
  Unk5abbd0Inner2 *p24;
};
struct Unk5abbd0Target {
  u8 pad0[0x14];
  f32 f14;
  u8 pad18[0x1c - 0x18];
  u8 c1c;
  u8 pad1d;
  u8 c1e;
  u8 pad1f[0x4c - 0x1f];
  f32 f4c;
};
struct Unk5abbd0Pad {
  u8 pad0[0x28];
  f32 f28;
};
struct Unk5abbd0Obj {
  u8 pad0[0x54];
  Unk5abbd0Inner1 *p54; // 0x54
  u8 pad58[0x5c - 0x58];
  f32 f5c;
  u8 pad60[0x64 - 0x60];
  f32 f64;
  f32 f68;
  f32 f6c;
  f32 f70;
  u8 pad74[0x80 - 0x74];
  nuvec_s pos80; // 0x80
  f32 f8c;
  u8 pad90[0x94 - 0x90];
  f32 f94;
  u8 pad98[0x1a0 - 0x98];
  f32 f1a0;
  u8 pad1a4[0x9bc - 0x1a4];
  Unk5abbd0Target *p9bc; // 0x9bc
  u8 pad9c0[0x9d9 - 0x9c0];
  u8 c9d9;
  u8 pad9da[0x112c - 0x9da];
  Unk5abbd0Pad *p112c; // 0x112c
  u8 pad1130[0x1310 - 0x1130];
  u32 f1310;
  u8 pad1314[0x133c - 0x1314];
  f32 f133c;
};
// Flags dword at 0x1fc shares the object; read through a cast below.
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void FUN_005d52f0(i32 id);
extern i32 g_unk00960da8;
extern const f64 g_unk0085ca08;
extern f32 FRAMETIME;
u16 GamePad_InputAngle(GameObject_s *object, void *pad);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// STUB: LEGOBATMAN 0x005abbd0
// Register-convention function (object in esi); callers are not matched yet.
static void Unk5abbd0(Unk5abbd0Obj *o) {
  Unk5abbd0Target *a;
  FUN_005cf760((char *)o, 0, -1);
  o->f1310 |= 0x8000;
  GameAudio_PlaySfx(0x60, &o->pos80, 0, 0);
  if (*(u8 *)((char *)o + 0x1fc) & 0x80) {
    FUN_005d52f0(g_unk00960da8);
  }
  a = o->p9bc;
  if (a->c1c == 0 && o->c9d9 == 1) {
    f32 d = a->f14 + g_unk008510a8 - o->f1a0;
    if (d > 0.0f) {
      f32 s = NuFsqrt(o->p54->p24->fb8 * g_unk0085ca08 * d);
      if (s > o->f6c) {
        o->f6c = s;
      }
    }
  } else if ((a->c1e & 4) && (*(u8 *)((char *)o + 0x1fc) & 0x80) &&
             a->f4c > 0.0f) {
    Unk5abbd0Inner2 *in = o->p54->p24;
    f32 x = (o->f5c - o->f8c) / FRAMETIME;
    f32 z = (o->f64 - o->f94) / FRAMETIME;
    f32 m2 = x * x + z * z;
    if (m2 > in->fb0 * in->fb0) {
      f32 sc = in->fb0 / NuFsqrt(m2);
      x = sc * x;
      z = sc * z;
    }
    if (o->p112c->f28 > 0.0f) {
      u16 ang = GamePad_InputAngle((GameObject_s *)o, o->p112c);
      Unk5abbd0Pad *pad = o->p112c;
      x = (NuSinApprox(ang) * pad->f28 + x) * g_unk00851018;
      z = (NuSinApprox(ang + 0x4000) * pad->f28 + z) * g_unk00851018;
    }
    o->f68 = x;
    o->f70 = z;
    o->f133c = 1.0f - o->p9bc->f4c;
  }
}

// Keeps the static above alive until its callers (0x5ac180, 0x5ac380,
// 0x5ac420) are matched.
void Unk_InlineUser_005abbd0(Unk5abbd0Obj *o) { Unk5abbd0(o); }

struct Unk5abdf0Obj {
  char pad0[0x50];
  void *model;
  char pad54[0x1fc - 0x54];
  u32 flags;
  char pad200[0x9d0 - 0x200];
  u16 anim;
};
extern i16 g_unk00961960, g_unk00961964;
extern f32 AnimSpeedZ(void *model, i32 animation);
extern u64 Cheats_CheckFlags(u64 flags);

// STUB: LEGOBATMAN 0x005abdf0
static void Unk5abdf0(Unk5abdf0Obj *o, f32 *out1, f32 *out2) {
  f32 s;
  if (out1 != 0) {
    if (g_unk00961960 != -1 && o->anim == (u16)g_unk00961960 &&
        (s = AnimSpeedZ(o->model, (i16)o->anim), s > 0.0f)) {
      if (s < 0.5f) {
        s = 0.5f;
      }
    } else {
      s = 1.0f;
    }
    if ((o->flags & 0x80) && Cheats_CheckFlags(2) != 0) {
      s = s + s;
    }
    *out1 = s;
  }
  if (out2 != 0) {
    if (g_unk00961964 != -1 && o->anim == (u16)g_unk00961964 &&
        (s = AnimSpeedZ(o->model, (i16)o->anim), s > 0.0f)) {
      if (s < 0.5f) {
        s = 0.5f;
      }
    } else {
      s = 0.75f;
    }
    if ((o->flags & 0x80) && Cheats_CheckFlags(2) != 0) {
      s = s + s;
    }
    *out2 = s;
  }
}

// Keeps Unk5abdf0 alive and static until its callers (0x5ac180, 0x5ac380,
// 0x5ac420, 0x5aca00) are in this file.
void Unk_InlineUser_005abdf0(Unk5abdf0Obj *o, f32 *a, f32 *b) {
  Unk5abdf0(o, a, b);
  Unk5abdf0(o, b, a);
}

// FUNCTION: LEGOBATMAN 0x005abf20
static u16 Grapple_SelectAngle(GrappleSelView *obj, u16 angle) {
  u32 base = obj->b->base;
  GrappleSelA *a = obj->a;
  if (a->flags & 8) {
    if (RotDiff(angle, a->target) < 0) {
      base += 0xc000;
    } else {
      base += 0x4000;
    }
  }
  return (u16)base;
}

u16 Unk_InlineUser_Grapple_005abf20(GrappleSelView *obj, u16 angle) {
  return Grapple_SelectAngle(obj, angle);
}

struct TechnoView_005ade50 {
  char pad0[0x9d9];
  u8 a;
  char pad1[0x15c2 - 0x9da];
  u8 b;
};

struct TechnoView_005adb00 {
  char pad0[0x998];
  f32 f998;
  char pad1[0x9d9 - 0x99c];
  u8 a;
  char pad2[0x9db - 0x9da];
  signed char id;
};
extern i32 g_unk009604e0;
extern i32 g_unk009604e4;
extern i32 g_unk009604e8;

struct TechnoView_005ac110 {
  char pad0[0x9bc];
  struct {
    char pad[0x20];
    u16 target;
  } *p9bc;
  char pad1[0x9cc - 0x9c0];
  u16 f9cc;
  char pad2[0x9e4 - 0x9ce];
  u32 flags;
};

struct TechnoView_005abf70 {
  char pad0[0x5a];
  u16 f5a;
  char pad1[0x9bc - 0x5c];
  struct {
    char pad[0x1e];
    u8 flags1e;
    char pad1[1];
    u16 target;
    char pad2[0x4c - 0x22];
    f32 f4c;
  } *p9bc;
  char pad2[0x9e4 - 0x9c0];
  u32 flags;
  char pad3[0x112c - 0x9e8];
  struct {
    char pad[0x28];
    f32 f28;
  } *p112c;
  char pad4[0x15be - 0x1130];
  u8 f15be;
};
extern i32 g_95fc34;

// STUB: LEGOBATMAN 0x005abf70
static void FUN_005abf70(TechnoView_005abf70 *t, u16 target, u16 angle, i32 *o1,
                         i32 *o2, i32 *o3, i32 *o4) {
  i32 a = 0;
  i32 b = 0;
  i32 r1 = 0;
  i32 r2 = 0;
  i32 d = RotDiff(0, target);
  u8 f = t->f15be;
  if (f & 1) {
    r1 = 1;
  } else if (f & 2) {
    r2 = 1;
  } else {
    i32 ad = abs(d);
    if (ad <= 0x2000) {
      r1 = 1;
    } else if (ad >= 0x6000) {
      r2 = 1;
    } else {
      u32 bit = (t->p9bc->flags1e >> 2) & 1;
      if (!(bit && t->p9bc->f4c == 0.0f) && !(!bit && g_95fc34 != r1)) {
        if (d > 0) {
          b = 1;
          if (t->p112c->f28 > 0.0f) {
            u16 n = t->p9bc->target - 0x4000;
            t->flags &= 0xffdfffff;
            t->f5a = n;
            if (RotDiff(angle, n) < 0) {
              t->f5a += 0x8000;
              t->flags |= 0x200000;
            }
            t->flags |= 0x40;
          }
        } else {
          a = 1;
          if (t->p112c->f28 > 0.0f) {
            u16 n = t->p9bc->target + 0x4000;
            t->flags |= 0x200000;
            t->f5a = n;
            if (RotDiff(angle, n) > 0) {
              t->f5a += 0x8000;
              t->flags &= 0xffdfffff;
            }
            t->flags |= 0x40;
          }
        }
      }
    }
  }
  if (t->p9bc->flags1e & 8) {
    r2 = 0;
    r1 = 0;
  }
  *o1 = r1;
  *o2 = r2;
  *o3 = a;
  *o4 = b;
}

// Keeps FUN_005abf70 alive and static until its callers (0x5ac380, 0x5ad570)
// are in this file.
void Unk_InlineUser_005abf70(TechnoView_005abf70 *t, u16 target, u16 angle,
                             i32 *o1, i32 *o2, i32 *o3, i32 *o4) {
  FUN_005abf70(t, target, angle, o1, o2, o3, o4);
  FUN_005abf70(t, angle, target, o2, o1, o4, o3);
}

// FUNCTION: LEGOBATMAN 0x005ac110
static void FUN_005ac110(TechnoView_005ac110 *t, u16 angle, i32 flag) {
  if (flag) {
    t->flags |= 0x800000;
    t->f9cc = 0xa000;
  } else {
    t->flags &= 0xff7fffff;
    t->f9cc = 0xe000;
  }
  if (abs(RotDiff(angle, t->p9bc->target)) >= 0x4000) {
    t->flags |= 0x10000000;
  } else {
    t->flags &= 0xefffffff;
  }
}

// Keeps FUN_005ac110 alive and static until its callers are in this file.
void Unk_InlineUser_005ac110(TechnoView_005ac110 *t, u16 angle, i32 flag) {
  FUN_005ac110(t, angle, flag);
  FUN_005ac110(t, angle + 0x8000, flag == 0);
}

// FUNCTION: LEGOBATMAN 0x005adb00
i32 FUN_005adb00(TechnoView_005adb00 *t) {
  signed char id = t->id;
  if (id != -1 &&
      (id == g_unk009604e0 || id == g_unk009604e4 || id == g_unk009604e8)) {
    u8 a = t->a;
    if (a == 1 || (a == 0 && t->f998 >= 0.5f)) {
      return 1;
    }
  }
  return 0;
}

i32 FUN_0073c990(f32 v);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVecScale(nuvec_s *out, nuvec_s *v, f32 s);

// FUNCTION: LEGOBATMAN 0x005adb60
void FUN_005adb60(char *self, nuvec_s *out) {
  char *tgt = *(char **)(self + 0x9bc);
  Pair_005aabd0 p;
  FindTwoGameObjects((char **)&p, (i32)tgt, 0, 0);
  if (p.b != 0 && self == (char *)p.b) {
    NuVecSub(out, (nuvec_s *)(p.a + 0x190), (nuvec_s *)(tgt + 0x30));
    NuVecNorm(out, out);
    NuVecScale(out, out, *(f32 *)(self + 0x988));
    NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x9bc) + 0x3c));
  } else {
    out->x = 0.0f;
    out->y = -*(f32 *)(self + 0x988);
    out->z = 0.0f;
    f32 s = NuSinApprox(*(u16 *)(self + 0x9cc));
    i32 n = ((i32)(*(u8 *)(self + 0x9da) << 16)) / 360;
    NuVecRotateX(out, out,
                 (i32)(s * n * *(f32 *)(*(char **)(self + 0x9bc) + 0x4c)));
    NuVecRotateY(out, out, *(u16 *)(self + 0x9ca));
    NuVecAdd(out, out, (nuvec_s *)(*(char **)(self + 0x9bc) + 0x3c));
  }
}

extern u16 g_unk00961974;
extern i32 g_unk009604e0;

static __forceinline i32 SteerToPoint_005adc70(char *self) {
  *(f32 *)(self + 0x1440) =
      (*(f32 *)(self + 0x94c) - *(f32 *)(self + 0x190)) * 20.0;
  *(f32 *)(self + 0x1444) =
      (*(f32 *)(self + 0x950) - *(f32 *)(self + 0x194)) * 20.0;
  *(f32 *)(self + 0x1448) =
      (*(f32 *)(self + 0x954) - *(f32 *)(self + 0x198)) * 20.0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005adc70
i32 FUN_005adc70(char *self) {
  if (g_unk00961974 != 0xffff && *(u16 *)(self + 0x9d0) == g_unk00961974) {
    char *t = *(char **)(self + 0x9bc);
    *(f32 *)(self + 0x1440) =
        (*(f32 *)(t + 0x24) - *(f32 *)(self + 0x5c)) * 7.0;
    *(f32 *)(self + 0x1448) =
        (*(f32 *)(t + 0x2c) - *(f32 *)(self + 0x64)) * 7.0;
    return 0;
  }
  if (*(u8 *)(self + 0x9d9) == 1 && *(i8 *)(self + 0x9db) == g_unk009604e0) {
    return SteerToPoint_005adc70(self);
  }
  if (*(u8 *)(self + 0x9d9) == 2) {
    return SteerToPoint_005adc70(self);
  }
  nuvec_s v;
  FUN_005adb60(self, &v);
  *(f32 *)(self + 0x1440) = (v.x - *(f32 *)(self + 0x190)) * 5.0;
  *(f32 *)(self + 0x1444) = (v.y - *(f32 *)(self + 0x194)) * 5.0;
  *(f32 *)(self + 0x1448) = (v.z - *(f32 *)(self + 0x198)) * 5.0;
  char *t = *(char **)(self + 0x9bc);
  if (t != 0 && (*(u8 *)(t + 0x1e) & 4) && *(u8 *)(self + 0x9da) == 0) {
    f32 amp = (f32)(*(f32 *)(self + 0x988) * (f64)0.075f);
    f64 sa = NuSinApprox(*(u16 *)(self + 0x9cc)) * amp;
    *(f32 *)(self + 0x1440) =
        (f32)(sa +
              ((f64)qrand() * 1.5259021893143654e-05 - 0.5) *
                  0.10000000149011612 +
              *(f32 *)(self + 0x1440));
    f32 c = NuSinApprox(*(u16 *)(self + 0x9cc) + 0x4000);
    *(f32 *)(self + 0x1448) =
        (f32)(((f64)qrand() * 1.5259021893143654e-05 - 0.5) *
                  0.10000000149011612 +
              c * amp + *(f32 *)(self + 0x1448));
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005ade50
void Techno_SetUnk15c2(TechnoView_005ade50 *t) {
  if (t->a != 1) {
    t->b = 2;
  }
}

struct Unk005ade70Inner {
  char pad0[0x30];
  f32 x;
  f32 y;
  f32 z;
};
struct Unk005ade70 {
  char pad0[0x988];
  f32 yoff;
  char pad1[0x9bc - 0x98c];
  Unk005ade70Inner *inner;
};

// FUNCTION: LEGOBATMAN 0x005ade70
i32 Unk_005ade70(Unk005ade70 *o, f32 *out) {
  out[0] = o->inner->x;
  out[1] = o->inner->y - o->yoff;
  out[2] = o->inner->z;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005adeb0
void FUN_005adeb0(char *o, f32 *out) {
  if (*(u8 *)(o + 0x9d9) == 1 && *(i8 *)(o + 0x9db) == g_unk009604e0) {
    out[0] = *(f32 *)(o + 0x94c);
    out[1] = *(f32 *)(o + 0x950) - (*(f32 *)(o + 0x188) - *(f32 *)(o + 0x17c));
    out[2] = *(f32 *)(o + 0x954);
  } else {
    ((u32 *)out)[0] = *(u32 *)(o + 0x5c);
    ((u32 *)out)[1] = *(u32 *)(o + 0x60);
    ((u32 *)out)[2] = *(u32 *)(o + 0x64);
  }
}

// FUNCTION: LEGOBATMAN 0x005adf10
void FUN_005adf10(char *obj, f32 *out) {
  char *t = *(char **)(obj + 0x9bc);
  char *pair[2];
  if (FindTwoGameObjects(pair, (i32)t, 0, 0) == 2 && pair[1] == obj) {
    *(nuvec_s *)out = *(nuvec_s *)(pair[0] + 0x190);
  } else {
    *(nuvec_s *)out = *(nuvec_s *)(t + 0x30);
  }
}
