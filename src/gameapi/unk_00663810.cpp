// gameapi/unk_00663810.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "ai/aisys_unk.h"
#include "emptystring_unk.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "rideobject_unk.h"
#include "timer_unk.h"
#include <string.h>

f32 g_unk00966c44 = 0.4f;
f32 g_unk00966c48 = 0.7f;
RIDEOBJECT_s lbl_00ad1198[4] = {0};
f32 g_unk00ad1278[2] = {0};
i32 g_unk00ad1280 = 0;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void FUN_006638e0(void) { memset(lbl_00ad1198, 0, 0xe0); }

struct nuhspecial_s;
i32 ActionFromName(const char *name);
int NuStrCmp(const char *a, const char *b);
char *NuSpecialGetName(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);

void Unk_00663900(GIZOBSTACLE_s *obstacle, GIZOBSTACLE_s *controlled,
                  const char *name, const char *ride_action,
                  const char *get_on_action, const char *get_off_action,
                  nuvec_s *offset, u16 rotation, f32 range,
                  u8 get_off_when_done) {
  for (i32 i = 0; i < 4; i++) {
    if (lbl_00ad1198[i].obstacle == 0) {
      lbl_00ad1198[i].obstacle = obstacle;
      if (controlled != 0) {
        lbl_00ad1198[i].controlled = controlled;
        for (i32 j = 0; j < lbl_00ad1198[i].controlled->parts->object_count;
             j++)
          lbl_00ad1198[i].controlled->parts->objects[j].serialized_flags |= 8;
      }
      lbl_00ad1198[i].active = 1;
      lbl_00ad1198[i].for_players = 0;
      lbl_00ad1198[i].get_off_when_done = get_off_when_done;
      lbl_00ad1198[i].ride_action = ActionFromName(ride_action);
      lbl_00ad1198[i].get_on_action = ActionFromName(get_on_action);
      lbl_00ad1198[i].get_off_action = ActionFromName(get_off_action);
      lbl_00ad1198[i].rotation = rotation;
      lbl_00ad1198[i].offset = *offset;
      lbl_00ad1198[i].radius_sqr = range * range;
      GAMEANIMSET *parts = lbl_00ad1198[i].obstacle->parts;
      if (NuStrCmp(name, "") != 0) {
        for (i32 j = 0; j < parts->object_count; j++) {
          if (NuSpecialExistsFn(&parts->objects[j].special) &&
              NuStrCmp(NuSpecialGetName(&parts->objects[j].special), name) ==
                  0) {
            lbl_00ad1198[i].special = &parts->objects[j].special;
            break;
          }
        }
      }
      if (lbl_00ad1198[i].special == 0)
        lbl_00ad1198[i].special = &parts->objects->special;
      return;
    }
  }
}

extern ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a94800;
int NuStrCpy(char *dst, const char *src);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

void FUN_00663aa0(GameObject_s *obj, f32 scale, f32 intensity) {
  nuvec_s v;
  f32 s;
  u16 a;
  ADDGAMEMSG msg;
  char buf[128];
  v = obj->position;
  u8 b = obj->object_id;
  v.y = obj->bottom1524 * obj->scale + obj->position.y +
        (obj->collision_max.y - obj->collision_min.y);
  s = obj->radius * 0.05f;
  b &= 7;
  a = (u16)(b << 13);
  v.x = NuSinApprox(
            (u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.5f) / 1.5 * 65536.0) +
            a) *
            s +
        v.x;
  v.y = s * 0.75 *
            NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.174f) /
                                   1.174f * 65536.0) +
                        a) +
        v.y;
  v.z = NuSinApprox((u16)(i32)(NuFmod(GameTimer.time_elapsed, 1.259f) / 1.259f *
                               65536.0) +
                    a) *
            s +
        v.z;
  NuStrCpy(buf, g_unk00a94800);
  msg = AddGameMsg_Default;
  msg.scale = scale;
  msg.text = buf;
  msg.position = &v;
  msg.alpha =
      (u8)(i32)((NuSinApprox(
                     (u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                       0.5f) *
                                2.0 * 65536.0)) *
                     24.0 +
                 104.0) *
                intensity);
  msg.flags = 0x1083;
  msg.b4f = 4;
  AddGameMsg(&msg);
}

