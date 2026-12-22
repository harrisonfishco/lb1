// gameapi/unk_00659930.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdlib.h>

// FUNCTION: LEGOBATMAN 0x00659930
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00659950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006599f0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00659a00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00659930(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk0065a0a0Entry {
  f32 a;
  f32 b;
  f32 c;
  f32 d;
  char pad[0x18];
};
extern Unk0065a0a0Entry g_unk00ad1d60[];

struct Unk0065a0a0Obj {
  char pad0[0x5c];
  f32 f5c;
  f32 pad60;
  f32 f64;
  char pad68[0x24c - 0x68];
  char kind;
  char pad24d[0x1440 - 0x24d];
  f32 o1440;
  f32 pad1444;
  f32 o1448;
};

extern double g_unk00851078;

struct Unk00659cc0Sys;
struct Unk00659cc0World {
  char pad0[0x2b0c];
  Unk00659cc0Sys *gizmoSys;
};
struct Unk00659cc0Data {
  char pad0[0xc4];
  char f_c4;
};
typedef void *(*Unk00659cc0Fn)(void *, void *);
extern Unk00659cc0Fn g_unk00ad1d58;
extern i32 obstacle_gizmotype_id;
extern Unk00659cc0World *g_unk00960894;
void *GizmoFindByData(Unk00659cc0Sys *sys, i32 type_id, void *data);
i32 GizmoGetOutput(Unk00659cc0Sys *sys, void *gizmo, i32 a, i32 b);

struct Unk659c10Inner {
  char pad0[0x84];
  u32 flags;
};
struct Unk659c10Obj {
  char pad0[0x5a];
  i16 f5a;
  char pad5c[0x9bc - 0x5c];
  Unk659c10Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  char b9db;
};
extern i32 g_unk009604b4;
extern i32 g_unk009675c4;
i32 FUN_00659a20(Unk659c10Obj *obj, i32 *out_angle, i32 *out_type,
                 i32 *out_diff, i32 force);

struct Unk659a20Pad {
  char pad0[0x28];
  f32 f28;
};
struct Unk659a20Obj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x24c - 0x5c];
  u8 b24c;
  char pad24d[0x8b4 - 0x24d];
  f32 f8b4;
  f32 f8b8;
  f32 f8bc;
  char b8c0;
  char pad8c1[0x9d0 - 0x8c1];
  u16 h9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x9df - 0x9dc];
  u8 b9df;
  char pad9e0[0x112c - 0x9e0];
  Unk659a20Pad *f112c;
  char pad1130[0x1414 - 0x1130];
  u32 f1414;
  char pad1418[0x15c0 - 0x1418];
  u8 b15c0;
};
struct Unk659a20Climb {
  u32 flags;
  char pad4[0x1c - 4];
};
extern i32 g_unk009604bc;
extern i32 g_unk009604b8;
extern i16 g_unk00961928;
extern i16 g_unk0096192c;
extern Unk659a20Climb ClimbTypes[];
i32 ClimbType_Allowed(void *obj, u32 type);
u16 GamePad_InputAngle(void *object, void *pad);
i32 RotDiff(u16 current, u16 target);

