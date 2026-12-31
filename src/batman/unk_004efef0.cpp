// batman/unk_004efef0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/charactermodel_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameobject1144_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/timer_unk.h"
#include "../gameapi/unk_006410f0.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "cinfoentry_unk.h"
#include "worldinfo_type_unk.h"
// The rest of this TU is the Mac's Signal file (saga
// legoapi/props/objects/signal.cpp, .. Signals_RegisterGizmo 0x4f2170);
// callbacks named by their RegisterGizmo slot.

#include "../gameapi/apichar_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "leveldata_unk.h"
#include "signal_unk.h"
#include "worldinfo_unk.h"
#include <math.h>
#include <stddef.h>
#include <string.h>
struct RTL_DATA;

f32 g_unk00943e94 = 1.8f;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuMtxRotateZInline(f32 *m, i32 a);

typedef struct SIGNALPROGRESS_s {
  u8 suit_letters[0x20]; // 0x00
  u32 active_mask;       // 0x20
  u32 visible_mask;      // 0x24
} SIGNALPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
extern "C" u8 EdFileReadUnsignedChar(void);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name);
int NuSpecialExistsFn(nuhspecial_s *sp);
struct GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);

static i32 Signals_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char special_name[0x100];
  char blowup_name[0x100];
  i32 i = 0;
  if (world->signal_count == 0) {
    i32 version = EdFileReadInt();
    world->signal_count = EdFileReadInt();
    for (i = 0; i < world->signal_count; i++) {
      SIGNAL *sig = &world->signals[i];
      EdFileRead(world->signals[i].name, 0x10);
      EdFileReadNuVec(&world->signals[i].position);
      world->signals[i].b74 = EdFileReadChar();
      if (version >= 2) {
        world->signals[i].b75 = EdFileReadChar();
        world->signals[i].s68 = EdFileReadShort();
      } else {
        world->signals[i].b75 = 'b';
        world->signals[i].s68 = 0;
      }
      if (version >= 4) {
        world->signals[i].saa = EdFileReadShort();
        EdFileReadNuVec(&world->signals[i].v9c);
        if (version < 6 && !(world->signals[i].saa & 1)) {
          world->signals[i].saa |= 1;
          world->signals[i].v9c = world->signals[i].position;
        }
      } else {
        world->signals[i].saa = 0;
        world->signals[i].v9c = world->signals[i].position;
      }
      if (version >= 5) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          memset(special_name, 0, sizeof(special_name));
          EdFileRead(special_name, len);
          NuSpecialFind(world->current_gscn, &world->signals[i].special,
                        special_name, 0);
          if (!NuSpecialExistsFn(&world->signals[i].special))
            memset(&world->signals[i].special, 0,
                   sizeof(world->signals[i].special));
        }
      }
      if (version >= 7) {
        i32 n = EdFileReadUnsignedChar();
        i32 k = 0;
        for (i32 j = 0; j < n; j++) {
          i32 len = EdFileReadChar();
          if (len != 0) {
            EdFileRead(blowup_name, len);
            blowup_name[len] = 0;
            struct GIZMOBLOWUP_s *b =
                GizmoBlowUp_FindByName(world, blowup_name);
            if (b != NULL) {
              world->signals[i].blowups[k] = b;
              k++;
            }
          }
        }
      }
    }
    return 1;
  }
  return 0;
}

extern "C" i16 NewPlatPickupInst(void *object, i32 type);

void Signals_InitTerrain(WORLDINFO_s *w) {
  i32 i;
  for (i = 0; i < w->signal_count; i++) {
    w->signals[i].platform_id =
        NewPlatPickupInst((char *)w->signals + i * 0x3d8, 2);
  }
}

static void *Signals_ReserveBufferSpace(void *world_info) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  world->signals = NULL;
  world->signal_count = 0;
  if (world->current_level->max_signals > 0) {
    world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
    world->signals = (SIGNAL *)world->buffer_ptr.void_ptr;
    world->buffer_ptr.addr +=
        world->current_level->max_signals * sizeof(SIGNAL);
  }
  return world->signals;
}

static void Signal_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((SIGNAL *)gizmo->object)->active = active != 0;
}

static i32 Signal_ActivateRev(GIZMO *gizmo, i32 active, i32 reverse) {
  if (gizmo == NULL || gizmo->object == NULL)
    return 0;
  SIGNAL *signal = (SIGNAL *)gizmo->object;
  if ((reverse & 1) != 0)
    return active == signal->active;
  signal->active = active == 0;
  return 1;
}

