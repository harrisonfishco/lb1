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
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gizmoblowup_unk.h"
#include "lighting_unk.h"
#include "supercarry00ad1080_unk.h"
#include "supercarry_unk.h"
#include "timer_unk.h"
#include "unk_006410f0.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

// GLOBAL: LEGOBATMAN 0x00966704
f32 g_unk00966704 = 3.0f;
// GLOBAL: LEGOBATMAN 0x00966708
f32 g_unk00966708 = 3.0f;
// GLOBAL: LEGOBATMAN 0x0096670c
f32 g_unk0096670c = 2.0f;
// GLOBAL: LEGOBATMAN 0x00966710
f32 g_unk00966710 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00966714
f32 g_unk00966714 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00966718
f32 g_unk00966718 = -6.0f;
// GLOBAL: LEGOBATMAN 0x0096671c
i32 g_unk0096671c = 1;
// GLOBAL: LEGOBATMAN 0x00966720
i32 g_unk00966720 = 1;
// GLOBAL: LEGOBATMAN 0x00966734
extern f32 g_unk00966734[4];
// GLOBAL: LEGOBATMAN 0x00966744
extern f32 g_unk00966744;
// GLOBAL: LEGOBATMAN 0x00966748
extern f32 g_unk00966748;
// GLOBAL: LEGOBATMAN 0x00966754
extern u16 g_unk00966754;
// GLOBAL: LEGOBATMAN 0x00966758
extern u16 g_unk00966758;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ad10a0
i32 (*CanSuperCarryFn)(GameObject_s *object) = 0;
// GLOBAL: LEGOBATMAN 0x00ad10a4
i32 g_unk00ad10a4 = 0;

