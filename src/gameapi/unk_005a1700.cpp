// gameapi/unk_005a1700.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"

#include "../batman/leveldata_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nusound/nusound_api.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include "playplane_unk.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <string.h>

f32 SeekLinearF(f32 current, f32 target, f32 step);

__declspec(noinline) void GameCam_NewShake(GAMECAMERA_s *camera, float amount,
                                           float duration, float speed);

extern i32 NuRndrSetSpecularLightPS(const NUVEC *direction,
                                    const NUVEC4 *intensity);

// GLOBAL: LEGOBATMAN 0x029f1bdc
extern NUVEC g_unk029f1bdc;
// GLOBAL: LEGOBATMAN 0x029f1be8
extern i32 g_unk029f1be8;
// GLOBAL: LEGOBATMAN 0x029f1bec
extern NUVEC4 g_unk029f1bec;
// GLOBAL: LEGOBATMAN 0x029f1bfc
extern i32 g_unk029f1bfc;
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
// GLOBAL: LEGOBATMAN 0x0095f66c
extern f32 GameCamShakeRadius;
// GLOBAL: LEGOBATMAN 0x0095f670
extern f32 GameCamShakeRetarget;
// GLOBAL: LEGOBATMAN 0x0095f674
extern f32 GameCamShakeDirSeek;
// GLOBAL: LEGOBATMAN 0x0095f678
extern f32 GameCamShakeOffsetSeek;
// GLOBAL: LEGOBATMAN 0x0095f66c
extern f32 GameCamShakeRadius;
// GLOBAL: LEGOBATMAN 0x0095f670
extern f32 GameCamShakeRetarget;
// GLOBAL: LEGOBATMAN 0x0095f674
extern f32 GameCamShakeDirSeek;
// FUNCTION: LEGOBATMAN 0x005a1650
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x005a1670
static void FUN_005a1670(const NUVEC *direction, const NUVEC4 *intensity) {
  if (direction != NULL) {
    g_unk029f1bdc = *direction;
    g_unk029f1be8 = 0;
  } else {
    g_unk029f1be8 = 1;
  }
  if (intensity != NULL) {
    g_unk029f1bec = *intensity;
    g_unk029f1bfc = 1;
  } else {
    g_unk029f1bfc = 0;
  }
  NuRndrSetSpecularLightPS(direction, intensity);
}

// Keeps FUN_005a1670 alive and static until its caller is in this file.
void Unk_InlineUser_005a1670(const NUVEC *direction, const NUVEC4 *intensity) {
  FUN_005a1670(direction, intensity);
}

// GLOBAL: LEGOBATMAN 0x0095f630
static i32 g_unk0095f630 = 10;
// GLOBAL: LEGOBATMAN 0x0095f634
static i32 g_unk0095f634 = 15;
// GLOBAL: LEGOBATMAN 0x0095f638
extern NUVEC PlayPlaneCorners[4];
// GLOBAL: LEGOBATMAN 0x0095f668
extern f32 PP_dist;
// GLOBAL: LEGOBATMAN 0x0095f66c
extern f32 GameCamShakeRadius;
// GLOBAL: LEGOBATMAN 0x0095f670
extern f32 GameCamShakeRetarget;
// GLOBAL: LEGOBATMAN 0x0095f674
extern f32 GameCamShakeDirSeek;
// GLOBAL: LEGOBATMAN 0x0095f678
extern f32 GameCamShakeOffsetSeek;

struct GAMECAMERA_s;
// FUNCTION: LEGOBATMAN 0x005a1700
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005a1720
void CamResetFloats_005a1720(GAMECAMERA_s *cam_) {
  GAMECAMERA_s *cam = (GAMECAMERA_s *)cam_;
  if (cam == 0) {
    cam = GameCam;
  }
  cam->adjusted_pitch_offset = 0.0f;
  cam->adjusted_yaw_offset = 0.0f;
  cam->look_pitch = 0.0f;
  cam->look_yaw = 0.0f;
  cam->look_pitch_target = 0.0f;
  cam->look_yaw_target = 0.0f;
  cam->unknown_218[0] = 0.0f;
  cam->unknown_218[1] = 0.0f;
  cam->unknown_218[2] = 0.0f;
  cam->unknown_218[3] = 1.0f;
}

