// gameapi/unk_006320a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "apichar_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "rail_unk.h"
#include "timer_unk.h"

f32 g_unk009641e4 = 25.0f;
f32 g_unk009641e8 = 3.0f;
f32 g_unk009641ec = 0.4f;
f32 g_unk009641f0 = 1.5f;
i32 g_unk009641f8 = 1;
f32 g_unk009641fc = 1.3f;
f32 g_unk00964200 = 0.7f;
f32 g_unk009642b0 = 40.0f;
f32 g_unk00acc99c = 0.0f;
f32 g_unk00acc9a0[2] = {0};

static f32 NuFabs(f32 f);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 NuSpecialExistsFn(nuhspecial_s *special);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void FUN_006320e0(WORLDINFO_s *w) {
  w->rail_sys = 0;
  if (w->current_level->max_railcreatures > 0) {
    w->rail_sys =
        (RAILSYS_s *)GameBufferAlloc(&w->buffer_ptr, &w->buffer_end, 8);
    w->rail_sys->count = 0;
    w->rail_sys->max = w->current_level->max_railcreatures;
    w->rail_sys->creatures = (RAILCREATURE_s *)GameBufferAlloc(
        &w->buffer_ptr, &w->buffer_end,
        w->rail_sys->max * sizeof(RAILCREATURE_s));
    for (i32 i = 0; i < w->rail_sys->max; i++) {
      w->rail_sys->creatures[i].object = -1;
      w->rail_sys->creatures[i].character_ids[0] = -1;
      w->rail_sys->creatures[i].character_ids[1] = -1;
      w->rail_sys->creatures[i].object = -1;
      w->rail_sys->creatures[i].character_ids[0] = -1;
      w->rail_sys->creatures[i].character_ids[1] = -1;
    }
  }
}

extern GameObject_s *Obj;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 NewPlayerCharacter(GameObject_s *obj, i32 a, i32 b, i32 c);
void *edSpline_SplineFind(WORLDINFO_s *owner, char *name);

i32 RailSys_CreateRailCreature(RAILSYS_s *sys, GameObject_s *obj,
                               i32 passenger) {
  char name[32];
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (sys != 0 && sys->max != 0 && obj != 0) {
    i32 i;
    RAILCREATURE_s *e = 0;
    for (i = 0; i < sys->max; i++) {
      if (!(sys->creatures[i].flags & 1)) {
        e = &sys->creatures[i];
        if (i >= sys->count) {
          sys->count = i + 1;
        }
        break;
      }
    }
    if (e == 0) {
      return -1;
    }
    memset(e, 0, sizeof(RAILCREATURE_s));
    e->flags |= 1;
    e->object = -1;
    e->character_ids[0] = -1;
    e->character_ids[1] = -1;
    e->object = obj - Obj;
    e->character_ids[0] = obj->character_id;
    if (passenger != -1) {
      e->character_ids[1] = passenger;
    }
    NewPlayerCharacter(obj, -1, obj->character_id, 1);
    NuSPrintf(name, "rail_%d", i + 1);
    e->spline = (nugspline_s *)edSpline_SplineFind(world, name);
    return i;
  }
  return -1;
}

void Rail_Reset(RAILSYS_s *list) {
  i32 i;
  if (list == 0) {
    return;
  }
  for (i = 0; i < list->count; i++) {
    i32 character_ids[2];
    nugspline_s *spline;
    i32 object;
    u8 in_use;
    character_ids[0] = list->creatures[i].character_ids[0];
    character_ids[1] = list->creatures[i].character_ids[1];
    object = list->creatures[i].object;
    spline = list->creatures[i].spline;
    in_use = (u8)list->creatures[i].in_use;
    memset(&list->creatures[i], 0, sizeof(RAILCREATURE_s));
    list->creatures[i].character_ids[0] = character_ids[0];
    list->creatures[i].character_ids[1] = character_ids[1];
    list->creatures[i].object = object;
    list->creatures[i].spline = spline;
    list->creatures[i].in_use = in_use;
  }
}

