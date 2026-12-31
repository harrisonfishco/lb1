// gameapi/unk_00642690.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/pcsettings_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nucamera.h"
#include "../nu2api/nu3d/nulightstate_unk.h"
#include "../nu2api/nu3d/nurndrlibscene.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec4.h"
#include "addpart_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gizmoblowup_unk.h"
#include "gizmoblowuptype_unk.h"
#include "lighting_unk.h"
#include "plug_unk.h"
#include "supercarry00ad1080_unk.h"
#include "supercarry_unk.h"
#include "timer_unk.h"
#include "unk_006410f0.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

f32 g_unk00966704 = 3.0f;
f32 g_unk00966708 = 3.0f;
f32 g_unk0096670c = 2.0f;
f32 g_unk00966710 = 0.1f;
f32 g_unk00966714 = 1.0f;
f32 g_unk00966718 = -6.0f;
i32 g_unk0096671c = 1;
i32 g_unk00966720 = 1;
extern f32 g_unk00966734[4];
extern f32 g_unk00966744;
extern f32 g_unk00966748;
extern u16 g_unk00966754;
extern u16 g_unk00966758;
struct GameObject_s;
i32 (*CanSuperCarryFn)(GameObject_s *object) = 0;
i32 g_unk00ad10a4 = 0;

float NuFmod(float a, float b);
static f32 NuFabs(f32 f);
static f32 NuFsign(f32 f);
static i16 NuASin(f32 sin);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void FUN_006428f0(i32 flag, f32 s) {
  f32 t;
  f32 *p;
  if (s > 1.0f) {
    s = 1.0f;
  } else if (s < 0.0f) {
    s = 0.0f;
  }
  if (flag != 0) {
    t = NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    g_unk00966734[0] =
        NuSinApprox((i32)((t + t) * 65536.0)) * g_unk00966748 + g_unk00966744;
    g_unk00966734[1] = g_unk00966734[0];
    if (s < 1.0f) {
      g_unk00966734[0] = (g_unk00966734[0] - 1.0f) * s + 1.0f;
    }
    t = NuFmod(GameTimer.time_elapsed, 1.5f);
    g_unk00966734[2] =
        NuSinApprox((i32)(t / 1.5 * 65536.0)) * g_unk00966748 + g_unk00966744;
    g_unk00966734[3] = g_unk00966734[0];
    return;
  }
  t = NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  p = g_unk00966734;
  do {
    *p = NuSinApprox((i32)((t + t) * 65536.0)) * g_unk00966748 + g_unk00966744;
    t = (f32)(t + 0.125);
    if (t >= 0.5f) {
      t = (f32)(t - 0.5);
    }
    if (s < 1.0f) {
      *p = (*p - 1.0f) * s + 1.0f;
    }
    p++;
  } while ((i32)p < (i32)&g_unk00966744);
}

// A carry in progress.
Unk00ad1080 g_unk00ad1080[1];
Unk00ad1080 *Unk_00642ac0(void *p) {
  if (!p)
    return 0;
  for (i32 i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active && g_unk00ad1080[i].blowup == p)
      return &g_unk00ad1080[i];
  }
  return 0;
}

Unk00ad1080 *SuperCarry_FindCoopCarryByObj(struct GameObject_s *obj) {
  GameObject_s *key = obj;
  if (!key)
    return 0;
  for (i32 i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active &&
        (g_unk00ad1080[i].p[0] == key || g_unk00ad1080[i].p[1] == key))
      return &g_unk00ad1080[i];
  }
  return 0;
}

Unk00ad1080 *Unk_00642b40() {
  for (i32 i = 0; i < 1; i++) {
    if (!g_unk00ad1080[i].active)
      return &g_unk00ad1080[i];
  }
  return 0;
}

static i32 FUN_00642b70(void *key) {
  i32 i;
  i32 which;
  for (i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active) {
      if (g_unk00ad1080[i].p[0] == key) {
        which = 0;
        goto found;
      }
      if (g_unk00ad1080[i].p[1] == key) {
        which = 1;
        goto found;
      }
    }
  }
  return 0;
found:
  g_unk00ad1080[i].p[which] = 0;
  g_unk00ad1080[i].busy = 0;
  if (g_unk00ad1080[i].p[which == 0] == 0) {
    g_unk00ad1080[i].active = 0;
    g_unk00ad1080[i].f4 = 0.0f;
    g_unk00ad1080[i].blowup = 0;
  }
  return 1;
}
i32 RotDiff(u16 current, u16 target);
struct nuvec_s;
extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);

u32 FUN_00642c00(GameObject_s *obj, void *special, u16 target, f32 *out,
                 f32 *out2, i16 *rot, f32 *size) {
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  if (out == 0 || out2 == 0 || rot == 0 || size == 0) {
    return 0;
  }
  NuSpecialGetBounds(special, &mn, &mx);
  i32 raw = RotDiff(obj->movement_facing_angle, target);
  i32 diff = abs(raw);
  if (diff < 0x2000) {
    *rot = 0;
  } else if (diff > 0x6000) {
    *rot = (i16)0x8000;
  } else {
    u16 r = raw < 0 ? 0xc000 : 0x4000;
    *rot = r;
  }
  NuVecSub(&d, &mx, &mn);
  i16 s = (i16)obj->start_angle;
  if (s == 0x4000 || s == -0x4000) {
    if (d.x * (f64)0.8f > d.z) {
      obj->start_angle = s + 0x4000;
    }
  } else if (d.z * (f64)0.8f > d.x) {
    obj->start_angle = s + 0x4000;
  }
  if (*rot == 0) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = -mn.z;
    *size = NuFabs(mn.z) + NuFabs(mx.z);
  } else if (*rot == -0x8000) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = mx.z;
    *size = NuFabs(mn.z) + NuFabs(mx.z);
  } else if (*rot == -0x4000) {
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = mx.x;
    *size = NuFabs(mn.x) + NuFabs(mx.x);
  } else {
    *rot = 0x4000;
    out[0] = 0.0f;
    out[1] = -mn.y;
    out[2] = -mn.x;
    *size = NuFabs(mn.x) + NuFabs(mx.x);
  }
  out2[0] = out[0];
  out2[1] = (mx.y - mn.y) * 0.5 + out[1];
  out2[2] = out[2];
  return target;
}
struct TERRSURFACE_s;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
f32 GameShadow(struct GameObject_s *object, struct nuvec_s *position,
               f32 probe_height, i32 terrain_mask);
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct numtx_s;
struct GIZMOBLOWUP_s;
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 vis);
i32 Plug_Plug(PLUG_s *p, i32 a, i32 b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);
extern i16 g_unk00960a2c[];
extern numtx_s numtx_identity;
PLUG_s *Plug_FindNearest(PLUGSYS_s *list, nuvec_s *pos, f32 *out_dist,
                         i32 filter, u32 mask, PLUG_s *only);
void Plug_MakeDrawMtx(struct PLUG_s *plug, NUMTX *matrix);
extern i32 g_unk00960e14;
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count,
                            i32 flags, GameObject_s *object);
void Hint_SetComplete(i32 id);
extern i32 g_unk00960a28;

static i32 FUN_00642e40(f32 *from, GIZMOBLOWUP_s *inner, char *pos, u16 rot,
                        char flag) {
  f32 dist;
  f32 a[3];
  f32 c[3];
  PLUG_s *hit = Plug_FindNearest(WORLD->plug_sys, (nuvec_s *)pos, &dist, 1,
                                 inner->saa, 0);
  if (hit != 0 && dist < hit->radius * hit->radius) {
    if (from != 0) {
      i32 i;
      a[0] = from[0];
      a[1] = from[1] + (f64)0.1f;
      a[2] = from[2];
      i = 0;
      if (g_unk00960a28 > 0) {
        do {
          f32 t = (f32)i / (g_unk00960a28 - 1);
          c[0] = t * (hit->position.x - a[0]) + a[0];
          c[1] = a[1] + t * (hit->position.y - a[1]);
          c[2] = a[2] + (hit->position.z - a[2]) * t;
          AddVariableShotDebrisEffect(
              WORLD->debris_sys->entries[g_unk00960a2c[i]].effect, (nuvec_s *)c,
              1, 0, 0);
          AddVariableShotDebrisEffect(
              WORLD->debris_sys->entries[g_unk00960a2c[i]].effect, (nuvec_s *)a,
              1, 0, 0);
          i++;
        } while (i < g_unk00960a28);
      }
    }
    Plug_MakeDrawMtx(hit, &inner->matrix);
    Plug_Plug(hit, 0, inner->saa);
    hit->blowup_index =
        (i32)((char *)inner - (char *)WORLD->gizmo_blowups) / 300;
    Hint_SetComplete(g_unk00960e14);
    GizmoBlowUp_AddEffects(&hit->position, inner, 0, 3, 0);
    GameAudio_PlaySfx(0x51, &hit->position, 0, 0);
    if (hit->flags & 8) {
      GizmoBlowup_SetVisibility(inner, 1);
    } else {
      GizmoBlowup_SetVisibility(inner, 0);
    }
    inner->flags = (inner->flags & 0x9fffffff) | 0x10010000;
    return 1;
  }
  if (flag == 0) {
    if (g_unk00966720 != 0) {
      NuMtxSetRotationY(&inner->matrix, rot);
      inner->rot_y = rot;
    } else {
      inner->matrix = numtx_identity;
    }
    NuMtxTranslate(&inner->matrix, (nuvec_s *)pos);
    inner->flags = (inner->flags & 0x9fffffff) | 0x800000;
    GizmoBlowup_SetVisibility(inner, 1);
    inner->flags |= 0x10000;
  }
  return 0;
}
struct nuhspecial_s;

struct GAMECAMERA_s;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
i32 qrand(void);
struct PART_s;
void KillPart(struct PART_s *part, i32 reason);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
extern f32 g_unk009ca98c;