void FUN_00663d40(void *key) {
  for (i32 i = 0; i < 4; i++) {
    if (lbl_00ad1198[i].obstacle == key) {
      if (lbl_00ad1198[i].rider != 0) {
        lbl_00ad1198[i].rider->character_context = 0xff;
      }
      lbl_00ad1198[i].fc = 0.0f;
      lbl_00ad1198[i].rider = 0;
      lbl_00ad1198[i].obstacle = 0;
      lbl_00ad1198[i].active = 0;
    }
  }
}

RIDEOBJECT_s *FUN_00663d80(void *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (lbl_00ad1198[i].obstacle == key) {
        return &lbl_00ad1198[i];
      }
    }
  }
  return 0;
}

struct GameObject_s;
RIDEOBJECT_s *RideObject_FindByObj(GameObject_s *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (lbl_00ad1198[i].rider == key) {
        return &lbl_00ad1198[i];
      }
    }
  }
  return 0;
}

// The platform of a part of an obstacle.

RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj, i32 for_player) {
  i32 i;
  for (i = 0; i < 4; i++) {
    if (lbl_00ad1198[i].obstacle && lbl_00ad1198[i].active == 1 &&
        lbl_00ad1198[i].rider == 0) {
      GAMEANIMOBJ *n = lbl_00ad1198[i].obstacle->parts->objects;
      if (n) {
        u16 id = obj->supporting_platform_id;
        do {
          if ((i16)id != -1 && id == ((u16 *)n->object_data)[1]) {
            if (for_player == 0 || lbl_00ad1198[i].for_players != 0)
              return &lbl_00ad1198[i];
          }
          n = n->next;
        } while (n);
      }
    }
  }
  return 0;
}

extern i32 MiniCutCam;
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

extern i32 g_unk0095f594;

RIDEOBJECT_s *FUN_00663e90(GameObject_s *obj, void *key) {
  i32 i = 0;
  RIDEOBJECT_s *e = lbl_00ad1198;
  for (; (i32)e < (i32)(lbl_00ad1198 + 4); e++, i++) {
    if (e->obstacle != 0 && e->rider == 0 && key == e->obstacle) {
      numtx_s *m;
      obj->character_context = g_unk0095f594;
      obj->context_object = lbl_00ad1198[i].obstacle;
      obj->context_timer = 0.0f;
      obj->context_phase = 2;
      m = NuSpecialGetDrawMtx(lbl_00ad1198[i].special);
      obj->saved_position.x = obj->position.x = obj->collision_position.x =
          lbl_00ad1198[i].offset.x + m->m30;
      obj->saved_position.y = obj->position.y = obj->collision_position.y =
          lbl_00ad1198[i].offset.y + m->m31;
      obj->saved_position.z = obj->position.z = obj->collision_position.z =
          lbl_00ad1198[i].offset.z + m->m32;
      lbl_00ad1198[i].rider = obj;
      return &lbl_00ad1198[i];
    }
  }
  return 0;
}

struct GIZOBSTACLE_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GAMECAMERA_s;
struct AISYS_s;
struct AIAREA_s;
struct ANIMPACKET_s;
struct numtx_s;
struct nuhspecial_s;

struct Unk663f80Anim {
  char pad0[0x4c];
  f32 f4c;
};
extern GameObject_s *player;
extern GameObject_s *player2;
extern u32 g_unk0095e728;
extern u32 g_unk0095e734;
extern i32 g_unk0095fe54;
extern i32 obstacle_gizmotype_id;
extern f32 FRAMETIME;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *m, i32 flag);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 rate);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 flag);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 amount);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type, void *data);
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
void Hint_SetComplete(i32 id);
void PlaySfxById(i32 sfx_id, nuvec_s *position);
f32 NuFmax(f32 a, f32 b);
struct GameObject_s;
void ConstantRumble(GameObject_s *obj, f32 a, f32 b);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 a, f32 b, f32 c);
void FUN_00663aa0_4(GameObject_s *obj, f32 scale, f32 intensity,
                    const char *text);