extern "C" i16 NewPlatPickupInst(void *m, i32 type);
extern "C" i32 DeletePlatinst(i32 index);

static void Signal_SetVisibility(SIGNAL *signal, i32 visible) {
  u8 was_visible = signal->visible;
  signal->visible = visible != 0;
  if (signal->visible && !was_visible) {
    signal->platform_id = NewPlatPickupInst(signal, 2);
    signal->has_platform = 1;
  } else if (!signal->visible && was_visible) {
    DeletePlatinst(signal->platform_id);
  }
}

static void Signal_SetGizmoVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    Signal_SetVisibility((SIGNAL *)gizmo->object, visible);
}

static nuvec_s *Signal_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((SIGNAL *)gizmo->object)->position;
  return NULL;
}

void Unk_004f0650(SIGNAL_s *view, const nuvec_s *pos) {
  if (view != NULL && pos != NULL) {
    view->position = *pos;
    *(nuvec_s *)&view->mtx.m30 = *pos;
  }
}

struct MINIANIMPACKET_s;
struct CHARACTERMODEL_s;
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);
void SetMiniAnimTimeRandom(CHARACTERMODEL_s *model, MINIANIMPACKET_s *packet);

static void Signal_ResetAnim(SIGNAL_s *signal) {
  APICHARSYS_s *sys = apicharsys;
  i16 *ids = sys->playermodelids;
  CHARACTERMODEL_s *model = NULL;
  i32 anim = 0x154;
  i32 id = ids[signal->character_id];
  if (id != -1) {
    model = &sys->models[id];
    if (model->animations[0x154] == 0)
      anim = 1;
  }
  ResetMiniAnimPacket(&signal->anim, anim);
  SetMiniAnimTimeRandom(model, &signal->anim);
}

extern const f32 g_unk0085d324;
extern const f32 g_unk0085d328;

extern SUIT_s *Unk_FindItemByByte19(char key);
extern "C" void NewTerrPlatformsOff(void);
void NuVecRotateZ(nuvec_s *out, nuvec_s *in, i32 a);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FUN_0063e260(void *c, RTL_DATA *b, void *a);
extern "C" nuvec_s ShadNorm;
extern "C" f32 ShadRoofY;
extern nuvec_s v010;
extern f32 g_unk009ca98c;
extern i16 id_BATMAN;
extern i16 id_ROBIN;
struct SUITTABLE_s;
extern SUITTABLE_s *g_itemTable;
static void Signal_ResetAnim(SIGNAL_s *signal);

static void FUN_004f0700(SIGNAL *s) {
  u8 b;
  s->f3d4 = 1.0f;
  if (NuSpecialExistsFn(&s->special) == 0) {
    f32 y;
    f32 d;
    NewTerrPlatformsOff();
    y = GameShadow(0, &s->position, g_unk009ca98c, -1);
    if (y != 2000000.0) {
      s->position.y = y;
      FindAnglesZX(&ShadNorm, &s->ang6a, &s->ang6c);
    }
    if (ShadRoofY != 2000000.0) {
      d = ShadRoofY - s->position.y;
      if (d > 0.0f && d < g_unk00943e94) {
        s->f3d4 = d / g_unk00943e94;
      }
    }
  }
  s->f78 = 0.85f;
  s->f7c = 1.0f;
  NuVecRotateZ(&s->v80, &v010, s->ang6c);
  NuVecRotateX(&s->v80, &s->v80, s->ang6a);
  NuVecScale(&s->v90, &s->v80, 0.6f);
  NuVecAdd(&s->v90, &s->v90, &s->position);
  s->suit = Unk_FindItemByByte19(s->b75);
  if (s->suit == 0) {
    s->suit = g_itemTable->items;
  }
  s->b74 = s->suit->type;
  s->b75 = s->suit->key;
  if (s->b74 == 'r') {
    s->off_object = 0x29;
    s->on_object = 0x2a;
    s->beam_object = 0x2b;
    s->character_id = id_ROBIN;
  } else {
    s->off_object = 0x26;
    s->on_object = 0x27;
    s->beam_object = 0x28;
    s->character_id = id_BATMAN;
  }
  b = s->flags77 & 0xbb | 3;
  s->flags77 = b;
  if (s->saa & 1) {
    b &= 0xf7;
  } else {
    b |= 8;
  }
  s->flags77 = b;
  NuMtxSetRotationY(&s->mtx, (u16)s->s68);
  NuMtxRotateZ(&s->mtx, s->ang6c);
  NuMtxRotateX(&s->mtx, s->ang6a);
  NuMtxTranslate(&s->mtx, &s->position);
  FUN_0063e260(&s->position, &s->rtl, WorldInfo_CurrentlyActive()->rtl_set);
  Signal_ResetAnim(s);
}