// Per-frame hit handling of a thrown part: bounces it, or breaks it (and its
// blowup), then shakes the camera by the impact speed.
void FUN_006430b0(PART_s *obj) {
  f32 speed = NuVecMag(&obj->velocity);
  GIZMOBLOWUP_s *inner = obj->thrown_blowup;
  GameAudio_PlaySfx(0x97, &obj->position, 0, 0);
  if (obj->flags148 & 0x8000) {
    KillPart(obj, 0);
    if (inner != 0) {
      GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    }
  } else if (obj->scale_time >= 3.0f && obj->impact_normal.y > 0.5f) {
    KillPart(obj, 0);
  } else if (inner != 0 && (inner->sa8 & 1)) {
    i32 info = -1;
    NewTerrPlatformsOff();
    if (GameShadow(0, &obj->position, g_unk009ca98c, -1) != 2000000.0) {
      info = ShadowInfo();
      EShadowInfo();
    }
    if (((obj->flags148 & 0x10) ||
         ((u32)info <= 0x1f && (((u32(*)[7])ClimbTypes)[info][0] & 0x40450)) ||
         ((i8)obj->surface219 >= 0 && (i8)obj->surface219 < 0x20 &&
          (((u32(*)[7])ClimbTypes)[(i8)obj->surface219][0] & 0x40450))) &&
        obj->reflection_height < 5.0f) {
      nuvec_s v;
      NuMemCpy(&v, &obj->velocity, 0xc);
      v.y = 0.0f;
      NuVecNorm(&v, &v);
      NuVecScale(&v, &v, (5.0 - obj->reflection_height) * 0.1f);
      NuVecAdd(&obj->velocity, &v, &obj->velocity);
      obj->velocity.y += 0.6f;
      obj->reflection_height += 1.0f;
      return;
    }
    if (obj->reflection_height == 5.0f) {
      obj->reflection_height += 1.0f;
    }
    f32 m[16];
    nuvec_s mn;
    nuvec_s mx;
    NuSpecialGetBounds(&inner->type->animated_special, &mn, &mx);
    NuMemCpy(m, obj, 0x40);
    f32 y = obj->glow_radius + mn.y;
    m[13] -= y;
    NuMemCpy(inner, m, 0x40);
    NuMemCpy(obj, m, 0x40);
    KillPart(obj, 0);
    if (g_unk00ad10a4 != 0 || obj->reflection_height > 5.0f) {
      GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
      GizmoBlowupAddDefaultExplosionDebris(&obj->position);
      GizmoBlowUp_AddEffects(&obj->position, inner, 1, 3, 0);
    }
  }
  if (speed >= 4.0f) {
    speed = 1.0f;
  } else {
    speed *= 0.25;
  }
  if (speed > 0.0f) {
    GameCam_Judder(0, speed * 0.3f, qrand() < 0x8000 ? 0 : 2, &obj->position);
  }
}
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// Draws the object's special on the object's matrix, its bottom lifted to the
// matrix origin.
i32 FUN_006433f0(PART_s *obj) {
  f32 m[16];
  nuvec_s mn;
  nuvec_s mx;
  char *special = (char *)obj->thrown_blowup->type + 0x30;
  NuSpecialGetBounds(special, &mn, &mx);
  NuMemCpy(m, obj, 0x40);
  f32 y = obj->glow_radius + mn.y;
  m[13] -= y;
  NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)m);
  return 0;
}

void FUN_00643460(PART_s *obj) {
  GIZMOBLOWUP_s *inner = obj->thrown_blowup;
  i32 layer = -1;
  i32 info = 0;
  char *pos;
  NewTerrPlatformsOff();
  if (GameShadow(0, (nuvec_s *)(pos = (char *)obj + 0x30), g_unk009ca98c, -1) !=
      2000000.0) {
    info = ShadowInfo();
    layer = EShadowInfo();
  }
  if ((obj->flags148 & 0x10) ||
      ((u32)info <= 0x1f && (((u32(*)[7])ClimbTypes)[info][0] & 0x1001)) ||
      layer == 3 || layer == 6) {
    inner->fdc = 5.0f;
    inner->flags |= 0x800000;
    FUN_00642e40(0, inner, (char *)inner + 0x40, obj->rotation_y, 0);
    GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    GizmoBlowUp_AddEffects((nuvec_s *)pos, inner, 1, 3, 0);
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
    return;
  }
  if (g_unk00ad10a4 == 0 && !(inner->sa8 & 4) && !(inner->flags & 0x40000000)) {
    FUN_00642e40((f32 *)pos, inner, pos, obj->rotation_y, 0);
    return;
  }
  FUN_00642e40((f32 *)pos, inner, pos, obj->rotation_y, 0);
  if ((obj->flags148 & 0x8000) || g_unk00ad10a4 != 0) {
    GizmoBlowUp_AddEffects((nuvec_s *)pos, inner, 0, 0xf, 0);
  }
}

extern "C" f32 EShadY;
extern TERRSURFACE_s LayerTypes[17];
void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);

void FUN_006435c0(PART_s *obj) {
  f32 shady = 2000000.0f;
  NewTerrPlatformsOff();
  nuvec_s *pos = &obj->position;
  f32 ground = GameShadow(0, pos, g_unk009ca98c, -1);
  if (ground != 2000000.0) {
    shady = EShadY;
    if (shady != 2000000.0) {
      i32 layer = EShadowInfo();
      u32 flags;
      if ((u32)layer <= 0x10 && !((flags = obj->flags148) & 0x8000) &&
          obj->transform.m31 < shady) {
        u32 ct = *(volatile u32 *)&LayerTypes[layer].flags;
        if ((ct & 9) != 0 || layer == 9) {
          obj->flags148 = flags | 0x8000;
        }
      }
    }
  }
  PushAway(pos, obj->glow_radius * (f64)0.8f, 0, 0, 0, 0, 0, 3.0f, 5);
  if (obj->scale_time >= 6.0f) {
    GIZMOBLOWUP_s *inner = obj->thrown_blowup;
    if (ground != 2000000.0 && shady == 2000000.0) {
      obj->transform.m31 = ground + obj->glow_radius;
    }
    KillPart(obj, 0);
    if (inner) {
      GizmoBlowupBlowup(inner, 0, -1, 0, 0, 0);
    }
  }
}
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
void QuatInterpolateRotationMatrix(numtx_s *result, numtx_s *first,
                                   numtx_s *second, f32 t);
struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 a);
extern i32 LEGOCONTEXT_SUPERCARRY;

i32 SuperCarry_BlowUp(i32 key, i32 arg) {
  u32 sv[3];
  numtx_s A;
  numtx_s B;
  numtx_s C;
  char *p;
  GameObject_s *b;
  i32 i;
  i32 idx;
  f32 *fa = &A.m00;
  f32 *fb = &B.m00;
  f32 *fc = &C.m00;
  if (key == 0) {
    return 0;
  }
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    b = &Obj[i];
    p = (char *)b + 0x9bc;
    if (!(*(i8 *)(p + 0x1f) == LEGOCONTEXT_SUPERCARRY && *(i32 *)p == key)) {
      continue;
    }
    idx = b->p54->game_character->hand_locators[0];
    if (idx != -1 && b->p50->points_of_interest[idx] != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY(&A, b->start_angle);
        } else {
          A = numtx_identity;
          *(u32 *)&A.m00 = *(u32 *)&b->carry_basis[0].x;
          *(u32 *)&A.m01 = *(u32 *)&b->carry_basis[0].y;
          *(u32 *)&A.m02 = *(u32 *)&b->carry_basis[0].z;
          *(u32 *)&A.m10 = *(u32 *)&b->carry_basis[1].x;
          *(u32 *)&A.m11 = *(u32 *)&b->carry_basis[1].y;
          *(u32 *)&A.m12 = *(u32 *)&b->carry_basis[1].z;
          *(u32 *)&A.m20 = *(u32 *)&b->carry_basis[2].x;
          *(u32 *)&A.m21 = *(u32 *)&b->carry_basis[2].y;
          *(u32 *)&A.m22 = *(u32 *)&b->carry_basis[2].z;
        }
        NuMtxRotateY(&A, b->movement_angle);
        NuMtxTranslate(&A, (nuvec_s *)&b->locator_matrices[idx].m30);
      } else {
        A = b->locator_matrices[idx];
      }
      idx = b->p54->game_character->hand_locators[1];
      if (idx != -1 && b->p50->points_of_interest[idx] != 0) {
        sv[0] = *(u32 *)&A.m30;
        sv[1] = *(u32 *)&A.m31;
        sv[2] = *(u32 *)&A.m32;
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = b->locator_matrices[idx];
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix(&A, &C, &B, 0.5f);
        }
        fa[12] = (b->locator_matrices[idx].m30 + *(f32 *)&sv[0]) * 0.5;
        fa[13] = (b->locator_matrices[idx].m31 + *(f32 *)&sv[1]) * 0.5;
        fa[14] = (b->locator_matrices[idx].m32 + *(f32 *)&sv[2]) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY(&A, b->start_angle);
      } else {
        A = numtx_identity;
        *(u32 *)&A.m00 = *(u32 *)&b->carry_basis[0].x;
        *(u32 *)&A.m01 = *(u32 *)&b->carry_basis[0].y;
        *(u32 *)&A.m02 = *(u32 *)&b->carry_basis[0].z;
        *(u32 *)&A.m10 = *(u32 *)&b->carry_basis[1].x;
        *(u32 *)&A.m11 = *(u32 *)&b->carry_basis[1].y;
        *(u32 *)&A.m12 = *(u32 *)&b->carry_basis[1].z;
        *(u32 *)&A.m20 = *(u32 *)&b->carry_basis[2].x;
        *(u32 *)&A.m21 = *(u32 *)&b->carry_basis[2].y;
        *(u32 *)&A.m22 = *(u32 *)&b->carry_basis[2].z;
      }
      NuMtxRotateY(&A, b->movement_angle);
      NuMtxTranslate(&A, &b->collision_position);
    }
    FUN_00642b70(b);
    b->flags130c |= 0x2000000;
    b->character_context = 0xff;
    NewRumble((nupad_s *)b->p112c->bound_pad, 0.6f, 0);
    GizmoBlowUp_AddEffects((nuvec_s *)&A.m30,
                           (GIZMOBLOWUP_s *)((char *)b->context_object), 0, arg,
                           0);
    return 1;
  }
  return 0;
}

