// gameapi/unk_00631020.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "gameapi_types.h"
#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x00965064
f32 g_unk00965064 = 0.75f;
// GLOBAL: LEGOBATMAN 0x00965068
f32 g_unk00965068 = 1.2f;
// GLOBAL: LEGOBATMAN 0x0096506c
f32 g_unk0096506c = 1.5f;
// GLOBAL: LEGOBATMAN 0x00965070
f32 g_unk00965070 = 1.25f;
// GLOBAL: LEGOBATMAN 0x00965074
f32 g_unk00965074 = 3.0f;
// GLOBAL: LEGOBATMAN 0x00965078
f32 g_unk00965078 = 8.0f;
// GLOBAL: LEGOBATMAN 0x0096507c
f32 g_unk0096507c = 6.0f;
// GLOBAL: LEGOBATMAN 0x00acd814
u32 g_unk00acd814 = 0;

// FUNCTION: LEGOBATMAN 0x00631020
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00631020(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct GCData00631be0 {
  char pad0[0x13c];
  u32 flags13c;
  char pad1[0x14c - 0x140];
  u32 flags14c;
  char pad2[0x1b6 - 0x150];
  u16 sfx;
  char pad3[0x240 - 0x1b8];
};

struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;
i32 GameAudio_GetSfxId(i32 id);

struct Unk631040Inner {
  char pad0[0x20];
  f32 f20, f24, f28, f2c;
};
struct Unk631040Mid {
  char pad0[0x24];
  Unk631040Inner *inner;
};
struct Unk631040Obj {
  char pad0[0x54];
  Unk631040Mid *mid;
  char pad58[0x19c - 0x58];
  f32 pos[3];
  char pad1a8[0x246 - 0x1a8];
  u16 rot;
};

// FUNCTION: LEGOBATMAN 0x00631040
void Unk631040(Unk631040Obj *obj, f32 *m, nuvec_s *out) {
  f32 local[12];
  i32 i;
  if (m == 0)
    m = local;
  m[0] = -obj->mid->inner->f20;
  m[1] = 0.0f;
  m[2] = obj->mid->inner->f24;
  m[3] = obj->mid->inner->f20;
  m[4] = 0.0f;
  m[5] = obj->mid->inner->f24;
  m[6] = obj->mid->inner->f28;
  m[7] = 0.0f;
  m[8] = obj->mid->inner->f2c;
  m[9] = -obj->mid->inner->f28;
  m[10] = 0.0f;
  m[11] = obj->mid->inner->f2c;
  if (out != 0) {
    for (i = 0; i < 4; i++) {
      NuVecRotateY(&out[i], &((nuvec_s *)m)[i], obj->rot);
      NuVecAdd(&out[i], &out[i], (nuvec_s *)obj->pos);
    }
  }
}

struct nupad_s;
struct ANIMPACKET_s;

struct Unk631120Cls {
  char pad0[0x14c];
  u32 flags14c; // 8 = rides, 0x2000/0x4000 = vehicle kinds
};
struct Unk631120Mid {
  char pad0[0x24];
  Unk631120Cls *cls;
};
struct Unk631120Anim {
  char pad0[4];
  u8 flags4; // 2 = looping/none
};
struct Unk631120Anims {
  char pad0[8];
  Unk631120Anim **anims; // 0x08
  i32 *loaded;           // 0x0c
};
struct Unk631120C {
  char pad0[0xe4];
  i32 fe4;
};
struct Unk631120B {
  char pad0[4];
  Unk631120C *c; // 0x04
  char pad8[0x6c - 8];
  f32 f6c;
};
struct Unk631120A {
  char pad0[4];
  Unk631120B *b; // 0x04
};
struct Unk631120Ctl {
  nupad_s *pad; // 0x00
  char pad4[4];
  u32 f8;
};
struct Unk631120Obj {
  char pad0[8];
  u8 packet[1]; // 0x08
  char pad9[0x50 - 9];
  Unk631120Anims *anims; // 0x50
  Unk631120Mid *mid;     // 0x54
  char pad58[0x6c - 0x58];
  f32 f6c; // 0x6c
  char pad70[0x80 - 0x70];
  nuvec_s pos; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 f1fc; // 0x1fc, 0x80 = player controlled
  char pad200[0x24c - 0x200];
  u8 b24c; // 0x24c
  u8 b24d; // 0x24d
  char pad24e[0x251 - 0x24e];
  i8 b251; // 0x251, climb type index
  char pad252[0x988 - 0x252];
  f32 f988; // 0x988
  f32 f98c; // 0x98c
  char pad990[4];
  f32 f994; // 0x994
  f32 f998; // 0x998
  char pad99c[0x9d0 - 0x99c];
  i16 anim; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  i8 kind; // 0x9db
  char pad9dc[0x9e4 - 0x9dc];
  u32 f9e4; // 0x9e4, 0x40 = entered, 0x200 = rumble hold
  char pad9e8[0x112c - 0x9e8];
  Unk631120Ctl *ctl; // 0x112c
  char pad1130[0x1228 - 0x1130];
  f32 f1228; // 0x1228
  char pad122c[0x1310 - 0x122c];
  u32 f1310;
  char pad1314[0x157c - 0x1314];
  Unk631120A *a; // 0x157c
  char pad1580[0x15b0 - 0x1580];
  i16 f15b0; // 0x15b0
};

struct Unk631120ClimbType {
  u32 flags;
  char pad[24];
};
struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x00960588
extern i32 g_unk00960588;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00961ac0
extern i16 g_unk00961ac0;
// GLOBAL: LEGOBATMAN 0x009618ac
extern i16 g_unk009618ac;
// GLOBAL: LEGOBATMAN 0x00960de0
extern i32 g_unk00960de0;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x00936444
extern u16 g_unk00936444;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

struct GameObject_s;
i32 ObjLandReady(GameObject_s *obj);
void Hint_SetComplete(i32 id);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 mode);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);

