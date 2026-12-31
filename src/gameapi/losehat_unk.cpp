// gameapi/losehat_unk.cpp: LoseHat (Mac); file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "addpart_unk.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "timer_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Hat drop at a locator matrix; name unknown.
void Unk0065c080(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b);

extern i32 g_unk0095f5a0;
extern f32 FRAMETIME;
void KillPart(PART_s *part, i32 reason);

i32 NuAngSub(i32 a, i32 b);
void PartRandomizeSeedsUnk(PART_s *p);

void FUN_0065ba90(PART_s *p) {
  p->flags10c |= 0x80;
  PartRandomizeSeedsUnk(p);
  i32 ang = NuAngSub(0xa000, qrand() / 4);
  f32 *v = &p->velocity.x;
  NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, ang);
  f64 q = 0.25;
  p->velocity.x *= q;
  p->collision_callback = 0;
  p->velocity.z *= q;
  p->velocity.y = NuFabs(p->velocity.y);
}

struct PART_s;
void NuVecRotateZ(nuvec_s *out, nuvec_s *v, i32 a);
void FUN_0065bb10(void *);
struct PART_s;

extern PART_s *Part;

extern i32 g_unk009621cc;
extern f32 g_unk00965734[];

void SetLevelLights(void *set, f32 scale);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
float NuFmod(float a, float b);

extern ADDGAMEMSG AddGameMsg_Default;
extern GameObject_s *Player[8];
extern "C" struct TERRAIN_SET *CurTerr;
extern nuvec_s v001;
extern u32 g_unk0095e730;
extern i16 g_unk00960a60;
extern i16 ClimbDefault;
extern char *g_unk00a94800;
extern char *txt_UNKNOWN;
struct Unk62c8b0Rgb;
extern Unk62c8b0Rgb g_unk0095f694[];