void FUN_00643aa0(GameObject_s *obj, void *m, nuvec_s *out) {
  nuvec_s v;
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  NuVecRotateY(out, &obj->external_force, obj->movement_angle);
  NuSpecialGetBounds(
      &((GIZMOBLOWUP_s *)obj->context_object)->type->animated_special, &mn,
      &mx);
  NuVecSub(&d, &mx, &mn);
  i32 deg;
  if ((d.x + d.z) * (f64)0.1f > d.y) {
    deg = g_unk00966754;
  } else {
    deg = g_unk00966758;
  }
  NuVecScale(&d, &d, 0.5f);
  u16 s9ca = obj->start_angle;
  mn.x = -d.x;
  mn.y = -d.y;
  mn.z = -d.z;
  mx.x = d.x;
  mx.y = d.y;
  mx.z = d.z;
  if (s9ca == 0) {
    NuMtxSetRotationX((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
    NuVecMtxTransform(&v, &mx, (numtx_s *)m);
    NuVecSub(&v, &v, &mx);
    NuVecRotateY(&v, &v, obj->movement_angle);
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x4000) {
    NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, (numtx_s *)m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, obj->movement_angle - 0xc000);
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x8000) {
    NuMtxSetRotationX((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, (numtx_s *)m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, obj->movement_angle - 0x8000);
    NuVecAdd(out, out, &v);
  } else {
    NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
    NuVecMtxTransform(&v, &mx, (numtx_s *)m);
    NuVecSub(&v, &v, &mx);
    NuVecRotateY(&v, &v, obj->movement_angle - 0x4000);
    NuVecAdd(out, out, &v);
  }
  NuMtxRotateY((numtx_s *)m, s9ca);
}

void FUN_00643d10(GameObject_s *obj, f32 *out, f32 offset) {
  GAMECHARACTERDATA_s *p = obj->p54->game_character;
  i32 a = p->hand_locators[0];
  if (a != -1 && obj->p50->points_of_interest[a] != 0) {
    u32 *s = (u32 *)&obj->locator_matrices[a].m30;
    ((u32 *)out)[0] = s[0];
    ((u32 *)out)[1] = s[1];
    ((u32 *)out)[2] = s[2];
    i32 b = obj->p54->game_character->hand_locators[1];
    if (b != -1 && obj->p50->points_of_interest[b] != 0) {
      GameObject_s *t = (GameObject_s *)((char *)obj + (b << 6));
      out[0] = (t->locator_matrices[0].m30 - out[0]) * 0.5 + out[0];
      out[1] = (t->locator_matrices[0].m31 - out[1]) * 0.5 + out[1];
      out[2] = (t->locator_matrices[0].m32 - out[2]) * 0.5 + out[2];
    }
  } else {
    ((u32 *)out)[0] = *(u32 *)&obj->collision_position.x;
    ((u32 *)out)[1] = *(u32 *)&obj->collision_position.y;
    ((u32 *)out)[2] = *(u32 *)&obj->collision_position.z;
  }
  if (offset != 0.0f) {
    out[0] = NuSinApprox(obj->movement_angle) * offset + out[0];
    out[2] = NuCosApprox(obj->movement_angle) * offset + out[2];
  }
}

void FUN_00643e20(GameObject_s *obj, f32 *out, f32 *add) {
  f32 v[3];
  ((u32 *)out)[0] = *(u32 *)&obj->collision_position.x;
  ((u32 *)out)[1] = *(u32 *)&obj->collision_position.y;
  ((u32 *)out)[2] = *(u32 *)&obj->collision_position.z;
  FUN_00643d10(obj, out, 0.0f);
  if (g_unk00966720 != 0) {
    if (add != 0) {
      NuVecRotateY((nuvec_s *)v, &obj->launch_origin, obj->movement_angle);
      NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
    }
    NuVecRotateY((nuvec_s *)v, &obj->external_force, obj->movement_angle);
    NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
  }
}
extern AddPartParams Default_ADDPART;
extern i32 g_unk00960e10;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 FUN_006433f0(PART_s *obj);
extern f32 FRAMETIME;

// Throws a part (hat/shield style) from the object, placing it on the matrix
// of the object's first or second attach node and aiming it by mode.
void FUN_00643ec0(GameObject_s *obj, i32 mode) {
  numtx_s A;
  numtx_s B;
  numtx_s C;
  f32 *fa = &A.m00;
  f32 *fb = &B.m00;
  f32 *fc = &C.m00;
  nuvec_s offset;
  nuvec_s pos;
  nuvec_s vel;
  f32 h;
  f32 speed;
  i32 idx[2];
  Unk00ad1080 *e = SuperCarry_FindCoopCarryByObj(obj);
  if (e != 0 && e->busy != 0) {
    return;
  }
  if ((obj->b1fc & 0x80) && mode == 0) {
    Hint_SetComplete(g_unk00960e10);
  }
  obj->context_variant_flags |= 0x20000000;
  idx[0] = obj->p54->game_character->hand_locators[0];
  if (mode == 2) {
    numtx_s R;
    nuvec_s v;
    nuvec_s w;
    FUN_00643aa0(obj, &A, &v);
    FUN_00643d10(obj, &w.x, 0.0f);
    NuVecAdd(&w, &w, &v);
    NuMtxSetRotationY(&R, obj->start_angle + obj->movement_angle);
    A = R;
    fa[12] = w.x;
    fa[13] = w.y;
    fa[14] = w.z;
  } else {
    if (idx[0] != -1 && obj->p50->points_of_interest[idx[0]] != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY(&A, obj->start_angle);
        } else {
          A = numtx_identity;
          *(nuvec_s *)&A.m00 = obj->external_force;
          *(nuvec_s *)&A.m10 = obj->launch_origin;
          *(nuvec_s *)&A.m20 = obj->v964;
        }
        NuMtxRotateY(&A, obj->movement_angle);
        NuMtxTranslate(&A, (nuvec_s *)&obj->locator_matrices[idx[0]].m30);
      } else {
        A = obj->locator_matrices[idx[0]];
      }
      idx[1] = obj->p54->game_character->hand_locators[1];
      if (idx[1] != -1 && obj->p50->points_of_interest[idx[1]] != 0) {
        pos = *(nuvec_s *)&fa[12];
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = obj->locator_matrices[idx[1]];
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix(&A, &C, &B, 0.5f);
        }
        fa[12] = (obj->locator_matrices[idx[1]].m30 + pos.x) * 0.5;
        fa[13] = (obj->locator_matrices[idx[1]].m31 + pos.y) * 0.5;
        fa[14] = (obj->locator_matrices[idx[1]].m32 + pos.z) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY(&A, obj->start_angle);
      } else {
        A = numtx_identity;
        *(nuvec_s *)&A.m00 = obj->external_force;
        *(nuvec_s *)&A.m10 = obj->launch_origin;
        *(nuvec_s *)&A.m20 = obj->v964;
      }
      NuMtxRotateY(&A, obj->movement_angle);
      NuMtxTranslate(&A, &obj->collision_position);
    }
    if (g_unk0096671c != 0) {
      if (g_unk00966720 != 0) {
        NuVecRotateY(&offset, &obj->external_force, obj->movement_angle);
        NuMtxTranslate(&A, &offset);
      }
    } else {
      *(nuvec_s *)&B.m00 = obj->external_force;
      *(nuvec_s *)&B.m10 = obj->launch_origin;
      *(nuvec_s *)&B.m20 = obj->v964;
      pos = *(nuvec_s *)&A.m30;
      NuMtxMulR(&A, &B, &A);
      *(nuvec_s *)&A.m30 = pos;
    }
  }
  h = GameShadow(0, (nuvec_s *)&fa[12], 1.0f, -1);
  if (h != 2000000.0) {
    if (fa[13] < h) {
      fa[13] = h + (f64)0.1f;
    }
  }
  AddPartParams part = Default_ADDPART;
  part.matrix = &A;
  if (mode == 0) {
    ((GIZMOBLOWUP_s *)obj->context_object)->flags |= 0x40000000;
    speed = g_unk00966704;
  } else if (mode == 1) {
    speed = g_unk0096670c;
  } else {
    speed = g_unk00966710;
  }
  vel.x = NuSinApprox(obj->facing_angle) * speed;
  vel.z = NuCosApprox(obj->facing_angle) * speed;
  if (mode == 3) {
    vel.y = g_unk00966714;
  } else {
    vel.y = g_unk00966708;
  }
  part.velocity = &vel;
  {
    GIZMOBLOWUP_s *g = (GIZMOBLOWUP_s *)obj->context_object;
    part.special = (nuhspecial_s *)(*(i32 *)&g->type + 0x30);
    part.end_radius = g->fb4;
    part.flags = 0x8011;
    part.start_radius = part.end_radius;
    if (g_unk00ad10a4 != 0 || (g->sa8 & 4)) {
      part.flags = 0x8111;
    }
  }
  part.time_step = FRAMETIME;
  part.gravity = g_unk00966718;
  part.owner = obj;
  part.bounce = 0.5f;
  part.update_fn = (void (*)(PART_s *))&FUN_006435c0;
  part.impact_fn = (void (*)(PART_s *))&FUN_006430b0;
  part.kill_fn = (void (*)(PART_s *, int))&FUN_00643460;
  part.lighting_data = (AddPartLightData *)&obj->lighting_packet;
  part.draw_fn = (int (*)(PART_s *))&FUN_006433f0;
  PART_s *ps = AddPart(&part);
  if (ps != 0) {
    ps->force_flags = ObjHitObj_Flags(obj);
    ps->force_flags = *(u32 *)&obj->big_jump_destination;
    ps->rotation_y = obj->start_angle + obj->movement_facing_angle;
  }
  GameAudio_PlaySfx(0x91, &obj->collision_position, 0, 0);
}
i32 ObjLandReady(GameObject_s *obj);