#define UNK631120_CLIMB_200(o)                                                 \
  ((o)->b251 >= 0 && (o)->b251 < 0x20 &&                                       \
   (((Unk631120ClimbType *)ClimbTypes)[(o)->b251].flags & 0x200))

// FUNCTION: LEGOBATMAN 0x00631120
void FUN_00631120(Unk631120Obj *obj) {
  if (g_unk00960588 == -1)
    return;
  u32 cls = obj->mid->cls->flags14c;
  i32 sel = (cls & 0x2000) && g_unk00960574 != -1 && obj->kind == g_unk00960574;
  i32 held = (cls & 0x4000) && ObjLandReady((GameObject_s *)obj);
  if (obj->kind == g_unk00960588) {
    if (obj->anims->loaded[obj->anim] != 0 &&
        AnimPlaying((ANIMPACKET_s *)obj->packet, obj->anim, 1, 0) == 0)
      return;
    if (!(obj->f9e4 & 0x200) && UNK631120_CLIMB_200(obj)) {
      NewRumble(obj->ctl->pad, 0.3f, 0);
      obj->f988 = g_unk0096506c;
      obj->f9e4 |= 0x200;
    }
    if ((obj->f9e4 & 0x200) && !(obj->f9e4 & 0x40) &&
        !UNK631120_CLIMB_200(obj)) {
      if (obj->mid->cls->flags14c & 8) {
        if (obj->b24c != 0xff && g_unk00aca588 != 0) {
          obj->f6c = g_unk00965078;
          GameAudio_PlaySfx(0xa1, &obj->pos, 0, 0);
        } else {
          obj->f6c = g_unk00965074;
        }
        if (obj->a != 0 && obj->a->b != 0) {
          if (obj->f15b0 == (i16)g_unk00936444)
            obj->a->b->c->fe4 = 0;
          obj->a->b->f6c = g_unk0096507c;
        }
        NewRumble(obj->ctl->pad, 0.4f, 0);
      }
      obj->f9e4 |= 0x40;
    }
    f32 t = obj->f994 + FRAMETIME;
    obj->f994 = t;
    if (obj->f9e4 & 0x40) {
      obj->f98c += FRAMETIME;
      if (obj->b24d & 2) {
        if (!UNK631120_CLIMB_200(obj))
          obj->kind = -1;
      }
      return;
    }
    if (!(obj->f9e4 & 0x200) && obj->f998 <= t) {
      obj->kind = -1;
      NewBuzzFrames(obj->ctl->pad, 2, 0);
      return;
    }
    f32 rate = obj->f988 == g_unk0096506c ? 6.0f : 4.0f;
    if (ParticlesPerSecond(rate, FRAMETIME) > 0)
      NewBuzzFrames(obj->ctl->pad, 1, 0);
    return;
  }
  if (!(obj->mid->cls->flags14c & 8)) {
    if (sel == 0)
      return;
  } else if (sel == 0 && held == 0) {
    if (obj->b24d == held)
      return;
    if (ObjLandReady((GameObject_s *)obj) == 0)
      return;
  }
  if (obj->f1fc & 0x80)
    obj->f1310 |= 0x4000000;
  if (UNK631120_CLIMB_200(obj)) {
    sel = 2;
  } else {
    if (!(obj->ctl->f8 & g_unk00acd814) || sel != 0 || g_unk00aca588 != sel)
      return;
    sel = 1;
  }
  obj->kind = (i8)g_unk00960588;
  if (g_unk00961ac0 != -1 && obj->anims->loaded[g_unk00961ac0] != 0)
    obj->anim = g_unk00961ac0;
  else
    obj->anim = g_unk009618ac;
  if (obj->anims->loaded[obj->anim] != 0 &&
      !(obj->anims->anims[obj->anim]->flags4 & 2))
    obj->f998 = AnimDuration(obj->f15b0, obj->anim, 0.0f, 0.0f, 1);
  else
    obj->f998 = g_unk00965064;
  obj->f9e4 &= ~0x40u;
  obj->f994 = obj->f98c = 0.0f;
  obj->f1228 = 1.0f;
  GameAudio_PlaySfx(0xa1, &obj->pos, 0, 0);
  NewRumble(obj->ctl->pad, 0.4f, 0);
  if (sel == 2) {
    if (g_unk00aca588 != 0) {
      obj->f988 = g_unk00965070;
      obj->f9e4 |= 0x200;
    } else {
      obj->f988 = g_unk0096506c;
      obj->f9e4 |= 0x200;
    }
  } else {
    obj->f988 = g_unk00965068;
    obj->f9e4 &= ~0x200u;
  }
  if ((obj->f1fc & 0x80) && g_unk00960de0 != -1)
    Hint_SetComplete(g_unk00960de0);
}