static void Signals_Reset(WORLDINFO_s *w, i32 unused, char *data) {
  SIGNAL_s *s;
  i32 i;
  if (w == NULL) {
    return;
  }
  s = w->signals;
  if (s == NULL) {
    return;
  }
  for (i = 0; i < w->signal_count; i++, s++) {
    FUN_004f0700(s);
    if (data != NULL && i < 32) {
      i32 idx = i / 32;
      u32 mask = 1 << (i & 0x1f);
      if (*(u8 *)(data + i) != 0) {
        s->suit = Unk_FindItemByByte19(*(u8 *)(data + i));
      }
      Signal_SetVisibility(s, (*(u32 *)(data + idx * 4 + 0x24) & mask) != 0);
      s->active = (*(u32 *)(data + idx * 4 + 0x20) & mask) != 0;
    }
  }
}

extern GameObject_s *Player[8];
SUIT_s *Unk_FindItemByIds(i32 id);

i32 Unk_004f0a70(i16 *type) {
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  SIGNAL_s *item = w->signals;
  i32 i;
  i32 j;
  for (i = 0; i < w->signal_count; i++, item++) {
    switch (*type) {
    case 0x194:
      for (j = 0; j < 8; j++) {
        if (Player[j] != NULL && (Player[j]->flags1fc & 0x1000) != 0 &&
            Player[j]->b257 == 0 && (Player[j]->flags1fc & 0x80) != 0 &&
            NuVecDistSqr(&item->position, &Player[j]->collision_position,
                         NULL) < 2.25f &&
            item->active && item->visible &&
            item->character_id == Player[j]->character_id) {
          return 1;
        }
      }
    case 0x195:
      for (j = 0; j < 8; j++) {
        if (Player[j] != NULL && (Player[j]->flags1fc & 0x1000) != 0 &&
            Player[j]->b257 == 0 && (Player[j]->flags1fc & 0x80) != 0 &&
            Player[j]->p1144 != Unk_FindItemByIds(Player[j]->character_id) &&
            NuVecDistSqr(&item->position, &Player[j]->collision_position,
                         NULL) < 2.25f &&
            item->active && item->visible) {
          u16 id = Player[j]->character_id;
          if ((u16)item->character_id == id &&
              item->suit == Unk_FindItemByIds((i16)id)) {
            return 1;
          }
        }
      }
      break;
    case 0x193:
      if (item->active && item->visible && item->b77_6) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

void FUN_004f0c80(SIGNAL_s *s) {
  f32 dx = GameCam->position.x - s->position.x;
  f32 dy = GameCam->position.y - s->position.y;
  f32 dz = GameCam->position.z - s->position.z;
  f32 d = NuFsqrt(dx * dx + dy * dy + dz * dz);
  if (GameTimer.update_count > 0) {
    if (d > 5.5f) {
      s->detail = 3;
    } else if (d > 2.75f) {
      s->detail = 2;
    } else {
      s->detail = 1;
    }
  }
}

static void Signals_EarlyUpdate(void *world_info, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->signal_count; i++)
    world->signals[i].f3d0 = 1.0f;
}

extern f32 FRAMETIME;
i32 qrand(void);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);

static void Signals_LateUpdate(WORLDINFO_s *world) {
  SIGNAL *s = world->signals;
  i32 i = 0;
  if (world->signal_count > 0) {
    do {
      f32 target;
      s->f78 = (f32)qrand() * 1.5259021893143654e-05 * 0.10000000149011612 +
               0.800000011920929;
      if (NuSpecialExistsFn(&s->special) != 0) {
        nuvec_s *dp = NuSpecialGetDrawPos(&s->special);
        if (dp != 0) {
          s->position = *dp;
          *(nuvec_s *)&s->mtx.m30 = *dp;
        }
      }
      if (!s->visible || !s->active) {
        s->f7c = 0.0f;
        s->b77_2 = 0;
      } else {
        if (s->b77_2) {
          i32 j = 0;
          do {
            GameObject_s *p = Player[j];
            if (p != 0 && (p->flags1fc & 1) != 0 &&
                (p->flags1fc & 0x1000) != 0) {
              SUIT_s *q = s->suit;
              if ((u16)p->character_id == (u16)q->character_id ||
                  (u16)p->character_id == (u16)q->other_character_id) {
                if (NuVecDistSqr(&p->collision_position, &s->v90, 0) <=
                    0.49000006914138794) {
                  nuvec_s off;
                  f32 along, dist, r, lat;
                  NuVecSub(&off, &p->collision_position, &s->position);
                  along = NuVecDot(&off, &s->v80);
                  dist = NuVecMag(&off);
                  r = p->radius + 0.30000001192092896;
                  lat = dist * dist - along * along;
                  if (lat < r * r) {
                    break;
                  }
                }
              }
            }
            j++;
          } while (j < 8);
          if (j == 8) {
            s->b77_2 = 0;
          }
          target = 0.0f;
        } else {
          target = s->f3d0;
        }
        FUN_004f0c80(s);
        s->f7c = SeekLinearF(s->f7c, target, FRAMETIME * 3.0);
        if (s->cnt > 0) {
          s->cnt = s->cnt - 1;
        }
        FUN_0063e260(&s->position, &s->rtl, world->rtl_set);
        if (s->character_id != -1) {
          if (s->b74 == 'b') {
            i16 m = apicharsys->playermodelids[id_BATMAN];
            if (m != -1) {
              UpdateMiniAnimPacket(&apicharsys->models[m], &s->anim,
                                   FRAMETIME * 30.0, 1.0f, FRAMETIME);
            }
          } else if (s->b74 == 'r') {
            i16 m = apicharsys->playermodelids[id_ROBIN];
            if (m != -1) {
              UpdateMiniAnimPacket(&apicharsys->models[m], &s->anim,
                                   FRAMETIME * 30.0, 1.0f, FRAMETIME);
            }
          }
        }
      }
      i++;
      s++;
    } while (i < world->signal_count);
  }
}

SIGNAL_s *FUN_004f11a0(WORLDINFO_s *w, nuvec_s *position, GameObject_s *object,
                       f32 *distance, i32 flag) {
  SIGNAL *nearest = NULL;
  f32 nearest_distance;
  SIGNAL *signal;
  i32 index;
  signal = w->signals;
  nearest_distance = 1e9f;
  for (index = 0; index < w->signal_count; ++index, ++signal) {
    f32 signal_distance;
    if (object != NULL) {
      if (!signal->visible || !signal->active || signal->b77_2 ||
          (flag != 0 &&
           ((u16)signal->suit->character_id != (u16)object->character_id ||
            (u16)signal->suit->other_character_id !=
                (u16)object->character_id))) {
        continue;
      }
      signal_distance = NuVecDistSqr(position, &signal->v90, NULL);
    } else {
      signal_distance = NuVecDistSqr(position, &signal->position, NULL);
    }
    if (signal_distance < nearest_distance) {
      nearest_distance = signal_distance;
      nearest = signal;
    }
  }
  if (distance != NULL) {
    *distance = nearest_distance;
  }
  return nearest;
}

SIGNAL_s *FindPickupByName(WORLDINFO_s *w, char *name) {
  SIGNAL_s *item = w->signals;
  for (i32 i = 0; i < w->signal_count; i++) {
    if (NuStrICmp(item->name, name) == 0)
      return item;
    item++;
  }
  return NULL;
}

int NuSpecialDrawAtAlpha(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);
extern WORLDINFO_s *WORLD;

// Draws the two rotating marker specials (level objects 200 and 201) at pos.
// pos arrives in edi (register convention), scale and alpha on the stack.
static void FUN_004f1330(nuvec_s *pos, f32 scale, f32 alpha) {
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  numtx_s mtx;
  numtx_s *m = &mtx;
  nuvec_s s;
  if (pos == NULL)
    return;
  s.x = s.y = s.z = scale;
  if (w->lev_objs[200].active != 0) {
    NuMtxSetScale(m, &s);
    NuMtxRotateZInline(
        &mtx.m00,
        -(u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
    NuMtxMulR(m, m, &GameCam->render_mtx);
    NuMtxTranslate(m, pos);
    NuSpecialDrawAtAlpha(&WORLD->lev_objs[200].special, m, alpha);
  }
  if (w->lev_objs[201].active != 0) {
    NuMtxSetScale(m, &s);
    NuMtxRotateZInline(
        &mtx.m00,
        (u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
    NuMtxMulR(m, m, &GameCam->render_mtx);
    NuMtxTranslate(m, pos);
    NuSpecialDrawAtAlpha(&WORLD->lev_objs[201].special, m, alpha);
  }
}

struct Unk4f1550Anim {
  f32 first;
  u32 rest[0x44 / 4];
};
struct MINIANIMPACKET_s;
extern i16 id_GLIDEPACK;
extern u16 id_NIGHTWING;
extern i16 id_BATGIRL;
extern WORLDINFO_s *WORLD;
struct ANIMPACKET_s;
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 GameDrawCharacterModel(CHARACTERMODEL_s *model, void *animation,
                           numtx_s *matrix, numtx_s *secondary,
                           numtx_s *reflection, numtx_s *aux,
                           GameObject_s *object, u32 flags,
                           void *character_data);

static void FUN_004f1550(SIGNAL *s, f32 scale) {
  i32 special;
  u32 flags = 0;
  special = -1;
  Unk4f1550Anim anim = {0.0f};
  numtx_s m;
  CHARACTERMODEL_s *model = NULL;
  CHARACTERDATA *cd = NULL;
  CHARACTERMODEL_s *model2 = NULL;
  numtx_s mtxs[20] = {};
  nuvec_s pos;
  nuvec_s sv;
  f32 h;
  if (s->suit == NULL) {
    return;
  }
  if (s->b74 == 'b') {
    i16 a = id_BATMAN;
    u16 t;
    if (a != -1 && (i16)(t = apicharsys->playermodelids[a]) != -1) {
      cd = &CDataList[a];
      h = cd->top - cd->bottom;
      model = &apicharsys->models[(i16)t];
    } else {
      a = id_BATGIRL;
      if (a != -1 && (i16)(t = apicharsys->playermodelids[a]) != -1) {
        cd = &CDataList[a];
        h = cd->top - cd->bottom;
        model = &apicharsys->models[(i16)t];
      }
    }
    if (s->suit->b14 & 2) {
      u16 u = apicharsys->playermodelids[id_GLIDEPACK];
      if ((i16)u != -1) {
        model2 = &apicharsys->models[(i16)u];
      }
    }
    u8 kind = s->suit->b4c;
    if (kind == 3) {
      special = 0x48;
    } else if (kind == 4) {
      special = 0x49;
    }
  } else if (s->b74 == 'r') {
    u16 a = id_ROBIN;
    u16 t;
    if (a != 0xffff && (i16)(t = apicharsys->playermodelids[(i16)a]) != -1) {
      cd = &CDataList[id_BATMAN];
      h = CDataList[(i16)a].top - CDataList[(i16)a].bottom;
      model = &apicharsys->models[(i16)t];
      if (s->suit->b4c == 9) {
        special = 0x4a;
      }
    } else {
      a = id_NIGHTWING;
      if (a == 0xffff) {
        return;
      }
      t = apicharsys->playermodelids[(i16)a];
      if ((i16)t == -1) {
        return;
      }
      cd = &CDataList[(i16)a];
      h = cd->top - cd->bottom;
      model = &apicharsys->models[(i16)t];
      if (s->suit->b4c == 9) {
        special = 0x4b;
      }
    }
  } else {
    return;
  }
  if (model == NULL) {
    return;
  }
  pos = s->v90;
  pos.y = pos.y - h * 0.5;
  NuMtxSetRotationY(
      &m, (u16)(i32)(NuFmod(GameTimer.time_elapsed, 5.0f) / 5.0 * 65536.0));
  NuMtxTranslate(&m, &pos);
  sv.x = sv.y = sv.z = scale;
  NuMtxPreScale(&m, &sv);
  AnimPacket_MiniToFull(&s->anim, (ANIMPACKET_s *)&anim);
  switch (s->detail) {
  case 1:
  case 4:
    flags = s->suit->other_layer_masks[1];
    break;
  case 2:
    flags = s->suit->other_layer_masks[2];
    break;
  case 3:
    flags = s->suit->other_layer_masks[3];
    break;
  }
  GameDrawCharacterModel(model, &anim, &m, NULL, NULL, mtxs, NULL, flags, NULL);
  if (model2 != NULL) {
    GameDrawCharacterModel(model2, &anim, &m, NULL, NULL, mtxs, NULL,
                           0xffffffff, NULL);
  }
  {
    u8 kb = (u8)cd->game_character->hand_locators[0];
    if (kb == 0xff) {
      return;
    }
    i32 k = (i8)kb;
    if (k == -1 || model->points_of_interest[k] == 0) {
      return;
    }
    m = mtxs[k];
    if (special != -1) {
      if (WORLD->lev_objs[special].active != 0) {
        NuSpecialDrawAt(&WORLD->lev_objs[special].special, &m);
      }
    }
  }
}

struct Unk4f1a00Blowup {
  u8 pad0[0x40];
  nuvec_s pos;
  u8 pad4c[0xa0 - 0x4c];
  u32 flags;
};
void FUN_0063de30(RTL_DATA *a, f32 b);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);

static void Signals_Draw(void *world, void *unused, f32 dt) {
  WORLDINFO_s *w = (WORLDINFO_s *)world;
  SIGNAL *s = ((WORLDINFO_s *)world)->signals;
  i32 i;
  numtx_s mtx, mtx2;
  for (i = 0; i < ((WORLDINFO_s *)world)->signal_count; i++, s++) {
    FUN_0063de30(&s->rtl, 1.0f);
    nuhspecial_s *special = &s->special;
    if ((NuSpecialExistsFn(special) && !NuSpecialGetVisibilityFn(special)) ||
        !s->visible) {
      if (!s->has_platform) {
        if (s->blowups[0] == NULL) {
          FUN_004f1330(&s->v9c, 1.0f, 1.0f);
        } else {
          s->has_platform = 1;
          for (i32 j = 0; j < 4; j++) {
            Unk4f1a00Blowup *b = (Unk4f1a00Blowup *)s->blowups[j];
            if (b == NULL) {
              break;
            }
            if (b->flags & 0x4000) {
              FUN_004f1330(&b->pos, 1.0f, 1.0f);
              s->has_platform = 0;
            }
          }
        }
      }
    } else {
      mtx = s->mtx;
      if (w->lev_objs[37].active != 0) {
        s->b77_6 = NuSpecialDrawAt(&w->lev_objs[37].special, &mtx) != 0;
      }
      if (s->active) {
        if (s->b77_6) {
          if (w->lev_objs[s->on_object].active != 0) {
            NuSpecialDrawAt(&w->lev_objs[s->on_object].special, &mtx);
          }
        }
        if (w->lev_objs[s->beam_object].active != 0) {
          f32 size = s->f78;
          f32 alpha = 1.0f;
          nuvec_s diff;
          NuVecSub(&diff, &GameCam->position, &s->position);
          f32 dot = NuVecDot(&diff, &s->v80);
          f32 mag = NuVecMag(&diff);
          f32 d = mag * mag - dot * dot;
          if (d < 2.25f) {
            f32 t;
            if (d <= 0.5625f) {
              t = 0.0f;
            } else {
              d = NuFsqrt(d);
              t = (d - 0.75) / 0.75;
            }
            if (dot < 0.0f || dot > 2.0f) {
              if (dot >= 0.0f) {
                d = dot - 2.0;
              } else {
                d = -dot;
              }
              if (d < 0.75f) {
                t += (1.0f - t) * (d / 0.75);
              } else {
                t = 1.0f;
              }
            }
            size *= t;
            alpha = t;
          }
          size *= s->f7c;
          alpha *= s->f7c;
          if (size > 0.0f) {
            mtx2 = mtx;
            f32 ys = s->f3d4;
            if (ys != 1.0f) {
              nuvec_s sv;
              sv.x = sv.z = 1.0f;
              sv.y = s->f3d4;
              NuMtxPreScale(&mtx2, &sv);
            }
            NuSpecialDrawAtAlpha(&w->lev_objs[s->beam_object].special, &mtx2,
                                 size);
          }
          if (alpha > 0.0f && s->cnt == 0) {
            FUN_004f1550(s, NuSinApprox((i32)(alpha * 16384.0)));
          }
        }
      } else if (s->b77_6) {
        if (w->lev_objs[s->off_object].active != 0) {
          NuSpecialDrawAt(&w->lev_objs[s->off_object].special, &mtx);
        }
      }
    }
  }
}

static i32 Signals_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_signals;
  return 0;
}

static void Signals_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id,
                              void *world_info, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->signal_count; i++) {
    if (NuStrLen(world->signals[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->signals[i]);
  }
}

static char *Signal_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((SIGNAL *)gizmo->object)->name : NULL;
}

static i32 Signal_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  SIGNAL *signal = (SIGNAL *)gizmo->object;
  if (signal->visible && signal->active)
    return 1;
  return 0;
}

static char *Signal_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

static i32 Signal_GetNumOutputs(GIZMO *gizmo) { return 1; }

static void *Signals_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(SIGNALPROGRESS));
}

