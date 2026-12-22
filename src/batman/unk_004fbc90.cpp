// batman/unk_004fbc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc0e0
static void NuMtxSetRotationYInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004fc060
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc1a0
static void NuMtxRotateYInline(f32 *m, i32 a);

// FUNCTION: LEGOBATMAN 0x004fbc90
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbcb0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x004fbd00
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x004fbd40
static i32 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x004fbf00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004fbfc0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004fc010
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x004fc030
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004fbc90(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_unk_004fbc90(f32 *v, f32 a, i32 i) {
  NuMtxSetRotationYInline(v + 64, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_004fbd40(f32 a) { return NuASin(a); }

#include "../nu2api/numath/nuvec.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
typedef struct TORPEDOPACKET { // size 0x88
  u8 count;                    // 0x00
  u8 flags;                    // 0x01
  u8 ricochet_count;           // 0x02
  u8 pickup_state;             // 0x03
  u8 target_type;              // 0x04
  u8 unknown_05[3];            // 0x05
  f32 pickup_timer;            // 0x08
  f32 ricochet_time;           // 0x0c
  f32 steal_timer;             // 0x10
  u32 pickup_data[5];          // 0x14
  u32 pickup_flags[5];         // 0x28
  NUVEC pickup_positions[5];   // 0x3c
  NUVEC ricochet_position;     // 0x78

  union { // size 0x4 by target_type (TORPEDO_TARGET_*)
    void *target;
    struct GIZMOBLOWUP *target_blowup;
    struct GIZTURRET_s *target_turret;
    struct gizobstacle_s *target_obstacle;
  }; // 0x84
} TORPEDOPACKET;

static TORPEDOPACKET TorpedoPackets[16] = {0};

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2a0
extern "C" void InitTorpedoPackets(void) {
  memset(TorpedoPackets, 0, sizeof(TorpedoPackets));
}

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc2c0
TORPEDOPACKET *GetTorpedoPacket(void) {
  i32 index;
  for (index = 0; index < 16; ++index) {
    if ((TorpedoPackets[index].flags & 1) == 0) {
      TorpedoPackets[index].flags |= 1;
      return &TorpedoPackets[index];
    }
  }
  return NULL;
}

#include <string.h>

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc310
void FreeTorpedoPacket(TORPEDOPACKET **packet) {
  i32 index;
  if (packet == NULL || *packet == NULL) {
    return;
  }
  for (index = 0; index < 16; ++index) {
    if (*packet == &TorpedoPackets[index] &&
        (TorpedoPackets[index].flags & 1) != 0) {
      memset(&TorpedoPackets[index], 0, sizeof(TorpedoPackets[index]));
      *packet = NULL;
      return;
    }
  }
}

void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                NUVEC *position, NUVEC *direction, f32 unused, i32 player_index,
                f32 speed, f32 lifetime, struct gameobject_s *owner,
                i32 random_types, i32 panel);

extern NUVEC v010;

// from saga-pc legogame/torpedo.cpp
// FUNCTION: LEGOBATMAN 0x004fc3a0
void DropTorpedoPickups(TORPEDOPACKET *packet, i32 count) {
  i32 index;
  if (packet == NULL || count == 0) {
    return;
  }
  if (count > packet->count) {
    count = packet->count;
  } else if (count < 0) {
    return;
  }
  for (index = 1; index <= count; ++index) {
    AddPickups(0, 0, 1, 0, &packet->pickup_positions[packet->count - index],
               &v010, 5.0f, -1, 1.0f, 2000000.0f, NULL, 1, 0);
  }
  packet->count = (u8)(packet->count - count);
}

struct Unk004fc450Obj {
  char pad[0x15b0];
  u16 f15b0;
};
extern u16 g_unk00936474;

// FUNCTION: LEGOBATMAN 0x004fc450
i32 Unk_004fc450(Unk004fc450Obj *obj) {
  if (obj != 0 && obj->f15b0 == g_unk00936474) {
    return 1;
  }
  return 3;
}

struct nuvec_s;
struct nuhspecial_s;
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" f32 NuSpecialGetOriginRadius(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x004fc480
static nuvec_s *Unk_004fc480(char *obj, f32 *radius, u8 type) {
  if (obj == 0) {
    return 0;
  }
  switch (type) {
  case 1:
    if (radius) {
      *radius = *(f32 *)(obj + 0xb4);
    }
    return (nuvec_s *)(obj + 0x58);
  case 2:
    if (radius) {
      *radius = NuSpecialGetOriginRadius(
          (nuhspecial_s *)(*(char **)(obj + 0x1c) + 4));
    }
    return NuSpecialGetDrawPos((nuhspecial_s *)(*(char **)(obj + 0x1c) + 4));
  case 3:
    if (radius) {
      *radius = *(f32 *)(obj + 0x6c);
    }
    return (nuvec_s *)(obj + 0x28);
  case 4:
    if (radius) {
      *radius = *(f32 *)(obj + 0x1dc);
    }
    return (nuvec_s *)(obj + 0x80);
  }
  return 0;
}

extern WORLDINFO_s *WORLD;
struct Unk004fdf00Mtx {
  f32 m[16];
};
extern "C" int FUN_005f7d00(void *);
extern void NuMtxPreScaleU(void *m, f32 s);
extern int NuSpecialDrawAt(void *sp, void *mtx);

extern "C" int GizObstacles_Hit(void *world, void *obstacle, void *position,
                                void *dir, int a);
extern int GizTurrets_Hit(void *world, void *turret, void *position, void *dir,
                          int a);
extern int GizmoBlowupBlowup(void *blowup, int effects, int hit_type, int a,
                             int b, int c);

// FUNCTION: LEGOBATMAN 0x004fc520
static void FUN_004fc520(void *obj, void *pos, void *dir, u8 type) {
  if (obj != NULL) {
    switch (type) {
    case 1:
      GizmoBlowupBlowup(obj, 1, 0x0b, 1, 0, 1);
      break;
    case 2:
      GizTurrets_Hit(WORLD, obj, pos, dir, -1);
      break;
    case 3:
      GizObstacles_Hit(WORLD, obj, pos, dir, -1);
      break;
    }
  }
}

extern f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// 0x12c-byte entries of the list at world+0x5230
struct Unk004fcca0Ent {
  char pad0[0x58];
  f32 pos[3]; // 0x58
  char pad64[0xa0 - 0x64];
  u32 fa0; // 0xa0
  u32 fa4; // 0xa4
  char pada8[0x126 - 0xa8];
  u16 f126; // 0x126
  char pad128[0x12c - 0x128];
};
// 0x13c-byte entries of the list at world+0x47cc
struct Unk004fcca0Anim {
  char pad0[0x1c];
  char *f1c; // 0x1c, special at +4
  char pad20[0x108 - 0x20];
  u32 f108; // 0x108
  char pad10c[0x13a - 0x10c];
  u16 f13a; // 0x13a
};
struct Unk004fcca0AnimList {
  Unk004fcca0Anim *items; // 0x00
  char pad4[4];
  u16 count; // 0x08
};
struct Unk004fcca0World {
  char pad0[0x12c];
  u32 f12c; // 0x12c
  char pad130[0x47cc - 0x130];
  Unk004fcca0AnimList *anims; // 0x47cc
  char pad47d0[0x5228 - 0x47d0];
  i32 count; // 0x5228
  char pad522c[4];
  Unk004fcca0Ent *list; // 0x5230
};
struct CInfoEntry {
  char pad0[8];
  u32 f8; // 0x08
  char padc[4];
};
// 0x1648-byte game objects
struct Unk004fcca0Info {
  char pad0[0x24];
  u8 *f24; // 0x24, byte at +0x144
};
struct Unk004fcca0Obj {
  char pad0[0x54];
  Unk004fcca0Info *f54; // 0x54
  char pad58[0x80 - 0x58];
  f32 pos80[3]; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 f1fc; // 0x1fc
  char pad200[0x24c - 0x200];
  i8 f24c; // 0x24c
  char pad24d[0x257 - 0x24d];
  u8 f257; // 0x257
  char pad258[0x9db - 0x258];
  i8 f9db; // 0x9db
  char pad9dc[0x1310 - 0x9dc];
  u32 f1310; // 0x1310
  char pad1314[0x15b0 - 0x1314];
  u16 f15b0; // 0x15b0
  char pad15b2[0x1648 - 0x15b2];
};

// GLOBAL: LEGOBATMAN 0x009364c4
extern u16 g_unk009364c4;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x0094176c
extern CInfoEntry *CInfo;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x009ca8c0
extern u32 g_unk009ca8c0;
// GLOBAL: LEGOBATMAN 0x009ce590
extern i8 g_unk009ce590;
// GLOBAL: LEGOBATMAN 0x009ce591
extern i8 g_unk009ce591;
// GLOBAL: LEGOBATMAN 0x009ce592
extern i8 g_unk009ce592;
// GLOBAL: LEGOBATMAN 0x009ce593
extern i8 g_unk009ce593;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern Unk004fcca0Obj *Player;
// GLOBAL: LEGOBATMAN 0x00ab3964
extern Unk004fcca0Obj *g_ab3964;
extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

// STUB: LEGOBATMAN 0x004fcca0
void *Unk_004fcca0(Unk004fcca0World *world, nuvec_s *pos, f32 radius,
                   u8 *out_type, i32 unused, u32 mask, Unk004fcca0Obj *self) {
  void *result;
  u8 type;
  f32 best;
  f32 d;
  i32 i;
  u64 m64;
  if (world->count == 0) {
    return 0;
  }
  m64 = mask;
  result = 0;
  type = 0;
  best = radius;
  if (self == 0 || self->f24c != -1) {
    for (i = 0; i < world->count; i++) {
      Unk004fcca0Ent *e = &world->list[i];
      if ((e->fa0 & 0x4000) && (e->fa0 & 0x8000) && !(e->fa0 & 1) &&
          (e->fa0 & 0x800000) && (e->fa4 & 0x1000000)) {
        u32 t = e->f126;
        if ((t & 7) == 0 || ((t &= 7) == g_unk009ce590 && (m64 & 0x40) != 0) ||
            (t == g_unk009ce591 && (m64 & 0x80) != 0) ||
            (t == g_unk009ce592 && (m64 & 0x100) != 0) ||
            (t == g_unk009ce593 && (m64 & 0x200) != 0)) {
          nuvec_s tmp;
          d = NuVecDistSqr((nuvec_s *)e->pos, pos, &tmp);
          if (d < best) {
            best = d;
            result = e;
            type = 1;
          }
        }
      }
    }
  }
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    Unk004fcca0Obj *p = (Unk004fcca0Obj *)&Obj[i];
    if ((p->f1fc & 0x1000) && p->f257 == 0) {
      if (world->f12c == g_unk009ca8c0) {
        if (self == 0 || self->f15b0 != g_unk009364fc || MiniCutCam != 0 ||
            p->f24c == -1 || ((u64)CInfo[p->f9db].f8 & 0x8000) != 0) {
          continue;
        }
      } else {
        if (p == Player || p == g_ab3964 ||
            ((u64)CInfo[p->f9db].f8 & 0x8000) != 0 ||
            !(p->f54->f24[0x144] & 0x20) ||
            (p->f15b0 == g_unk009364c4 && !(p->f1310 & 0x20000000))) {
          continue;
        }
      }
      {
        nuvec_s tmp;
        d = NuVecDistSqr((nuvec_s *)p->pos80, pos, &tmp);
        if (radius > d && best > d) {
          best = d;
          result = p;
          type = 4;
        }
      }
    }
  }
  if (WORLD->area != 0 && world->anims != 0) {
    Unk004fcca0AnimList *l = world->anims;
    for (i = 0; i < l->count; i++) {
      Unk004fcca0Anim *q = &l->items[i];
      if ((q->f13a & 4) && (q->f13a & 2) && !(q->f13a & 0x30) && q->f1c != 0 &&
          (self != 0 && self->f15b0 == g_unk009364fc ? MiniCutCam == 0
                                                     : (q->f108 & 0x80000))) {
        nuvec_s *p = NuSpecialGetDrawPos((nuhspecial_s *)(q->f1c + 4));
        if (p != 0) {
          nuvec_s tmp;
          d = NuVecDistSqr(p, pos, &tmp);
          if (best > d) {
            best = d;
            result = q;
            type = 2;
          }
        }
      }
    }
  }
  if (result != 0) {
    if (out_type != 0) {
      *out_type = type;
    }
    return result;
  }
  return 0;
}

struct Unk004fd8e0Obj {
  char pad0[1];
  u8 f1;
  char pad2[2];
  u8 type;
  char pad5[0x84 - 5];
  char *target;
};
struct Unk004fd8e0Owner {
  char pad0[4];
  char *f4;
  char pad8[0x88 - 8];
  f32 pos[3];
};
extern "C" void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" f32 NuVecMagSqr(nuvec_s *v);

// STUB: LEGOBATMAN 0x004fd8e0
void Unk_004fd8e0(Unk004fd8e0Owner *owner, Unk004fd8e0Obj *o) {
  f32 radius;
  f32 diff[3];
  if (o != NULL) {
    if (o->target != NULL) {
      nuvec_s *p = Unk_004fc480(o->target, &radius, o->type);
      if (p != NULL) {
        NuVecSub((nuvec_s *)diff, p, (nuvec_s *)owner->pos);
        f64 r = radius;
        if (NuVecMagSqr((nuvec_s *)diff) < r * r) {
          char *t = owner->f4;
          i32 id = t ? *(i8 *)(t + 0x24c) : -1;
          FUN_004fc520(o->target, owner->pos, (void *)id, o->type);
        }
      }
    }
    o->f1 = 1;
  }
}

struct Unk004fdce0BoltSys {
  char pad0[0x18];
  i32 (*shoot_direction)(char *object, nuvec_s *direction, void *bolt); // 0x18
};
struct Unk004fdce0Bolt {
  char pad0[0xf0];
  u64 f0; // 0xf0
  u32 f8; // 0xf8
};
extern Unk004fdce0BoltSys *g_unk00962094;
extern i32 g_unk00961c0c, g_unk00961c10, g_unk00961c38, g_unk00961c3c,
    g_unk00961c40, g_unk00961c44;
extern u16 g_unk009364c0, g_unk0093648c, g_unk009364c4, g_unk00936548;
Unk004fdce0Bolt *FUN_005ebf50(char *owner, nuvec_s *pos, f32 *mtx, i32 type_id,
                              u32 hit_flags);
void FUN_005d52f0(i32 id);

struct Unk004fdce0Obj {
  char pad0[0x1fc];
  u32 f1fc; // 0x1fc
  char pad1[0x114c - 0x200];
  char *f114c; // 0x114c
  char pad2[0x15b0 - 0x1150];
  u16 f15b0; // 0x15b0
  char pad3[0x1600 - 0x15b2];
  i16 f1600; // 0x1600
};

// STUB: LEGOBATMAN 0x004fdce0
void FUN_004fdce0(Unk004fdce0Obj *obj) {
  nuvec_s pos;
  f32 m[16];
  Unk004fdce0Bolt *bolt;
  i32 id;
  u16 angle;
  u32 bit;
  nuvec_s dir;
  char *src;
  src = obj->f114c + (*(u8 *)obj->f114c + 4) * 0xc;
  *(u32 *)&pos.x = *(u32 *)(src + 0);
  *(u32 *)&pos.y = *(u32 *)(src + 4);
  *(u32 *)&pos.z = *(u32 *)(src + 8);
  angle = (u16)g_unk00962094->shoot_direction((char *)obj, &dir, 0);
  NuMtxSetRotationYInline(m, angle);
  if (obj->f1600 >= 0) {
    bolt = FUN_005ebf50((char *)obj, &pos, m, obj->f1600, 0);
  } else {
    u16 model = obj->f15b0;
    if (WORLD != 0 && WORLD->area != 0 &&
        (*((u8 *)WORLD->area + 0x7c) & 4) != 0) {
      id = g_unk00961c0c;
    } else if (model == g_unk009364c0) {
      id = g_unk00961c38;
    } else if (model == g_unk00936474) {
      id = g_unk00961c3c;
    } else if (model == g_unk0093648c) {
      id = g_unk00961c40;
    } else if (model == g_unk009364c4 || model == g_unk00936548) {
      id = g_unk00961c44;
    } else {
      goto fallback;
    }
    bolt = FUN_005ebf50((char *)obj, &pos, m, id, 0);
  }
  if (bolt == 0) {
  fallback:
    bolt = FUN_005ebf50((char *)obj, &pos, m, g_unk00961c10, 0);
  }
  if (bolt != 0) {
    bolt->f0 |= 0x400000000ULL;
    bolt->f8 |= 0x100000;
  }
  obj->f114c[0]--;
  obj->f114c[1] |= 2;
  bit = (obj->f1fc >> 7) & 1;
  if (bit != 0 && obj->f15b0 == g_unk0093648c) {
    FUN_005d52f0(0x1f2);
    return;
  }
  if (bit != 0 && obj->f15b0 == g_unk00936474) {
    FUN_005d52f0(0x1ed);
  }
}

// FUNCTION: LEGOBATMAN 0x004fdf00
int Unk_004fdf00(Unk004fdf00Mtx *mtx) {
  int r = FUN_005f7d00(mtx);
  if (r != 0) {
    if (WORLD->lev_objs[0x6e].active != 0) {
      Unk004fdf00Mtx tmp = *mtx;
      NuMtxPreScaleU(&tmp, 4.0f);
      NuSpecialDrawAt(&WORLD->lev_objs[0x6e].special, &tmp);
    }
  }
  return r;
}

struct nuvec_s;
struct numtx_s {
  f32 m[16];
};
struct BTWorld_s;
struct BoltTypeKw_s {
  u8 pad0[0x20];
  f32 scale; // 0x20
};
BoltTypeKw_s *BoltType_FindByID(i32 id, BTWorld_s *world);
i32 RotDiff(u16 current, u16 target);
i32 FUN_0073c990(f64 v);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxPreScaleU(numtx_s *m, f32 s);

// GLOBAL: LEGOBATMAN 0x00969630
extern numtx_s g_unk00969630;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 g_unk009364fc;
// GLOBAL: LEGOBATMAN 0x009364c0
extern u16 g_unk009364c0;
// GLOBAL: LEGOBATMAN 0x00936474
extern u16 g_unk00936474;
// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 g_unk0093648c;
// GLOBAL: LEGOBATMAN 0x009364c4
extern u16 g_unk009364c4;
// GLOBAL: LEGOBATMAN 0x00936548
extern u16 g_unk00936548;
// GLOBAL: LEGOBATMAN 0x00961c34
extern i32 g_unk00961c34;
// GLOBAL: LEGOBATMAN 0x00961c38
extern i32 g_unk00961c38;
// GLOBAL: LEGOBATMAN 0x00961c3c
extern i32 g_unk00961c3c;
// GLOBAL: LEGOBATMAN 0x00961c40
extern i32 g_unk00961c40;
// GLOBAL: LEGOBATMAN 0x00961c44
extern i32 g_unk00961c44;

struct Unk004fecd0Obj {
  char pad0[0x246];
  u16 f246; // 0x246
  char pad248[0x114c - 0x248];
  TORPEDOPACKET *packet; // 0x114c
  char pad1150[0x159e - 0x1150];
  u16 f159e; // 0x159e
  char pad15a0[0x15b0 - 0x15a0];
  u16 f15b0; // 0x15b0
};

// FUNCTION: LEGOBATMAN 0x004fecd0
void Unk_004fecd0(Unk004fecd0Obj *obj) {
  f32 mbuf[16];
  numtx_s &matrix = *(numtx_s *)mbuf;
  i32 index;
  if (obj->packet == 0 || obj->f15b0 == g_unk009364fc) {
    return;
  }
  for (index = 0; index < obj->packet->count; index++) {
    u16 pitch = obj->f159e;
    i32 id;
    BoltTypeKw_s *bolt;
    f32 scale;
    if (obj->packet->pickup_timer < (f64)0.4f &&
        index == obj->packet->count - 1) {
      pitch = (u16)((f64)RotDiff(0, pitch) *
                    (f64)NuSinApprox((i32)(obj->packet->pickup_timer /
                                           (f64)0.4f * 16384.0)));
    }
    matrix.m[0] = g_unk00969630.m[0];
    matrix.m[1] = g_unk00969630.m[1];
    matrix.m[2] = g_unk00969630.m[2];
    matrix.m[3] = g_unk00969630.m[3];
    matrix.m[4] = g_unk00969630.m[4];
    matrix.m[5] = g_unk00969630.m[5];
    matrix.m[6] = g_unk00969630.m[6];
    matrix.m[7] = g_unk00969630.m[7];
    matrix.m[8] = g_unk00969630.m[8];
    matrix.m[9] = g_unk00969630.m[9];
    matrix.m[10] = g_unk00969630.m[10];
    matrix.m[11] = g_unk00969630.m[11];
    matrix.m[12] = g_unk00969630.m[12];
    matrix.m[13] = g_unk00969630.m[13];
    matrix.m[14] = g_unk00969630.m[14];
    matrix.m[15] = g_unk00969630.m[15];
    NuMtxPreRotateX(&matrix, 0x4000 - pitch);
    NuMtxRotateYInline(matrix.m, obj->f246);
    NuMtxTranslate(&matrix, (nuvec_s *)&obj->packet->pickup_positions[index]);
    if (obj->f15b0 == g_unk009364c0) {
      id = g_unk00961c38;
    } else if (obj->f15b0 == g_unk00936474) {
      id = g_unk00961c3c;
    } else if (obj->f15b0 == g_unk0093648c) {
      id = g_unk00961c40;
    } else if (obj->f15b0 == g_unk009364c4 || obj->f15b0 == g_unk00936548) {
      id = g_unk00961c44;
    } else {
      id = g_unk00961c34;
    }
    bolt = BoltType_FindByID(id, (BTWorld_s *)WORLD);
    scale = bolt ? bolt->scale : 1.0f;
    NuMtxPreScaleU(&matrix, scale);
    if (WORLD->lev_objs[0x68].active && obj->f15b0 == g_unk009364c0) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x68].special, &matrix);
    }
    if (WORLD->lev_objs[0x69].active && obj->f15b0 == g_unk00936474) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x69].special, &matrix);
    }
    if (WORLD->lev_objs[0x6a].active && obj->f15b0 == g_unk0093648c) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x6a].special, &matrix);
    }
    if (WORLD->lev_objs[0x6b].active &&
        (obj->f15b0 == g_unk009364c4 || obj->f15b0 == g_unk00936548)) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x6b].special, &matrix);
      if (WORLD->lev_objs[0x6f].active) {
        NuSpecialDrawAt(&WORLD->lev_objs[0x6f].special, &matrix);
      }
    } else if (WORLD->lev_objs[0x6d].active) {
      NuSpecialDrawAt(&WORLD->lev_objs[0x6d].special, &matrix);
    }
  }
}