struct Area00631610 {
  char pad0[0x7c];
  u32 flags;
};
struct WORLDINFO_s {
  char pad0[0x12c];
  void *f12c;
  Area00631610 *area; // 0x130
};
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

struct Unk00631610Obj {
  char pad0[0x16];
  u8 b16;
};

// FUNCTION: LEGOBATMAN 0x00631610
i32 FUN_00631610(Unk00631610Obj *obj) {
  if (WORLD->area != NULL && (WORLD->area->flags & 0x40))
    return 0;
  if (obj->b16 != 0)
    return 0;
  for (i32 i = 0; i < 8; i++) {
    if (((Unk631120Obj *)Player[i]) != 0 &&
        (((Unk631120Obj *)Player[i])->f1310 & 0x4000000))
      return 1;
  }
  return 0;
}

struct Unk631670Rec {
  char pad0[0xbc];
  f32 fbc;
  char pad0c0[0x13c - 0xc0];
  u32 f13c;
  char pad140[0x14c - 0x140];
  u32 f14c;
};
struct Unk631670Mid {
  char pad0[0x24];
  Unk631670Rec *inner;
};
struct Unk631670Tab {
  char pad0[0xc];
  i32 *slots;
};
struct Unk631670Obj {
  char pad0[0x50];
  Unk631670Tab *tab;
  Unk631670Mid *mid;
  u16 f58;
  u16 f5a;
  nuvec_s position;
  f32 f68;
  char pad6c[0x70 - 0x6c];
  f32 f70;
  char pad74[0x80 - 0x74];
  nuvec_s pos;
  char pad8c[0x1dc - 0x8c];
  f32 radius;
  char pad1e0[0x1fc - 0x1e0];
  u32 flags1fc;
  char pad200[0x246 - 0x200];
  u16 f246;
  char pad248[0x24c - 0x248];
  i8 b24c;
  u8 b24d;
  char pad24e[0x254 - 0x24e];
  u8 b254;
  char pad255[0x257 - 0x255];
  u8 dead;
  char pad258[0x98c - 0x258];
  f32 f98c;
  char pad990[0x998 - 0x990];
  f32 f998;
  char pad99c[0x9a8 - 0x99c];
  Unk631670Obj *f9a8;
  char pad9ac[0x9d0 - 0x9ac];
  i16 f9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da;
  i8 b9db;
  char pad9dc[0x112c - 0x9dc];
  nupad_s **pads;
  char pad1130[0x11e4 - 0x1130];
  f32 f11e4;
  char pad11e8[0x131c - 0x11e8];
  u8 b131c;
  char pad131d[0x140c - 0x131d];
  u32 f140c;
  char pad1410[0x1464 - 0x1410];
  f32 f1464;
  char pad1468[4];
  f32 f146c;
  char pad1470[0x1640 - 0x1470];
  i16 anim;
  char pad1642[0x1648 - 0x1642];
};