struct Unk5a1770Raw {
  u8 pad0[0x90];
  u8 lx, ly, rx, ry; // 0x90..0x93
};
struct Unk5a1770Pad {
  Unk5a1770Raw *raw; // 0x00
  u32 btn;           // 0x04
  u8 pad8[0x1d];
  u8 type; // 0x25
};
struct Unk5a1770Pl {
  u8 pad0[0x1fc];
  u32 flags; // 0x1fc
  u8 pad200[0x112c - 0x200];
  Unk5a1770Pad *pad; // 0x112c
};
struct Unk5a1770Wx {
  u8 pad0[0xc8];
  f32 fc8, fcc;
};
struct Unk5a1770World {
  u8 pad0[0x12c];
  Unk5a1770Wx *f12c;
};
f32 SeekValF(f32 current, f32 target, f32 step);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 qrand(void);
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00ab3960
struct GameObject_s;
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00a96094
i32 (*g_unk00a96094)(Unk5a1770Pl *);
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ab399c
extern f32 g_unk00ab399c[2];
// GLOBAL: LEGOBATMAN 0x00869d58
extern f32 g_unk00869d58;
// GLOBAL: LEGOBATMAN 0x00851084
extern f32 g_unk00851084;

// FUNCTION: LEGOBATMAN 0x005a1770
void CamPadSway_005a1770(GAMECAMERA_s *cam_) {
  GAMECAMERA_s *cam = (GAMECAMERA_s *)cam_;
  if (cam == 0) {
    cam = GameCam;
  }
  cam->look_pitch_target = 0.0f;
  cam->look_yaw_target = 0.0f;
  if (MiniCutCam == 0) {
    f32 n = 0.0f;
    for (i32 i = 0; i < 2; i++) {
      Unk5a1770Pl *pl = (Unk5a1770Pl *)Player[i];
      if (pl != 0 && (pl->flags & 0x80) && pl->pad->raw != 0) {
        f32 xv, yv;
        i32 mode = 1;
        if (g_unk00a96094 != 0)
          mode = g_unk00a96094(pl);
        if (mode == 2) {
          Unk5a1770Pad *pad = ((Unk5a1770Pl *)Player[i])->pad;
          if (pad->type == 1) {
            u32 btn = pad->btn;
            u32 m = btn & (g_unk0095f748 | g_unk0095f74c);
            if (m == g_unk0095f748)
              xv = -1.0f;
            else if (m == g_unk0095f74c)
              xv = 1.0f;
            else
              xv = 0.0f;
            m = btn & (g_unk0095f740 | g_unk0095f744);
            if (m == g_unk0095f740)
              yv = -1.0f;
            else if (m == g_unk0095f744)
              yv = 1.0f;
            else
              yv = 0.0f;
          } else {
            xv = (f32)(((Unk5a1770Pl *)Player[i])->pad->raw->rx - 127.5);
            xv = xv * (1.0f / 127.5f);
            yv = (f32)(((Unk5a1770Pl *)Player[i])->pad->raw->ry - 127.5);
            yv = yv * (1.0f / 127.5f);
          }
          Unk5a1770Wx *wx = ((Unk5a1770World *)WORLD)->f12c;
          cam->look_pitch_target =
              (f32)((g_unk0095f630 << 16) / 360) * yv * wx->fc8 +
              cam->look_pitch_target;
          cam->look_yaw_target =
              (f32)((g_unk0095f634 << 16) / 360) * xv * wx->fcc +
              cam->look_yaw_target;
          n = n + 1.0;
        } else if (mode == 1) {
          Unk5a1770Raw *raw = ((Unk5a1770Pl *)Player[i])->pad->raw;
          xv = (f32)(raw->lx - 127.5);
          xv = xv * (1.0f / 127.5f);
          yv = (f32)(raw->ly - 127.5);
          yv = yv * (1.0f / 127.5f);
          Unk5a1770Wx *wx = ((Unk5a1770World *)WORLD)->f12c;
          cam->look_pitch_target =
              yv * (f32)((g_unk0095f630 << 16) / 360) * wx->fc8 +
              cam->look_pitch_target;
          cam->look_yaw_target =
              (f32)((g_unk0095f634 << 16) / 360) * xv * wx->fcc +
              cam->look_yaw_target;
          n = n + 1.0;
        }
      }
      if (n > 1.0f) {
        f32 inv = 1.0f / n;
        cam->look_pitch_target = cam->look_pitch_target * inv;
        cam->look_yaw_target = cam->look_yaw_target * inv;
      }
    }
  }
  {
    f32 c1 = cam->look_pitch_target;
    f32 c2 = cam->look_yaw_target;

    if (NuFabs(cam->look_pitch_target) < 182.0f &&
        NuFabs(cam->look_yaw_target) < 182.0f && g_unk00ab399c[0] >= 10.0f &&
        g_unk00ab399c[1] >= 10.0f) {
      cam->unknown_218[0] = cam->unknown_218[0] + FRAMETIME;
      if (ParticlesPerSecond(0.333f, FRAMETIME) > 0) {
        f32 a = (g_unk0095f630 << 16) / 360;
        cam->unknown_218[1] = qrand() * 1.5259021893143654e-5 * a * 2.0 - a;
        f32 b = (g_unk0095f634 << 16) / 360;
        cam->unknown_218[2] = qrand() * 1.5259021893143654e-5 * b * 2.0 - b;
        if (cam->unknown_218[0] < 10.0f) {
          f32 s = cam->unknown_218[0] / 10.0;
          cam->unknown_218[1] = cam->unknown_218[1] * s;
          cam->unknown_218[2] = cam->unknown_218[2] * s;
        }
      }
      c1 = cam->unknown_218[1];
      c2 = cam->unknown_218[2];
      f32 s3 = FRAMETIME * 3.0;
      cam->unknown_218[3] = SeekLinearF(cam->unknown_218[3], 0.075f, s3);
    } else {
      cam->unknown_218[0] = 0.0f;
      cam->unknown_218[1] = 0.0f;
      cam->unknown_218[2] = 0.0f;
      f32 s3 = FRAMETIME * 1.5;
      cam->unknown_218[3] = SeekLinearF(cam->unknown_218[3], 1.0f, s3);
    }
    f32 s3 = cam->unknown_218[3] * 3.0;
    cam->look_pitch = SeekLinearF(
        cam->look_pitch, c1, ((g_unk0095f630 << 16) / 360) * FRAMETIME * 2.0f);
    cam->look_yaw = SeekLinearF(
        cam->look_yaw, c2, ((g_unk0095f634 << 16) / 360) * FRAMETIME * 2.0f);
    cam->adjusted_pitch_offset =
        SeekValF(cam->adjusted_pitch_offset, cam->look_pitch, s3);
    cam->adjusted_yaw_offset =
        SeekValF(cam->adjusted_yaw_offset, cam->look_yaw, s3);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/camera.cpp
// FUNCTION: LEGOBATMAN 0x005a1db0
static void MakePlayPlane(KEEP_SCREEN_PLANE *plane, NUVEC *a, NUVEC *b,
                          NUVEC *c, NUVEC *d) {
  NUVEC first_edge;
  NUVEC second_edge;
  plane->point.x = (a->x + b->x + c->x + d->x) * 0.25f;
  plane->point.y = (a->y + b->y + c->y + d->y) * 0.25f;
  plane->point.z = (a->z + b->z + c->z + d->z) * 0.25f;
  NuVecSub(&first_edge, b, a);
  NuVecSub(&second_edge, c, a);
  NuVecCross(&plane->normal, &first_edge, &second_edge);
  NuVecNorm(&plane->normal, &plane->normal);
}

struct PlayCorner {
  NUVEC near_point;
  NUVEC far_point;
};
extern f32 PANEL3DMULX;
extern f32 PANEL3DMULY;
// GLOBAL: LEGOBATMAN 0x00a96374
extern i32 PlayPlanesUseRenderMtx;
// GLOBAL: LEGOBATMAN 0x00a96098
KEEP_SCREEN_PLANE PlayPlane[6];

// FUNCTION: LEGOBATMAN 0x005a1e30
void MakePlayPlanes(GAMECAMERA_s *camera) {
  NUVEC ray;
  PlayCorner corners[4];
  i32 i;
  for (i = 0; i < 4; i++) {
    ray.x = PlayPlaneCorners[i].x * PANEL3DMULX;
    ray.y = PlayPlaneCorners[i].y * PANEL3DMULY;
    ray.z = PlayPlaneCorners[i].z;
    NuVecMtxRotate(&ray, &ray,
                   PlayPlanesUseRenderMtx != 0 ? &camera->render_mtx
                                               : &camera->target_mtx);
    NuVecAdd(&corners[i].near_point, &ray, &camera->position);
    NuVecNorm(&ray, &ray);
    corners[i].far_point.x = corners[i].near_point.x + PP_dist * ray.x;
    corners[i].far_point.y = (PP_dist * ray.y) + corners[i].near_point.y;
    corners[i].far_point.z = corners[i].near_point.z + PP_dist * ray.z;
  }
  // Plane order is near, left, right, top, bottom, far.
  MakePlayPlane(&PlayPlane[1], &corners[0].near_point, &corners[0].far_point,
                &corners[2].far_point, &corners[2].near_point);
  MakePlayPlane(&PlayPlane[2], &corners[1].far_point, &corners[1].near_point,
                &corners[3].near_point, &corners[3].far_point);
  MakePlayPlane(&PlayPlane[3], &corners[0].near_point, &corners[1].near_point,
                &corners[1].far_point, &corners[0].far_point);
  MakePlayPlane(&PlayPlane[4], &corners[2].near_point, &corners[2].far_point,
                &corners[3].far_point, &corners[3].near_point);
  MakePlayPlane(&PlayPlane[0], &corners[0].near_point, &corners[2].near_point,
                &corners[3].near_point, &corners[1].near_point);
  MakePlayPlane(&PlayPlane[5], &corners[0].far_point, &corners[1].far_point,
                &corners[3].far_point, &corners[2].far_point);
}

// FUNCTION: LEGOBATMAN 0x005a1fb0
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration,
                      float speed) {
  if (camera == 0) {
    camera = GameCam;
  }
  camera->shake_intensity = amount;
  camera->shake_decay = duration;
  camera->shake_freq = speed;
}

// FUNCTION: LEGOBATMAN 0x005a1fe0
void GameCam_UpdateShake(GAMECAMERA_s *camera, f32 ambient_amount) {
  nuvec_s offset;
  f32 amount;
  f32 rate;
  if (camera == 0) {
    camera = GameCam;
  }
  if (camera->shake_decay > 0.0f) {
    camera->shake_decay -= FRAMETIME;
  }
  if (camera->shake_decay > 0.0f) {
    amount = camera->shake_intensity;
  } else {
    amount = ambient_amount > 0.0f ? ambient_amount : 0.0f;
  }
  camera->shake_amplitude =
      SeekLinearF(camera->shake_amplitude, amount, FRAMETIME * 2.0f);
  if (NuVecDistSqr(&camera->shake_direction, &camera->shake_target, 0) <
      GameCamShakeRetarget * GameCamShakeRetarget) {
    camera->shake_target.x = 0.0f;
    camera->shake_target.y = qrand() * (1.0f / 65535.0f) * GameCamShakeRadius;
    camera->shake_target.z = 0.0f;
    NuVecRotateZ(&camera->shake_target, &camera->shake_target, qrand());
    camera->shake_target.x *= 4.0f / 3.0f;
  }
  rate = GameCamShakeDirSeek;
  if (camera->shake_decay > 0.0f) {
    rate = GameCamShakeDirSeek * camera->shake_freq;
  }
  SeekVec(&camera->shake_direction, &camera->shake_direction,
          &camera->shake_target, rate);
  rate = GameCamShakeOffsetSeek;
  if (camera->shake_decay > 0.0f) {
    rate = GameCamShakeOffsetSeek * camera->shake_freq;
  }
  SeekVec(&camera->shake_offset, &camera->shake_offset,
          &camera->shake_direction, rate);
  NuVecScale(&offset, &camera->shake_offset, camera->shake_amplitude);
  NuMtxPreRotateX(&camera->render_mtx,
                  (i32)(offset.y / GameCamShakeRadius *
                        (camera->shake_amplitude * 910.0f)));
  NuMtxPreRotateY(&camera->render_mtx,
                  (i32)(offset.x / GameCamShakeRadius *
                        (camera->shake_amplitude * 910.0f)));
}