// STUB: LEGOBATMAN 0x00659a20
i32 FUN_00659a20(Unk659c10Obj *o, i32 *out_angle, i32 *out_type, i32 *out_diff,
                 i32 force) {
  Unk659a20Obj *obj = (Unk659a20Obj *)o;
  i32 special;
  if ((g_unk009604bc != -1 && obj->b9db == g_unk009604bc) ||
      (g_unk009604b8 != -1 && obj->b9db == g_unk009604b8) ||
      (g_unk0096049c != -1 && obj->b9db == g_unk0096049c && obj->b9df == 9)) {
    special = 1;
  } else {
    special = 0;
  }
  if (obj->b24c == 0xff && !(obj->f1414 & 0xc0000))
    goto fail;
  if (!(obj->f112c->f28 > 0.0f) && !special)
    goto fail;
  if (obj->b15c0 == 0)
    goto fail;
  if (ClimbType_Allowed(obj, obj->b8c0))
    goto fail;
  {
    if (obj->b8c0 >= 0 && obj->b8c0 < 0x20) {
      if (ClimbTypes[obj->b8c0].flags & 0x800000)
        goto fail;
    }
    double fa = NuFabs(obj->f8b8);
    if (!(fa < NuSinApprox(0x78e3)))
      goto fail;
    u16 cur;
    if (special) {
      cur = obj->f5a;
    } else {
      cur = GamePad_InputAngle(obj, obj->f112c);
    }
    u16 target = NuAtan2D(obj->f8b4, obj->f8bc);
    i32 diff = RotDiff(cur, target);
    if (out_diff)
      *out_diff = diff;
    if (!force && abs(diff) <= 0x4e38) {
      if (abs(diff) <= 0x1555)
        goto fail;
      u16 h = obj->h9d0;
      if (h == 0xffff)
        goto fail;
      if (h != (u16)g_unk0096192c && h != (u16)g_unk00961928)
        goto fail;
    }
    if (out_angle)
      *(u16 *)out_angle = target;
    if (out_type)
      *out_type = obj->b8c0;
    return 1;
  }
fail:
  if (out_type)
    *out_type = -1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00659c10
void FUN_00659c10(Unk659c10Obj *obj) {
  i32 base;
  if (FUN_00659a20(obj, &base, 0, 0, 0)) {
    i32 v = 0;
    if (obj->f9bc && g_unk009604b4 != -1 && obj->b9db == g_unk009604b4) {
      u32 fl = obj->f9bc->flags;
      if (fl & 0x40) {
        v = g_unk009675c4;
        if (fl & 1) {
          v = -v;
        }
      }
    }
    obj->f5a = base + ((v + 180) << 16) / 360;
  }
}

// FUNCTION: LEGOBATMAN 0x00659cc0
i32 FUN_00659cc0(void *a, Unk00659cc0Data *data, void **out) {
  void **dst = out;
  if (dst == 0) {
    dst = (void **)&out;
  }
  if (g_unk00ad1d58 == 0 || (*dst = g_unk00ad1d58(a, data)) != 0) {
    if (GizmoGetOutput(g_unk00960894->gizmoSys,
                       GizmoFindByData(g_unk00960894->gizmoSys,
                                       obstacle_gizmotype_id, data),
                       0, 1) == 0 ||
        data->f_c4 != 0) {
      return 1;
    }
  }
  return 0;
}

struct Unk659d40Model {
  char pad0[0xc];
  void **anims; // 0x0c
};
struct Unk659d40Part {
  char pad0[0x24];
  struct {
    char pad0[0x14c];
    u8 f14c;
  } *f24;
};
struct Unk659d40Obj {
  char pad0[0x50];
  Unk659d40Model *f50;
  Unk659d40Part *f54;
  u16 f58;
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
  char pad248[0x998 - 0x248];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x112c - 0x9dc];
  f32 *f112c;
  char pad1130[0x1440 - 0x1130];
  f32 f1440;
  char pad1444[0x1448 - 0x1444];
  f32 f1448;
  char pad144c[0x15c0 - 0x144c];
  u8 b15c0;
};

// GLOBAL: LEGOBATMAN 0x00961924
extern i16 g_unk00961924;
// GLOBAL: LEGOBATMAN 0x00857e00
extern f32 g_unk00857e00;
// GLOBAL: LEGOBATMAN 0x0085cc50
extern f32 g_unk0085cc50;
// GLOBAL: LEGOBATMAN 0x008510a4
extern f32 g_unk008510a4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
f32 AnimSpeedZ(void *model, i32 animation);

// Stand-in for 0x659c90 (lives in another file): gives FUN_00659d40 and
// FUN_00659fb0 its register convention.
static void FUN_00659c90(Unk659d40Obj *obj) {
  if ((obj->f54->f24->f14c & 4) == 0) {
    u16 w = obj->f5a + 0x8000;
    obj->f246 = w;
    obj->f58 = w;
    obj->f5a = w;
  }
  obj->b9db = (i8)0xff;
}