void UpdateMiniAnimPacket(CHARACTERMODEL_s *model,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
extern f32 FRAMETIME;
extern i32 HIGHGAMEOBJECT;

void RailSys_Update(RAILSYS_s *list, f32 blend) {
  i32 i;
  if (list == 0) {
    return;
  }
  RAILCREATURE_s *e = list->creatures;
  for (i = 0; i < list->count; i++, e++) {
    if (e->flags & 1) {
      u32 flags = e->flags;
      GameObject_s *o;
      i32 oi = e->object;
      if (oi != -1 && oi < HIGHGAMEOBJECT) {
        o = &Obj[oi];
      } else {
        o = 0;
      }
      if (g_unk00a95060.time_elapsed > 0.0f) {
        if (o && (o->flags1fc & 0x1000)) {
          if ((flags & 4) && o->b257) {
            e->flags = flags & ~4;
          } else {
            i32 c = e->character_ids[0];
            u16 m = (u16)apicharsys->playermodelids[c];
            if (m != 0xffff) {
              UpdateMiniAnimPacket(&apicharsys->models[(i16)m],
                                   &e->mini_anims[0], FRAMETIME * 30.0, 1.0f,
                                   blend);
              UpdateMiniAnimPacket(
                  &apicharsys->models[(i16)apicharsys->playermodelids[c]],
                  &e->mini_anims[1], FRAMETIME * 30.0, 1.0f, blend);
            }
          }
        } else {
          e->flags = flags & ~1;
        }
      }
    }
  }
}

void Rail_ClearRailSpecials(RAILSYS_s *list, i32 index) {
  if (list && index > 0 && index < list->count) {
    memset(&list->creatures[index].last_special, 0, sizeof(nuhspecial_s));
    memset(&list->creatures[index].special, 0, sizeof(nuhspecial_s));
  }
}

void Rail_SetRailSpecial(RAILSYS_s *list, i32 index, nuhspecial_s *special) {
  if (list && index >= 0 && index <= list->count) {
    if (NuSpecialExistsFn(special)) {
      list->creatures[index].last_special = list->creatures[index].special;
      list->creatures[index].special = *special;
    }
  }
}

void Rail_SetJump(RAILSYS_s *list, i32 index, i32 on) {
  if (list && index >= 0 && index <= list->count) {
    list->creatures[index].jump = (on != 0);
  }
}

i32 Rail_GetRailId(RAILSYS_s *list, GameObject_s *e) {
  if (list != 0 && e != 0) {
    i32 key = e - Obj;
    i32 i = 0;
    i32 count = list->count;
    if (count > 0) {
      RAILCREATURE_s *p = list->creatures;
      do {
        if (p->object == key)
          return i;
        i++;
        p++;
      } while (i < count);
    }
  }
  return -1;
}

i32 Rail_GetObjectId(RAILSYS_s *list, i32 index, i32 side) {
  if (list && index >= 0 && index < list->count) {
    return list->creatures[index].character_ids[side != 0];
  }
  return -1;
}

MINIANIMPACKET_s *Rail_GetMiniAnim(RAILSYS_s *list, i32 index, i32 side) {
  if (list && index >= 0 && index < list->count) {
    return &list->creatures[index].mini_anims[side != 0];
  }
  return 0;
}

numtx_s *Rail_GetPoiMtx(RAILSYS_s *list, i32 index, i32 side) {
  if (list && index >= 0 && index < list->count) {
    return list->creatures[index].poi_mtx[side != 0];
  }
  return 0;
}

extern i32 g_unk00965644;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
void ConstantRumble(GameObject_s *obj, f32 a, f32 b);
void PlaySfxById(i32 sfx_id, nuvec_s *position);

void DrawRailSparks(RAILSYS_s *list, i32 index, GameObject_s *obj) {
  u32 mask = 0;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (!(list != 0 && index >= 0 && index <= list->count && obj != 0))
    return;
  RAILCREATURE_s *e;
  if (list->creatures[index].side > 0.4000000059604645) {
    mask = 0xc;
  } else {
    e = &list->creatures[index];
    if (e->side < (-0.4000000059604645)) {
      mask = 3;
    }
  }
  e = &list->creatures[index];
  if (e->speed_target > 4.0f) {
    mask |= 6;
  }
  if ((mask & 1) && obj->p50->points_of_interest[2] != 0) {
    AddVariableShotDebrisEffectTimed1(
        world->debris_sys->entries[g_unk00965644].effect,
        (nuvec_s *)&obj->locator_matrices[2].m30, 0x28, FRAMETIME, 0, 0, 0);
  }
  if ((mask & 2) && obj->p50->points_of_interest[3] != 0) {
    AddVariableShotDebrisEffectTimed1(
        world->debris_sys->entries[g_unk00965644].effect,
        (nuvec_s *)&obj->locator_matrices[3].m30, 0x28, FRAMETIME, 0, 0, 0);
  }
  if ((mask & 4) && obj->p50->points_of_interest[4] != 0) {
    AddVariableShotDebrisEffectTimed1(
        world->debris_sys->entries[g_unk00965644].effect,
        (nuvec_s *)&obj->locator_matrices[4].m30, 0x28, FRAMETIME, 0, 0, 0);
  }
  if ((mask & 8) && obj->p50->points_of_interest[5] != 0) {
    AddVariableShotDebrisEffectTimed1(
        world->debris_sys->entries[g_unk00965644].effect,
        (nuvec_s *)&obj->locator_matrices[5].m30, 0x28, FRAMETIME, 0, 0, 0);
  }
  if (mask != 0) {
    ConstantRumble(obj, 0.25f, 0.0f);
    PlaySfxById(GetSfxId("sparks"), &obj->position);
    PlaySfxById(GetSfxId("minecart_wheels_squeal"), &obj->position);
  }
}

extern nuvec_s v001;
extern GameObject_s *Player[8];
extern WORLDINFO_s *WORLD;
struct nuinstanim_s;
f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
f32 NuSpecialGetAnimEndFrame(nuhspecial_s *special);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flag);
i32 FUN_005de050(WORLDINFO_s *a, GameObject_s *b);

