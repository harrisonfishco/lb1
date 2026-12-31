// gameapi/unk_006649c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/nusound/nusound_api.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameobject_unk.h"
#include <math.h>

f32 g_unk00967cf4 = 5.5f;
f32 g_unk00967cf8 = 4.0f;
f32 g_unk00967cfc = -9.5f;
f32 g_unk00967d00 = 6.0f;
f32 g_unk00967d04 = 3.0f;
f32 g_unk00967d08 = -5.0f;

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 g_unk009605a4;
extern i16 g_unk00961b0c;
extern i32 g_unk00960eb4;
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
struct GameObject_s;
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
void Hint_SetComplete(i32 id);

extern u8 g_unk00ab0648;
extern nuvec_s v001;

// Nearest valid target in the world's 0x12c-byte entry array, in front of the
// player (a pickup/grab candidate).

void *FUN_00664ab0(WORLDINFO_s *world, GameObject_s *player) {
  i32 i;
  f32 best = 100000.0f;
  char *entry = (char *)world->gizmo_blowups;
  void *result = 0;
  if (entry != 0) {
    for (i = 0; i < world->gizmo_blowup_count; i++, entry += 0x12c) {
      u32 flags = *(u32 *)(entry + 0xa0);
      if (flags & 1)
        continue;
      if ((flags & 0x800000) && (flags & 0x4000) && (flags & 0x8000) &&
          (*(u8 *)(entry + 0xa8) & 8)) {
        u16 id = *(u16 *)(entry + 0x10e);
        if (id == 0xffff || (u16)player->s15b8 != id) {
          nuvec_s diff;
          nuvec_s dir;
          f32 radius;
          f32 d = NuVecDistSqr((nuvec_s *)(entry + 0x40),
                               &player->collision_position, &diff);
          g_unk00ab0648 = d < 4.0f;
          if (best > d) {
            radius = player->radius + (f64)0.35f;
            if (d < radius * radius) {
              NuVecRotateY(&dir, &v001, player->facing_angle);
              if (diff.x * dir.x + diff.z * dir.z > 0.0f) {
                best = d;
                result = entry;
              }
            }
          }
        }
      }
    }
  }
  return result;
}

void Unk_00664c20(GameObject_s *o, i32 a, i32 *p) {
  f32 dur;
  f32 zero = 0.0f;
  o->character_context = g_unk009605a4;
  o->big_jump_destination = (nuvec_s *)a;
  o->context_phase = 1;
  o->action_movement_state = 0;
  o->context_animation = g_unk00961b0c;
  dur = AnimDuration(o->character_id, o->context_animation, zero, zero, 1);
  o->context_timer = dur;
  if (p) {
    o->f988 = 1.0f;
    *(i32 *)&o->carry_basis[0].x = p[0];
    *(i32 *)&o->carry_basis[0].y = p[1];
    *(i32 *)&o->carry_basis[0].z = p[2];
  } else {
    o->f988 = zero;
  }
  if (dur <= zero) {
    o->context_timer = 0.5f;
  }
  o->context_duration = o->context_timer;
  o->attach_offset.x = zero;
  SuperCarry_PickUpBlowUp(o);
  Hint_SetComplete(g_unk00960eb4);
}

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
struct nuhspecial_s;
struct numtx_s;
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

i32 FUN_00664d00(char *o) {
  char *p = *(char **)(o + 0x228);
  char *sp = *(char **)(p + 0xb0) + 0x30;
  nuvec_s mn, mx;
  f32 m[16];
  NuSpecialGetBounds(sp, &mn, &mx);
  NuMemCpy(m, o, 0x40);
  f32 s = (f32)(*(f32 *)(o + 0xfc) / 10.0 * 360.0);
  NuMtxPreRotateX((numtx_s *)m,
                  (i32)(((i32) * (i8 *)(p + 0x11e) * s * 65536.0) / 360.0));
  NuMtxPreRotateY((numtx_s *)m,
                  (i32)(((i32) * (i8 *)(p + 0x11f) * s * 65536.0) / 360.0));
  NuMtxPreRotateZ((numtx_s *)m,
                  (i32)(((i32) * (i8 *)(p + 0x120) * s * 65536.0) / 360.0));
  NuSpecialDrawAt((nuhspecial_s *)sp, (numtx_s *)m);
  return 0;
}