extern i32 g_unk009604ac;
extern i32 g_unk00960488;
extern i32 g_unk00960590;
extern i32 g_unk009604f8;
extern i16 g_unk00961ad0;
extern i16 g_unk009618d0;
struct GameObject_s;
void Player_ClearContext(GameObject_s *o, i32 mode);
void Player_ResetContexts(GameObject_s *o);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 mode);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);
void PlayHurtSfx(GameObject_s *o);
void FUN_0043eab0(struct Unk43eab0Obj *o, int a, f32 f);
struct GameObject_s;
struct nuvec_s;
i32 KillPlayer(GameObject_s *o, i32 a, i32 b, nuvec_s *c);
i32 qrand(void);

// FUNCTION: LEGOBATMAN 0x00631670
i32 FUN_00631670(Unk631670Obj *a, Unk631670Obj *b) {
  Unk631670Rec *rec;
  Unk631670Mid *mid;
  u32 fl = a->flags1fc;
  if ((fl & 0x80) && (b->flags1fc & 0x80) == 0 &&
      (g_unk009604ac == -1 || a->b9db != g_unk009604ac || a->f9a8 != b) &&
      (b->f140c & 0x80000000) == 0 &&
      (g_unk00960488 == -1 || b->b9db != g_unk00960488) &&
      (g_unk00960590 == -1 || b->b9db != g_unk00960590) &&
      (g_unk009604f8 == -1 || b->b9db != g_unk009604f8)) {
    Unk631670Mid *mid = b->mid;
    rec = mid->inner;
    if ((rec->f13c & 0x40) == 0 && (rec->fbc == 0.0f || b->b131c != 1) &&
        (fl & 4) == 0 && b->b24d != 0) {
      if (b->mid->inner->f14c & 0x10) {
        NewBuzzFrames(*a->pads, 1, 0);
        if (b->b254 != 0) {
          FUN_0043eab0((struct Unk43eab0Obj *)b, 1, 0.0f);
        }
        KillPlayer((GameObject_s *)b, 2, 1, 0);
      } else {
        if ((g_unk00961ad0 != -1 && b->tab->slots[g_unk00961ad0] != 0) ||
            (g_unk009618d0 != -1 && b->tab->slots[g_unk009618d0] != 0)) {
          nuvec_s d;
          u16 ang;
          Player_ClearContext((GameObject_s *)b, 0);
          Player_ResetContexts((GameObject_s *)b);
          b->b9db = (i8)g_unk00960590;
          if (g_unk00961ad0 == -1 || b->tab->slots[g_unk00961ad0] == 0) {
            b->f9d0 = g_unk009618d0;
          } else {
            b->f9d0 = g_unk00961ad0;
          }
          b->f68 = b->f68 * 0.5;
          b->f70 = 0.5 * b->f70;
          b->f98c = 0.0f;
          b->f998 = (f32)qrand() * 1.5259021893143654e-05 + 1.0;
          if (b->b24c == -1) {
            b->f998 = (f32)qrand() * 1.5259021893143654e-05 + b->f998;
          }
          NuVecSub(&d, &b->pos, &a->pos);
          ang = NuAtan2D(d.x, d.z);
          if (b->f1464 * d.x + b->f146c * d.z < 0.0) {
            ang += 0x8000;
            b->b9d9 = 1;
          } else {
            b->b9d9 = 0;
          }
          i32 yaw = (u16)ang;
          if (g_unk00961ad0 == -1 || b->f9d0 != g_unk00961ad0) {
            b->f246 = yaw;
            b->f58 = yaw;
            b->f5a = yaw;
          }
          b->f11e4 = 0.0f;
          NewBuzzFrames(*a->pads, 1, 0);
          PlayHurtSfx((GameObject_s *)b);
          NewBuzz(*b->pads, 0.1f, 0);
          return 1;
        }
      }
    }
  }
  return 0;
}

typedef struct CHARCONTEXTINFO_s CHARCONTEXTINFO;
extern CHARCONTEXTINFO *CInfo;
// GLOBAL: LEGOBATMAN 0x009ca8cc
extern void *g_unk009ca8cc;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
struct GameObject_s;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 a,
              i32 b, i32 c);
void FUN_005cf760(char *obj, i32 type, i32 sfx);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);