float NuFmod(float a, float b);
// FUNCTION: LEGOBATMAN 0x00642690
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006426b0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x006426e0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00642820
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006428d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x006428f0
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
// FUNCTION: LEGOBATMAN 0x00642ac0
Unk00ad1080 *Unk_00642ac0(void *p) {
  if (!p)
    return 0;
  for (i32 i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active && g_unk00ad1080[i].blowup == p)
      return &g_unk00ad1080[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00642b00
Unk00ad1080 *SuperCarry_FindCoopCarryByObj(struct GameObject_s *obj) {
  void *key = (void *)obj;
  if (!key)
    return 0;
  for (i32 i = 0; i < 1; i++) {
    if (g_unk00ad1080[i].active &&
        (g_unk00ad1080[i].p[0] == key || g_unk00ad1080[i].p[1] == key))
      return &g_unk00ad1080[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00642b40
Unk00ad1080 *Unk_00642b40() {
  for (i32 i = 0; i < 1; i++) {
    if (!g_unk00ad1080[i].active)
      return &g_unk00ad1080[i];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00642b70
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

// FUNCTION: LEGOBATMAN 0x00642c00
u32 FUN_00642c00(char *obj, void *special, u16 target, f32 *out, f32 *out2,
                 i16 *rot, f32 *size) {
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  if (out == 0 || out2 == 0 || rot == 0 || size == 0) {
    return 0;
  }
  NuSpecialGetBounds(special, &mn, &mx);
  i32 raw = RotDiff(*(u16 *)(obj + 0x5a), target);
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
  i16 s = *(i16 *)(obj + 0x9ca);
  if (s == 0x4000 || s == -0x4000) {
    if (d.x * (f64)0.8f > d.z) {
      *(i16 *)(obj + 0x9ca) = s + 0x4000;
    }
  } else if (d.z * (f64)0.8f > d.x) {
    *(i16 *)(obj + 0x9ca) = s + 0x4000;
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
struct ClimbType_s;
struct TERRSURFACE_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
extern "C" void NewTerrPlatformsOff(void);
extern "C" i32 ShadowInfo(void);
extern "C" i32 EShadowInfo(void);
f32 GameShadow(struct GameObject_s *object, struct nuvec_s *position,
               f32 probe_height, i32 terrain_mask);
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct numtx_s;
struct GIZMOBLOWUP_s;
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 vis);
i32 Plug_Plug(struct Unk66ebf0 *p, i32 a, i32 b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);
struct Unk642e40Mtx {
  u32 w[16];
};
// GLOBAL: LEGOBATMAN 0x00960a2c
extern i16 g_unk00960a2c[];
// GLOBAL: LEGOBATMAN 0x009696f0
extern numtx_s numtx_identity;
struct Unk66e8b0Ent *Plug_FindNearest(struct Unk66e8b0List *list, nuvec_s *pos,
                                      f32 *out_dist, i32 filter, u32 mask,
                                      struct Unk66e8b0Ent *only);
void Plug_MakeDrawMtx(struct carry_plug_s *plug, NUMTX *matrix);
// GLOBAL: LEGOBATMAN 0x00960e14
extern i32 g_unk00960e14;
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count,
                            i32 flags, GameObject_s *object);
void Hint_SetComplete(i32 id);
// GLOBAL: LEGOBATMAN 0x00960a28
extern i32 g_unk00960a28;

// FUNCTION: LEGOBATMAN 0x00642e40
static i32 FUN_00642e40(f32 *from, char *inner, char *pos, u16 rot, char flag) {
  f32 dist;
  f32 a[3];
  f32 c[3];
  char *hit = (char *)Plug_FindNearest(
      (struct Unk66e8b0List *)(*(void **)(((char *)WORLD) + 0x52f8)),
      (nuvec_s *)pos, &dist, 1, *(u16 *)(inner + 0xaa), 0);
  if (hit != 0 && dist < *(f32 *)(hit + 0x40) * *(f32 *)(hit + 0x40)) {
    if (from != 0) {
      i32 i;
      a[0] = from[0];
      a[1] = from[1] + (f64)0.1f;
      a[2] = from[2];
      i = 0;
      if (g_unk00960a28 > 0) {
        do {
          f32 t = (f32)i / (g_unk00960a28 - 1);
          c[0] = t * (*(f32 *)(hit + 0x10) - a[0]) + a[0];
          c[1] = a[1] + t * (*(f32 *)(hit + 0x14) - a[1]);
          c[2] = a[2] + (*(f32 *)(hit + 0x18) - a[2]) * t;
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              (nuvec_s *)c, 1, 0, 0);
          AddVariableShotDebrisEffect(
              *(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) +
                       g_unk00960a2c[i] * 0x14),
              (nuvec_s *)a, 1, 0, 0);
          i++;
        } while (i < g_unk00960a28);
      }
    }
    Plug_MakeDrawMtx((struct carry_plug_s *)hit, (numtx_s *)inner);
    Plug_Plug((struct Unk66ebf0 *)hit, 0, *(u16 *)(inner + 0xaa));
    *(i32 *)(hit + 0x28) =
        (i32)(inner - *(char **)(((char *)WORLD) + 0x5230)) / 300;
    Hint_SetComplete(g_unk00960e14);
    GizmoBlowUp_AddEffects((nuvec_s *)(hit + 0x10), (GIZMOBLOWUP_s *)inner, 0,
                           3, 0);
    GameAudio_PlaySfx(0x51, (nuvec_s *)(hit + 0x10), 0, 0);
    if (*(u8 *)(hit + 0x26) & 8) {
      GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
    } else {
      GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 0);
    }
    *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x10010000;
    return 1;
  }
  if (flag == 0) {
    if (g_unk00966720 != 0) {
      NuMtxSetRotationY((numtx_s *)inner, rot);
      *(u16 *)(inner + 0xf6) = rot;
    } else {
      *(Unk642e40Mtx *)inner = (*(Unk642e40Mtx *)&numtx_identity);
    }
    NuMtxTranslate((numtx_s *)inner, (nuvec_s *)pos);
    *(u32 *)(inner + 0xa0) = (*(u32 *)(inner + 0xa0) & 0x9fffffff) | 0x800000;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)inner, 1);
    *(u32 *)(inner + 0xa0) |= 0x10000;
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
// FUNCTION: LEGOBATMAN 0x006430b0
void FUN_006430b0(char *obj) {
  f32 speed = NuVecMag((nuvec_s *)(obj + 0x80));
  char *inner = *(char **)(obj + 0x228);
  GameAudio_PlaySfx(0x97, (nuvec_s *)(obj + 0x30), 0, 0);
  if (*(u32 *)(obj + 0x148) & 0x8000) {
    KillPart((struct PART_s *)obj, 0);
    if (inner != 0) {
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
    }
  } else if (*(f32 *)(obj + 0xfc) >= 3.0f && *(f32 *)(obj + 0xb4) > 0.5f) {
    KillPart((struct PART_s *)obj, 0);
  } else if (inner != 0 && (*(u8 *)(inner + 0xa8) & 1)) {
    i32 info = -1;
    NewTerrPlatformsOff();
    if (GameShadow(0, (nuvec_s *)(obj + 0x30), g_unk009ca98c, -1) !=
        2000000.0) {
      info = ShadowInfo();
      EShadowInfo();
    }
    if (((*(u32 *)(obj + 0x148) & 0x10) ||
         ((u32)info <= 0x1f && (((u32(*)[7])ClimbTypes)[info][0] & 0x40450)) ||
         (*(i8 *)(obj + 0x219) >= 0 && *(i8 *)(obj + 0x219) < 0x20 &&
          (((u32(*)[7])ClimbTypes)[*(i8 *)(obj + 0x219)][0] & 0x40450))) &&
        *(f32 *)(obj + 0x22c) < 5.0f) {
      nuvec_s v;
      NuMemCpy(&v, obj + 0x80, 0xc);
      v.y = 0.0f;
      NuVecNorm(&v, &v);
      NuVecScale(&v, &v, (5.0 - *(f32 *)(obj + 0x22c)) * 0.1f);
      NuVecAdd((nuvec_s *)(obj + 0x80), &v, (nuvec_s *)(obj + 0x80));
      *(f32 *)(obj + 0x84) += 0.6f;
      *(f32 *)(obj + 0x22c) += 1.0f;
      return;
    }
    if (*(f32 *)(obj + 0x22c) == 5.0f) {
      *(f32 *)(obj + 0x22c) += 1.0f;
    }
    f32 m[16];
    nuvec_s mn;
    nuvec_s mx;
    NuSpecialGetBounds(*(char **)(inner + 0xb0) + 0x30, &mn, &mx);
    NuMemCpy(m, obj, 0x40);
    f32 y = *(f32 *)(obj + 0xe0) + mn.y;
    m[13] -= y;
    NuMemCpy(inner, m, 0x40);
    NuMemCpy(obj, m, 0x40);
    KillPart((struct PART_s *)obj, 0);
    if (g_unk00ad10a4 != 0 || *(f32 *)(obj + 0x22c) > 5.0f) {
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
      GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)(obj + 0x30));
      GizmoBlowUp_AddEffects((nuvec_s *)(obj + 0x30), (GIZMOBLOWUP_s *)inner, 1,
                             3, 0);
    }
  }
  if (speed >= 4.0f) {
    speed = 1.0f;
  } else {
    speed *= 0.25;
  }
  if (speed > 0.0f) {
    GameCam_Judder(0, speed * 0.3f, qrand() < 0x8000 ? 0 : 2,
                   (nuvec_s *)(obj + 0x30));
  }
}
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// Draws the object's special on the object's matrix, its bottom lifted to the
// matrix origin.
// FUNCTION: LEGOBATMAN 0x006433f0
i32 FUN_006433f0(char *obj) {
  f32 m[16];
  nuvec_s mn;
  nuvec_s mx;
  char *special = *(char **)(*(char **)(obj + 0x228) + 0xb0) + 0x30;
  NuSpecialGetBounds(special, &mn, &mx);
  NuMemCpy(m, obj, 0x40);
  f32 y = *(f32 *)(obj + 0xe0) + mn.y;
  m[13] -= y;
  NuSpecialDrawAt((nuhspecial_s *)special, (numtx_s *)m);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00643460
void FUN_00643460(char *obj) {
  char *inner = *(char **)(obj + 0x228);
  i32 layer = -1;
  i32 info = 0;
  char *pos;
  NewTerrPlatformsOff();
  if (GameShadow(0, (nuvec_s *)(pos = obj + 0x30), g_unk009ca98c, -1) !=
      2000000.0) {
    info = ShadowInfo();
    layer = EShadowInfo();
  }
  if ((*(u32 *)(obj + 0x148) & 0x10) ||
      ((u32)info <= 0x1f && (((u32(*)[7])ClimbTypes)[info][0] & 0x1001)) ||
      layer == 3 || layer == 6) {
    *(f32 *)(inner + 0xdc) = 5.0f;
    *(u32 *)(inner + 0xa0) |= 0x800000;
    FUN_00642e40(0, inner, inner + 0x40, *(u16 *)(obj + 0x13e), 0);
    GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
    GizmoBlowUp_AddEffects((nuvec_s *)pos, (GIZMOBLOWUP_s *)inner, 1, 3, 0);
    GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
    return;
  }
  if (g_unk00ad10a4 == 0 && !(*(u8 *)(inner + 0xa8) & 4) &&
      !(*(u32 *)(inner + 0xa0) & 0x40000000)) {
    FUN_00642e40((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
    return;
  }
  FUN_00642e40((f32 *)pos, inner, pos, *(u16 *)(obj + 0x13e), 0);
  if ((*(u32 *)(obj + 0x148) & 0x8000) || g_unk00ad10a4 != 0) {
    GizmoBlowUp_AddEffects((nuvec_s *)pos, (GIZMOBLOWUP_s *)inner, 0, 0xf, 0);
  }
}

extern "C" f32 EShadY;
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s LayerTypes[17];
void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);

// FUNCTION: LEGOBATMAN 0x006435c0
void FUN_006435c0(char *obj) {
  f32 shady = 2000000.0f;
  NewTerrPlatformsOff();
  nuvec_s *pos = (nuvec_s *)(obj + 0x30);
  f32 ground = GameShadow(0, pos, g_unk009ca98c, -1);
  if (ground != 2000000.0) {
    shady = EShadY;
    if (shady != 2000000.0) {
      i32 layer = EShadowInfo();
      u32 flags;
      if ((u32)layer <= 0x10 && !((flags = *(u32 *)(obj + 0x148)) & 0x8000) &&
          *(f32 *)(obj + 0x34) < shady) {
        u32 ct = *(volatile u32 *)&LayerTypes[layer].flags;
        if ((ct & 9) != 0 || layer == 9) {
          *(u32 *)(obj + 0x148) = flags | 0x8000;
        }
      }
    }
  }
  PushAway(pos, *(f32 *)(obj + 0xe0) * (f64)0.8f, 0, 0, 0, 0, 0, 3.0f, 5);
  if (*(f32 *)(obj + 0xfc) >= 6.0f) {
    char *inner = *(char **)(obj + 0x228);
    if (ground != 2000000.0 && shady == 2000000.0) {
      *(f32 *)(obj + 0x34) = ground + *(f32 *)(obj + 0xe0);
    }
    KillPart((struct PART_s *)obj, 0);
    if (inner) {
      GizmoBlowupBlowup((GIZMOBLOWUP_s *)inner, 0, -1, 0, 0, 0);
    }
  }
}
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
void QuatInterpolateRotationMatrix(numtx_s *result, numtx_s *first,
                                   numtx_s *second, f32 t);
struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 a);
// GLOBAL: LEGOBATMAN 0x009604fc
extern i32 LEGOCONTEXT_SUPERCARRY;

// FUNCTION: LEGOBATMAN 0x00643720
i32 SuperCarry_BlowUp(i32 key, i32 arg) {
  u32 sv[3];
  Unk642e40Mtx A;
  Unk642e40Mtx B;
  Unk642e40Mtx C;
  char *p;
  char *b;
  i32 i;
  i32 idx;
  f32 *fa = (f32 *)A.w;
  f32 *fb = (f32 *)B.w;
  f32 *fc = (f32 *)C.w;
  if (key == 0) {
    return 0;
  }
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    b = ((char *)Obj) + i * 0x1648;
    p = b + 0x9bc;
    if (!(*(i8 *)(p + 0x1f) == LEGOCONTEXT_SUPERCARRY && *(i32 *)p == key)) {
      continue;
    }
    idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x208);
    if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(b + 0x9ca));
        } else {
          A = (*(Unk642e40Mtx *)&numtx_identity);
          A.w[0] = *(u32 *)(b + 0x94c);
          A.w[1] = *(u32 *)(b + 0x950);
          A.w[2] = *(u32 *)(b + 0x954);
          A.w[4] = *(u32 *)(b + 0x958);
          A.w[5] = *(u32 *)(b + 0x95c);
          A.w[6] = *(u32 *)(b + 0x960);
          A.w[8] = *(u32 *)(b + 0x964);
          A.w[9] = *(u32 *)(b + 0x968);
          A.w[10] = *(u32 *)(b + 0x96c);
        }
        NuMtxRotateY((numtx_s *)&A, *(u16 *)(b + 0x246));
        NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(b + idx * 0x40 + 0xbc8));
      } else {
        A = *(Unk642e40Mtx *)(b + idx * 0x40 + 0xb98);
      }
      idx = *(i8 *)(*(char **)(*(char **)(b + 0x54) + 0x24) + 0x209);
      if (idx != -1 && *(i32 *)(*(char **)(b + 0x50) + idx * 4 + 0x14) != 0) {
        sv[0] = A.w[12];
        sv[1] = A.w[13];
        sv[2] = A.w[14];
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = *(Unk642e40Mtx *)(b + idx * 0x40 + 0xb98);
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix((numtx_s *)&A, (numtx_s *)&C,
                                        (numtx_s *)&B, 0.5f);
        }
        fa[12] = (*(f32 *)(b + idx * 0x40 + 0xbc8) + *(f32 *)&sv[0]) * 0.5;
        fa[13] = (*(f32 *)(b + idx * 0x40 + 0xbcc) + *(f32 *)&sv[1]) * 0.5;
        fa[14] = (*(f32 *)(b + idx * 0x40 + 0xbd0) + *(f32 *)&sv[2]) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(b + 0x9ca));
      } else {
        A = (*(Unk642e40Mtx *)&numtx_identity);
        A.w[0] = *(u32 *)(b + 0x94c);
        A.w[1] = *(u32 *)(b + 0x950);
        A.w[2] = *(u32 *)(b + 0x954);
        A.w[4] = *(u32 *)(b + 0x958);
        A.w[5] = *(u32 *)(b + 0x95c);
        A.w[6] = *(u32 *)(b + 0x960);
        A.w[8] = *(u32 *)(b + 0x964);
        A.w[9] = *(u32 *)(b + 0x968);
        A.w[10] = *(u32 *)(b + 0x96c);
      }
      NuMtxRotateY((numtx_s *)&A, *(u16 *)(b + 0x246));
      NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(b + 0x80));
    }
    FUN_00642b70(b);
    *(u32 *)(b + 0x130c) |= 0x2000000;
    *(u8 *)(b + 0x9db) = 0xff;
    NewRumble((nupad_s *)(**(void ***)(b + 0x112c)), 0.6f, 0);
    GizmoBlowUp_AddEffects((nuvec_s *)&A.w[12],
                           (GIZMOBLOWUP_s *)(*(char **)(b + 0x9bc)), 0, arg, 0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00643aa0
void FUN_00643aa0(char *obj, void *m, nuvec_s *out) {
  nuvec_s v;
  nuvec_s mn;
  nuvec_s mx;
  nuvec_s d;
  NuVecRotateY(out, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
  NuSpecialGetBounds((char *)*(char **)(*(char **)(obj + 0x9bc) + 0xb0) + 0x30,
                     &mn, &mx);
  NuVecSub(&d, &mx, &mn);
  i32 deg;
  if ((d.x + d.z) * (f64)0.1f > d.y) {
    deg = g_unk00966754;
  } else {
    deg = g_unk00966758;
  }
  NuVecScale(&d, &d, 0.5f);
  u16 s9ca = *(u16 *)(obj + 0x9ca);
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
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246));
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x4000) {
    NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * -0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, (numtx_s *)m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0xc000);
    NuVecAdd(out, out, &v);
  } else if (s9ca == 0x8000) {
    NuMtxSetRotationX((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
    mn.y = mx.y;
    NuVecMtxTransform(&v, &mn, (numtx_s *)m);
    NuVecSub(&v, &v, &mn);
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x8000);
    NuVecAdd(out, out, &v);
  } else {
    NuMtxSetRotationZ((numtx_s *)m, ((i16)deg * 0x10000) / 0x168);
    NuVecMtxTransform(&v, &mx, (numtx_s *)m);
    NuVecSub(&v, &v, &mx);
    NuVecRotateY(&v, &v, *(u16 *)(obj + 0x246) - 0x4000);
    NuVecAdd(out, out, &v);
  }
  NuMtxRotateY((numtx_s *)m, s9ca);
}