static void Signals_ClearProgress(void *world, void *progress_data) {
  SIGNALPROGRESS *progress = (SIGNALPROGRESS *)progress_data;
  if (progress != NULL) {
    memset(progress->suit_letters, 0, sizeof(progress->suit_letters));
    progress->active_mask = 0xffffffff;
    progress->visible_mask = 0xffffffff;
  }
}

static void Signals_LateUpdate(WORLDINFO_s *world);
static void Signals_Draw(void *world, void *unused, f32 dt);
static void Signals_StoreProgress(void *world, void *unused, void *progress);
static void Signals_Reset(WORLDINFO_s *w, i32 unused, char *data);
static i32 Signals_Load(void *world, void *unused);

static void Signals_StoreProgress(void *world, void *unused, void *progress) {
  WORLDINFO_s *w = (WORLDINFO_s *)world;
  SIGNALPROGRESS *p = (SIGNALPROGRESS *)progress;
  if (p == NULL)
    return;
  memset(p->suit_letters, 0, sizeof(p->suit_letters));
  p->active_mask = -1;
  p->visible_mask = -1;
  if (w == NULL || w->signals == NULL)
    return;
  SIGNAL_s *s = w->signals;
  for (i32 i = 0; i < w->signal_count && i < 32; i++, s++) {
    i32 word = i / 32;
    i32 bit = 1 << (i & 0x1f);
    p->suit_letters[i] = w->signals[i].suit->key;
    if ((s->flags77 & 1) == 0)
      (&p->visible_mask)[word] &= ~bit;
    if ((s->flags77 & 2) == 0)
      (&p->active_mask)[word] &= ~bit;
  }
}