extern GameObject_s *Player[8];
void GameCam_NewShake(struct GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);
void GameCam_HitJudder(void);
struct GIZMOBLOWUP_s;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a,
                      GameObject_s *b, i32 c);
void GizmoBlowUp_AddEffects(nuvec_s *a, GIZMOBLOWUP_s *b, i32 c, i32 d,
                            GameObject_s *e);
i32 ObjHitObj(GameObject_s *a, GameObject_s *b, i32 c, i32 d, i32 e, i32 f);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);

void FUN_00664e00(char *o) {
  char *blowup = *(char **)(o + 0x228);
  GameObject_s *pl = (GameObject_s *)(*(char **)(o + 0xd4));
  f32 d[3];
  f32 dist;
  char *pos;
  if (pl->b1fc & 0x80) {
    NuSoundAddRumble(*(nupad_s **)pl->p112c, 0.2f, 0, 0.0f, 0.4f);
  }
  GameCam_NewShake(0, 1.0f, 0.75f, 1.0f);
  GameCam_HitJudder();
  *(u32 *)(blowup + 0xa0) |= 0x800000;
  GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 0, -1, 0, 0, 0);
  pos = o + 0x30;
  GizmoBlowUp_AddEffects((nuvec_s *)pos, (GIZMOBLOWUP_s *)blowup, 1, 3, 0);
  if (*(u8 *)(o + 0x10c) & 8) {
    GameObject_s **p = Player;
    do {
      GameObject_s *t = (*p);
      if (t && (t->b1fc & 0x80) && t->b257 == 0) {
        dist = NuFabs(
            NuVecDist(&t->collision_position, (nuvec_s *)pos, (nuvec_s *)d));
        if (dist < (*p)->radius + *(f32 *)(o + 0xe0) + (f64)0.1f) {
          ObjHitObj(pl, *p, 2, 0, 0, 1);
          NewRumble((nupad_s *)(*(void **)pl->p112c), 0.5f, 0);
          NewBuzz((nupad_s *)(*(void **)pl->p112c), 0.1f, 0);
        }
      }
      p++;
    } while ((i32)p < (i32)&Player[2]);
  }
  GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
}

extern nuvec_s v000;
void FUN_00643d10(GameObject_s *obj, f32 *out, f32 offset);

void FUN_00664f90(GameObject_s *o, f32 *m) {
  f32 off[3];
  u32 posb[3];
  f32 *pos = (f32 *)posb;
  u32 vec[3];
  f32 lm[16];
  f32 t;
  u32 *src;
  f32 w;
  vec[0] = (*(u32 *)&v000.x);
  vec[1] = *(u32 *)&v000.y;
  vec[2] = *(u32 *)&v000.z;
  u32 *q = (u32 *)((char *)o->context_object + 0x30);
  posb[0] = q[0];
  posb[1] = q[1];
  posb[2] = q[2];
  NuMtxSetIdentity((numtx_s *)lm);
  NuMtxSetIdentity((numtx_s *)m);
  src = (u32 *)o->context_object;
  ((u32 *)lm)[0] = src[0];
  ((u32 *)lm)[1] = src[1];
  ((u32 *)lm)[2] = src[2];
  ((u32 *)lm)[4] = src[4];
  ((u32 *)lm)[5] = src[5];
  ((u32 *)lm)[6] = src[6];
  ((u32 *)lm)[8] = src[8];
  ((u32 *)lm)[9] = src[9];
  ((u32 *)lm)[10] = src[10];
  FUN_00643d10(o, off, 0.0f);
  NuVecAdd((nuvec_s *)off, (nuvec_s *)off, (nuvec_s *)vec);
  if (o->context_timer >= 0.0f) {
    t = o->context_timer / o->attach_offset.x;
  } else {
    t = 1.0f;
  }
  *(numtx_s *)m = *(numtx_s *)lm;
  NuMtxPreRotateX((numtx_s *)m, (i32)((1.0f - t) * -30.0 * 65536.0 / 360.0));
  m[12] = t * (off[0] - pos[0]) + pos[0];
  m[13] = t * (off[1] - pos[1]) + pos[1] +
          NuSinApprox((i32)(t * 32768.0)) * (f64)0.1f;
  m[14] = pos[2] + (off[2] - pos[2]) * t;
}