// FUNCTION: LEGOBATMAN 0x00643d10
void FUN_00643d10(char *obj, f32 *out, f32 offset) {
  char *p = *(char **)(*(char **)(obj + 0x54) + 0x24);
  i32 a = *(signed char *)(p + 0x208);
  if (a != -1 && *(i32 *)(*(char **)(obj + 0x50) + a * 4 + 0x14) != 0) {
    u32 *s = (u32 *)(obj + 0xbc8 + (a << 6));
    ((u32 *)out)[0] = s[0];
    ((u32 *)out)[1] = s[1];
    ((u32 *)out)[2] = s[2];
    i32 b = *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x209);
    if (b != -1 && *(i32 *)(*(char **)(obj + 0x50) + b * 4 + 0x14) != 0) {
      char *t = obj + (b << 6);
      out[0] = (*(f32 *)(t + 0xbc8) - out[0]) * 0.5 + out[0];
      out[1] = (*(f32 *)(t + 0xbcc) - out[1]) * 0.5 + out[1];
      out[2] = (*(f32 *)(t + 0xbd0) - out[2]) * 0.5 + out[2];
    }
  } else {
    ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
    ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
    ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
  }
  if (offset != 0.0f) {
    out[0] = NuSinApprox(*(u16 *)(obj + 0x246)) * offset + out[0];
    out[2] = NuCosApprox(*(u16 *)(obj + 0x246)) * offset + out[2];
  }
}

// FUNCTION: LEGOBATMAN 0x00643e20
void FUN_00643e20(char *obj, f32 *out, f32 *add) {
  f32 v[3];
  ((u32 *)out)[0] = *(u32 *)(obj + 0x80);
  ((u32 *)out)[1] = *(u32 *)(obj + 0x84);
  ((u32 *)out)[2] = *(u32 *)(obj + 0x88);
  FUN_00643d10(obj, out, 0.0f);
  if (g_unk00966720 != 0) {
    if (add != 0) {
      NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x958),
                   *(u16 *)(obj + 0x246));
      NuVecAdd((nuvec_s *)add, (nuvec_s *)out, (nuvec_s *)v);
    }
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
    NuVecAdd((nuvec_s *)out, (nuvec_s *)out, (nuvec_s *)v);
  }
}
struct ADDPART_s {
  u32 w[0x36];
};
struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
// GLOBAL: LEGOBATMAN 0x00960e10
extern i32 g_unk00960e10;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 FUN_006433f0(char *obj);
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// Throws a part (hat/shield style) from the object, placing it on the matrix
// of the object's first or second attach node and aiming it by mode.
// FUNCTION: LEGOBATMAN 0x00643ec0
void FUN_00643ec0(char *obj, i32 mode) {
  Unk642e40Mtx A;
  Unk642e40Mtx B;
  Unk642e40Mtx C;
  f32 *fa = (f32 *)A.w;
  f32 *fb = (f32 *)B.w;
  f32 *fc = (f32 *)C.w;
  nuvec_s offset;
  nuvec_s pos;
  nuvec_s vel;
  f32 h;
  f32 speed;
  i32 idx[2];
  Unk00ad1080 *e = SuperCarry_FindCoopCarryByObj((GameObject_s *)obj);
  if (e != 0 && *((u8 *)e + 1) != 0) {
    return;
  }
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && mode == 0) {
    Hint_SetComplete(g_unk00960e10);
  }
  *(u32 *)(obj + 0x9e4) |= 0x20000000;
  idx[0] = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x208);
  if (mode == 2) {
    Unk642e40Mtx R;
    nuvec_s v;
    nuvec_s w;
    FUN_00643aa0(obj, &A, &v);
    FUN_00643d10(obj, (f32 *)&w, 0.0f);
    NuVecAdd(&w, &w, &v);
    NuMtxSetRotationY((numtx_s *)&R,
                      *(u16 *)(obj + 0x9ca) + *(u16 *)(obj + 0x246));
    A = R;
    fa[12] = w.x;
    fa[13] = w.y;
    fa[14] = w.z;
  } else {
    if (idx[0] != -1 &&
        *(i32 *)(*(char **)(obj + 0x50) + idx[0] * 4 + 0x14) != 0) {
      if (g_unk0096671c != 0) {
        if (g_unk00966720 != 0) {
          NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(obj + 0x9ca));
        } else {
          A = (*(Unk642e40Mtx *)&numtx_identity);
          *(nuvec_s *)&A.w[0] = *(nuvec_s *)(obj + 0x94c);
          *(nuvec_s *)&A.w[4] = *(nuvec_s *)(obj + 0x958);
          *(nuvec_s *)&A.w[8] = *(nuvec_s *)(obj + 0x964);
        }
        NuMtxRotateY((numtx_s *)&A, *(u16 *)(obj + 0x246));
        NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(obj + idx[0] * 0x40 + 0xbc8));
      } else {
        A = *(Unk642e40Mtx *)(obj + idx[0] * 0x40 + 0xb98);
      }
      idx[1] = *(i8 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x209);
      if (idx[1] != -1 &&
          *(i32 *)(*(char **)(obj + 0x50) + idx[1] * 4 + 0x14) != 0) {
        pos = *(nuvec_s *)&fa[12];
        if (g_unk0096671c == 0) {
          C = A;
          fc[12] = fc[13] = fc[14] = 0.0f;
          B = *(Unk642e40Mtx *)(obj + idx[1] * 0x40 + 0xb98);
          fb[12] = fb[13] = fb[14] = 0.0f;
          QuatInterpolateRotationMatrix((numtx_s *)&A, (numtx_s *)&C,
                                        (numtx_s *)&B, 0.5f);
        }
        fa[12] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbc8) + pos.x) * 0.5;
        fa[13] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbcc) + pos.y) * 0.5;
        fa[14] = (*(f32 *)(obj + idx[1] * 0x40 + 0xbd0) + pos.z) * 0.5;
      }
    } else {
      if (g_unk00966720 != 0) {
        NuMtxSetRotationY((numtx_s *)&A, *(u16 *)(obj + 0x9ca));
      } else {
        A = (*(Unk642e40Mtx *)&numtx_identity);
        *(nuvec_s *)&A.w[0] = *(nuvec_s *)(obj + 0x94c);
        *(nuvec_s *)&A.w[4] = *(nuvec_s *)(obj + 0x958);
        *(nuvec_s *)&A.w[8] = *(nuvec_s *)(obj + 0x964);
      }
      NuMtxRotateY((numtx_s *)&A, *(u16 *)(obj + 0x246));
      NuMtxTranslate((numtx_s *)&A, (nuvec_s *)(obj + 0x80));
    }
    if (g_unk0096671c != 0) {
      if (g_unk00966720 != 0) {
        NuVecRotateY(&offset, (nuvec_s *)(obj + 0x94c), *(u16 *)(obj + 0x246));
        NuMtxTranslate((numtx_s *)&A, &offset);
      }
    } else {
      *(nuvec_s *)&B.w[0] = *(nuvec_s *)(obj + 0x94c);
      *(nuvec_s *)&B.w[4] = *(nuvec_s *)(obj + 0x958);
      *(nuvec_s *)&B.w[8] = *(nuvec_s *)(obj + 0x964);
      pos = *(nuvec_s *)&A.w[12];
      NuMtxMulR((numtx_s *)&A, (numtx_s *)&B, (numtx_s *)&A);
      *(nuvec_s *)&A.w[12] = pos;
    }
  }
  h = GameShadow(0, (nuvec_s *)&fa[12], 1.0f, -1);
  if (h != 2000000.0) {
    if (fa[13] < h) {
      fa[13] = h + (f64)0.1f;
    }
  }
  ADDPART_s part = (*(ADDPART_s *)&Default_ADDPART);
  part.w[0] = (u32)&A;
  if (mode == 0) {
    *(u32 *)(*(char **)(obj + 0x9bc) + 0xa0) |= 0x40000000;
    speed = g_unk00966704;
  } else if (mode == 1) {
    speed = g_unk0096670c;
  } else {
    speed = g_unk00966710;
  }
  vel.x = NuSinApprox(*(u16 *)(obj + 0x58)) * speed;
  vel.z = NuCosApprox(*(u16 *)(obj + 0x58)) * speed;
  if (mode == 3) {
    vel.y = g_unk00966714;
  } else {
    vel.y = g_unk00966708;
  }
  part.w[2] = (u32)&vel;
  {
    char *g = *(char **)(obj + 0x9bc);
    part.w[0x24 / 4] = *(i32 *)(g + 0xb0) + 0x30;
    *(f32 *)&part.w[0x18 / 4] = *(f32 *)(g + 0xb4);
    part.w[0x2c / 4] = 0x8011;
    *(f32 *)&part.w[0x14 / 4] = *(f32 *)&part.w[0x18 / 4];
    if (g_unk00ad10a4 != 0 || (*(u8 *)(g + 0xa8) & 4)) {
      part.w[0x2c / 4] = 0x8111;
    }
  }
  *(f32 *)&part.w[0x9c / 4] = FRAMETIME;
  *(f32 *)&part.w[0x1c / 4] = g_unk00966718;
  part.w[0xc / 4] = (u32)obj;
  *(f32 *)&part.w[0x20 / 4] = 0.5f;
  part.w[0x4c / 4] = (u32)&FUN_006435c0;
  part.w[0x3c / 4] = (u32)&FUN_006430b0;
  part.w[0x44 / 4] = (u32)&FUN_00643460;
  part.w[0xa4 / 4] = (u32)(obj + 0x530);
  part.w[0x58 / 4] = (u32)&FUN_006433f0;
  PART_s *ps = AddPart((AddPartParams *)&part);
  if (ps != 0) {
    *(i32 *)((char *)ps + 0x228) = ObjHitObj_Flags((GameObject_s *)obj);
    *(u32 *)((char *)ps + 0x228) = *(u32 *)(obj + 0x9bc);
    *(u16 *)((char *)ps + 0x13e) = *(u16 *)(obj + 0x9ca) + *(u16 *)(obj + 0x5a);
  }
  GameAudio_PlaySfx(0x91, (nuvec_s *)(obj + 0x80), 0, 0);
}
i32 ObjLandReady(GameObject_s *obj);