ADDGIZMOTYPE *Signals_RegisterGizmo(i32 type_id) {
  static char *name = "Signal";
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(SIGNALPROGRESS);
  addtype.fns.get_max_gizmos_fn = Signals_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Signals_AddGizmos;
  addtype.fns.early_update_fn = Signals_EarlyUpdate;
  addtype.fns.late_update_fn =
      ((void (*)(void *, void *, f32))Signals_LateUpdate);
  addtype.fns.draw_fn = Signals_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Signal_GetGizmoName;
  addtype.fns.get_output_fn = Signal_GetOutput;
  addtype.fns.get_output_name_fn = Signal_GetOutputName;
  addtype.fns.get_num_outputs_fn = Signal_GetNumOutputs;
  addtype.fns.activate_fn = Signal_Activate;
  addtype.fns.activate_rev_fn = Signal_ActivateRev;
  addtype.fns.set_visibility_fn = Signal_SetGizmoVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Signal_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Signals_AllocateProgressData;
  addtype.fns.clear_progress_fn = Signals_ClearProgress;
  addtype.fns.store_progress_fn = Signals_StoreProgress;
  addtype.fns.reset_fn = ((void (*)(void *, void *, void *))Signals_Reset);
  addtype.fns.reserve_buffer_space_fn = Signals_ReserveBufferSpace;
  addtype.fns.load_fn = Signals_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  return &addtype;
}

