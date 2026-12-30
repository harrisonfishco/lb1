// gameapi/losehat_unk.cpp: LoseHat (Mac); file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gamepads_unk.h"
#include "timer_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0065b9e0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0065ba00
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0065baa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Hat drop at a locator matrix; name unknown.
void Unk0065c0b0(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b);

struct HatPartView {
  char pad0[0x100];
  f32 f100;
  char pad104[0x240 - 0x104];
  u32 f240;
};
struct HatObjView {
  char pad0[8];
  char packet[0x50 - 8];
  void *model;
  char pad54[0x98c - 0x54];
  f32 timer;
  char pad990[0x9bc - 0x990];
  HatPartView *part;
  char pad9c0[0x9d0 - 0x9c0];
  short anim;
  char pad9d2[0x9d8 - 0x9d2];
  unsigned char flag;
  char pad9d9[2];
  signed char slot;
  char pad9dc[0x1574 - 0x9dc];
  u32 f1574;
};
extern i32 g_unk009605a0;
extern f32 FRAMETIME;
void KillPart(PART_s *part, i32 reason);

i32 NuAngSub(i32 a, i32 b);
void PartRandomizeSeedsUnk(char *p);

// FUNCTION: LEGOBATMAN 0x0065bac0
void FUN_0065bac0(char *p) {
  *(u32 *)(p + 0x10c) |= 0x80;
  PartRandomizeSeedsUnk(p);
  i32 ang = NuAngSub(0xa000, qrand() / 4);
  f32 *v = (f32 *)(p + 0x80);
  NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
  f64 q = 0.25;
  ((f32 *)(p + 0x80))[0] *= q;
  *(u32 *)(p + 0x1c0) = 0;
  *(f32 *)(p + 0x88) *= q;
  *(f32 *)(p + 0x84) = NuFabs(*(f32 *)(p + 0x84));
}

struct HatAddPart {
  void *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc_0;
  u32 padc_1;
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  char *special;
  u32 pad28;
  u32 flags;
  u32 pad30_0;
  u32 pad30_1;
  u32 pad30_2;
  void (*f3c)(void *);
  void (*f40)(void *);
  u32 pad44;
  void (*f48)(void *);
  u32 pad4c;
  void (*f50)(void *);
  u32 pad54;
  void (*f58)(void *);
  u32 pad5c_0;
  u32 pad5c_1;
  u32 pad5c_2;
  u32 pad5c_3;
  u32 pad5c_4;
  u32 pad5c_5;
  u32 pad5c_6;
  u32 pad5c_7;
  u32 pad5c_8;
  u32 pad5c_9;
  u32 pad5c_10;
  u32 pad5c_11;
  u32 pad5c_12;
  u32 pad5c_13;
  u32 pad5c_14;
  u32 pad5c_15;
  f32 time_step;
  u32 owner_byte;
  u32 pada4_0;
  u32 pada4_1;
  u32 pada4_2;
  u32 pada4_3;
  u32 pada4_4;
  u32 pada4_5;
  u32 pada4_6;
  u32 pada4_7;
  u32 pada4_8;
  u32 pada4_9;
  u32 pada4_10;
  u32 pada4_11;
  u8 fd4;
  u8 padd5a;
  u8 padd5b;
  u8 padd5c;
};
struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *p);
void NuVecRotateZ(nuvec_s *out, nuvec_s *v, i32 a);
void FUN_0065bb40(void *);
void PartStop_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
struct PART_s;
void PartCollide_3D(PART_s *part);

struct HatPartDraw {
  u8 pad0[0x30];
  nuvec_s pos; // 0x30
  u8 pad3c[0x148 - 0x3c];
  u32 flags;    // 0x148
  u32 hasLight; // 0x14c
  u8 special[0x21a - 0x150];
  u8 f21a;
};

// GLOBAL: LEGOBATMAN 0x00a361b0
extern PART_s *Part;

// GLOBAL: LEGOBATMAN 0x009631cc
extern i32 g_unk009631cc;
// GLOBAL: LEGOBATMAN 0x00966734
extern f32 g_unk00966734[];

i32 PartDraw_Flickerer(PART_s *part);
void SetLevelLights(void *set, f32 scale);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
float NuFmod(float a, float b);