struct Unk00665120Part {
  u32 w[0x36];
};
struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern i32 g_unk00ad10a4;
extern f32 FRAMETIME;
f32 NuRandFloat(void);
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel,
                     f32 spd, f32 grav);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *o);
void PlayGruntSfx(GameObject_s *o);
void PlayJumpSfx(GameObject_s *o, i32 type);

void FUN_00665120(GameObject_s *o) {
  f32 m[16];
  f32 vel[3];
  Unk00665120Part part;
  PART_s *p;
  if (o->b1fc & 0x80) {
    NuSoundAddRumble(*(nupad_s **)o->p112c, 0.1f, 0, 0.0f, 0.2f);
  }
  GameCam_HitJudder();
  FUN_00664f90(o, m);
  part = (*(Unk00665120Part *)&Default_ADDPART);
  part.w[0] = (u32)m;
  *(i8 *)((char *)o->context_object + 0x11e) = (i8)g_unk00967d08;
  *(i8 *)((char *)o->context_object + 0x11f) =
      (i8)(NuRandFloat() * g_unk00967d00);
  *(i8 *)((char *)o->context_object + 0x120) =
      (i8)(NuRandFloat() * g_unk00967d04);
  *(u32 *)((char *)o->context_object + 0xa0) |= 0x40000000;
  if (o->f988 == 0.0f) {
    vel[0] = -NuSinApprox(o->facing_angle) * g_unk00967cf8;
    vel[2] = -NuCosApprox(o->facing_angle) * g_unk00967cf8;
    vel[1] = g_unk00967cf4;
  } else {
    MakeThrowVector((nuvec_s *)vel, (nuvec_s *)&m[12], &o->external_force,
                    &v000, g_unk00967cf8, g_unk00967cfc);
  }
  part.w[2] = (u32)vel;
  part.w[9] = *(u32 *)((char *)o->context_object + 0xb0) + 0x30;
  *(f32 *)&part.w[6] = *(f32 *)((char *)o->context_object + 0xb4);
  part.w[11] = 0x8011;
  *(f32 *)&part.w[5] = *(f32 *)&part.w[6];
  if (o->f988 != 0.0f) {
    part.w[11] = 0x8019;
  }
  if (g_unk00ad10a4 != 0 || (*(u8 *)((char *)o->context_object + 0xa8) & 4)) {
    part.w[11] |= 0x100;
  }
  *(f32 *)&part.w[39] = FRAMETIME;
  *(f32 *)&part.w[7] = g_unk00967cfc;
  part.w[3] = (u32)(char *)o;
  part.w[17] = (u32)FUN_00664e00;
  part.w[41] = (u32)((char *)o + 0x530);
  part.w[22] = (u32)FUN_00664d00;
  p = AddPart((AddPartParams *)&part);
  if (p != 0) {
    p->force_flags = ObjHitObj_Flags(o);
    p->force_flags = *(u32 *)&o->big_jump_destination;
    p->rotation_y = (i16)o->start_angle + (i16)o->movement_facing_angle;
  }
  PlayGruntSfx(o);
  PlayJumpSfx(o, 0);
}