static i32 PlayerTargetCheck(GameObject_s *a, SIGNAL_s *b) {
  SUIT_s *target;
  SUIT_s *info;
  if ((a->flags1fc & 0x80) == 0) {
    return 0;
  }
  target = a->p1144;
  if (target == NULL) {
    return 0;
  }
  info = b->suit;
  if ((u16)a->character_id != (u16)info->character_id &&
      (u16)a->character_id != (u16)info->other_character_id) {
    return 0;
  }
  if (target == info) {
    return 0;
  }
  if (b->f7c < 0.25f) {
    return 0;
  }
  return 1;
}

struct ANIMPACKET_s;
extern f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target,
                        i32 source);
extern f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
i32 NetCharMatches(GameObject_s *p, i32 v);
void Unk005cf920(GameObject_s *obj);
struct nupad_s;
void NewRumble(nupad_s *pad, float strength, i32);
void NewBuzz(nupad_s *pad, float duration, i32);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern u32 g_itemMask;
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

void Signal_MoveCode(WORLDINFO_s *world, GameObject_s *object_) {
  GameObject_s *object = object_;
  if (object->character_context == 0x4c) {
    f32 *animation_time = 0;
    if (object->p50->animations[object->context_animation] == 0 ||
        (animation_time = AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                                      object->context_animation, 1, 0)) != 0) {
      i32 exchange = 0;
      object->signal->cnt = 2;
      f32 elapsed = object->context_timer + FRAMETIME;
      object->context_timer = elapsed;
      if (elapsed >= object->context_duration) {
        object->character_context = -1;
        if ((object->context_variant_flags & 0x40) == 0) {
          exchange = 1;
        }
        Unk005cf920(object);
      } else if ((object->context_variant_flags & 0x40) == 0 &&
                 animation_time != 0) {
        f32 frame = AnimListFrame(object->p50, object->context_animation, 0);
        if (frame >= 1.0f && *animation_time >= frame) {
          exchange = 1;
        }
      }
      if (exchange != 0) {
        object->signal->b77_2 = 1;
        object->context_variant_flags |= 0x40;
        object->capabilities &= ~object->p1144->character_flags;
        SIGNAL *signal = object->signal;
        SUIT_s *old_suit = object->p1144;
        object->p1144 = signal->suit;
        signal->suit = old_suit;
        object->capabilities |= object->p1144->character_flags;
        for (i32 i = 0; i < g_itemTable->count; i++) {
          if (object->p1144 == &g_itemTable->items[i]) {
            g_itemMask |= 1 << i;
            break;
          }
        }
        Signal_ResetAnim(object->signal);
        NewBuzz((nupad_s *)object->p112c->bound_pad, 0.1f, 0);
        NewRumble((nupad_s *)object->p112c->bound_pad, 0.4f, 0);
      }
      if ((object->context_variant_flags & 0x40) == 0) {
        NewRumble((nupad_s *)object->p112c->bound_pad,
                  (f32)(qrand() * (f64)(1.0f / 65535.0f) * (f64)0.4f), 0);
      }
    }
  }
  f32 distance;
  SIGNAL *signal =
      FUN_004f11a0(world, &object->collision_position, object, &distance, 0);
  if (signal != 0 && distance <= 0.49000006914138794) {
    if (PlayerTargetCheck(object, signal) == 0) {
      distance =
          0.12250001728534698 > distance
              ? 0.0f
              : (f32)((distance - 0.12250001728534698) / 0.36750005185604095);
      if (distance < signal->f3d0) {
        signal->f3d0 = distance;
      }
    } else if (object->flags1fc & 0x80) {
      if (!NetCharMatches(object, 0x4c) || object->p9c4 != signal) {
        if (!(distance < 0.1224999949336052) &&
            !(object->ground_flags != 0 &&
              object->s15b8 == signal->platform_id)) {
          return;
        }
        if (object->ground_flags != 0 && object->s15b8 != signal->platform_id) {
          return;
        }
        if (object->character_context == 0x4c ||
            object->character_context == 0x1f ||
            object->character_context == 0x2b ||
            object->character_context == 0x4b ||
            (((CInfoEntry *)CInfo)[object->character_context].flags & 0x800) !=
                0) {
          return;
        }
      }
      object->context_timer = 0.0f;
      object->character_context = 0x4c;
      object->signal = signal;
      object->context_animation = 0x96;
      object->context_duration =
          AnimDuration(object->character_id, 0x96, 0.0f, 0.0f, 1);
      if (object->context_duration <= 0.0f) {
        object->context_duration = 1.0f;
      }
      object->context_variant_flags &= ~0x40;
      object->start_angle = object->movement_angle;
      GameAudio_PlaySfx(0x79, &object->collision_position, 0, 0);
    }
  }
}

struct Unk004f2810Target {
  char pad0[0x90];
  f32 x;
  f32 y;
  f32 z;
};

i32 FUN_004f2810(GameObject_s *p) {
  Unk004f2810Target *t = (Unk004f2810Target *)p->context_object;
  p->target_velocity.x = (t->x - p->collision_position.x) * 5.0;
  p->target_velocity.y = (t->y - p->collision_position.y) * 5.0;
  p->target_velocity.z = (t->z - p->collision_position.z) * 5.0;
  return 1;
}

f32 FUN_004f2880(f32 x) {
  x = fabsf(x);
  return x;
}

f32 FUN_004f28a0(f32 x) {
  x = fabsf(x);
  return x;
}