i32 FUN_00644560(GameObject_s *obj, i32 flag) {
  if ((*(i32(*(*))(char *)) & CanSuperCarryFn) != 0 &&
      (*(i32(*(*))(char *)) & CanSuperCarryFn)((char *)obj) != 0 &&
      (obj->b1fc & 0x80)) {
    if (flag == 0 || (obj->ground_flags != 0 && ObjLandReady(obj) != 0)) {
      return 1;
    }
  }
  return 0;
}
u16 SeekRot(u16 current, u16 target, f32 rate);

extern "C" void PlatOnOff(i32 index, i32 enabled);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlayGruntSfx(GameObject_s *object);

extern void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
extern i16 g_unk0096197c;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
i32 FUN_005f5350(GameObject_s *obj, struct Unk5f5350TgtA *a,
                 struct Unk5f5350TgtB *b);
Unk00ad1080 *Unk_00642ac0(void *p);
extern GameObject_s *player;
extern GameObject_s *player2;

static __inline Unk00ad1080 *SCSlot_Alloc() {
  for (i32 i = 0; i < 1; i++) {
    if (!g_unk00ad1080[i].active)
      return &g_unk00ad1080[i];
  }
  return 0;
}
u32 FUN_00642c00(GameObject_s *obj, void *special, u16 target, f32 *out,
                 f32 *out2, i16 *rot, f32 *size);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

static __forceinline i32 SuperCarry_Walk(GameObject_s *obj, u16 angle,
                                         f32 speed) {
  obj->target_velocity.x = NuSinApprox(angle) * speed;
  obj->target_velocity.z = NuCosApprox(angle) * speed;
  return 0;
}
static char *FUN_00644ab0(GameObject_s *obj, WORLDINFO_s *w, GIZMOBLOWUP_s *p2);

void SuperCarry_PickUpBlowUp(GameObject_s *obj) {
  ((SUPERCARRYOBJ_s *)obj->techno)->flags122 |= 1;
  ((SUPERCARRYOBJ_s *)obj->techno)->flags |= 0x20000000;
  obj->context_variant_flags &= ~0x20000000;
  ((SUPERCARRYOBJ_s *)obj->techno)->flags &= ~0x800000;
  ((SUPERCARRYOBJ_s *)obj->techno)->flags &= ~0x4000;
  PlatOnOff(((SUPERCARRYOBJ_s *)obj->techno)->platform, 0);
  NewBuzzFrames((nupad_s *)obj->p112c->bound_pad, 1, 0);
  GameAudio_PlaySfx(0x92, &((SUPERCARRYOBJ_s *)obj->techno)->pos, 0, 0);
  PlayGruntSfx(obj);
}
extern GameObject_s *Player[8];

void FUN_00644650(struct CreditsObj_s *obj) {
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    for (i32 i = 0; i < g_unk00ab3988; i++) {
      GameObject_s *p = Player[i];
      if (p != 0 && (p->flags1fc & 1) != 0 && (p->flags1fc & 0x1000) != 0 &&
          p->character_context == LEGOCONTEXT_SUPERCARRY) {
        if (p->blowup != 0) {
          p->blowup->flags &= ~0x20000000;
          p->blowup->flags &= ~0x40000000;
          p->blowup->flags |= 0x800000;
          GizmoBlowup_SetVisibility(p->blowup, 1);
        }
        p->character_context = -1;
      }
    }
  }
}
extern i16 LEGOACT_SUPERCARRY_IDLE;

void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate) {
  f32 f = 0.0f;
  Unk00ad1080 *s = 0;
  i32 idx = -1;
  i32 angle;
  if ((obj->p54->game_character->flags148 & 0x80000000) && (blowup->sa8 & 4))
    return;
  obj->context_variant_flags &= 0xdfffffff;
  GameObject_s *other = player;
  if (other == obj)
    other = player2;
  if (!(blowup->sa8 & 2) && other &&
      other->character_context == LEGOCONTEXT_SUPERCARRY &&
      (GIZMOBLOWUP_s *)other->context_object == blowup)
    return;
  if (FUN_005f5350(obj, (struct Unk5f5350TgtA *)blowup, 0))
    return;
  if (blowup->sa8 & 2) {
    s = Unk_00642ac0(blowup);
    if (s) {
      if (s->p[0]) {
        if (s->p[1])
          return;
      }
      idx = (s->p[0] == 0);
      if (idx != -1) {
        angle = s->p[idx]->start_angle;
        goto have_angle;
      }
    } else {
      s = SCSlot_Alloc();
      if (s == 0)
        return;
      s->active = 1;
      s->p[0] = obj;
      s->blowup = (void *)blowup;
    }
  }
  angle = (u16)NuAtan2D(blowup->matrix.m20, blowup->matrix.m22);
have_angle:
  if (g_unk00966720) {
    u16 r = FUN_00642c00(obj, &blowup->type->animated_special, angle,
                         &obj->external_force.x, &obj->launch_origin.x,
                         (i16 *)&obj->start_angle, &f);
    if (idx == -1) {
      obj->movement_facing_angle = r - obj->start_angle;
    } else {
      obj->movement_facing_angle = -s->p[idx]->movement_facing_angle;
      obj->start_angle = -s->p[idx]->start_angle;
    }
  } else {
    NuMtxRotateY(&blowup->matrix, 0x8000 - obj->movement_facing_angle);
    obj->external_force = (*(nuvec_s *)&blowup->matrix.m00);
    obj->launch_origin = (*(nuvec_s *)&blowup->matrix.m10);
    obj->v964 = (*(nuvec_s *)&blowup->matrix.m20);
  }
  if (s) {
    if (idx != -1) {
      s->p[idx == 0] = obj;
      s->busy = 1;
    } else {
      s->f4 = f;
    }
  }
  obj->character_context = (u8)LEGOCONTEXT_SUPERCARRY;
  obj->context_variant_flags &= 0xffbfffbf;
  obj->context_object = (void *)blowup;
  obj->force_target = 0;
  obj->action_movement_state = 0;
  blowup->flags &= 0xefffffff;
  f32 *pos = &((GIZMOBLOWUP_s *)obj->context_object)->mid_position.x;
  if (immediate == 0 && g_unk0096197c != -1 &&
      obj->p50->animations[g_unk0096197c] != 0) {
    obj->context_phase = 0;
    obj->context_animation = g_unk0096197c;
    f32 d =
        AnimDuration(obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
    obj->context_timer = d;
    if (d <= 0.0f)
      obj->context_timer = 0.5f;
    obj->movement_facing_angle = NuAtan2D(pos[0] - obj->collision_position.x,
                                          pos[2] - obj->collision_position.z);
  } else {
    obj->context_phase = 2;
    obj->context_animation = LEGOACT_SUPERCARRY_IDLE;
    obj->context_timer = 0.0f;
    if (immediate == 0) {
      if (!(blowup->sa8 & 2) || idx != -1)
        SuperCarry_PickUpBlowUp(obj);
    }
  }
  GAMECHARACTERDATA_s *p24 = obj->p54->game_character;
  if (p24->flags13c & 0x100)
    obj->f988 = p24->turn_rate;
  else
    obj->f988 = 0.5f;
}
extern i16 LEGOACT_SUPERCARRY_WALK;

extern nuvec_s v001;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type);

static char *FUN_00644ab0(GameObject_s *obj, WORLDINFO_s *w,
                          GIZMOBLOWUP_s *p2) {
  struct {
    f32 best;
    char *found;
  } res;
  nuvec_s dv;
  nuvec_s rot;
  GIZMOBLOWUP_s *e;
  i32 i;
  res.best = 100000.0f;
  NuVecRotateY(&rot, &v001, obj->movement_facing_angle);
  e = w->gizmo_blowups;
  i = 0;
  res.found = 0;
  if (e == 0)
    goto done;
  i32 n = w->gizmo_blowup_count;
  if (i < n) {
    do {
      if (p2 != 0) {
        e = p2;
        i = n;
      }
      u32 fl = e->flags;
      if ((fl & 1) == 0 && (fl & 0x800000) != 0 && (fl & 0x4000) != 0 &&
          (fl & 0x8000) != 0 && (e->sa8 & 5) != 0 &&
          (e->platform_id == -1 || obj->s15b8 != e->platform_id)) {
        u32 pf = obj->p54->game_character->flags148;
        PLAYERITEMTYPE_s *it;
        if (((pf & 0x80000000) == 0 || (e->sa8 & 4) == 0) &&
            ((pf & 0x200) == 0 || (obj->flags1418 & 0x400000) != 0 ||
             (it = PlayerItemType_FindFromIx(e->type->b106)) == 0 ||
             (it->flags & 0x200000) == 0) &&
            ((e->sa8 & 4) == 0 ||
             (it = PlayerItemType_FindFromIx(e->type->b106)) == 0 ||
             PlayerItems_DontPickUpItemType(obj, it) == 0) &&
            !(e->bounds_min.y > obj->upper_position.y)) {
          f32 d = NuVecDistSqr(&e->mid_position, &obj->collision_position, &dv);
          if (d < res.best) {
            f32 r = obj->radius + e->fb4 + 0.25;
            if (d < r * r) {
              if (dv.x * rot.x + dv.z * rot.z > 0.0) {
                res.best = d;
                res.found = (char *)e;
              } else if ((e->sa8 & 4) != 0) {
                f32 t = d * 2.0f;
                if (t < res.best) {
                  res.best = t;
                  res.found = (char *)e;
                }
              }
            }
          }
        }
      }
      n = w->gizmo_blowup_count;
      i++;
      e++;
    } while (i < n);
  }
  if (Player[0] != 0 && Player[1] != 0 &&
      (obj == Player[0] || obj == Player[1])) {
    GameObject_s *o = Player[obj->b24c == 0];
    if (o->character_context == LEGOCONTEXT_SUPERCARRY) {
      e = (GIZMOBLOWUP_s *)o->context_object;
      if ((e->sa8 & 2) != 0) {
        f32 d = NuVecDistSqr(&e->mid_position, &obj->collision_position, &dv);
        if (d < res.best) {
          f32 r = obj->radius + e->fb4 + 0.25;
          if (d < r * r && rot.z * dv.z + rot.x * dv.x > 0.0) {
            res.found = (char *)e;
          }
        }
      }
    }
  }
done:
  return res.found;
}