i32 MovePlayer_Rails(GameObject_s *object) {
  i32 idx = -1;
  nuhspecial_s *sp = 0;
  f32 fa = 0.0f;
  f32 fb;
  f32 step;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  GAMEPAD_s *rd = object->p112c;
  RAILSYS_s *sys = world->rail_sys;
  nuvec_s v1 = v001;
  if (sys != 0) {
    fa = rd->input_direction_z;
    fb = rd->input_direction_x;
    if (object->p54->game_character->flags148 & 0x20000000) {
      idx = Rail_GetRailId(sys, object);
      if (idx != -1) {
        nuvec_s v2 = v001;
        nuvec_s neg;
        sp = &sys->creatures[idx].special;
        if (object->b1fc & 0x80) {
          f32 f_old = ((RAILCREATURE_s *)sp)->side;
          sys->creatures[idx].side_target =
              SeekLinearF(sys->creatures[idx].side_target, fa,
                          FRAMETIME * g_unk009641e4 * NuFabs(fa));
          sys->creatures[idx].side_target = SeekLinearF(
              sys->creatures[idx].side_target, 0.0f, g_unk009641e8 * FRAMETIME);
          sys->creatures[idx].side = SeekValF(
              sys->creatures[idx].side, sys->creatures[idx].side_target, 8.0f);
          if (f_old != 0.0f && sys->creatures[idx].side < 0.0005f &&
              sys->creatures[idx].side > (-0.0005f)) {
            PlaySfxById(GetSfxId("minecart_rail_clunk"), &object->position);
            sys->creatures[idx].side = 0.0f;
          }
          if (!(sys->creatures[idx].flags & 2)) {
            step = NuFabs(fb) * g_unk009641ec;
            sys->creatures[idx].speed_target = fb * -g_unk009642b0;
            sys->creatures[idx].speed_target =
                SeekLinearF(sys->creatures[idx].speed_target, 0.0f,
                            g_unk009641f0 * FRAMETIME);
            sys->creatures[idx].speed =
                SeekValF(sys->creatures[idx].speed,
                         sys->creatures[idx].speed_target, step);
            sys->creatures[idx].speed =
                SeekValF(sys->creatures[idx].speed, 4.0f, g_unk009641f0);
            if (sys->creatures[idx].speed < 0.0f) {
              sys->creatures[idx].speed = 0.0f;
            }
          }
        } else if ((u8)object->b24c != 0xff) {
          nuvec_s d;
          NuVecDist(&object->collision_position, &Player[0]->collision_position,
                    &d);
          NuVecRotateY(&d, &d, object->movement_angle);
          step = g_unk009641e4 * FRAMETIME;
          sys->creatures[idx].side_target =
              SeekLinearF(sys->creatures[idx].side_target, 0.0f, step);
          sys->creatures[idx].side = SeekValF(
              sys->creatures[idx].side, sys->creatures[idx].side_target, 8.0f);
          sys->creatures[idx].speed_target = 6.0f;
          sys->creatures[idx].speed_target =
              SeekLinearF(sys->creatures[idx].speed_target, 0.0f,
                          g_unk009641f0 * FRAMETIME);
          sys->creatures[idx].speed =
              SeekValF(sys->creatures[idx].speed,
                       sys->creatures[idx].speed_target, step);
          if (sys->creatures[idx].speed < 0.0f) {
            sys->creatures[idx].speed = 0.0f;
          }
        } else {
          nuvec_s d;
          NuVecDist(&object->collision_position, &Player[0]->collision_position,
                    &d);
          NuVecRotateY(&d, &d, object->movement_angle);
          if (d.z < 0.0f) {
            step = g_unk009641e4 * FRAMETIME;
            sys->creatures[idx].side_target =
                SeekLinearF(sys->creatures[idx].side_target, 1.0f, step);
          } else {
            step = g_unk009641e4 * FRAMETIME;
            sys->creatures[idx].side_target =
                SeekLinearF(sys->creatures[idx].side_target, (-1.0f), step);
          }
          sys->creatures[idx].side = SeekValF(
              sys->creatures[idx].side, sys->creatures[idx].side_target, 8.0f);
          if (d.x < 0.0f) {
            sys->creatures[idx].speed_target = g_unk009642b0;
            sys->creatures[idx].speed_target =
                SeekLinearF(sys->creatures[idx].speed_target, 0.0f,
                            g_unk009641f0 * FRAMETIME);
            sys->creatures[idx].speed =
                SeekValF(sys->creatures[idx].speed,
                         sys->creatures[idx].speed_target, step);
            sys->creatures[idx].speed =
                SeekValF(sys->creatures[idx].speed, 12.0f, g_unk009641f0);
            if (sys->creatures[idx].speed < 0.0f) {
              sys->creatures[idx].speed = 0.0f;
            }
          } else {
            sys->creatures[idx].speed_target = -g_unk009642b0;
            sys->creatures[idx].speed_target =
                SeekLinearF(sys->creatures[idx].speed_target, 0.0f,
                            g_unk009641f0 * FRAMETIME);
            sys->creatures[idx].speed =
                SeekValF(sys->creatures[idx].speed,
                         sys->creatures[idx].speed_target, step);
            sys->creatures[idx].speed =
                SeekValF(sys->creatures[idx].speed, 9.0f, g_unk009641f0);
            if (sys->creatures[idx].speed < 0.0f) {
              sys->creatures[idx].speed = 0.0f;
            }
          }
        }
        if (!(sys->creatures[idx].flags & 4) &&
            (sys->creatures[idx].flags & 2) &&
            sys->creatures[idx].speed > 10.0f) {
          sys->creatures[idx].flags |= 4;
        }
        object->flags1fc |= 0x20;
        object->b15c2 = 5;
        if (NuSpecialExistsFn(sp)) {
          f32 x;
          nuinstanim_s *ia = NuSpecialGetInstAnim(&sys->creatures[idx].special);
          if (ia != 0) {
            x = ia->ltime - sys->creatures[idx].speed;
            if (x < 1.0f) {
              if (NuSpecialExistsFn(&sys->creatures[idx].last_special)) {
                sp = &sys->creatures[idx].last_special;
                x = (f32)(NuSpecialGetAnimEndFrame(sp) + (x - 2.0));
              } else {
                x = 1.0f;
              }
            }
          } else {
            x = 1.0f;
          }
          if (NuSpecialGetVisibilityFn(sp)) {
            f32 y0 = object->vehicle_orientation.m31;
            EvalAnim(sp, x, &object->vehicle_orientation, 1);
            NuMtxPreRotateY(&object->vehicle_orientation, 0x8000);
            object->v1c0 = *(nuvec_s *)&object->vehicle_orientation.m30;
            if (sys->creatures[idx].flags & 4) {
              object->vehicle_orientation.m31 =
                  object->velocity.y * FRAMETIME + y0;
            }
          } else {
            EvalAnim(sp, x, &object->vehicle_orientation, 1);
            NuMtxPreRotateY(&object->vehicle_orientation, 0x8000);
          }
          nuvec_s *position = (nuvec_s *)&object->vehicle_orientation.m30;
          numtx_s mtx = object->vehicle_orientation;
          NuVecDist(position, &object->position, &object->target_velocity);
          NuVecScale(&object->target_velocity, &object->target_velocity,
                     1.0f / FRAMETIME);
          object->start_position = *position;
          object->position = *position;
          object->last_safe_position = *position;
          NuVecRotateY(&v1, &v1, object->movement_angle + 0x4000);
          NuVecScale(&v1, &v1,
                     (f32)(sys->creatures[idx].side * 0.3330000042915344));
          NuVecAdd(&object->position, &object->position, &v1);
          NuVecNeg(&neg, position);
          NuMtxPreTranslate(&mtx, &neg);
          NuVecMtxRotate(&v2, &v2, &mtx);
          {
            i32 ang = NuAtan2D(v2.x, v2.z);
            object->movement_angle = (u16)ang;
            object->movement_facing_angle = (u16)ang;
            object->facing_angle = (u16)ang;
          }
          DrawRailSparks(sys, idx, object);
        } else if (NuSpecialExistsFn(&sys->creatures[idx].special)) {
          NuSpecialGetVisibilityFn(&sys->creatures[idx].special);
        }
      }
      FUN_005de050(WORLD, object);
      return 1;
    }
  }
  return 0;
}
extern f32 g_unk009c998c;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