struct HatPartHit {
  u8 pad0[0x30];
  nuvec_s pos; // 0x30
  u8 pad3c[0xe4 - 0x3c];
  f32 radius; // 0xe4
  u8 pade8[0x148 - 0xe8];
  u32 flags; // 0x148
};

// GLOBAL: LEGOBATMAN 0x00960c98
extern ADDGAMEMSG AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x009f78f4
extern "C" struct TERRAIN_SET *CurTerr;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
// GLOBAL: LEGOBATMAN 0x00961a60
extern i16 g_unk00961a60;
// GLOBAL: LEGOBATMAN 0x009618a4
extern i16 ClimbDefault;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;
struct Unk62c8e0Rgb;
// GLOBAL: LEGOBATMAN 0x00960694
extern Unk62c8e0Rgb g_unk00960694[];

struct KpObj;
i32 ObjLandReady(GameObject_s *obj);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
void LoseHat(GameObject_s *object);
void FUN_005f83e0(KpObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

// FUNCTION: LEGOBATMAN 0x0065bb40
// Loose hat update: a player standing under it and facing it picks it up.
void FUN_0065bb40(void *vp) {
  HatPartHit *p = (HatPartHit *)vp;
  GameObject_s *other = 0;
  i32 found = 0;
  if (p->pos.y < *(i32 *)((char *)CurTerr + 0x1bac) - 5.0)
    p->flags &= ~1;
  if ((p->flags & 2) && g_unk009605a0 != -1) {
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != 0 && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000) &&
          obj->b257 == 0 && (obj->flags1fc & 0x80) && obj->ground_flags != 0 &&
          ObjLandReady((GameObject_s *)obj)) {
        nuvec_s delta;
        f32 dist = NuVecXZDistSqr(&p->pos, &obj->collision_position, &delta);
        f32 range = obj->radius + p->radius + 0.2f;
        if (dist < range * range) {
          nuvec_s forward;
          NuVecRotateY(&forward, &v001, (u16)obj->movement_facing_angle);
          if (delta.x * forward.x + delta.z * forward.z > 0.0 &&
              (obj->p112c->buttons_pressed & g_unk0095f730))
            found = 1;
          if (found) {
            obj->character_context = (char)g_unk009605a0;
            obj->b9d8 = 0;
            obj->techno = (TECHNO_s *)p;
            obj->context_animation = g_unk00961a60;
            f32 t = AnimDuration(obj->character_id, obj->context_animation,
                                 0.0f, 0.0f, 1);
            obj->context_timer = t;
            if (t <= 0.0f) {
              obj->context_timer = 0.5f;
              obj->context_animation = ClimbDefault;
            }
            if (obj->hat != 0) {
              LoseHat(obj);
            } else {
              i32 locator = ((i8 *)obj->p54->game_character)[0x229];
              if (locator != -1)
                FUN_005f83e0((KpObj *)obj, locator, -1, 1, 0.0f, 0, 0, 0.0f,
                             0x41);
            }
          } else {
            other = obj;
          }
        }
      }
    }
    if (other != 0 && (p->flags & 1)) {
      ADDGAMEMSG msg = AddGameMsg_Default;
      msg.text = g_unk00a95800 ? g_unk00a95800 : txt_UNKNOWN;
      msg.scale = 2.0f;
      msg.position = &p->pos;
      msg.flags = 0x87;
      msg.b4f = 4;
      if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 &&
          (Player[1]->flags1fc & 0x80))
        msg.b4f = (other->b24c ? 2 : 8) | 4;
      msg.red = ((u8(*)[3])g_unk00960694)[other->b24c][0];
      msg.green = ((u8(*)[3])g_unk00960694)[other->b24c][1];
      msg.blue = ((u8(*)[3])g_unk00960694)[other->b24c][2];
      msg.alpha =
          (u8)(i32)(NuSinApprox(
                        (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                          0.5f) *
                                   2.0f * 65536.0)) *
                        48.0 +
                    80.0);
      AddGameMsg(&msg);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0065bed0