// FUNCTION: LEGOBATMAN 0x00631960
void FUN_00631960(GameObject_s *object_) {
  Unk631670Obj *object = (Unk631670Obj *)object_;
  Unk631670Obj *nearest = NULL;
  if (object->b9db != g_unk00960590) {
    return;
  }
  f32 nearest_distance = 1000000000.0f;
  Unk631670Obj *candidate = (Unk631670Obj *)Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, candidate++) {
    if ((candidate->flags1fc & 1) == 0 || (candidate->flags1fc & 0x1000) == 0 ||
        candidate->dead != 0 || (candidate->mid->inner->f13c & 0x1000) == 0 ||
        (CInfo[candidate->b9db].flags & 0x8000) != 0) {
      continue;
    }
    f32 radius = object->radius + candidate->radius + (f64)0.1f;
    f32 distance = NuVecDistSqr(&object->pos, &candidate->pos, NULL);
    if (distance < radius * radius && (object->flags1fc & 0x80) == 0) {
      object->f98c = 0.0f;
      return;
    }
    if (distance < nearest_distance && candidate != object) {
      nearest_distance = distance;
      nearest = candidate;
    }
  }
  object->f98c += FRAMETIME;
  if (object->f98c >= object->f998) {
    if (WORLD->f12c == g_unk009ca8cc && nearest != NULL &&
        (object->flags1fc & 0x80) == 0) {
      ObjHitObj((GameObject_s *)nearest, (GameObject_s *)object, 10, 1, 0, 1);
    } else {
      object->b9db = -1;
      if (object->tab->slots[object->anim] != 0) {
        FUN_005cf760((char *)object, 0, -1);
        if (nearest != NULL && (object->flags1fc & 0x80) != 0) {
          nuvec_s direction;
          NuVecSub(&direction, &object->position, &nearest->position);
          direction.y = 0.0f;
          NuVecNorm(&direction, &direction);
          NuVecScale(&direction, &direction, 12.0f);
          NuVecAdd((nuvec_s *)&object->f68, (nuvec_s *)&object->f68,
                   &direction);
        }
      }
    }
  } else {
    NewRumble(*object->pads, (f32)(qrand() * (f64)(1.0f / 65535.0f) * 0.4f), 0);
  }
}

// FUNCTION: LEGOBATMAN 0x00631be0
i32 GCData_GetSfxId(i32 index) {
  if ((i16)((GCData00631be0 *)GCDataList)[index].sfx != -1) {
    return (i16)((GCData00631be0 *)GCDataList)[index].sfx;
  }
  if ((((GCData00631be0 *)GCDataList)[index].flags13c & 0x100000) &&
      !(((GCData00631be0 *)GCDataList)[index].flags14c & 0x100)) {
    return GameAudio_GetSfxId(0x6e);
  }
  return 0;
}

extern i32 g_unk009605ac;
extern i32 g_unk00960574;
struct Unk631c30Obj {
  char pad0[0x9d9];
  u8 b9d9;
  char pad9da;
  signed char b9db;
};

// FUNCTION: LEGOBATMAN 0x00631c30
i32 FUN_00631c30(Unk631c30Obj *o) {
  if (o->b9db != -1) {
    if (o->b9db == g_unk009605ac) {
      return 1;
    }
    if (o->b9db == g_unk00960574 && o->b9d9 == 2) {
      return 1;
    }
  }
  return 0;
}

struct Anim631c70 {
  u8 n;
  char pad1[0x13];
  i32 a[5];
  i32 b[16];
};
struct Obj631c70 {
  char pad0[0x58];
  u16 f58;
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
  char pad248[0x114c - 0x248];
  Anim631c70 *anim;
  char pad1150[0x1254 - 0x1150];
  f32 f1254;
  char pad1258[0x1304 - 0x1258];
  u16 f1304;
  u16 f1306;
  u16 f1308;
  char pad130a[6];
  u32 flags;
};
// FUNCTION: LEGOBATMAN 0x00631c70
void FUN_00631c70(Obj631c70 *obj) {
  obj->flags &= ~8u;
  obj->f58 = obj->f5a = obj->f246 = obj->f58 + 0x8000;
  if (obj->anim) {
    for (i32 i = 0; i < obj->anim->n; i++) {
      obj->anim->a[i] += 0x8000;
      i32 *q = &obj->anim->a[i];
      obj->anim->b[i] = 0x8000 - obj->anim->b[i];
    }
  }
  obj->flags &= ~0x10u;
  obj->f1254 = 1.0f;
  obj->f1306 = 0;
  obj->f1304 = 0;
  obj->f1308 = 0;
}

// FUNCTION: LEGOBATMAN 0x00631d20
void Unk_00631d20(void) {}