// FUNCTION: LEGOBATMAN 0x00644560
i32 FUN_00644560(char *obj, i32 flag) {
  if ((*(i32(*(*))(char *)) & CanSuperCarryFn) != 0 &&
      (*(i32(*(*))(char *)) & CanSuperCarryFn)(obj) != 0 &&
      (*(u8 *)(obj + 0x1fc + 0) & 0x80)) {
    if (flag == 0 ||
        (*(u8 *)(obj + 0x24d) != 0 && ObjLandReady((GameObject_s *)obj) != 0)) {
      return 1;
    }
  }
  return 0;
}
u16 SeekRot(u16 current, u16 target, f32 rate);

extern "C" void PlatOnOff(i32 index, i32 enabled);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void PlayGruntSfx(GameObject_s *object);

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

struct Unk644650Gizmo {
  char pad0[0xa0];
  u32 f_a0;
};
struct Unk644650Player {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x9bc - 0x200];
  Unk644650Gizmo *gizmo;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
};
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
u32 FUN_00642c00(char *obj, void *special, u16 target, f32 *out, f32 *out2,
                 i16 *rot, f32 *size);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

static __forceinline i32 SuperCarry_Walk(GameObject_s *obj, u16 angle,
                                         f32 speed) {
  OF(obj, nuvec_s, 0x1440).x = NuSinApprox(angle) * speed;
  OF(obj, nuvec_s, 0x1440).z = NuCosApprox(angle) * speed;
  return 0;
}
static char *FUN_00644ab0(GameObject_s *obj, char *w, char *p2);

// FUNCTION: LEGOBATMAN 0x006445b0
void SuperCarry_PickUpBlowUp(GameObject_s *obj) {
  SUPERCARRY_OBJ(obj)->flags122 |= 1;
  SUPERCARRY_OBJ(obj)->flags |= 0x20000000;
  *(u32 *)((u8 *)obj + 0x9e4) &= ~0x20000000;
  SUPERCARRY_OBJ(obj)->flags &= ~0x800000;
  SUPERCARRY_OBJ(obj)->flags &= ~0x4000;
  PlatOnOff(SUPERCARRY_OBJ(obj)->platform, 0);
  NewBuzzFrames(obj->p112c->pad, 1, 0);
  GameAudio_PlaySfx(0x92, &SUPERCARRY_OBJ(obj)->pos, 0, 0);
  PlayGruntSfx(obj);
}
extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x00644650
void FUN_00644650(struct CreditsObj_s *obj) {
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    for (i32 i = 0; i < g_unk00ab3988; i++) {
      Unk644650Player *p = (Unk644650Player *)Player[i];
      if (p != 0 && (p->flags & 1) != 0 && (p->flags & 0x1000) != 0 &&
          p->b9db == LEGOCONTEXT_SUPERCARRY) {
        if (p->gizmo != 0) {
          p->gizmo->f_a0 &= ~0x20000000;
          p->gizmo->f_a0 &= ~0x40000000;
          p->gizmo->f_a0 |= 0x800000;
          GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)p->gizmo, 1);
        }
        p->b9db = -1;
      }
    }
  }
}
// GLOBAL: LEGOBATMAN 0x00961980
extern i16 LEGOACT_SUPERCARRY_IDLE;