void FUN_00633330(RAILSYS_s *list, nuvec_s *a, nuvec_s *pos,
                  GameObject_s **objs, i32 count) {
  WorldInfo_CurrentlyActive();
  if (g_unk009641f8 != 0 && objs != 0) {
    nuvec_s d;
    f32 sum = 0.0f;
    i32 i;
    i32 n = 0;
    NuVecDist(pos, a, &d);
    for (i = 0; i < count; i++) {
      GameObject_s *o = objs[i];
      if (o != 0 && (o->b1fc & 0x80)) {
        i32 idx = Rail_GetRailId(list, o);
        if (idx != -1) {
          sum += list->creatures[idx].speed;
          n++;
        }
      }
    }
    if (n != 0) {
      sum = sum / n;
      if (sum >= 15.0) {
        sum = g_unk009641fc;
      } else if (sum < 7.0) {
        sum = g_unk00964200;
      } else {
        sum = 1.0f;
      }
      g_unk00acc99c = SeekLinearF(g_unk00acc99c, sum, FRAMETIME);
      NuVecScale(&d, &d, g_unk00acc99c);
      NuVecAdd(&d, &d, a);
      f32 y = pos->y;
      *pos = d;
      pos->y = y;
      GameShadow(0, pos, g_unk009c998c, -1);
    }
  }
}

void Unk_006334b0(void) {}