i32 FUN_00644dc0(GameObject_s *obj, f32 speed, u16 target) {
  Unk00ad1080 *s = SuperCarry_FindCoopCarryByObj(obj);
  obj->target_velocity.x = 0.0f;
  obj->target_velocity.z = 0.0f;
  if (s != NULL) {
    if (s->busy == 0) {
      obj->target_velocity.x = 0.0f;
      obj->target_velocity.y = 0.0f;
      obj->target_velocity.z = 0.0f;
    } else {
      i32 k = obj != s->p[0];
      f32 half;
      f32 dist;
      nuvec_s d;
      if (obj->b1fc & 0x80) {
        dist = NuFabs(NuVecDist(&s->p[k]->collision_position,
                                &s->p[k == 0]->collision_position, &d));
        NuAtan2D(-d.x, -d.z);
        half = obj->p54->game_character->run_speed * 0.5f;
        if (speed > 0.0f) {
          if (dist > s->f4 + 0.12f) {
            return SuperCarry_Walk(obj, NuAtan2D(-d.x, -d.z), half);
          } else if (s->f4 + 0.1f > dist) {
            return SuperCarry_Walk(obj, NuAtan2D(d.x, d.z), half);
          } else {
            obj->target_velocity.x =
                NuSinApprox(obj->p112c->input_angle) * half;
            obj->target_velocity.z =
                NuCosApprox(obj->p112c->input_angle) * half;
            return 0;
          }
        } else {
          obj->target_velocity.x = 0.0f;
          obj->target_velocity.y = 0.0f;
          obj->target_velocity.z = 0.0f;
        }
      } else {
        GameObject_s *other = s->p[k == 0];
        dist = NuFabs(NuVecDist(&obj->collision_position,
                                &other->collision_position, &d));
        half = obj->p54->game_character->run_speed * 0.5f;
        if (dist > s->f4 + 0.12f) {
          return SuperCarry_Walk(obj, NuAtan2D(-d.x, -d.z), half);
        } else if (s->f4 + 0.1f > dist) {
          return SuperCarry_Walk(obj, NuAtan2D(d.x, d.z), half);
        } else if (other->p112c->input_magnitude == 0.0f) {
          obj->target_velocity.x = 0.0f;
          obj->target_velocity.y = 0.0f;
          obj->target_velocity.z = 0.0f;
        }
      }
      return 0;
    }
  }
  if (speed > 0.0f) {
    f32 spd;
    u16 a;
    if (obj->context_phase == 3 && obj->context_animation != -1 &&
        obj->p50->animations[obj->context_animation] != NULL) {
      spd = AnimSpeedZ(obj->p50, obj->context_animation);
      if (spd <= 0.0f) {
        spd = obj->p54->game_character->run_speed * 0.5f;
      }
    } else if (obj->context_phase == 3) {
      spd = obj->p54->game_character->run_speed * 0.5f;
    } else if (obj->context_phase == 6) {
      if ((i16)LEGOACT_SUPERCARRY_WALK != 0 &&
          obj->p50->animations[(i16)LEGOACT_SUPERCARRY_WALK] != NULL) {
        spd = AnimSpeedZ(obj->p50, (i16)LEGOACT_SUPERCARRY_WALK);
      } else {
        spd = obj->p54->game_character->run_speed * 0.5f;
      }
    } else {
      spd = 0.0f;
    }
    if ((obj->context_variant_flags & 0x400000) != 0 &&
        obj->force_target != NULL) {
      a = target;
    } else {
      a = obj->facing_angle;
    }
    if (spd > 0.0f) {
      obj->target_velocity.x = NuSinApprox(a) * spd;
      obj->target_velocity.z = NuCosApprox(a) * spd;
    }
  } else if (s != NULL && s->busy != 0 && !(obj->b1fc & 0x80)) {
    GameObject_s *other = s->p[obj == s->p[0]];
    if (other->p112c->input_magnitude != 0.0f) {
      obj->target_velocity = other->target_velocity;
    }
  }
  return 0;
}

i32 FUN_006451c0(GameObject_s *obj, i32 target) {
  u8 mode = obj->context_phase;
  if (mode == 0) {
    obj->movement_angle = obj->facing_angle =
        SeekRot(obj->facing_angle, obj->movement_facing_angle, 12.0f);
  } else if (mode == 5) {
    GameObject_s *o = obj->force_target;
    if (o != 0)
      obj->movement_facing_angle =
          NuAtan2D(o->collision_position.x - obj->collision_position.x,
                   o->collision_position.z - obj->collision_position.z);
    obj->movement_angle = obj->facing_angle =
        SeekRot(obj->facing_angle, obj->movement_facing_angle, 8.0f);
  } else {
    if (mode != 2 && mode != 3 && mode != 6)
      return 1;
    Unk00ad1080 *s = SuperCarry_FindCoopCarryByObj(obj);
    if (s != 0) {
      if (s->busy == 0)
        return 1;
      u32 k = (obj != s->p[0]);
      nuvec_s d;
      NuVecDist(&s->p[k]->collision_position, &s->p[k == 0]->collision_position,
                &d);
      i32 a = NuAtan2D(-d.x, -d.z);
      obj->facing_angle = (u16)a;
      if (obj->p112c->input_magnitude > 0.0f)
        obj->facing_angle =
            TurnRot(a, target, (i32)(obj->f988 * 16384.0 * 8.0), 0);
      obj->movement_angle =
          SeekRot(obj->movement_angle, obj->facing_angle, 10.0f);
      obj->movement_facing_angle = obj->facing_angle;
      return 0;
    }
    GameObject_s *o;
    if ((obj->context_variant_flags & 0x400000) != 0 &&
        (o = obj->force_target) != 0) {
      u16 a = NuAtan2D(o->position.x - obj->position.x,
                       o->position.z - obj->position.z);
      obj->facing_angle =
          TurnRot(obj->facing_angle, a, (i32)(obj->f988 * 16384.0 * 8.0), 0);
      obj->movement_angle =
          SeekRot(obj->movement_angle, obj->facing_angle, 10.0f);
      obj->movement_facing_angle = obj->facing_angle;
      return 1;
    } else {
      if (obj->p112c->input_magnitude > 0.0f) {
        obj->facing_angle = TurnRot(obj->facing_angle, target,
                                    (i32)(obj->f988 * 16384.0 * 8.0), 0);
      }
    }
    obj->movement_angle =
        SeekRot(obj->movement_angle, obj->facing_angle, 10.0f);
    obj->movement_facing_angle = obj->facing_angle;
  }
  return 1;
}

i32 SuperCarry_PutDownDrop = 1;
f32 SUPERCARRY_JUMPSPEED = 1.4f;
f32 g_unk0096672c = 2.0f; // boss lock-on range
f32 g_unk00966730 = 2.5f; // boss lock-off range
f32 g_unk00966734[4] = {1.0f, 1.0f, 1.0f, 1.0f};
f32 g_unk00966744 = 1.0f;
f32 g_unk00966748 = 0.5f;
i32 g_unk00966750 = 5599;
u16 g_unk00966754 = 70;
u16 g_unk00966758 = 10;
i32 g_unk00ad10a8 = 0; // SuperCarry_UseActionButton
i32 g_unk00ad10ac = 0; // throwing allowed
i32 g_unk00ad10b0 = 0; // bashing allowed
i32 g_unk00ad10b4 = 0; // jumping allowed
i32 g_unk00ad10b8 = 0;
i32 g_unk00ad10bc = 0;
u32 g_unk00ad10c0 = 0;

struct Unk645490Tech {
  char pad0[0xa0];
  u32 fa0;
  char pad1[0x122 - 0xa4];
  u8 b122;
};

void FUN_00643ec0(GameObject_s *obj, i32 mode);

extern ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a95800;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

extern u32 g_unk009623b4;

void FUN_00643e20(GameObject_s *obj, f32 *out, f32 *add);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);

struct Unk006458d0Techno {
  numtx_s mtx; // 0x00
  u8 pad40[0x58 - 0x40];
  nuvec_s v58; // 0x58
  u8 pad64[0xb0 - 0x64];
  char *type; // 0xb0, special lives at +0x30
};

extern i32 g_unk0096671c;
extern i32 dco_locatorposonly;

void FUN_00643aa0(GameObject_s *obj, void *m, nuvec_s *out);
void FUN_00643d10(GameObject_s *obj, f32 *out, f32 offset);
void QuatInterpolateRotationMatrix(NUMTX *result, NUMTX *first, NUMTX *second,
                                   f32 fraction);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj,
                           i32 object_id, nuhspecial_s *special, i32 locator,
                           i32 second_locator, numtx_s *joints, i32 reflect,
                           u32 layers, numtx_s *rotation, nuvec_s *translation,
                           f32 scale, f32 scale_y, i32 flags, numtx_s *out);

struct ANIMPACKET_s;
struct GameObject_s;

extern u32 g_unk0095f728; // jump button
extern u32 g_unk0095f72c; // action button
extern u32 g_unk0095f730; // special button
extern i32 g_unk00960e0c;
extern i32 g_unk00960e44;
extern i16 LEGOACT_SUPERCARRY_THROW;
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
extern i16 LEGOACT_SUPERCARRY_BASH;
extern i16 LEGOACT_SUPERCARRY_JUMP;
extern i16 LEGOACT_SUPERCARRY_LAND;
extern i16 g_unk0096199c; // falling
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
extern f32 PUNCHGAP;
extern i32 g_unk009cb0d4; // objopponent_ignoreaiopponent
extern i32 (*CanSuperCarryFn)(GameObject_s *object);
extern i32 g_unk00ad10a4;
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 a, i32 b);
GameObject_s *ObjOpponent(GameObject_s *object, f32 range, f32 extra_radius,
                          i32 allow_untargeted, i32 mode, i32 player_filter);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