// FUNCTION: LEGOBATMAN 0x00644700
void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate) {
  f32 f = 0.0f;
  Unk00ad1080 *s = 0;
  i32 idx = -1;
  i32 angle;
  if ((OF(OF(OF(obj, void *, 0x54), void *, 0x24), u32, 0x148) & 0x80000000) &&
      (OF(blowup, u8, 0xa8) & 4))
    return;
  OF(obj, u32, 0x9e4) &= 0xdfffffff;
  GameObject_s *other = player;
  if (other == obj)
    other = player2;
  if (!(OF(blowup, u8, 0xa8) & 2) && other &&
      OF(other, i8, 0x9db) == LEGOCONTEXT_SUPERCARRY &&
      OF(other, void *, 0x9bc) == blowup)
    return;
  if (FUN_005f5350(obj, (struct Unk5f5350TgtA *)blowup, 0))
    return;
  if (OF(blowup, u8, 0xa8) & 2) {
    s = Unk_00642ac0(blowup);
    if (s) {
      if (s->p[0]) {
        if (s->p[1])
          return;
      }
      idx = (s->p[0] == 0);
      if (idx != -1) {
        angle = OF(s->p[idx], u16, 0x9ca);
        goto have_angle;
      }
    } else {
      s = SCSlot_Alloc();
      if (s == 0)
        return;
      s->active = 1;
      s->p[0] = obj;
      s->blowup = blowup;
    }
  }
  angle = (u16)NuAtan2D(OF(blowup, f32, 0x20), OF(blowup, f32, 0x28));
have_angle:
  if (g_unk00966720) {
    u16 r = FUN_00642c00((char *)obj, (char *)OF(blowup, void *, 0xb0) + 0x30,
                         angle, (f32 *)((char *)obj + 0x94c),
                         (f32 *)((char *)obj + 0x958),
                         (i16 *)((char *)obj + 0x9ca), &f);
    if (idx == -1) {
      OF(obj, u16, 0x5a) = r - OF(obj, u16, 0x9ca);
    } else {
      OF(obj, u16, 0x5a) = -OF(s->p[idx], u16, 0x5a);
      OF(obj, u16, 0x9ca) = -OF(s->p[idx], u16, 0x9ca);
    }
  } else {
    NuMtxRotateY((numtx_s *)blowup, 0x8000 - OF(obj, u16, 0x5a));
    OF(obj, nuvec_s, 0x94c) = OF(blowup, nuvec_s, 0);
    OF(obj, nuvec_s, 0x958) = OF(blowup, nuvec_s, 0x10);
    OF(obj, nuvec_s, 0x964) = OF(blowup, nuvec_s, 0x20);
  }
  if (s) {
    if (idx != -1) {
      s->p[idx == 0] = obj;
      s->busy = 1;
    } else {
      s->f4 = f;
    }
  }
  OF(obj, u8, 0x9db) = (u8)LEGOCONTEXT_SUPERCARRY;
  OF(obj, u32, 0x9e4) &= 0xffbfffbf;
  OF(obj, void *, 0x9bc) = blowup;
  OF(obj, u32, 0x9a8) = 0;
  OF(obj, u8, 0x9df) = 0;
  OF(blowup, u32, 0xa0) &= 0xefffffff;
  f32 *pos = (f32 *)((char *)OF(obj, void *, 0x9bc) + 0x58);
  if (immediate == 0 && g_unk0096197c != -1 &&
      OF(OF(obj, void *, 0x50), void **, 0xc)[g_unk0096197c] != 0) {
    OF(obj, u8, 0x9d9) = 0;
    OF(obj, i16, 0x9d0) = g_unk0096197c;
    f32 d =
        AnimDuration(OF(obj, i16, 0x15b0), OF(obj, i16, 0x9d0), 0.0f, 0.0f, 1);
    OF(obj, f32, 0x98c) = d;
    if (d <= 0.0f)
      OF(obj, f32, 0x98c) = 0.5f;
    OF(obj, u16, 0x5a) =
        NuAtan2D(pos[0] - OF(obj, f32, 0x80), pos[2] - OF(obj, f32, 0x88));
  } else {
    OF(obj, u8, 0x9d9) = 2;
    OF(obj, u16, 0x9d0) = LEGOACT_SUPERCARRY_IDLE;
    OF(obj, f32, 0x98c) = 0.0f;
    if (immediate == 0) {
      if (!(OF(blowup, u8, 0xa8) & 2) || idx != -1)
        SuperCarry_PickUpBlowUp(obj);
    }
  }
  void *p24 = OF(OF(obj, void *, 0x54), void *, 0x24);
  if (OF(p24, u32, 0x13c) & 0x100)
    OF(obj, f32, 0x988) = OF(p24, f32, 0x108);
  else
    OF(obj, f32, 0x988) = 0.5f;
}
// GLOBAL: LEGOBATMAN 0x00961984
extern i16 LEGOACT_SUPERCARRY_WALK;

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type);

// FUNCTION: LEGOBATMAN 0x00644ab0
static char *FUN_00644ab0(GameObject_s *obj, char *w, char *p2) {
  struct {
    f32 best;
    char *found;
  } res;
  nuvec_s dv;
  nuvec_s rot;
  char *e;
  i32 i;
  res.best = 100000.0f;
  NuVecRotateY(&rot, (nuvec_s *)((f32 *)&v001), OF(obj, u16, 0x5a));
  e = OF(w, char *, 0x5230);
  i = 0;
  res.found = 0;
  if (e == 0)
    goto done;
  i32 n = OF(w, i32, 0x5228);
  if (i < n) {
    do {
      if (p2 != 0) {
        e = p2;
        i = n;
      }
      u32 fl = OF(e, u32, 0xa0);
      if ((fl & 1) == 0 && (fl & 0x800000) != 0 && (fl & 0x4000) != 0 &&
          (fl & 0x8000) != 0 && (OF(e, u16, 0xa8) & 5) != 0 &&
          (OF(e, i16, 0x10e) == -1 ||
           OF(obj, i16, 0x15b8) != OF(e, i16, 0x10e))) {
        u32 pf = OF(OF(OF(obj, void *, 0x54), void *, 0x24), u32, 0x148);
        void *it;
        if (((pf & 0x80000000) == 0 || (OF(e, u16, 0xa8) & 4) == 0) &&
            ((pf & 0x200) == 0 || (OF(obj, u32, 0x1418) & 0x400000) != 0 ||
             (it = PlayerItemType_FindFromIx(
                  OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
             (OF(it, u64, 0x30) & 0x200000) == 0) &&
            ((OF(e, u8, 0xa8) & 4) == 0 ||
             (it = PlayerItemType_FindFromIx(
                  OF(OF(e, char *, 0xb0), i8, 0x106))) == 0 ||
             PlayerItems_DontPickUpItemType(obj, (PLAYERITEMTYPE_s *)it) ==
                 0) &&
            !(OF(e, f32, 0x68) > OF(obj, f32, 0x194))) {
          f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58),
                               (nuvec_s *)((char *)obj + 0x80), &dv);
          if (d < res.best) {
            f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + 0.25;
            if (d < r * r) {
              if (dv.x * rot.x + dv.z * rot.z > 0.0) {
                res.best = d;
                res.found = e;
              } else if ((OF(e, u8, 0xa8) & 4) != 0) {
                f32 t = d * 2.0f;
                if (t < res.best) {
                  res.best = t;
                  res.found = e;
                }
              }
            }
          }
        }
      }
      n = OF(w, i32, 0x5228);
      i++;
      e += 0x12c;
    } while (i < n);
  }
  if (Player[0] != 0 && Player[1] != 0 &&
      ((void *)obj == Player[0] || (void *)obj == (void *)Player[1])) {
    void *o = (void *)Player[OF(obj, i8, 0x24c) == 0];
    if (OF(o, i8, 0x9db) == LEGOCONTEXT_SUPERCARRY) {
      e = OF(o, char *, 0x9bc);
      if ((OF(e, u8, 0xa8) & 2) != 0) {
        f32 d = NuVecDistSqr((nuvec_s *)(e + 0x58),
                             (nuvec_s *)((char *)obj + 0x80), &dv);
        if (d < res.best) {
          f32 r = OF(obj, f32, 0x1dc) + OF(e, f32, 0xb4) + 0.25;
          if (d < r * r && rot.z * dv.z + rot.x * dv.x > 0.0) {
            res.found = e;
          }
        }
      }
    }
  }
done:
  return res.found;
}

