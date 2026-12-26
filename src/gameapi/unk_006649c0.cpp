// gameapi/unk_006649c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/nusound/nusound_api.h"
#include "anim_unk.h"
#include <math.h>

// FUNCTION: LEGOBATMAN 0x006649c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006649e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00664a80
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00664a90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006649c0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

extern const f32 g_unk008510a4;
extern u8 g_unk009605a4;
extern i16 g_unk00961b0c;
extern i32 g_unk00960eb4;
extern "C" f32 _AnimDuration(i32 a, i32 b, f32 c, f32 d, i32 e);
struct GameObject_s;
void SuperCarry_PickUpBlowUp(GameObject_s *obj);
void Hint_SetComplete(i32 id);

// GLOBAL: LEGOBATMAN 0x00851130
extern const f64 g_unk00851130;
// GLOBAL: LEGOBATMAN 0x00ab0648
extern u8 g_unk00ab0648;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern f32 g_unk0095fd2c[3];

// Nearest valid target in the world's 0x12c-byte entry array, in front of the
// player (a pickup/grab candidate).

// FUNCTION: LEGOBATMAN 0x00664ab0
void *FUN_00664ab0(void *world, char *player) {
  i32 i;
  f32 best = 100000.0f;
  char *entry = *(char **)((char *)world + 0x5230);
  void *result = 0;
  if (entry != 0) {
    for (i = 0; i < *(i32 *)((char *)world + 0x5228); i++, entry += 0x12c) {
      u32 flags = *(u32 *)(entry + 0xa0);
      if (flags & 1)
        continue;
      if ((flags & 0x800000) && (flags & 0x4000) && (flags & 0x8000) &&
          (*(u8 *)(entry + 0xa8) & 8)) {
        u16 id = *(u16 *)(entry + 0x10e);
        if (id == 0xffff || *(u16 *)(player + 0x15b8) != id) {
          nuvec_s diff;
          nuvec_s dir;
          f32 radius;
          f32 d = NuVecDistSqr((nuvec_s *)(entry + 0x40),
                               (nuvec_s *)(player + 0x80), &diff);
          g_unk00ab0648 = d < 4.0f;
          if (best > d) {
            radius = *(f32 *)(player + 0x1dc) + (f64)0.35f;
            if (d < radius * radius) {
              NuVecRotateY(&dir, (nuvec_s *)g_unk0095fd2c,
                           *(u16 *)(player + 0x58));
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

// FUNCTION: LEGOBATMAN 0x00664c20
void Unk_00664c20(char *o, i32 a, i32 *p) {
  f32 dur;
  f32 zero = 0.0f;
  *(u8 *)(o + 0x9db) = g_unk009605a4;
  *(i32 *)(o + 0x9bc) = a;
  *(u8 *)(o + 0x9d9) = 1;
  *(u8 *)(o + 0x9df) = 0;
  *(i16 *)(o + 0x9d0) = g_unk00961b0c;
  dur = _AnimDuration(*(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), zero, zero, 1);
  *(f32 *)(o + 0x98c) = dur;
  if (p) {
    *(f32 *)(o + 0x988) = 1.0f;
    *(i32 *)(o + 0x94c) = p[0];
    *(i32 *)(o + 0x950) = p[1];
    *(i32 *)(o + 0x954) = p[2];
  } else {
    *(f32 *)(o + 0x988) = zero;
  }
  if (dur <= zero) {
    *(f32 *)(o + 0x98c) = g_unk008510a4;
  }
  *(f32 *)(o + 0x998) = *(f32 *)(o + 0x98c);
  *(f32 *)(o + 0x970) = zero;
  SuperCarry_PickUpBlowUp((GameObject_s *)o);
  Hint_SetComplete(g_unk00960eb4);
}

extern "C" void NuSpecialGetBounds(void *special, nuvec_s *min, nuvec_s *max);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
struct nuhspecial_s;
struct numtx_s;
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x00664d00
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

extern const f32 g_unk008510bc;
extern const f32 g_unk00851af4;
extern const f32 g_unk0085158c;
extern const f32 g_unk008514cc;
extern const f64 g_unk008510a8;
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

// FUNCTION: LEGOBATMAN 0x00664e00
void FUN_00664e00(char *o) {
  char *blowup = *(char **)(o + 0x228);
  char *pl = *(char **)(o + 0xd4);
  f32 d[3];
  f32 dist;
  char *pos;
  if (*(u8 *)(pl + 0x1fc) & 0x80) {
    NuSoundAddRumble(**(nupad_s ***)(pl + 0x112c), g_unk00851af4, 0, 0.0f,
                     g_unk008510bc);
  }
  GameCam_NewShake(0, 1.0f, g_unk0085158c, 1.0f);
  GameCam_HitJudder();
  *(u32 *)(blowup + 0xa0) |= 0x800000;
  GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 0, -1, 0, 0, 0);
  pos = o + 0x30;
  GizmoBlowUp_AddEffects((nuvec_s *)pos, (GIZMOBLOWUP_s *)blowup, 1, 3, 0);
  if (*(u8 *)(o + 0x10c) & 8) {
    GameObject_s **p = Player;
    do {
      char *t = (char *)*p;
      if (t && (*(u8 *)(t + 0x1fc) & 0x80) && *(u8 *)(t + 0x257) == 0) {
        dist = NuFabs(
            NuVecDist((nuvec_s *)(t + 0x80), (nuvec_s *)pos, (nuvec_s *)d));
        if (dist <
            *(f32 *)((char *)*p + 0x1dc) + *(f32 *)(o + 0xe0) + g_unk008510a8) {
          ObjHitObj((GameObject_s *)pl, *p, 2, 0, 0, 1);
          NewRumble((nupad_s *)(**(void ***)(pl + 0x112c)), g_unk008510a4, 0);
          NewBuzz((nupad_s *)(**(void ***)(pl + 0x112c)), g_unk008514cc, 0);
        }
      }
      p++;
    } while ((i32)p < (i32)&Player[2]);
  }
  GizmoBlowupAddDefaultExplosionDebris((nuvec_s *)pos);
}

extern u32 g_unk00ab056c, g_unk00ab0570, g_unk00ab0574;
void FUN_00643d10(char *obj, f32 *out, f32 offset);

// FUNCTION: LEGOBATMAN 0x00664f90
void FUN_00664f90(char *o, f32 *m) {
  f32 off[3];
  u32 posb[3];
  f32 *pos = (f32 *)posb;
  u32 vec[3];
  f32 lm[16];
  f32 t;
  u32 *src;
  f32 w;
  vec[0] = g_unk00ab056c;
  vec[1] = g_unk00ab0570;
  vec[2] = g_unk00ab0574;
  u32 *q = (u32 *)(*(char **)(o + 0x9bc) + 0x30);
  posb[0] = q[0];
  posb[1] = q[1];
  posb[2] = q[2];
  NuMtxSetIdentity((numtx_s *)lm);
  NuMtxSetIdentity((numtx_s *)m);
  src = *(u32 **)(o + 0x9bc);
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
  if (*(f32 *)(o + 0x98c) >= 0.0f) {
    t = *(f32 *)(o + 0x98c) / *(f32 *)(o + 0x970);
  } else {
    t = 1.0f;
  }
  *(numtx_s *)m = *(numtx_s *)lm;
  NuMtxPreRotateX((numtx_s *)m, (i32)((1.0f - t) * -30.0 * 65536.0 / 360.0));
  m[12] = t * (off[0] - pos[0]) + pos[0];
  m[13] = t * (off[1] - pos[1]) + pos[1] +
          NuSinApprox((i32)(t * 32768.0)) * g_unk008510a8;
  m[14] = pos[2] + (off[2] - pos[2]) * t;
}

struct Unk00665120Part {
  u32 w[0x36];
};
// GLOBAL: LEGOBATMAN 0x0095e070
extern Unk00665120Part g_unk0095e070;
// GLOBAL: LEGOBATMAN 0x00967cf4
extern f32 g_unk00967cf4;
// GLOBAL: LEGOBATMAN 0x00967cf8
extern f32 g_unk00967cf8;
// GLOBAL: LEGOBATMAN 0x00967cfc
extern f32 g_unk00967cfc;
// GLOBAL: LEGOBATMAN 0x00967d00
extern f32 g_unk00967d00;
// GLOBAL: LEGOBATMAN 0x00967d04
extern f32 g_unk00967d04;
// GLOBAL: LEGOBATMAN 0x00967d08
extern f32 g_unk00967d08;
// GLOBAL: LEGOBATMAN 0x00ad10a4
extern i32 g_unk00ad10a4;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
f32 NuRandFloat(void);
void Jump_CalcLaunchVel(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *o);
void PlayGruntSfx(GameObject_s *o);
void PlayJumpSfx(GameObject_s *o, i32 type);

// FUNCTION: LEGOBATMAN 0x00665120
void FUN_00665120(char *o) {
  f32 m[16];
  f32 vel[3];
  Unk00665120Part part;
  char *p;
  if (*(u8 *)(o + 0x1fc) & 0x80) {
    NuSoundAddRumble(**(nupad_s ***)(o + 0x112c), g_unk008514cc, 0, 0.0f,
                     g_unk00851af4);
  }
  GameCam_HitJudder();
  FUN_00664f90(o, m);
  part = g_unk0095e070;
  part.w[0] = (u32)m;
  *(i8 *)(*(char **)(o + 0x9bc) + 0x11e) = (i8)g_unk00967d08;
  *(i8 *)(*(char **)(o + 0x9bc) + 0x11f) = (i8)(NuRandFloat() * g_unk00967d00);
  *(i8 *)(*(char **)(o + 0x9bc) + 0x120) = (i8)(NuRandFloat() * g_unk00967d04);
  *(u32 *)(*(char **)(o + 0x9bc) + 0xa0) |= 0x40000000;
  if (*(f32 *)(o + 0x988) == 0.0f) {
    vel[0] = -NuSinApprox(*(u16 *)(o + 0x58)) * g_unk00967cf8;
    vel[2] = -NuSinApprox(*(u16 *)(o + 0x58) + 0x4000) * g_unk00967cf8;
    vel[1] = g_unk00967cf4;
  } else {
    Jump_CalcLaunchVel(vel, &m[12], (f32 *)(o + 0x94c), (f32 *)&g_unk00ab056c,
                       g_unk00967cf8, g_unk00967cfc);
  }
  part.w[2] = (u32)vel;
  part.w[9] = *(u32 *)(*(char **)(o + 0x9bc) + 0xb0) + 0x30;
  *(f32 *)&part.w[6] = *(f32 *)(*(char **)(o + 0x9bc) + 0xb4);
  part.w[11] = 0x8011;
  *(f32 *)&part.w[5] = *(f32 *)&part.w[6];
  if (*(f32 *)(o + 0x988) != 0.0f) {
    part.w[11] = 0x8019;
  }
  if (g_unk00ad10a4 != 0 || (*(u8 *)(*(char **)(o + 0x9bc) + 0xa8) & 4)) {
    part.w[11] |= 0x100;
  }
  *(f32 *)&part.w[39] = FRAMETIME;
  *(f32 *)&part.w[7] = g_unk00967cfc;
  part.w[3] = (u32)o;
  part.w[17] = (u32)FUN_00664e00;
  part.w[41] = (u32)(o + 0x530);
  part.w[22] = (u32)FUN_00664d00;
  p = (char *)AddPart((AddPartParams *)&part);
  if (p != 0) {
    *(u32 *)(p + 0x228) = ObjHitObj_Flags((GameObject_s *)o);
    *(u32 *)(p + 0x228) = *(u32 *)(o + 0x9bc);
    *(i16 *)(p + 0x13e) = *(i16 *)(o + 0x9ca) + *(i16 *)(o + 0x5a);
  }
  PlayGruntSfx((GameObject_s *)o);
  PlayJumpSfx((GameObject_s *)o, 0);
}

// GLOBAL: LEGOBATMAN 0x00851120
extern const f32 g_unk00851120;
// GLOBAL: LEGOBATMAN 0x008510a4
extern const f32 g_unk008510a4;
// GLOBAL: LEGOBATMAN 0x008543e8
extern const f64 g_unk008543e8;
// GLOBAL: LEGOBATMAN 0x0086e9ec
extern const f32 g_unk0086e9ec;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
struct WORLDINFO_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void *FUN_00664ab0(void *world, char *player);
void Unk_00664c20(char *o, void *a, i32 b);
void FUN_0062c880(char *o, void *a, i32 b);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct Unk665380V3 {
  u32 a;
  u32 b;
  u32 c;
};

// FUNCTION: LEGOBATMAN 0x00665380
void FUN_00665380(GameObject_s *o_) {
  char *o = (char *)o_;
  f32 v[3];
  f32 c[3];
  i8 st = *(i8 *)(o + 0x9db);
  if ((st == -1 || st == *(i32 *)&g_unk009605a4) &&
      (*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x13c) & 0x800000)) {
    if (st == -1) {
      void *p = FUN_00664ab0(WorldInfo_CurrentlyActive(), o);
      if (p != 0) {
        if (*(u32 *)(*(char **)(o + 0x112c) + 4) & g_unk0095f730) {
          Unk_00664c20(o, p, 0);
        } else {
          FUN_0062c880(o, p, 0x26);
        }
      }
    }
    if (*(i8 *)(o + 0x9db) == *(i32 *)&g_unk009605a4) {
      if (*(i32 *)(o + 0x9bc) != 0) {
        i32 ang;
        Hint_SetComplete(g_unk00960eb4);
        GameCam_NewShake(0, g_unk0085158c, g_unk008510a4, g_unk00851120);
        NuVecSub((nuvec_s *)v, (nuvec_s *)(*(char **)(o + 0x9bc) + 0x58),
                 (nuvec_s *)(o + 0x80));
        ang = NuAtan2D(v[0], v[2]);
        *(u16 *)(o + 0x5a) = ang;
        c[1] = c[0] = 0.0f;
        c[2] = g_unk008543e8 - *(f32 *)(o + 0xac);
        NuVecRotateY((nuvec_s *)c, (nuvec_s *)c, (u16)ang);
        NuVecAdd((nuvec_s *)c, (nuvec_s *)(*(char **)(o + 0x9bc) + 0x40),
                 (nuvec_s *)c);
        NuVecSub((nuvec_s *)v, (nuvec_s *)c, (nuvec_s *)(o + 0x80));
        v[1] = 0.0f;
        NuVecScale((nuvec_s *)v, (nuvec_s *)v, g_unk0086e9ec);
        *(Unk665380V3 *)(o + 0x68) = *(Unk665380V3 *)v;
      }
      if (*(u8 *)(o + 0x9d9) == 1) {
        f32 *p =
            AnimPlaying((ANIMPACKET_s *)(o + 8), *(i16 *)(o + 0x9d0), 1, 0);
        f32 frame;
        if (p != 0 || *(i32 *)(*(char **)(*(char **)(o + 0x50) + 0xc) +
                               *(i16 *)(o + 0x9d0) * 4) == 0) {
          if (*(f32 *)(o + 0x98c) == *(f32 *)(o + 0x998)) {
            GameAudio_PlaySfx(0xc4, (nuvec_s *)(o + 0x80), 0, 0);
          }
          *(f32 *)(o + 0x98c) = *(f32 *)(o + 0x98c) - FRAMETIME;
        }
        frame = AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50),
                              *(i16 *)(o + 0x9d0), 1);
        if (((frame > 1.0f && p != 0 && frame <= *p) ||
             *(f32 *)(o + 0x98c) <= 0.0f) &&
            *(i32 *)(o + 0x9bc) != 0) {
          FUN_00665120(o);
          *(i32 *)(o + 0x9bc) = 0;
          return;
        }
        if (*(f32 *)(o + 0x98c) <= 0.0f) {
          *(u8 *)(o + 0x9db) = 0xff;
        }
      }
    }
  }
}

extern i32 g_unk00ab3648;
extern char *g_unk00ab364c;
extern i32 g_unk00ab0598;
void FUN_00664f90(char *o, f32 *m);

// FUNCTION: LEGOBATMAN 0x00665610
void FUN_00665610(void) {
  i32 i;
  f32 m[16];
  f32 frame;
  f32 *p;
  for (i = 0; i < g_unk00ab3648; i++) {
    char *o = g_unk00ab364c + i * 0x1648;
    if (*(i8 *)(o + 0x9db) == *(i32 *)&g_unk009605a4 &&
        *(i32 *)(o + 0x9bc) != 0) {
      frame = AnimListFrame(*(CHARACTERMODEL_s **)(o + 0x50),
                            *(i16 *)(o + 0x9d0), 0);
      p = AnimPlaying((ANIMPACKET_s *)(o + 8), *(i16 *)(o + 0x9d0), 1, 0);
      if ((frame > 1.0f && p != 0 && frame <= *p) ||
          *(f32 *)(o + 0x98c) <= 0.0f) {
        if (*(f32 *)(o + 0x970) == 0.0f) {
          *(f32 *)(o + 0x970) = *(f32 *)(o + 0x98c);
        }
        FUN_00664f90(o, m);
        NuSpecialDrawAt(
            (nuhspecial_s *)(*(char **)(*(char **)(o + 0x9bc) + 0xb0) + 0x30),
            (numtx_s *)m);
        g_unk00ab0598 = 0;
      } else {
        char *s = *(char **)(o + 0x9bc);
        NuSpecialDrawAt((nuhspecial_s *)(*(char **)(s + 0xb0) + 0x30),
                        (numtx_s *)s);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00665750
f32 FUN_00665750(f32 v) {
  v = sqrtf(v);
  return v;
}

// FUNCTION: LEGOBATMAN 0x00665770
void Unk_00665770(void) {}