// Part draw callback: lights the part, draws its special, and draws the
// level object marker rotating beside it.
i32 FUN_0065bed0(HatPartDraw *p) {
  numtx_s m;
  f32 sign;
  i32 r = PartDraw_Flickerer((PART_s *)p);
  if (r != 0 && (p->flags & 2) != 0 && (p->f21a & 0x20) != 0) {
    p->flags &= ~0x200;
    if (p->hasLight != 0) {
      u16 t;
      u32 idx = (u32)((char *)p - ((char *)Part)) / 0x250;
      m = *(numtx_s *)p;
      SetLevelLights(WORLD->rtl_set, g_unk00966734[(i32)(idx & 3)]);
      if (NuSpecialDrawAt((nuhspecial_s *)p->special, &m) != 0) {
        p->flags |= 0x600;
        if (g_unk009631cc != -1 && WORLD->lev_objs[g_unk009631cc].active != 0) {
          sign = (idx & 1) ? 1.0f : -1.0f;
          t = (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0);
          i32 ang = (i32)((((i32)(idx & 3) << 14) - t) * sign);
          NuMtxSetRotationZ(&m, ang);
          NuMtxMulR(&m, &m, (numtx_s *)((u8 *)GameCam + 0xb8));
          NuMtxTranslate(&m, &p->pos);
          NuSpecialDrawAt(&WORLD->lev_objs[g_unk009631cc].special, &m);
        }
      }
      SetLevelLights(WORLD->rtl_set, 1.0f);
    }
    r = 0;
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x0065c0b0
void Unk0065c0b0(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b) {
  HatObjView *o = (HatObjView *)object;
  nuvec_s dir;
  if (mtx == 0 || o == 0 || o->f1574 == 0)
    return;
  if (vel == 0) {
    dir.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 1.0f;
    NuVecRotateZ(&dir, &dir, qrand());
    NuVecRotateX(&dir, &dir, qrand());
    vel = &dir;
  }
  HatAddPart params = (*(HatAddPart *)&Default_ADDPART);
  params.f14 = 0.1f;
  params.f18 = 0.1f;
  params.gravity = -5.0f;
  params.matrix = mtx;
  params.velocity = vel;
  params.flags = 0x42d2;
  params.special = *(char **)(o->f1574 + 0x24) + 0x14;
  params.time_step = FRAMETIME;
  params.f48 = (void (*)(void *))FUN_0065bb40;
  params.owner_byte = *(u8 *)((char *)o + 0x259);
  params.fd4 = 0x22;
  params.f50 = ((void (*)(void *))PartStop_Flickerer);
  params.f58 = (void (*)(void *))FUN_0065bed0;
  params.f3c = ((void (*)(void *))PartImpact_Brick);
  params.f40 = (void (*)(void *))PartCollide_3D;
  char *r = (char *)AddPart((AddPartParams *)&params);
  if (r != 0)
    *(u32 *)(r + 0x240) = o->f1574;
}

// FUNCTION: LEGOBATMAN 0x0065c1e0
void HatTimerUpdate(GameObject_s *o_) {
  HatObjView *o = (HatObjView *)o_;
  if (o->slot != g_unk009605a0)
    return;
  o->timer = o->timer - FRAMETIME;
  if (o->part != 0)
    o->part->f100 = 5.0f;
  f32 a = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 0);
  f32 b = AnimListFrame((CHARACTERMODEL_s *)o->model, o->anim, 1);
  f32 *p = AnimPlaying((ANIMPACKET_s *)o->packet, o->anim, 1, 0);
  if ((a > 1.0f && p != 0 && *p >= a) || o->timer <= 0.0f) {
    if (o->part != 0) {
      o->f1574 = o->part->f240;
      KillPart((PART_s *)o->part, 2);
      o->part = 0;
    }
    if (o->timer <= 0.0f)
      o->slot = -1;
  }
  if (o->flag == 0) {
    if (b > 1.0f && p != 0 && *p >= b)
      o->flag = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0065c320
void LoseHat(GameObject_s *object) {
  if (object->hat == 0)
    return;
  i32 locator = object->p54->game_character->hat_locator;
  if (locator != -1 && object->p50->points_of_interest[locator] != 0) {
    Unk0065c0b0(&object->locator_matrices[locator], 0, object, 1);
    object->hat = 0;
    return;
  }
  locator = object->p54->game_character->helmet_locator;
  if (locator != -1 && object->p50->points_of_interest[locator] != 0)
    Unk0065c0b0(&object->locator_matrices[locator], 0, object, 1);
  object->hat = 0;
}