// STUB: LEGOBATMAN 0x00659d40
i32 FUN_00659d40(Unk659d40Obj *obj, u16 input) {
  u16 ang = obj->f5a;
  obj->f1440 = NuSinApprox(ang);
  obj->f1448 = NuSinApprox(ang + 0x4000);
  u16 side = (u16)(ang + 0x4000);
  f32 a = PushingTowardsAngle(input, side);
  f32 b = PushingTowardsAngle(input, obj->f5a);
  f32 speed;
  if (obj->f112c[10] != 0.0f) {
    f32 lim = NuSinApprox(0x6aaa);
    if (a > lim) {
      if (g_unk0096192c != -1 && obj->f50->anims[g_unk0096192c] != 0) {
        obj->f9d0 = g_unk0096192c;
        speed = AnimSpeedZ(obj->f50, g_unk0096192c);
      } else {
        speed = g_unk008510a4;
      }
    } else if (a < -lim) {
      if (g_unk00961928 != -1 && obj->f50->anims[g_unk00961928] != 0) {
        obj->f9d0 = g_unk00961928;
        speed = -AnimSpeedZ(obj->f50, g_unk00961928);
      } else {
        speed = g_unk00857e00;
      }
    } else {
      speed = 0.0f;
      if ((f64)b < NuSinApprox(0x5555)) {
        obj->f9d0 = g_unk00961924;
        obj->f998 = obj->f998 + FRAMETIME;
        if (obj->f998 > g_unk0085cc50) {
          FUN_00659c90(obj);
          obj->f998 = 0.0f;
          return 0;
        }
        goto after;
      }
      obj->f9d0 = g_unk00961924;
    }
  } else {
    speed = 0.0f;
    obj->f9d0 = g_unk00961924;
  }
  obj->f998 = 0.0f;
after:
  if (obj->b9db == g_unk009604a4 && obj->b15c0 == 0) {
    if ((obj->f54->f24->f14c & 4) == 0) {
      u16 w = obj->f5a + 0x8000;
      obj->f246 = w;
      obj->f58 = w;
      obj->f5a = w;
    }
    obj->b9db = (i8)0xff;
  }
  if (speed != 0.0f) {
    obj->f1440 = NuSinApprox(side) * speed + obj->f1440;
    obj->f1448 = NuSinApprox(side + 0x4000) * speed + obj->f1448;
  }
  return 0;
}

struct Unk659fb0Info {
  char pad0[8];
  u64 flags;
};
struct Unk659fb0Inner {
  char pad0[0xaa];
  u8 faa;
};
struct Unk659fb0Obj {
  char pad0[0x9bc];
  Unk659fb0Inner *f9bc;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
  char pad9dc[0x1250 - 0x9dc];
  f32 f1250;
};
extern Unk659fb0Info *CInfo;
extern i32 g_unk009604bc;
void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);