void FUN_00663f80(void *unused, GameObject_s *obj) {
  RIDEOBJECT_s *e;
  nuvec_s tgt;
  numtx_s *dm;
  if (g_unk0095f594 == -1) {
    return;
  }
  if (obj->character_context == g_unk0095f594) {
    e = FUN_00663d80(obj->context_object);
    if (e == 0) {
      return;
    }
    dm = NuSpecialGetDrawMtx(e->special);
    NuVecAdd(&tgt, (nuvec_s *)&dm->m30, &e->offset);
    obj->b15c2 = 5;
    EvalAnim(
        e->special,
        ((Unk663f80Anim * (*)(void *)) NuSpecialGetInstAnim)(e->special)->f4c,
        &obj->vehicle_orientation, 1);
    NuMtxPreRotateY(&obj->vehicle_orientation, e->rotation);
    if (obj->context_phase != 1 && obj->context_phase != 0) {
      SeekVec(&obj->collision_position, &obj->collision_position, &tgt, 100.0f);
    } else {
      obj->collision_position.x =
          SeekValF(obj->collision_position.x, tgt.x, 10.0f);
      obj->collision_position.y =
          SeekValF(obj->collision_position.y, tgt.y, 100.0f);
      obj->collision_position.z =
          SeekValF(obj->collision_position.z, tgt.z, 10.0f);
    }
    *(nuvec_s *)&obj->vehicle_orientation.m30 = obj->collision_position;
    obj->position = obj->collision_position;
    obj->position.y = obj->collision_position.y -
                      (obj->top1528 + obj->bottom1524) * obj->scale * 0.5;
    switch (obj->context_phase) {
    case 0: {
      f32 t;
      ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, e->get_on_action);
      obj->context_animation = (i16)e->get_on_action;
      t = AnimDuration(obj->character_id, e->get_on_action, 0.0f, 0.0f, 1);
      obj->context_timer = t;
      if (t <= 0.0f) {
        obj->context_timer = 0.5f;
      }
      obj->context_phase = 1;
      return;
    }
    case 1: {
      f32 t;
      if (obj->b24c == 0 || obj->b24c == 1) {
        g_unk00ad1278[obj->b24c] = 0.0f;
      }
      t = obj->context_timer - FRAMETIME;
      obj->context_timer = t;
      if (t <= 0.0f) {
        obj->context_phase = 2;
      }
      return;
    }
    case 2: {
      GameObject_s *other;
      GameObject_s *pa;
      i32 ang;
      f32 sh;
      GAMEANIMOBJ *n;
      i32 found;
      i32 inArea;
      obj->flags1418 |= 0x1000000;
      if (obj->context_animation != e->ride_action) {
        ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, e->ride_action);
        obj->context_animation = (i16)e->ride_action;
      }
      if ((obj->flags1fc & 0x80) == 0) {
        return;
      }
      if (e->controlled != 0 && e->controlled->parts->state != 2) {
        GizObstacle_StopLooping(e->controlled, 1);
        return;
      }
      found = 1;
      inArea = 0;
      pa = player;
      if (pa != 0 && player2 != 0) {
        g_unk00ad1280 = 1;
        other = player2;
        if (e->rider != pa) {
          other = pa;
        }
        n = e->obstacle->parts->objects;
        if (n != 0) {
          do {
            if (other->supporting_platform_id != -1 &&
                (u16)other->supporting_platform_id ==
                    ((u16 *)n->object_data)[1]) {
              found = 1;
              g_unk00ad1280 = 0;
              break;
            }
            found = 0;
            n = n->next;
          } while (n != 0);
        }
        {
          AIAREA_s *area = AISysFindArea(WORLD->aisys, e->obstacle->name);
          if (area != 0 && area->system != 0) {
            i32 idx = ((char *)area - (char *)area->system->areas) >> 6;
            if (((i64)(1 << idx) & other->area_mask) != 0) {
              inArea = 1;
            }
          }
        }
      }
      if (((obj->p112c->buttons_held & g_unk0095e728) != 0 && found != 0) ||
          inArea != 0) {
        if (g_unk00ad1278[obj->b24c] < 0.0f) {
          g_unk00ad1278[obj->b24c] = 0.0f;
        }
        Hint_SetComplete(g_unk0095fe54);
        PlaySfxById(0x9f, &obj->collision_position);
        g_unk00ad1278[obj->b24c] =
            SeekLinearF(g_unk00ad1278[obj->b24c], 1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->context_object,
                                        g_unk00ad1278[obj->b24c]);
        ang = (i32)(NuFmax(g_unk00966c44, g_unk00ad1278[obj->b24c]) * 16384.0 +
                    49152.0);
        ConstantRumble(obj, NuCosApprox(ang), 0.0f);
        ang = (i32)(NuFmax(g_unk00966c48, g_unk00ad1278[obj->b24c]) * 16384.0 +
                    32768.0);
        sh = NuCosApprox(ang);
        GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
      } else {
        if ((obj->p112c->buttons_pressed & g_unk0095e734) != 0) {
          obj->context_phase = 3;
        }
        g_unk00ad1278[obj->b24c] =
            SeekLinearF(g_unk00ad1278[obj->b24c], -1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->context_object,
                                        g_unk00ad1278[obj->b24c]);
        ConstantRumble(obj, g_unk00966c44, 0.0f);
        ang = (i32)(NuFmax(g_unk00966c48, g_unk00ad1278[obj->b24c]) * 16384.0 +
                    32768.0);
        sh = NuCosApprox(ang);
        GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
      }
      if (e->get_off_when_done != 0 &&
          GizmoGetOutput(WORLD->gizmo_sys,
                         GizmoFindByData(WORLD->gizmo_sys,
                                         obstacle_gizmotype_id, e->obstacle),
                         0, 1) != 0) {
        obj->context_phase = 3;
      }
      return;
    }
    case 3: {
      f32 t;
      obj->flags1418 &= ~0x1000000;
      if (obj->context_animation != e->get_off_action) {
        ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, e->get_off_action);
        t = AnimDuration(obj->character_id, e->get_off_action, 0.0f, 0.0f, 1);
        obj->context_timer = t;
        if (t <= 0.0f) {
          obj->context_timer = 0.5f;
        }
        obj->context_animation = (i16)e->get_off_action;
      }
      if ((obj->flags1fc & 0x80) != 0 &&
          GizmoGetOutput(WORLD->gizmo_sys,
                         GizmoFindByData(WORLD->gizmo_sys,
                                         obstacle_gizmotype_id,
                                         obj->context_object),
                         0, 1) == 0) {
        g_unk00ad1278[obj->b24c] =
            SeekLinearF(g_unk00ad1278[obj->b24c], -1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->context_object,
                                        g_unk00ad1278[obj->b24c]);
      }
      t = obj->context_timer - FRAMETIME;
      obj->context_timer = t;
      if (t <= 0.0f) {
        obj->context_timer = 0.0f;
        obj->character_context = -1;
        e->rider = 0;
        if ((obj->flags1fc & 0x80) != 0) {
          if (GizmoGetOutput(WORLD->gizmo_sys,
                             GizmoFindByData(WORLD->gizmo_sys,
                                             obstacle_gizmotype_id,
                                             obj->context_object),
                             0, 1) != 0) {
            e->for_players = 0;
          } else if (e->controlled != 0) {
            GizObstacle_StopLooping(e->controlled, 0);
            GizObstacle_JumpToStart(e->controlled);
            GizObstacle_PlayForwards(e->controlled);
          }
        }
        obj->position = tgt;
        obj->collision_position = tgt;
      }
      return;
    }
    }
  } else if (obj->character_context == -1) {
    nuvec_s dd;
    f32 d;
    RIDEOBJECT_s *e = RideObject_FindAvailable(obj, 1);
    if ((obj->flags1fc & 0x80) == 0 || e == 0) {
      return;
    }
    dm = NuSpecialGetDrawMtx(e->special);
    tgt.x = e->offset.x + dm->m30;
    tgt.y = e->offset.y + dm->m31;
    tgt.z = e->offset.z + dm->m32;
    d = NuVecDistSqr(&tgt, &obj->collision_position, &dd);
    if (!(d < e->radius_sqr)) {
      return;
    }
    if ((obj->p112c->buttons_pressed & g_unk0095e734) != 0) {
      obj->character_context = g_unk0095f594;
      obj->context_object = e->obstacle;
      obj->context_timer = 0.0f;
      obj->context_phase = 0;
      e->rider = obj;
      return;
    }
    if (MiniCutCam == 0) {
      ((void (*)(GameObject_s *, f32, f32, const char *))FUN_00663aa0)(
          obj, 0.75f, 1.0f, "[T]");
    }
  }
}

int FUN_006648f0(void *unused, GameObject_s *obj) {
  f32 d;
  RIDEOBJECT_s *e = RideObject_FindAvailable(obj, 1);
  if ((obj->flags1fc & 0x80) && e && MiniCutCam == 0) {
    numtx_s *m = NuSpecialGetDrawMtx(e->special);
    nuvec_s v;
    nuvec_s dd;
    v.x = m->m30 + e->offset.x;
    v.y = m->m31 + e->offset.y;
    v.z = m->m32 + e->offset.z;
    d = NuVecDistSqr(&v, &obj->collision_position, &dd);
    if (d < e->radius_sqr) {
      return 1;
    }
  }
  return 0;
}