void PlayJumpSfx(GameObject_s *object, i32 type);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);
GameObject_s *FindNearestBoss(nuvec_s *position, f32 range,
                              GameObject_s *exclude);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action,
                         u8 action2, f32 parameter);
i32 FUN_0062b910(WORLDINFO_s *world, GameObject_s *obj);
bool IsUnk0062bf50Clear(struct Unk0062bf50 *p, i32 item);
struct Unk0062bff0Target *FUN_0062bff0(struct Unk0062bff0Obj *o);
void FUN_0062c880(GameObject_s *obj, i32 a, i32 b);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 gap);
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate);

#define HAS_ANIM(object, action) (((object)->p50->animations)[action] != 0)

// The bits of GameObject_s 0x1fc and 0x9e4 this file tests one at a time.
struct CarryFlags1fc {
  u32 : 7;
  u32 active_player : 1; // bit 7
  u32 : 24;
};
struct CarryFlags9e4 {
  u32 : 6;
  u32 event_done : 1; // bit 6
  u32 : 8;
  u32 fell : 1; // bit 15
  u32 : 6;
  u32 has_boss_target : 1; // bit 22
  u32 : 9;
};

extern GIZMOBLOWUPTYPE_s *g_unk00ac739c;

i32 SuperCarry_Carrying(GameObject_s *object) {
  if (LEGOCONTEXT_SUPERCARRY != -1 &&
      object->character_context == LEGOCONTEXT_SUPERCARRY) {
    if (object->context_phase == 2 || object->context_phase == 3 ||
        object->context_phase == 6)
      return 1;
  }
  return 0;
}

void SuperCarry_Release(GameObject_s *object) {
  GameObject_s *o = object;
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    if (o->character_context == LEGOCONTEXT_SUPERCARRY) {
      Unk645490Tech *t = (Unk645490Tech *)o->context_object;
      if (t != 0 && (t->b122 & 1) && (t->fa0 & 0x50800000) == 0 &&
          (o->context_variant_flags & 0x20000000) == 0) {
        FUN_00642b70(o);
        FUN_00643ec0(o, 1);
        o->character_context = (char)0xff;
      }
    }
  }
}

i32 FUN_006454f0(void) { return g_unk00ad10b8 != 0; }

GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object,
                                       GIZMOBLOWUPTYPE_s *type) {
  if (LEGOCONTEXT_SUPERCARRY != -1 &&
      object->character_context == LEGOCONTEXT_SUPERCARRY && type != 0) {
    // 0x9bc holds the carried blowup while super-carrying.
    GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)object->techno;
    if (blowup != 0 && blowup->type == type && object->context_phase != 4 &&
        object->context_phase != 1)
      return blowup;
  }
  return 0;
}

void *AddPulseGameMsg(void *position, f32 intensity) {
  ADDGAMEMSG msg;
  msg = AddGameMsg_Default;
  msg.scale = 2.5f;
  msg.text = g_unk00a95800;
  msg.position = (nuvec_s *)position;
  msg.flags = 0x87;
  msg.b4f = 4;
  msg.alpha =
      (u8)(i32)((f32)(u8)(i32)(NuSinApprox(
                                   (u16)(i32)(NuFmod(
                                                  GameTimer
                                                      .time_elapsed_mod_seconds,
                                                  0.5f) *
                                              2.0f * 65536.0f)) *
                                   48.0 +
                               80.0) *
                intensity);
  return AddGameMsg(&msg);
}

void FUN_00645660(GameObject_s *obj, i32 unused) {
  GIZMOBLOWUP_s *item = obj->blowup;
  nuvec_s out, add, diff, mx, mn, pt;
  if (LEGOCONTEXT_SUPERCARRY == -1)
    return;
  if (obj->character_context != LEGOCONTEXT_SUPERCARRY)
    return;
  if (item == 0)
    return;
  if (obj->context_phase == 0)
    return;
  nuvec_s *pos = &obj->collision_position;
  FUN_00643e20(obj, &out.x, &add.x);
  NuSpecialGetBounds(&item->type->animated_special, &mn, &mx);
  pt.y = mn.y;
  if (obj->start_angle != 0 && obj->start_angle != 0x8000) {
    f32 t;
    NuVecRotateY(&mn, &mn, 0x4000);
    NuVecRotateY(&mx, &mx, 0x4000);
    t = mn.z;
    mn.z = mx.z;
    mx.z = t;
  }
  g_unk00ad10c0 = g_unk00ad10c0 + 1;
  switch (g_unk00ad10c0 % 3) {
  case 0:
    pt.x = mn.x;
    pt.z = (mx.z - mn.x) * (f64)0.65f + mn.z;
    break;
  case 1:
    pt.x = mx.x;
    pt.z = (mx.z - mn.x) * (f64)0.65f + mn.z;
    break;
  case 2:
    pt.x = (mx.x - mn.x) * 0.5 + mn.x;
    pt.z = mx.z * (f64)1.2f;
    break;
  }
  NuVecRotateY(&pt, &pt, -obj->start_angle);
  NuVecMtxTransform(&pt, &pt, &item->matrix);
  NuVecAdd(&pt, &pt, &add);
  PushAway(&add, 0.1f, 0, 0, 0, (i32)&obj, 1, 10.0f, 5);
  if (obj->flags1fc & 0x80) {
    NuVecSub(&diff, &pt, pos);
    NuVecMag(&diff);
    if (NewRayCastScaleYMask(&obj->collision_position, &diff, 0.0f, 1.0f, 0,
                             g_unk009623b4 | 0x1f) != 0) {
      NuVecAdd(&diff, pos, &diff);
      PushAway(&diff, 10.0f, 0, 0, (i32)obj, 0, 0, 10.0f, 1);
    }
  }
}