// STUB: LEGOBATMAN 0x00659fb0
void FUN_00659fb0(Unk659fb0Obj *obj) {
  f32 zero = 0.0f;
  i32 id = obj->b9db;
  if (CInfo[id].flags & 0x2000) {
    if (g_unk009604bc != -1 && id == g_unk009604bc) {
      GameCam_Blend(0, 0.5f, zero, 1);
      obj->f1250 = 0.0f;
      *(u8 *)&obj->b9db = 0xff;
      return;
    }
    if (g_unk009604b4 != -1 && id == g_unk009604b4) {
      if (obj->f9bc && (obj->f9bc->faa & 0x80)) {
        GameCam_Blend(0, 1.0f, zero, 1);
        obj->f1250 = 0.0f;
        *(u8 *)&obj->b9db = 0xff;
        return;
      }
    } else if (g_unk009604a4 != -1 && id == g_unk009604a4) {
      FUN_00659c90((Unk659d40Obj *)obj);
      obj->f1250 = 0.0f;
      *(u8 *)&obj->b9db = 0xff;
      return;
    }
    *(u8 *)&obj->b9db = 0xff;
    obj->f1250 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0065a0a0
int FUN_0065a0a0(Unk0065a0a0Obj *obj) {
  char k = obj->kind;
  if (k == 0 || k == 1) {
    Unk0065a0a0Entry *e = &g_unk00ad1d60[k];
    if (e->a > 0.0f) {
      obj->o1440 = (e->b - obj->f5c) * 5.0;
      obj->o1448 = (e->d - obj->f64) * 5.0;
    }
  }
  return 0;
}

struct Unk65a100Entry {
  f32 timer;      // 0x00
  nuvec_s pos;    // 0x04
  nuvec_s normal; // 0x10
  i32 plat_id;    // 0x1c
  void *obstacle; // 0x20
  u16 angle;      // 0x24
  char pad26[0x28 - 0x26];
};
struct Unk65a100Inner {
  char pad0[0x13c];
  u32 flags13c;
};
struct Unk65a100Part {
  char pad0[0x24];
  Unk65a100Inner *f24;
};
struct Unk65a100Obj {
  char pad0[0x54];
  Unk65a100Part *f54;
  u16 pad58;
  u16 f5a;
  f32 f5c;
  f32 f60;
  f32 f64;
  char pad68[0xa8 - 0x68];
  f32 fa8;
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x1fc - 0x18c];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  i8 b24c;
  u8 b24d;
  char pad24e[0x98c - 0x24e];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  u16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 b9db;
  char pad9dc[0x1524 - 0x9dc];
  f32 f1524;
};
struct Unk65a100Input {
  char pad0[8];
  u32 f8;
};
struct Unk65a100Msg {
  char *text;
  nuvec_s *position;
  void *target;
  f32 scale;
  f32 target_scale;
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u32 flags;
  u32 p1c, p20, p24, p28, p2c, p30, p34, p38, p3c, p40, p44, p48;
  u8 b4c, b4d, b4e;
  u8 b4f;
};
struct Unk65a100Obstacle {
  char pad0[0x94];
  u32 f94;
};
struct Unk65a100World {
  char pad0[0x47b4];
  void *obstacles;
};

// GLOBAL: LEGOBATMAN 0x009604b8
extern i32 g_unk009604b8;
// GLOBAL: LEGOBATMAN 0x009604bc
extern i32 g_unk009604bc;
// GLOBAL: LEGOBATMAN 0x00ad1d60
extern Unk65a100Entry g_unk65a100_entries[];
// GLOBAL: LEGOBATMAN 0x0094176c
extern Unk659fb0Info *CInfo;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x009618ac
extern u16 g_unk009618ac;
// GLOBAL: LEGOBATMAN 0x00a9602c
extern u32 g_unk00a9602c;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *g_unk0095eb6c;
// GLOBAL: LEGOBATMAN 0x00960c98
extern Unk65a100Msg AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00960694
extern u8 g_unk00960694[][3];
// GLOBAL: LEGOBATMAN 0x00ab06d4
extern u32 g_unk00ab06d4;
// GLOBAL: LEGOBATMAN 0x0086e968
extern f32 g_unk0086e968;
// GLOBAL: LEGOBATMAN 0x008510bc
extern f32 g_unk008510bc;
// GLOBAL: LEGOBATMAN 0x00851124
extern f32 g_unk00851124;
// GLOBAL: LEGOBATMAN 0x008510cc
extern f32 g_unk008510cc;

extern "C" i32 NewRayCastScaleYMask(nuvec_s *a, nuvec_s *b, f32 c, f32 d, i32 e,
                                    i32 f);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void NewRayCastGetImpactNormal(nuvec_s *normal);
extern "C" i32 TerrainPlatId(void);
extern "C" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" i32 Players_BothActive();
void *GizSpinner_Find(void *world, nuvec_s *position, i32 flag);
void *GizObstacle_FindNearest(void *sys, nuvec_s *position, void *obj,
                              f32 *dist, i32 mask);
i32 FUN_005cfd10(char *obj);
void *AddGameMsg(Unk65a100Msg *message);

// STUB: LEGOBATMAN 0x0065a100
i32 FUN_0065a100(Unk65a100Obj *obj, Unk65a100Input *input) {
  if (g_unk009604b8 == -1) {
    return 0;
  }
  if (obj->b24c != 0 && obj->b24c != 1) {
    return 0;
  }
  Unk65a100Entry *e = &g_unk65a100_entries[obj->b24c];
  if (g_unk009604bc != -1 && obj->b9db == g_unk009604bc) {
    e->timer = 0.0f;
    return 0;
  }
  if (obj->b9db == g_unk009604b8) {
    obj->f98c = obj->f98c + FRAMETIME;
    if (obj->f998 <= obj->f98c) {
      obj->b9db = (i8)0xff;
    }
    return 0;
  }
  if ((obj->f1fc & 0x80) == 0 || (obj->f54->f24->flags13c & 0x800000) == 0 ||
      FUN_005cfd10((char *)obj) == 0 || (CInfo[obj->b9db].flags & 0x2000)) {
    e->timer = 0.0f;
    return 0;
  }
  if (e->timer > 0.0f) {
    e->timer = e->timer - FRAMETIME;
  }
  if (obj->b24d != 0 && e->timer > 0.0f && (input->f8 & g_unk0095f730)) {
    obj->b9db = (i8)g_unk009604b8;
    obj->f98c = 0.0f;
    obj->f998 = 1.0f;
    obj->f9d0 = g_unk009618ac;
    obj->f5a = e->angle + 0x8000;
    return 1;
  }
  i32 both = Players_BothActive();
  if (obj->b24d != 0 && (!both || (i32)(g_unk00a9602c & 1) == (i32)obj->b24c)) {
    nuvec_s a;
    nuvec_s b;
    a.x = obj->f5c;
    a.y = obj->f1524 * obj->fa8 + obj->f60 + (obj->f188 - obj->f17c) * 0.5;
    a.z = obj->f64;
    b.x = NuSinApprox(obj->f5a) * (f64)0.3f;
    b.y = 0.0f;
    b.z = NuSinApprox(obj->f5a + 0x4000) * (f64)0.3f;
    if (NewRayCastScaleYMask(&a, &b, 0.0f, 1.0f, 0, 0x1f)) {
      i32 type = NewRayCastGetImpactTerrainType();
      if (type == 0x1e || type == 0x1f) {
        void *prev = e->timer > 0.0f ? e->obstacle : 0;
        f32 dist;
        NuVecAdd(&e->pos, &a, &b);
        if (!GizSpinner_Find(g_unk00960894, &e->pos, 1)) {
          Unk65a100Obstacle *ob = (Unk65a100Obstacle *)GizObstacle_FindNearest(
              ((Unk65a100World *)g_unk00960894)->obstacles, &e->pos, obj, &dist,
              7);
          e->obstacle = ob;
          if (ob && (ob->f94 & g_unk00ab06d4) &&
              FUN_00659cc0(obj, (Unk00659cc0Data *)ob, 0) &&
              dist < g_unk0086e968) {
            e->timer = g_unk008510bc;
            if (e->obstacle == prev) {
              e->timer = g_unk00851124;
            }
            e->plat_id = TerrainPlatId();
            if (e->plat_id != -1) {
              NewRayCastGetImpactNormal(&e->normal);
              e->angle = NuAtan2D(e->normal.x, e->normal.z);
            }
          }
        }
      }
    }
  }
  if (!(e->timer > 0.0f)) {
    return 0;
  }
  f32 ratio;
  if (e->timer > g_unk00851124) {
    ratio = 1.0 - (e->timer - (f64)0.3f) / (f64)0.1f;
  } else if (e->timer > (f64)0.1f) {
    ratio = 1.0f;
    goto show;
  } else {
    ratio = e->timer / (f64)0.1f;
  }
  if (!(ratio > 0.0f)) {
    return 0;
  }
show:
  Unk65a100Msg msg = AddGameMsg_Default;
  msg.text = g_unk00a95800 ? g_unk00a95800 : g_unk0095eb6c;
  msg.position = &e->pos;
  msg.scale = g_unk008510cc;
  msg.flags = 0x87;
  msg.b4f = 4;
  if (both) {
    msg.b4f = ((obj->b24c ? 2 : 8) | 4);
  }
  msg.red = g_unk00960694[obj->b24c][0];
  msg.green = g_unk00960694[obj->b24c][1];
  msg.blue = g_unk00960694[obj->b24c][2];
  u8 s = (u8)(i32)(NuSinApprox((u16)(i32)(NuFmod(g_unk00a96028, g_unk008510a4) *
                                          2.0f * 65536.0)) *
                       48.0 +
                   80.0);
  msg.alpha = (u8)(i32)(s * ratio);
  AddGameMsg(&msg);
  return 0;
}