extern u32 g_unk0095f730;
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void *FUN_00664ab0(WORLDINFO_s *world, GameObject_s *player);
void Unk_00664c20(GameObject_s *o, i32 a, i32 *p);
void FUN_0062c880(GameObject_s *obj, int a, int b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk665380V3 {
  u32 a;
  u32 b;
  u32 c;
};

void FUN_00665380(GameObject_s *o_) {
  GameObject_s *o = o_;
  f32 v[3];
  f32 c[3];
  i8 st = o->character_context;
  if ((st == -1 || st == *(i32 *)&g_unk009605a4) &&
      (o->p54->game_character->flags13c & 0x800000)) {
    if (st == -1) {
      void *p = FUN_00664ab0((WORLDINFO_s *)WorldInfo_CurrentlyActive(), o);
      if (p != 0) {
        if (*(u32 *)((char *)o->p112c + 4) & g_unk0095f730) {
          Unk_00664c20(o, (i32)p, 0);
        } else {
          FUN_0062c880(o, (i32)p, 0x26);
        }
      }
    }
    if (o->character_context == *(i32 *)&g_unk009605a4) {
      if (o->big_jump_destination != 0) {
        i32 ang;
        Hint_SetComplete(g_unk00960eb4);
        GameCam_NewShake(0, 0.75f, 0.5f, 2.0f);
        NuVecSub((nuvec_s *)v, (nuvec_s *)((char *)o->context_object + 0x58),
                 &o->collision_position);
        ang = NuAtan2D(v[0], v[2]);
        o->movement_facing_angle = ang;
        c[1] = c[0] = 0.0f;
        c[2] = (f64)-0.1f - o->collision_radius;
        NuVecRotateY((nuvec_s *)c, (nuvec_s *)c, (u16)ang);
        NuVecAdd((nuvec_s *)c, (nuvec_s *)((char *)o->context_object + 0x40),
                 (nuvec_s *)c);
        NuVecSub((nuvec_s *)v, (nuvec_s *)c, &o->collision_position);
        v[1] = 0.0f;
        NuVecScale((nuvec_s *)v, (nuvec_s *)v, 7.0f);
        (*(Unk665380V3 *)&o->velocity.x) = *(Unk665380V3 *)v;
      }
      if (o->context_phase == 1) {
        f32 *p = AnimPlaying((ANIMPACKET_s *)&o->anim_time,
                             o->context_animation, 1, 0);
        f32 frame;
        if (p != 0 || *(i32 *)((char *)o->p50->animations +
                               o->context_animation * 4) == 0) {
          if (o->context_timer == o->context_duration) {
            GameAudio_PlaySfx(0xc4, &o->collision_position, 0, 0);
          }
          o->context_timer = o->context_timer - FRAMETIME;
        }
        frame = AnimListFrame(o->p50, o->context_animation, 1);
        if (((frame > 1.0f && p != 0 && frame <= *p) ||
             o->context_timer <= 0.0f) &&
            o->big_jump_destination != 0) {
          FUN_00665120(o);
          o->big_jump_destination = 0;
          return;
        }
        if (o->context_timer <= 0.0f) {
          *(u8 *)&o->character_context = 0xff;
        }
      }
    }
  }
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern i32 dco_locatorposonly;
void FUN_00664f90(GameObject_s *o, f32 *m);

void FUN_00665610(void) {
  i32 i;
  f32 m[16];
  f32 frame;
  f32 *p;
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    GameObject_s *o = &Obj[i];
    if (o->character_context == *(i32 *)&g_unk009605a4 &&
        o->big_jump_destination != 0) {
      frame = AnimListFrame(o->p50, o->context_animation, 0);
      p = AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation, 1,
                      0);
      if ((frame > 1.0f && p != 0 && frame <= *p) || o->context_timer <= 0.0f) {
        if (o->attach_offset.x == 0.0f) {
          o->attach_offset.x = o->context_timer;
        }
        FUN_00664f90(o, m);
        NuSpecialDrawAt(
            (nuhspecial_s *)(*(char **)((char *)o->context_object + 0xb0) +
                             0x30),
            (numtx_s *)m);
        dco_locatorposonly = 0;
      } else {
        char *s = (char *)o->context_object;
        NuSpecialDrawAt((nuhspecial_s *)(*(char **)(s + 0xb0) + 0x30),
                        (numtx_s *)s);
      }
    }
  }
}

f32 FUN_00665750(f32 v) {
  v = sqrtf(v);
  return v;
}

void Unk_00665770(void) {}