struct KpObj;
i32 ObjLandReady(GameObject_s *obj);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
void LoseHat(GameObject_s *object);
void FUN_005f83b0(KpObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

// Loose hat update: a player standing under it and facing it picks it up.
void FUN_0065bb10(void *vp) {
  PART_s *p = (PART_s *)vp;
  GameObject_s *other = 0;
  i32 found = 0;
  if (p->position.y < *(i32 *)((char *)CurTerr + 0x1bac) - 5.0)
    p->flags148 &= ~1;
  if ((p->flags148 & 2) && g_unk0095f5a0 != -1) {
    for (i32 i = 0; i < 8; i++) {
      GameObject_s *obj = Player[i];
      if (obj != 0 && (obj->flags1fc & 1) && (obj->flags1fc & 0x1000) &&
          obj->b257 == 0 && (obj->flags1fc & 0x80) && obj->ground_flags != 0 &&
          ObjLandReady(obj)) {
        nuvec_s delta;
        f32 dist =
            NuVecXZDistSqr(&p->position, &obj->collision_position, &delta);
        f32 range = obj->radius + p->collision_radius + 0.2f;
        if (dist < range * range) {
          nuvec_s forward;
          NuVecRotateY(&forward, &v001, (u16)obj->movement_facing_angle);
          if (delta.x * forward.x + delta.z * forward.z > 0.0 &&
              (obj->p112c->buttons_pressed & g_unk0095e730))
            found = 1;
          if (found) {
            obj->character_context = (char)g_unk0095f5a0;
            obj->b9d8 = 0;
            obj->part = p;
            obj->context_animation = g_unk00960a60;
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
              i32 locator = obj->p54->game_character->hat_layer;
              if (locator != -1)
                FUN_005f83b0((KpObj *)obj, locator, -1, 1, 0.0f, 0, 0, 0.0f,
                             0x41);
            }
          } else {
            other = obj;
          }
        }
      }
    }
    if (other != 0 && (p->flags148 & 1)) {
      ADDGAMEMSG msg = AddGameMsg_Default;
      msg.text = g_unk00a94800 ? g_unk00a94800 : txt_UNKNOWN;
      msg.scale = 2.0f;
      msg.position = &p->position;
      msg.flags = 0x87;
      msg.b4f = 4;
      if (Player[0] != 0 && (Player[0]->flags1fc & 0x80) && Player[1] != 0 &&
          (Player[1]->flags1fc & 0x80))
        msg.b4f = (other->b24c ? 2 : 8) | 4;
      msg.red = ((u8(*)[3])g_unk0095f694)[other->b24c][0];
      msg.green = ((u8(*)[3])g_unk0095f694)[other->b24c][1];
      msg.blue = ((u8(*)[3])g_unk0095f694)[other->b24c][2];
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

// Part draw callback: lights the part, draws its special, and draws the
// level object marker rotating beside it.
i32 FUN_0065bea0(PART_s *p) {
  numtx_s m;
  f32 sign;
  i32 r = PartDraw_Flickerer(p);
  if (r != 0 && (p->flags148 & 2) != 0 && (p->b21a & 0x20) != 0) {
    p->flags148 &= ~0x200;
    if (p->source_special != 0) {
      u16 t;
      u32 idx = (u32)((char *)p - ((char *)Part)) / 0x250;
      m = p->transform;
      SetLevelLights(WORLD->rtl_set, g_unk00965734[(i32)(idx & 3)]);
      if (NuSpecialDrawAt(&p->special, &m) != 0) {
        p->flags148 |= 0x600;
        if (g_unk009621cc != -1 && WORLD->lev_objs[g_unk009621cc].active != 0) {
          sign = (idx & 1) ? 1.0f : -1.0f;
          t = (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0);
          i32 ang = (i32)((((i32)(idx & 3) << 14) - t) * sign);
          NuMtxSetRotationZ(&m, ang);
          NuMtxMulR(&m, &m, &GameCam->render_mtx);
          NuMtxTranslate(&m, &p->position);
          NuSpecialDrawAt(&WORLD->lev_objs[g_unk009621cc].special, &m);
        }
      }
      SetLevelLights(WORLD->rtl_set, 1.0f);
    }
    r = 0;
  }
  return r;
}

void Unk0065c080(void *mtx, nuvec_s *vel, GameObject_s *object, i32 b) {
  GameObject_s *o = object;
  nuvec_s dir;
  if (mtx == 0 || o == 0 || o->hat == 0)
    return;
  if (vel == 0) {
    dir.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 1.0f;
    NuVecRotateZ(&dir, &dir, qrand());
    NuVecRotateX(&dir, &dir, qrand());
    vel = &dir;
  }
  AddPartParams params = Default_ADDPART;
  params.start_radius = 0.1f;
  params.end_radius = 0.1f;
  params.gravity = -5.0f;
  params.matrix = (numtx_s *)mtx;
  params.velocity = vel;
  params.flags = 0x42d2;
  params.special = (nuhspecial_s *)o->hat->game_character->icon_special;
  params.time_step = FRAMETIME;
  params.unknown_fn_48 = (PART_ACTION)FUN_0065bb10;
  params.hostility_group = o->object_id;
  params.flicker_flags = 0x22;
  params.stop_fn = PartStop_Flickerer;
  params.draw_fn = (PART_DRAW)FUN_0065bea0;
  params.impact_fn = PartImpact_Brick;
  params.collision_fn = PartCollide_3D;
  PART_s *r = AddPart(&params);
  if (r != 0)
    r->hat = o->hat;
}

void HatTimerUpdate(GameObject_s *o) {
  if (o->character_context != g_unk0095f5a0)
    return;
  o->context_timer = o->context_timer - FRAMETIME;
  if (o->part != 0)
    o->part->time_remaining = 5.0f;
  f32 a = AnimListFrame(o->p50, o->context_animation, 0);
  f32 b = AnimListFrame(o->p50, o->context_animation, 1);
  f32 *p =
      AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation, 1, 0);
  if ((a > 1.0f && p != 0 && *p >= a) || o->context_timer <= 0.0f) {
    if (o->part != 0) {
      o->hat = o->part->hat;
      KillPart(o->part, 2);
      o->part = 0;
    }
    if (o->context_timer <= 0.0f)
      o->character_context = -1;
  }
  if (o->b9d8 == 0) {
    if (b > 1.0f && p != 0 && *p >= b)
      o->b9d8 = 1;
  }
}

void LoseHat(GameObject_s *object) {
  if (object->hat == 0)
    return;
  i32 locator = object->p54->game_character->hat_locator;
  if (locator != -1 && object->p50->points_of_interest[locator] != 0) {
    Unk0065c080(&object->locator_matrices[locator], 0, object, 1);
    object->hat = 0;
    return;
  }
  locator = object->p54->game_character->helmet_locator;
  if (locator != -1 && object->p50->points_of_interest[locator] != 0)
    Unk0065c080(&object->locator_matrices[locator], 0, object, 1);
  object->hat = 0;
}