// FUNCTION: LEGOBATMAN 0x00644dc0
i32 FUN_00644dc0(GameObject_s *obj, f32 speed, u16 target) {
  Unk00ad1080 *s = SuperCarry_FindCoopCarryByObj((GameObject_s *)obj);
  OF(obj, nuvec_s, 0x1440).x = 0.0f;
  OF(obj, nuvec_s, 0x1440).z = 0.0f;
  if (s != NULL) {
    if (s->busy == 0) {
      OF(obj, nuvec_s, 0x1440).x = 0.0f;
      OF(obj, nuvec_s, 0x1440).y = 0.0f;
      OF(obj, nuvec_s, 0x1440).z = 0.0f;
    } else {
      i32 k = obj != s->p[0];
      f32 half;
      f32 dist;
      nuvec_s d;
      if (OF(obj, u8, 0x1fc) & 0x80) {
        dist = NuFabs(NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80),
                                (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d));
        NuAtan2D(-d.x, -d.z);
        half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5f;
        if (speed > 0.0f) {
          if (dist > s->f4 + 0.12f) {
            return SuperCarry_Walk(obj, NuAtan2D(-d.x, -d.z), half);
          } else if (s->f4 + 0.1f > dist) {
            return SuperCarry_Walk(obj, NuAtan2D(d.x, d.z), half);
          } else {
            OF(obj, nuvec_s, 0x1440).x =
                NuSinApprox(OF(obj, GAMEPAD_s *, 0x112c)->input_angle) * half;
            OF(obj, nuvec_s, 0x1440).z =
                NuCosApprox(OF(obj, GAMEPAD_s *, 0x112c)->input_angle) * half;
            return 0;
          }
        } else {
          OF(obj, nuvec_s, 0x1440).x = 0.0f;
          OF(obj, nuvec_s, 0x1440).y = 0.0f;
          OF(obj, nuvec_s, 0x1440).z = 0.0f;
        }
      } else {
        GameObject_s *other = (GameObject_s *)s->p[k == 0];
        dist = NuFabs(NuVecDist((nuvec_s *)((char *)obj + 0x80),
                                (nuvec_s *)((char *)other + 0x80), &d));
        half = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5f;
        if (dist > s->f4 + 0.12f) {
          return SuperCarry_Walk(obj, NuAtan2D(-d.x, -d.z), half);
        } else if (s->f4 + 0.1f > dist) {
          return SuperCarry_Walk(obj, NuAtan2D(d.x, d.z), half);
        } else if (OF(other, GAMEPAD_s *, 0x112c)->input_magnitude == 0.0f) {
          OF(obj, nuvec_s, 0x1440).x = 0.0f;
          OF(obj, nuvec_s, 0x1440).y = 0.0f;
          OF(obj, nuvec_s, 0x1440).z = 0.0f;
        }
      }
      return 0;
    }
  }
  if (speed > 0.0f) {
    f32 spd;
    u16 a;
    if (OF(obj, u8, 0x9d9) == 3 && OF(obj, i16, 0x9d0) != -1 &&
        OF(OF(obj, void *, 0x50), void **, 0xc)[OF(obj, i16, 0x9d0)] != NULL) {
      spd = AnimSpeedZ((CHARACTERMODEL_s *)OF(obj, void *, 0x50),
                       OF(obj, i16, 0x9d0));
      if (spd <= 0.0f) {
        spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5f;
      }
    } else if (OF(obj, u8, 0x9d9) == 3) {
      spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5f;
    } else if (OF(obj, u8, 0x9d9) == 6) {
      if ((i16)LEGOACT_SUPERCARRY_WALK != 0 &&
          OF(OF(obj, void *, 0x50), void **,
             0xc)[(i16)LEGOACT_SUPERCARRY_WALK] != NULL) {
        spd = AnimSpeedZ((CHARACTERMODEL_s *)OF(obj, void *, 0x50),
                         (i16)LEGOACT_SUPERCARRY_WALK);
      } else {
        spd = OF(OF(OF(obj, void *, 0x54), void *, 0x24), f32, 0xb0) * 0.5f;
      }
    } else {
      spd = 0.0f;
    }
    if ((OF(obj, u32, 0x9e4) & 0x400000) != 0 &&
        OF(obj, void *, 0x9a8) != NULL) {
      a = target;
    } else {
      a = OF(obj, u16, 0x58);
    }
    if (spd > 0.0f) {
      OF(obj, nuvec_s, 0x1440).x = NuSinApprox(a) * spd;
      OF(obj, nuvec_s, 0x1440).z = NuCosApprox(a) * spd;
    }
  } else if (s != NULL && s->busy != 0 && !(OF(obj, u8, 0x1fc) & 0x80)) {
    void *other = s->p[obj == s->p[0]];
    if (OF(other, GAMEPAD_s *, 0x112c)->input_magnitude != 0.0f) {
      OF(obj, nuvec_s, 0x1440) = OF(other, nuvec_s, 0x1440);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006451c0
i32 FUN_006451c0(GameObject_s *obj, i32 target) {
  u8 mode = OF(obj, u8, 0x9d9);
  if (mode == 0) {
    OF(obj, u16, 0x246) = OF(obj, u16, 0x58) =
        SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 12.0f);
  } else if (mode == 5) {
    void *o = OF(obj, void *, 0x9a8);
    if (o != 0)
      OF(obj, u16, 0x5a) = NuAtan2D(OF(o, f32, 0x80) - OF(obj, f32, 0x80),
                                    OF(o, f32, 0x88) - OF(obj, f32, 0x88));
    OF(obj, u16, 0x246) = OF(obj, u16, 0x58) =
        SeekRot(OF(obj, u16, 0x58), OF(obj, u16, 0x5a), 8.0f);
  } else {
    if (mode != 2 && mode != 3 && mode != 6)
      return 1;
    Unk00ad1080 *s = SuperCarry_FindCoopCarryByObj((GameObject_s *)obj);
    if (s != 0) {
      if (s->busy == 0)
        return 1;
      u32 k = (obj != s->p[0]);
      nuvec_s d;
      NuVecDist((nuvec_s *)((char *)s->p[k] + 0x80),
                (nuvec_s *)((char *)s->p[k == 0] + 0x80), &d);
      i32 a = NuAtan2D(-d.x, -d.z);
      OF(obj, u16, 0x58) = (u16)a;
      if (OF(OF(obj, void *, 0x112c), f32, 0x28) > 0.0f)
        OF(obj, u16, 0x58) =
            TurnRot(a, target, (i32)(OF(obj, f32, 0x988) * 16384.0 * 8.0), 0);
      OF(obj, u16, 0x246) =
          SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
      OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
      return 0;
    }
    void *o;
    if ((OF(obj, u32, 0x9e4) & 0x400000) != 0 &&
        (o = OF(obj, void *, 0x9a8)) != 0) {
      u16 a = NuAtan2D(OF(o, f32, 0x5c) - OF(obj, f32, 0x5c),
                       OF(o, f32, 0x64) - OF(obj, f32, 0x64));
      OF(obj, u16, 0x58) = TurnRot(
          OF(obj, u16, 0x58), a, (i32)(OF(obj, f32, 0x988) * 16384.0 * 8.0), 0);
      OF(obj, u16, 0x246) =
          SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
      OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
      return 1;
    } else {
      if (OF(OF(obj, void *, 0x112c), f32, 0x28) > 0.0f) {
        OF(obj, u16, 0x58) =
            TurnRot(OF(obj, u16, 0x58), target,
                    (i32)(OF(obj, f32, 0x988) * 16384.0 * 8.0), 0);
      }
    }
    OF(obj, u16, 0x246) =
        SeekRot(OF(obj, u16, 0x246), OF(obj, u16, 0x58), 10.0f);
    OF(obj, u16, 0x5a) = OF(obj, u16, 0x58);
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x00966724
i32 SuperCarry_PutDownDrop = 1;
// GLOBAL: LEGOBATMAN 0x00966728
f32 SUPERCARRY_JUMPSPEED = 1.4f;
// GLOBAL: LEGOBATMAN 0x0096672c
f32 g_unk0096672c = 2.0f; // boss lock-on range
// GLOBAL: LEGOBATMAN 0x00966730
f32 g_unk00966730 = 2.5f; // boss lock-off range
// GLOBAL: LEGOBATMAN 0x00966734
f32 g_unk00966734[4] = {1.0f, 1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x00966744
f32 g_unk00966744 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00966748
f32 g_unk00966748 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00966750
i32 g_unk00966750 = 5599;
// GLOBAL: LEGOBATMAN 0x00966754
u16 g_unk00966754 = 70;
// GLOBAL: LEGOBATMAN 0x00966758
u16 g_unk00966758 = 10;
// GLOBAL: LEGOBATMAN 0x00ad10a8
i32 g_unk00ad10a8 = 0; // SuperCarry_UseActionButton
// GLOBAL: LEGOBATMAN 0x00ad10ac
i32 g_unk00ad10ac = 0; // throwing allowed
// GLOBAL: LEGOBATMAN 0x00ad10b0
i32 g_unk00ad10b0 = 0; // bashing allowed
// GLOBAL: LEGOBATMAN 0x00ad10b4
i32 g_unk00ad10b4 = 0; // jumping allowed
// GLOBAL: LEGOBATMAN 0x00ad10b8
i32 g_unk00ad10b8 = 0;
// GLOBAL: LEGOBATMAN 0x00ad10bc
i32 g_unk00ad10bc = 0;
// GLOBAL: LEGOBATMAN 0x00ad10c0
u32 g_unk00ad10c0 = 0;

struct Unk645490Tech {
  char pad0[0xa0];
  u32 fa0;
  char pad1[0x122 - 0xa4];
  u8 b122;
};
struct Unk645490Obj {
  char pad0[0x9bc];
  Unk645490Tech *tech;
  char pad1[0x9db - 0x9c0];
  char b9db;
  char pad2[0x9e4 - 0x9dc];
  u32 f9e4;
};

void FUN_00643ec0(char *obj, i32 mode);

extern ADDGAMEMSG AddGameMsg_Default;
extern char *g_unk00a95800;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

struct Unk645660Item {
  char pad0[0xb0];
  char *type; // special lives at +0x30
};
struct Unk645660Obj {
  char pad0[0x80];
  nuvec_s pos; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags1fc;
  char pad200[0x9bc - 0x200];
  Unk645660Item *item; // 0x9bc
  char pad9c0[0x9ca - 0x9c0];
  u16 angle; // 0x9ca
  char pad9cc[0x9d9 - 0x9cc];
  u8 b9d9;
  char pad9da;
  char b9db;
};
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;

void FUN_00643e20(char *obj, f32 *out, f32 *add);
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

// GLOBAL: LEGOBATMAN 0x0096671c
extern i32 g_unk0096671c;
// GLOBAL: LEGOBATMAN 0x00ab0598
extern i32 dco_locatorposonly;

void FUN_00643aa0(char *obj, void *m, nuvec_s *out);
void FUN_00643d10(char *obj, f32 *out, f32 offset);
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
struct JObj;

// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728; // jump button
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c; // action button
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730; // special button
// GLOBAL: LEGOBATMAN 0x00960e0c
extern i32 g_unk00960e0c;
// GLOBAL: LEGOBATMAN 0x00960e44
extern i32 g_unk00960e44;
// GLOBAL: LEGOBATMAN 0x00961988
extern i16 LEGOACT_SUPERCARRY_THROW;
// GLOBAL: LEGOBATMAN 0x0096198c
extern i16 LEGOACT_SUPERCARRY_PUTDOWN;
// GLOBAL: LEGOBATMAN 0x00961990
extern i16 LEGOACT_SUPERCARRY_BASH;
// GLOBAL: LEGOBATMAN 0x00961994
extern i16 LEGOACT_SUPERCARRY_JUMP;
// GLOBAL: LEGOBATMAN 0x00961998
extern i16 LEGOACT_SUPERCARRY_LAND;
// GLOBAL: LEGOBATMAN 0x0096199c
extern i16 g_unk0096199c; // falling
// GLOBAL: LEGOBATMAN 0x009619a0
extern i16 LEGOACT_SUPERCARRY_FALLLAND;
// GLOBAL: LEGOBATMAN 0x00965604
extern f32 PUNCHGAP;
// GLOBAL: LEGOBATMAN 0x009cb0d4
extern i32 g_unk009cb0d4; // objopponent_ignoreaiopponent
// GLOBAL: LEGOBATMAN 0x00ad10a0
extern i32 (*CanSuperCarryFn)(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00ad10a4
extern i32 g_unk00ad10a4;
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);

i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 a, i32 b);
JObj *ObjOpponent(JObj *object, f32 range, f32 extra_radius,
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
i32 FUN_0062b910(struct Unk62acf0World *world, struct Unk62b910Obj *obj);
bool IsUnk0062bf50Clear(struct Unk0062bf50 *p, i32 item);
struct Unk0062bff0Target *FUN_0062bff0(struct Unk0062bff0Obj *o);
void FUN_0062c880(char *obj, i32 a, i32 b);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 gap);
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
void SuperCarry_Start(GameObject_s *obj, void *blowup, i32 immediate);

#define HAS_ANIM(object, action) (((void **)(object)->p50->p0c)[action] != 0)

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

struct Unk646ee0Obj {
  u8 pad0[0x16];
  u8 b16;
};
extern GIZMOBLOWUPTYPE_s *g_unk00ac739c;

// FUNCTION: LEGOBATMAN 0x00645450
i32 SuperCarry_Carrying(GameObject_s *object) {
  if (LEGOCONTEXT_SUPERCARRY != -1 &&
      object->character_context == LEGOCONTEXT_SUPERCARRY) {
    if (object->context_phase == 2 || object->context_phase == 3 ||
        object->context_phase == 6)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00645490
void SuperCarry_Release(GameObject_s *object) {
  Unk645490Obj *o = (Unk645490Obj *)object;
  if (LEGOCONTEXT_SUPERCARRY != -1) {
    if (o->b9db == LEGOCONTEXT_SUPERCARRY) {
      Unk645490Tech *t = o->tech;
      if (t != 0 && (t->b122 & 1) && (t->fa0 & 0x50800000) == 0 &&
          (o->f9e4 & 0x20000000) == 0) {
        FUN_00642b70(o);
        FUN_00643ec0((char *)o, 1);
        o->b9db = (char)0xff;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006454f0
i32 FUN_006454f0(void) { return g_unk00ad10b8 != 0; }

// FUNCTION: LEGOBATMAN 0x00645500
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

// FUNCTION: LEGOBATMAN 0x00645550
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

// FUNCTION: LEGOBATMAN 0x00645660
void FUN_00645660(Unk645660Obj *obj, i32 unused) {
  Unk645660Item *item = obj->item;
  nuvec_s out, add, diff, mx, mn, pt;
  if (LEGOCONTEXT_SUPERCARRY == -1)
    return;
  if (obj->b9db != LEGOCONTEXT_SUPERCARRY)
    return;
  if (item == 0)
    return;
  if (obj->b9d9 == 0)
    return;
  nuvec_s *pos = &obj->pos;
  FUN_00643e20((char *)obj, &out.x, &add.x);
  NuSpecialGetBounds(item->type + 0x30, &mn, &mx);
  pt.y = mn.y;
  if (obj->angle != 0 && obj->angle != 0x8000) {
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
  NuVecRotateY(&pt, &pt, -obj->angle);
  NuVecMtxTransform(&pt, &pt, (numtx_s *)item);
  NuVecAdd(&pt, &pt, &add);
  PushAway(&add, 0.1f, 0, 0, 0, (i32)&obj, 1, 10.0f, 5);
  if (obj->flags1fc & 0x80) {
    NuVecSub(&diff, &pt, pos);
    NuVecMag(&diff);
    if (NewRayCastScaleYMask(&obj->pos, &diff, 0.0f, 1.0f, 0,
                             g_unk009623b4 | 0x1f) != 0) {
      NuVecAdd(&diff, pos, &diff);
      PushAway(&diff, 10.0f, 0, 0, (i32)obj, 0, 0, 10.0f, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006458d0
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
    FUN_00643aa0((char *)obj, &mtx, &off);
    if (slot != 0) {
      nuvec_s pos;
      GameObject_s *other = slot->p[0] != obj ? slot->p[0] : slot->p[1];
      NuVecSub(&v, (nuvec_s *)((char *)obj + 0xc08),
               (nuvec_s *)((char *)obj + 0xbc8));
      NuVecScale(&v, &v, 0.5f);
      NuVecAdd(&v, (nuvec_s *)((char *)obj + 0xbc8), &v);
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
        NuVecSub(&pos, (nuvec_s *)((char *)other + 0xc08),
                 (nuvec_s *)((char *)other + 0xbc8));
        NuVecScale(&pos, &pos, 0.5f);
        NuVecAdd(&pos, (nuvec_s *)((char *)other + 0xbc8), &pos);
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
    nuvec_s *r = (nuvec_s *)((char *)obj + 0x94c);
    *(nuvec_s *)&mtx.m00 = r[0];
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
    FUN_00643d10((char *)obj, &v.x, 0.0f);
    NuVecAdd(&v, &v, &off);
    to = mtx;
    to.m30 = to.m31 = to.m32 = 0.0f;
    f32 t;
    if (*(f32 *)((char *)obj + 0x970) <= 0.0f) {
      t = 1.0f;
    } else {
      if (*(f32 *)((char *)obj + 0x970) > 0.25f) {
        f32 lo = *(f32 *)((char *)obj + 0x970) - 0.25;
        t = 1.0f -
            (obj->context_timer - lo) / (*(f32 *)((char *)obj + 0x970) - lo);
      } else {
        t = 1.0f - obj->context_timer / *(f32 *)((char *)obj + 0x970);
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
      char *data = *(char **)((char *)obj->p54 + 0x24);
      DrawObjectOnCharacter(
          WORLD, obj, -1,
          (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
          *(signed char *)(data + 0x208), *(signed char *)(data + 0x209),
          (numtx_s *)obj->locator_mtx, *(u8 *)((char *)obj + 0x15c4),
          obj->u1584, &mtx, &off, 1.0f, 1.0f, 0, 0);
    }
  } else {
    char *data = *(char **)((char *)obj->p54 + 0x24);
    DrawObjectOnCharacter(
        WORLD, obj, -1,
        (nuhspecial_s *)(((Unk006458d0Techno *)obj->techno)->type + 0x30),
        *(signed char *)(data + 0x208), *(signed char *)(data + 0x209),
        (numtx_s *)obj->locator_mtx, *(u8 *)((char *)obj + 0x15c4), obj->u1584,
        &mtx, &off, 1.0f, 1.0f, 0, 0);
  }
  dco_locatorposonly = 0;
}

// from saga-pc legoapi/carrying.cpp (SuperCarry_MoveCode)
// FUNCTION: LEGOBATMAN 0x00645f20
void FUN_00645f20(WORLDINFO_s *world, GameObject_s *object) {
  nuvec_s offset;
  nuvec_s position;
  if (LEGOCONTEXT_SUPERCARRY == -1) {
    return;
  }
  if (object->character_context == LEGOCONTEXT_SUPERCARRY) {
    f32 *frame = 0;
    if (OF(object, CarryFlags1fc, 0x1fc).active_player) {
      GameObjectSetCanUse(object, 0, 8, 0, 0.5f);
    } else if (object->use_action != 8) {
      SuperCarry_Release((GameObject_s *)object);
      return;
    }
    if (g_unk00ad10bc != 0 &&
        (object->context_phase == 2 || object->context_phase == 3 ||
         object->context_phase == 6)) {
      if (!OF(object, CarryFlags9e4, 0x9e4).has_boss_target) {
        object->force_target =
            FindNearestBoss(&object->position, g_unk0096672c, object);
        if (object->force_target != 0) {
          OF(object, CarryFlags9e4, 0x9e4).has_boss_target = 1;
        }
      } else {
        object->force_target =
            FindNearestBoss(&object->position, g_unk00966730, object);
        if (object->force_target == 0) {
          OF(object, CarryFlags9e4, 0x9e4).has_boss_target = 0;
        }
      }
    }
    if (HAS_ANIM(object, object->context_animation)) {
      frame = AnimPlaying(&OF(object, ANIMPACKET_s, 8),
                          object->context_animation, 1, 0);
      if (frame == 0) {
        return;
      }
    }
    switch (object->context_phase) {
    case 0: {
      i32 event = 0;
      if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
        char *blowup = (char *)object->techno;
        object->movement_facing_angle =
            NuAtan2D(OF(blowup, f32, 0x58) - object->collision_position.x,
                     OF(blowup, f32, 0x60) - object->collision_position.z);
        if (frame != 0) {
          f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                                     object->context_animation, 0);
          if (marker >= 1.0f && *frame >= marker) {
            event = 1;
          }
        }
      }
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        object->context_phase = 2;
        object->context_animation = LEGOACT_SUPERCARRY_IDLE;
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
          event = 1;
        }
      }
      if (event) {
        object->context_variant_flags |= 0x40;
        SuperCarry_PickUpBlowUp(object);
        OF(object, f32, 0x970) = object->context_timer;
      }
      return;
    }
    case 1: {
      i32 event = 0;
      if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
        if (frame != 0) {
          f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                                     object->context_animation, 0);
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
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
          event = 1;
        }
      }
      if (event) {
        object->context_variant_flags |= 0x40;
        NewBuzzFrames(object->p112c->pad, 1, 0);
        FUN_00643d10((char *)object, &position.x, 0.1f);
        if (SuperCarry_PutDownDrop != 0) {
          if (!FUN_00642e40(
                  &position.x, (char *)object->techno, (char *)object + 0x970,
                  OF(object, u16, 0x9ca) + object->movement_facing_angle, 1)) {
            FUN_00643ec0((char *)object, 3);
          }
        } else {
          FUN_00642e40(
              &position.x, (char *)object->techno, (char *)object + 0x970,
              OF(object, u16, 0x9ca) + object->movement_facing_angle, 0);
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
          char *plug = (char *)Plug_FindNearest(
              (struct Unk66e8b0List *)OF(WORLD, void *, 0x52f8),
              &object->collision_position, &dist, 1,
              OF(object->techno, u16, 0xaa), 0);
          if (plug != 0 && dist < OF(plug, f32, 0x40) * OF(plug, f32, 0x40)) {
            FUN_0062c880((char *)object, (i32)plug, 0xf);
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
            GameObject_s *target = (GameObject_s *)ObjOpponent(
                (JObj *)object, 1.0f, PUNCHGAP, 1, 0, 1);
            object->force_target = target;
            if (target == 0) {
              g_unk009cb0d4 = 1;
              object->force_target = (GameObject_s *)ObjOpponent(
                  (JObj *)object, 1.0f, PUNCHGAP, 1, 0, 2);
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
              NewRumble(object->p112c->pad, 0.6f, 0);
            }
            return;
          }
          if (put_down && g_unk00ad10a4 == 0 && object->f21c != 2000000.0f &&
              object->lower_position.y - object->f21c < 0.1f &&
              FUN_0062b910((struct Unk62acf0World *)world,
                           (struct Unk62b910Obj *)object) == 0) {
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
              OF(object, f32, 0x970) = object->lower_position.x;
              OF(object, f32, 0x974) = object->f21c;
              OF(object, f32, 0x978) = object->lower_position.z;
              NuVecRotateY(&offset, &OF(object, nuvec_s, 0x94c),
                           object->movement_angle);
              OF(object, nuvec_s, 0x970).x =
                  offset.x + OF(object, nuvec_s, 0x970).x;
              OF(object, nuvec_s, 0x970).z =
                  OF(object, nuvec_s, 0x970).z + offset.z;
            } else {
              FUN_00642b70(object);
              FUN_00643d10((char *)object, &position.x, 0.1f);
              if (SuperCarry_PutDownDrop != 0) {
                if (!FUN_00642e40(&position.x, (char *)object->techno,
                                  (char *)object + 0x970,
                                  OF(object, u16, 0x9ca) +
                                      object->movement_facing_angle,
                                  1)) {
                  FUN_00643ec0((char *)object, 3);
                }
              } else {
                FUN_00642e40(
                    &position.x, (char *)object->techno, (char *)object + 0x970,
                    OF(object, u16, 0x9ca) + object->movement_facing_angle, 0);
              }
              object->character_context = -1;
            }
            return;
          }
        }
      }
      if (g_unk00ad10b4 != 0 && LEGOACT_SUPERCARRY_JUMP != -1 &&
          (OF(object->p54->p24, u32, 0x144) & 0x2000) == 0 &&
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
              (-object->velocity.y / OF(object->p54->p24, f32, 0xb8)) * 2.0f;
        }
        object->context_variant_flags &= ~0x8000;
        object->context_duration += 0.1f;
        object->ground_flags = 0;
        OF(object, u16, 0x159c) = 0;
        OF(object, f32, 0x9a4) = object->collision_min.y;
        ResetAnimPacket(&OF(object, ANIMPACKET_s, 8), -1);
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
      if (OF(object, f32, 0x1230) > 0.2f && g_unk0096199c != -1 &&
          HAS_ANIM(object, g_unk0096199c)) {
        object->context_animation = g_unk0096199c;
      }
      return;
    }
    case 4: {
      i32 event;
      if (object->context_timer <= 0.0f &&
          OF(object, CarryFlags9e4, 0x9e4).event_done) {
        object->character_context = -1;
        return;
      }
      event = 0;
      if (frame != 0 && !OF(object, CarryFlags9e4, 0x9e4).event_done) {
        f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                                   object->context_animation, 0);
        if (marker >= 1.0f && *frame >= marker) {
          event = 1;
        }
      }
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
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
      NewRumble(object->p112c->pad, 0.6f, 0);
      return;
    }
    case 5: {
      i32 event;
      if (object->context_timer <= 0.0f &&
          OF(object, CarryFlags9e4, 0x9e4).event_done) {
        object->character_context = -1;
        return;
      }
      event = 0;
      if (frame != 0 && !OF(object, CarryFlags9e4, 0x9e4).event_done) {
        f32 marker = AnimListFrame((CHARACTERMODEL_s *)object->p50,
                                   object->context_animation, 0);
        if (marker >= 1.0f && *frame >= marker) {
          event = 1;
        }
      }
      object->context_timer -= FRAMETIME;
      if (object->context_timer <= 0.0f) {
        if (!OF(object, CarryFlags9e4, 0x9e4).event_done) {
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
      if (OF(object, CarryFlags9e4, 0x9e4).event_done) {
        GIZMOBLOWUP_s *blowup;
        i32 effect;
        FUN_00643e20((char *)object, &position.x, 0);
        blowup = (GIZMOBLOWUP_s *)object->techno;
        effect = 3;
        if (OF(blowup, f32, 0xbc) > 0.0f) {
          effect = 0xb;
        }
        GizmoBlowUp_AddEffects(&position, blowup, 0, effect, 0);
        NewRumble(object->p112c->pad, 0.6f, 0);
        NewBuzzFrames(object->p112c->pad, 2, 0);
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
          i32 fell = OF(object, CarryFlags9e4, 0x9e4).fell;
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
              ResetAnimPacket(&OF(object, ANIMPACKET_s, 8), -1);
              object->velocity.x = object->velocity.z = 0.0f;
              NewBuzzFrames(
                  object->p112c->pad,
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
        } else if (OF(object, CarryFlags9e4, 0x9e4).fell &&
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
          (!OF(object, CarryFlags9e4, 0x9e4).fell &&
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
    char *target;
    char *blowup;
    if (CanSuperCarryFn == 0 || CanSuperCarryFn(object) == 0) {
      return;
    }
    if ((object->b1fc & 0x80) == 0) {
      return;
    }
    if (object->ground_flags == 0 ||
        ObjLandReady((GameObject_s *)object) == 0) {
      return;
    }
    if (SuperCarry_FindCoopCarryByObj(object)) {
      FUN_00642b70(object);
    }
    if (((i32 (*)(void *, i32))IsUnk0062bf50Clear)(object, 0xc)) {
      blowup = FUN_00644ab0(object, (char *)world, 0);
      if (blowup != 0) {
        FUN_0062c880((char *)object, (i32)blowup, 0xc);
      }
    }
    target = (char *)FUN_0062bff0((struct Unk0062bff0Obj *)object);
    if (target == 0) {
      return;
    }
    blowup = FUN_00644ab0(object, (char *)world, target);
    if (blowup == 0) {
      return;
    }
    if ((OF(object->p112c, u32, 4) & g_unk0095f730) != 0) {
      SuperCarry_Start(object, blowup, 0);
      if ((object->b1fc & 0x80) != 0 && (OF(blowup, u8, 0xa8) & 1) != 0) {
        Hint_SetComplete(g_unk00960e0c);
        if ((object->p54->model_flags & 0x40000000) != 0) {
          Hint_SetComplete(g_unk00960e44);
        }
      }
    } else if ((object->b1fc & 0x80) != 0 && (OF(blowup, u8, 0xa8) & 1) != 0) {
      g_unk00ad10b8 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00646ee0
i32 FUN_00646ee0(Unk646ee0Obj *obj) {
  if (obj->b16 == 0) {
    i32 context = LEGOCONTEXT_SUPERCARRY;
    if (context != -1) {
      GIZMOBLOWUPTYPE_s *type = g_unk00ac739c;
      for (i32 i = 0; i < 8; i++) {
        GameObject_s *o = (GameObject_s *)Player[i];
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
// FUNCTION: LEGOBATMAN 0x00646f50
void Unk_00646f50(void) {}