void FUN_006458d0(GameObject_s *obj) {
  if (!(obj->flags130c & 0x2000000)) {
    if (LEGOCONTEXT_SUPERCARRY == -1 ||
        obj->character_context != LEGOCONTEXT_SUPERCARRY)
      return;
    if (!((obj->context_phase == 0 && (obj->context_variant_flags & 0x40)) ||
          (obj->context_phase == 1 && !(obj->context_variant_flags & 0x40)) ||
          obj->context_phase == 2 || obj->context_phase == 3 ||
          obj->context_phase == 6 || obj->context_phase == 7 ||
          (obj->context_phase == 4 && !(obj->context_variant_flags & 0x40)) ||
          (obj->context_phase == 5 && !(obj->context_variant_flags & 0x40))))
      return;
  }
  Unk00ad1080 *slot = SuperCarry_FindCoopCarryByObj(obj);
  numtx_s mtx;
  nuvec_s off;
  nuvec_s v;
  if (g_unk00966720 != 0) {
    FUN_00643aa0(obj, &mtx, &off);
    if (slot != 0) {
      nuvec_s pos;
      GameObject_s *other = slot->p[0] != obj ? slot->p[0] : slot->p[1];
      NuVecSub(&v, (nuvec_s *)&obj->locator_matrices[1].m30,
               (nuvec_s *)&obj->locator_matrices[0].m30);
      NuVecScale(&v, &v, 0.5f);
      NuVecAdd(&v, (nuvec_s *)&obj->locator_matrices[0].m30, &v);
      if (slot->busy == 0) {
        pos.y = v.y;
        f32 len = slot->f4 + (f64)0.1f;
        f32 c = NuSinApprox(obj->movement_angle + 0x4000);
        f32 s = NuSinApprox(obj->movement_angle);
        pos.x = 0.0f * c + v.x + len * s;
        pos.z = len * c + v.z - 0.0f * s;
        pos.y = GameShadow(0, &pos, g_unk009ca98c, 0);
        slot->position = pos;
      } else {
        NuVecSub(&pos, (nuvec_s *)&other->locator_matrices[1].m30,
                 (nuvec_s *)&other->locator_matrices[0].m30);
        NuVecScale(&pos, &pos, 0.5f);
        NuVecAdd(&pos, (nuvec_s *)&other->locator_matrices[0].m30, &pos);
      }
      f32 ratio = (v.y - pos.y) / slot->f4;
      g_unk00966750 = (i16)NuASin(ratio);
      off.y -= (v.y - pos.y) * 0.5;
      NuMtxRotateX(&mtx, g_unk00966750);
      ((Unk006458d0Techno *)obj->techno)->v58 = pos;
      ((Unk006458d0Techno *)obj->techno)->v58.y = v.y;
      ((Unk006458d0Techno *)obj->techno)->mtx = mtx;
    }
  } else {
    mtx = numtx_identity;
    nuvec_s *r = &obj->external_force;
    *(nuvec_s *)&mtx.m00 = *r;
    *(nuvec_s *)&mtx.m10 = r[1];
    *(nuvec_s *)&mtx.m20 = r[2];
  }
  if (g_unk0096671c != 0) {
    NuMtxRotateY(&mtx, obj->movement_angle);
    if (obj->context_phase != 0)
      ((Unk006458d0Techno *)obj->techno)->mtx = mtx;
    dco_locatorposonly = 1;
  }
  if (obj->context_phase == 0 && obj->techno != 0 &&
      (obj->context_variant_flags & 0x40)) {
    numtx_s from;
    numtx_s to;
    nuvec_s pos;
    Unk006458d0Techno *techno = (Unk006458d0Techno *)obj->techno;
    pos = *(nuvec_s *)&techno->mtx.m30;
    NuMtxSetIdentity(&from);
    techno = (Unk006458d0Techno *)obj->techno;
    *(nuvec_s *)&from.m00 = *(nuvec_s *)&techno->mtx.m00;
    *(nuvec_s *)&from.m10 = *(nuvec_s *)&techno->mtx.m10;
    *(nuvec_s *)&from.m20 = *(nuvec_s *)&techno->mtx.m20;
    FUN_00643d10(obj, &v.x, 0.0f);
    NuVecAdd(&v, &v, &off);
    to = mtx;
    to.m30 = to.m31 = to.m32 = 0.0f;
    f32 t;
    if (obj->attach_offset.x <= 0.0f) {
      t = 1.0f;
    } else {
      if (obj->attach_offset.x > 0.25f) {
        f32 lo = obj->attach_offset.x - 0.25;
        t = 1.0f - (obj->context_timer - lo) / (obj->attach_offset.x - lo);
      } else {
        t = 1.0f - obj->context_timer / obj->attach_offset.x;
      }
      if (t > 1.0f)
        t = 1.0f;
    }
    QuatInterpolateRotationMatrix(&mtx, &from, &to, t);
    mtx.m30 = (v.x - pos.x) * t + pos.x;
    mtx.m31 = NuSinApprox((i32)(t * 32768.0)) * (f64)0.1f +
              ((v.y - pos.y) * t + pos.y);
    mtx.m32 = (v.z - pos.z) * t + pos.z;
    NuSpecialDrawAt(
        (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
        &mtx);
  } else if (slot != 0) {
    if ((slot->busy != 0 && slot->p[0] == obj) || slot->busy == 0) {
      GAMECHARACTERDATA_s *data = obj->p54->game_character;
      DrawObjectOnCharacter(
          WORLD, obj, -1,
          (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
          data->hand_locators[0], data->hand_locators[1],
          &obj->locator_matrices[0], obj->reflection_active, obj->u1584, &mtx,
          &off, 1.0f, 1.0f, 0, 0);
    }
  } else {
    GAMECHARACTERDATA_s *data = obj->p54->game_character;
    DrawObjectOnCharacter(
        WORLD, obj, -1,
        (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
        data->hand_locators[0], data->hand_locators[1],
        &obj->locator_matrices[0], obj->reflection_active, obj->u1584, &mtx,
        &off, 1.0f, 1.0f, 0, 0);
  }
  dco_locatorposonly = 0;
}

// from saga-pc legoapi/carrying.cpp (SuperCarry_MoveCode)
void FUN_00645f20(WORLDINFO_s *world, GameObject_s *object) {
  nuvec_s offset;
  nuvec_s position;
  if (LEGOCONTEXT_SUPERCARRY == -1) {
    return;
  }
  if (object->character_context == LEGOCONTEXT_SUPERCARRY) {
    f32 *frame = 0;
    if ((*(CarryFlags1fc *)&object->b1fc).active_player) {
      GameObjectSetCanUse(object, 0, 8, 0, 0.5f);
    } else if (object->use_action != 8) {
      SuperCarry_Release(object);
      return;
    }
    if (g_unk00ad10bc != 0 &&
        (object->context_phase == 2 || object->context_phase == 3 ||
         object->context_phase == 6)) {
      if (!(*(CarryFlags9e4 *)&object->b9e4).has_boss_target) {
        object->force_target =
            FindNearestBoss(&object->position, g_unk0096672c, object);
        if (object->force_target != 0) {
          (*(CarryFlags9e4 *)&object->b9e4).has_boss_target = 1;
        }
      } else {
        object->force_target =
            FindNearestBoss(&object->position, g_unk00966730, object);
        if (object->force_target == 0) {
          (*(CarryFlags9e4 *)&object->b9e4).has_boss_target = 0;
        }
      }
    }
    if (HAS_ANIM(object, object->context_animation)) {
      frame = AnimPlaying(&(*(ANIMPACKET_s *)&object->anim_time),
                          object->context_animation, 1, 0);
      if (frame == 0) {
        return;
      }
    }
    switch (object->context_phase) {
    case 0: {
      i32 event = 0;
      if (!(*(CarryFlags9e4 *)&object->b9e4).event_done) {
        GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)object->techno;
        object->movement_facing_angle =
            NuAtan2D(blowup->mid_position.x - object->collision_position.x,
                     blowup->mid_position.z - object->collision_position.z);
        if (frame != 0) {
          f32 marker = AnimListFrame(object->p50, object->context_animation, 0);
          if (marker >= 1.0f && *frame >= marker) {
            event = 1;
          }
        }
      }
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        object->context_phase = 2;
        object->context_animation = LEGOACT_SUPERCARRY_IDLE;
        if (!(*(CarryFlags9e4 *)&object->b9e4).event_done) {
          event = 1;
        }
      }
      if (event) {
        object->context_variant_flags |= 0x40;
        SuperCarry_PickUpBlowUp(object);
        object->attach_offset.x = object->context_timer;
      }
      return;
    }
    case 1: {
      i32 event = 0;
      if (!(*(CarryFlags9e4 *)&object->b9e4).event_done) {
        if (frame != 0) {
          f32 marker = AnimListFrame(object->p50, object->context_animation, 0);
          if (marker >= 1.0f && *frame >= marker) {
            event = 1;
          }
        } else if (SuperCarry_PutDownDrop != 0) {
          event = 1;
        }
      }
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        FUN_00642b70(object);
        object->character_context = -1;
        if (!(*(CarryFlags9e4 *)&object->b9e4).event_done) {
          event = 1;
        }
      }
      if (event) {
        object->context_variant_flags |= 0x40;
        NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 1, 0);
        FUN_00643d10(object, &position.x, 0.1f);
        if (SuperCarry_PutDownDrop != 0) {
          if (!FUN_00642e40(&position.x, (GIZMOBLOWUP_s *)object->techno,
                            (char *)object + 0x970,
                            object->start_angle + object->movement_facing_angle,
                            1)) {
            FUN_00643ec0(object, 3);
          }
        } else {
          FUN_00642e40(&position.x, (GIZMOBLOWUP_s *)object->techno,
                       (char *)object + 0x970,
                       object->start_angle + object->movement_facing_angle, 0);
        }
      }
      return;
    }
    case 2:
    case 3: {
      i32 throw_object = 0;
      i32 put_down = 0;
      object->context_timer = object->context_timer + FRAMETIME;
      if (object->ground_flags != 0) {
        if (((i32 (*)(void *, i32))IsUnk0062bf50Clear)(object, 0xf)) {
          f32 dist;
          PLUG_s *plug = Plug_FindNearest(
              WORLD->plug_sys, &object->collision_position, &dist, 1,
              (*(u16 *)((char *)(object->techno) + (0xaa))), 0);
          if (plug != 0 && dist < plug->radius * plug->radius) {
            FUN_0062c880(object, (i32)(char *)plug, 0xf);
          }
        }
        if (g_unk00ad10a8 != 0) {
          if (object->p112c->buttons_pressed & g_unk0095f72c) {
            throw_object = 1;
          } else if (object->p112c->buttons_pressed & g_unk0095f730) {
            put_down = 1;
          }
        } else if (object->p112c->buttons_pressed & g_unk0095f730) {
          if (g_unk00ad10b0 != 0 || g_unk00ad10ac != 0) {
            if (object->p112c->input_magnitude > 0.0f) {
              throw_object = 1;
            } else {
              put_down = 1;
              if (g_unk00ad10a4 != 0) {
                throw_object = 1;
              }
            }
          } else {
            put_down = 1;
          }
        }
        if (throw_object || put_down) {
          if ((throw_object || g_unk00ad10a8 == 0) && g_unk00ad10b0 != 0 &&
              LEGOACT_SUPERCARRY_BASH != -1 &&
              HAS_ANIM(object, LEGOACT_SUPERCARRY_BASH)) {
            g_unk009cb0d4 = 1;
            GIZMOBLOWUP_s *target =
                (GIZMOBLOWUP_s *)ObjOpponent(object, 1.0f, PUNCHGAP, 1, 0, 1);
            object->force_target = (GameObject_s *)target;
            if (target == 0) {
              g_unk009cb0d4 = 1;
              object->force_target =
                  ObjOpponent(object, 1.0f, PUNCHGAP, 1, 0, 2);
            }
            if (object->force_target != 0) {
              object->context_phase = 5;
              object->context_animation = LEGOACT_SUPERCARRY_BASH;
              object->context_variant_flags &= ~0x40;
              object->context_timer =
                  AnimDuration(object->character_id, object->context_animation,
                               0.0f, 0.0f, 1);
              if (object->context_timer <= 0.0f) {
                object->context_timer = 0.5f;
              }
              return;
            }
          }
          if (throw_object && g_unk00ad10ac != 0) {
            if (SuperCarry_FindCoopCarryByObj(object)) {
              return;
            }
            if (LEGOACT_SUPERCARRY_THROW != -1 &&
                HAS_ANIM(object, LEGOACT_SUPERCARRY_THROW)) {
              object->context_phase = 4;
              object->context_animation = LEGOACT_SUPERCARRY_THROW;
              object->context_variant_flags &= ~0x40;
              object->context_timer =
                  AnimDuration(object->character_id, object->context_animation,
                               0.0f, 0.0f, 1);
              if (object->context_timer <= 0.0f) {
                object->context_timer = 0.5f;
              }
            } else {
              FUN_00642b70(object);
              object->character_context = -1;
              object->flags130c |= 0x2000000;
              NewRumble((nupad_s *)object->p112c->bound_pad, 0.6f, 0);
            }
            return;
          }
          if (put_down && g_unk00ad10a4 == 0 && object->f21c != 2000000.0f &&
              object->lower_position.y - object->f21c < 0.1f &&
              FUN_0062b910(world, object) == 0) {
            if (LEGOACT_SUPERCARRY_PUTDOWN != -1 &&
                HAS_ANIM(object, LEGOACT_SUPERCARRY_PUTDOWN)) {
              object->context_phase = 1;
              object->context_animation = LEGOACT_SUPERCARRY_PUTDOWN;
              object->context_variant_flags &= ~0x40;
              object->context_timer =
                  AnimDuration(object->character_id, object->context_animation,
                               0.0f, 0.0f, 1);
              if (object->context_timer <= 0.0f) {
                object->context_timer = 0.5f;
              }
              object->attach_offset.x = object->lower_position.x;
              object->attach_offset.y = object->f21c;
              object->attach_offset.z = object->lower_position.z;
              NuVecRotateY(&offset, &object->external_force,
                           object->movement_angle);
              object->attach_offset.x = offset.x + object->attach_offset.x;
              object->attach_offset.z = object->attach_offset.z + offset.z;
            } else {
              FUN_00642b70(object);
              FUN_00643d10(object, &position.x, 0.1f);
              if (SuperCarry_PutDownDrop != 0) {
                if (!FUN_00642e40(&position.x, (GIZMOBLOWUP_s *)object->techno,
                                  (char *)object + 0x970,
                                  object->start_angle +
                                      object->movement_facing_angle,
                                  1)) {
                  FUN_00643ec0(object, 3);
                }
              } else {
                FUN_00642e40(
                    &position.x, (GIZMOBLOWUP_s *)object->techno,
                    (char *)object + 0x970,
                    object->start_angle + object->movement_facing_angle, 0);
              }
              object->character_context = -1;
            }
            return;
          }
        }
      }
      if (g_unk00ad10b4 != 0 && LEGOACT_SUPERCARRY_JUMP != -1 &&
          (object->p54->game_character->flags144 & 0x2000) == 0 &&
          (object->p112c->buttons_pressed & g_unk0095f728) != 0 &&
          object->ground_flags != 0) {
        object->context_phase = 6;
        object->context_animation = HAS_ANIM(object, LEGOACT_SUPERCARRY_JUMP)
                                        ? LEGOACT_SUPERCARRY_JUMP
                                        : LEGOACT_SUPERCARRY_WALK;
        object->context_timer = 0.0f;
        object->velocity.y = SUPERCARRY_JUMPSPEED;
        if (HAS_ANIM(object, object->context_animation)) {
          object->context_duration = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 0);
        } else {
          object->context_duration =
              (-object->velocity.y / object->p54->game_character->air_gravity) *
              2.0f;
        }
        object->context_variant_flags &= ~0x8000;
        object->context_duration += 0.1f;
        object->ground_flags = 0;
        object->terrain_contact_mask = 0;
        object->jump_start_height = object->collision_min.y;
        ResetAnimPacket(&(*(ANIMPACKET_s *)&object->anim_time), -1);
        PlayJumpSfx(object, 0);
        return;
      }
      if (object->p112c->input_magnitude > 0.0f) {
        object->context_phase = 3;
        object->context_animation = LEGOACT_SUPERCARRY_WALK;
      } else {
        object->context_phase = 2;
        object->context_animation = LEGOACT_SUPERCARRY_IDLE;
      }
      if (object->nearby_floor_distance > 0.2f && g_unk0096199c != -1 &&
          HAS_ANIM(object, g_unk0096199c)) {
        object->context_animation = g_unk0096199c;
      }
      return;
    }
    case 4: {
      i32 event;
      if (object->context_timer <= 0.0f &&
          (*(CarryFlags9e4 *)&object->b9e4).event_done) {
        object->character_context = -1;
        return;
      }
      event = 0;
      if (frame != 0 && !(*(CarryFlags9e4 *)&object->b9e4).event_done) {
        f32 marker = AnimListFrame(object->p50, object->context_animation, 0);
        if (marker >= 1.0f && *frame >= marker) {
          event = 1;
        }
      }
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        if (!(*(CarryFlags9e4 *)&object->b9e4).event_done) {
          event = 1;
        } else {
          object->character_context = -1;
        }
      }
      if (!event) {
        return;
      }
      object->context_variant_flags |= 0x40;
      object->flags130c |= 0x2000000;
      NewRumble((nupad_s *)object->p112c->bound_pad, 0.6f, 0);
      return;
    }
    case 5: {
      i32 event;
      if (object->context_timer <= 0.0f &&
          (*(CarryFlags9e4 *)&object->b9e4).event_done) {
        object->character_context = -1;
        return;
      }
      event = 0;
      if (frame != 0 && !(*(CarryFlags9e4 *)&object->b9e4).event_done) {
        f32 marker = AnimListFrame(object->p50, object->context_animation, 0);
        if (marker >= 1.0f && *frame >= marker) {
          event = 1;
        }
      }
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        if (!(*(CarryFlags9e4 *)&object->b9e4).event_done) {
          event = 1;
        } else {
          object->character_context = -1;
        }
      }
      if (!event) {
        return;
      }
      object->context_variant_flags |= 0x40;
      if (ObjOpponentStillThere(object, object->force_target, PUNCHGAP)) {
        ObjHitObj(object, object->force_target, 1, 0x2000, 0, 1);
      } else if (object->character_context != -1 &&
                 object->context_timer > 0.0f) {
        object->context_variant_flags &= ~0x40;
      }
      if ((*(CarryFlags9e4 *)&object->b9e4).event_done) {
        GIZMOBLOWUP_s *blowup;
        i32 effect;
        FUN_00643e20(object, &position.x, 0);
        blowup = (GIZMOBLOWUP_s *)object->techno;
        effect = 3;
        if (blowup->fbc > 0.0f) {
          effect = 0xb;
        }
        GizmoBlowUp_AddEffects(&position, blowup, 0, effect, 0);
        NewRumble((nupad_s *)object->p112c->bound_pad, 0.6f, 0);
        NewBuzzFrames((nupad_s *)object->p112c->bound_pad, 2, 0);
      }
      return;
    }
    case 6: {
      object->context_timer += FRAMETIME;
      if (object->context_timer >= object->context_duration) {
        object->context_variant_flags |= 0x8000;
      }
      if (object->context_timer >= 0.1f) {
        if (object->ground_flags != 0) {
          i32 fell = (*(CarryFlags9e4 *)&object->b9e4).fell;
          if (fell || object->p112c->input_magnitude == 0.0f) {
            object->context_phase = 7;
            if (fell && LEGOACT_SUPERCARRY_FALLLAND != -1 &&
                HAS_ANIM(object, LEGOACT_SUPERCARRY_FALLLAND)) {
              object->context_animation = LEGOACT_SUPERCARRY_FALLLAND;
            } else {
              object->context_animation = LEGOACT_SUPERCARRY_LAND;
            }
            if (object->context_animation != -1 &&
                HAS_ANIM(object, object->context_animation)) {
              object->context_timer =
                  AnimDuration(object->character_id, object->context_animation,
                               0.0f, 0.0f, 1);
              if (object->context_timer <= 0.0f) {
                object->context_timer = 0.5f;
              }
              ResetAnimPacket(&(*(ANIMPACKET_s *)&object->anim_time), -1);
              object->velocity.x = object->velocity.z = 0.0f;
              NewBuzzFrames(
                  (nupad_s *)object->p112c->bound_pad,
                  object->context_animation == LEGOACT_SUPERCARRY_FALLLAND ? 2
                                                                           : 1,
                  0);
              PlayLandSfx(object, 0, 0);
              return;
            }
          }
          if (object->p112c->input_magnitude > 0.0f) {
            object->context_phase = 3;
            object->context_animation = LEGOACT_SUPERCARRY_WALK;
          } else {
            object->context_phase = 2;
            object->context_animation = LEGOACT_SUPERCARRY_IDLE;
          }
        } else if ((*(CarryFlags9e4 *)&object->b9e4).fell &&
                   object->context_timer >= object->context_duration + 0.1f &&
                   g_unk0096199c != -1 && HAS_ANIM(object, g_unk0096199c)) {
          object->context_animation = g_unk0096199c;
        }
      }
      return;
    }
    case 7:
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f ||
          (!(*(CarryFlags9e4 *)&object->b9e4).fell &&
           object->p112c->input_magnitude > 0.0f)) {
        if (object->p112c->input_magnitude > 0.0f) {
          object->context_phase = 3;
          object->context_animation = LEGOACT_SUPERCARRY_WALK;
        } else {
          object->context_phase = 2;
          object->context_animation = LEGOACT_SUPERCARRY_IDLE;
        }
      }
      return;
    }
  } else {
    GIZMOBLOWUP_s *target;
    GIZMOBLOWUP_s *blowup;
    if (CanSuperCarryFn == 0 || CanSuperCarryFn(object) == 0) {
      return;
    }
    if ((object->b1fc & 0x80) == 0) {
      return;
    }
    if (object->ground_flags == 0 || ObjLandReady(object) == 0) {
      return;
    }
    if (SuperCarry_FindCoopCarryByObj(object)) {
      FUN_00642b70(object);
    }
    if (((i32 (*)(void *, i32))IsUnk0062bf50Clear)(object, 0xc)) {
      blowup = (GIZMOBLOWUP_s *)FUN_00644ab0(object, world, 0);
      if (blowup != 0) {
        FUN_0062c880(object, (i32)(char *)blowup, 0xc);
      }
    }
    target = (GIZMOBLOWUP_s *)FUN_0062bff0((struct Unk0062bff0Obj *)object);
    if (target == 0) {
      return;
    }
    blowup = (GIZMOBLOWUP_s *)FUN_00644ab0(object, world, target);
    if (blowup == 0) {
      return;
    }
    if ((object->p112c->buttons_held & g_unk0095f730) != 0) {
      SuperCarry_Start(object, blowup, 0);
      if ((object->b1fc & 0x80) != 0 && (blowup->sa8 & 1) != 0) {
        Hint_SetComplete(g_unk00960e0c);
        if ((object->p54->model_flags & 0x40000000) != 0) {
          Hint_SetComplete(g_unk00960e44);
        }
      }
    } else if ((object->b1fc & 0x80) != 0 && (blowup->sa8 & 1) != 0) {
      g_unk00ad10b8 = 1;
    }
  }
}

i32 FUN_00646ee0(GameObject_s *obj) {
  if (obj->anim_packet[14] == 0) {
    i32 context = LEGOCONTEXT_SUPERCARRY;
    if (context != -1) {
      GIZMOBLOWUPTYPE_s *type = g_unk00ac739c;
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *o = Player[i];
        if (o != NULL && (o->b1fc & 0x80) && o->character_context == context &&
            SuperCarry_CarryingType(o, type) == NULL)
          return 1;
      }
      return 0;
    }
  }
  return 0;
}

// from saga legoapi/gizmo/base/gizmo_sys.cpp
void Unk_00646f50(void) {}
