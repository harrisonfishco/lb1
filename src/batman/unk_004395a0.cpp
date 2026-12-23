// batman/unk_004395a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nurand.h"

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockrot_s { // size 0x4
  u16 x;                   // 0x0
  u16 y;                   // 0x2
} SOCKROT;

// TCS layout, from saga-pc legoapi/props/system/socksys.h
typedef struct sockposition_s { // size 0x38
  u8 unknown_00;                // 0x00
  i8 sock_index;                // 0x01
  i16 segment;                  // 0x02
  f32 ratio;                    // 0x04
  NUVEC midpoint;               // 0x08
  NUVEC camera_position;        // 0x14
  SOCKROT camera_rotation;      // 0x20

  union { // size 0x4
    SOCKROT midpoint_rotation;

    struct {              // size 0x4
      u16 midpoint_pitch; // 0x24
      u16 heading;        // 0x26
    };
  }; // 0x24

  i16 next_segment;        // 0x28
  i8 candidate_count;      // 0x2a
  u8 flags;                // 0x2b
  f32 distance;            // 0x2c
  f32 normalized_distance; // 0x30
  u32 candidate_mask;      // 0x34
} SOCKPOSITION;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct gamecamera_s { // size 0x230

  union { // size 0x38
    SOCKPOSITION sock_position;

    struct {         // size 0x2
      u8 unknown_00; // 0x000
      u8 sock;       // 0x001
    };
  }; // 0x000

  NUMTX mtx;                        // 0x038
  NUMTX target_mtx;                 // 0x078
  NUMTX render_mtx;                 // 0x0b8
  NUVEC shaken_right;               // 0x0f8
  NUVEC shaken_up;                  // 0x104
  NUVEC dir;                        // 0x110
  NUVEC position;                   // 0x11c
  NUVEC target;                     // 0x128
  NUVEC blend_start_position;       // 0x134
  NUVEC desired_position;           // 0x140
  NUVEC blend_end_position;         // 0x14c
  NUVEC blend_destination_position; // 0x158
  NUVEC blend_start_target;         // 0x164
  u8 unknown_170[0xc];              // 0x170
  NUVEC blend_end_target;           // 0x17c
  NUVEC blend_destination_target;   // 0x188
  NUVEC shake_offset;               // 0x194
  NUVEC shake_direction;            // 0x1a0
  NUVEC shake_target;               // 0x1ac
  i32 seek_override;                // 0x1b8
  f32 blend_time;                   // 0x1bc
  f32 blend_duration;               // 0x1c0
  f32 blend_curve;                  // 0x1c4
  f32 judder_time;                  // 0x1c8
  f32 judder_duration;              // 0x1cc
  f32 shake_amplitude;              // 0x1d0
  f32 shake_intensity;              // 0x1d4
  f32 shake_decay;                  // 0x1d8
  f32 shake_freq;                   // 0x1dc
  f32 position_seek;                // 0x1e0
  f32 angle_seek;                   // 0x1e4
  f32 pullback_target;              // 0x1e8
  f32 pullback;                     // 0x1ec
  f32 lateral_target;               // 0x1f0
  f32 lateral;                      // 0x1f4
  i32 pitch;                        // 0x1f8

  union { // size 0x4
    i32 yaw;
    i32 input_yaw;
  }; // 0x1fc

  i32 roll;                  // 0x200
  f32 look_pitch_target;     // 0x204
  f32 look_yaw_target;       // 0x208
  f32 look_pitch;            // 0x20c
  f32 look_yaw;              // 0x210
  f32 adjusted_pitch_offset; // 0x214
  f32 adjusted_yaw_offset;   // 0x218
  u16 blend_start_pitch;     // 0x21c
  u16 desired_pitch;         // 0x21e
  u16 blend_start_yaw;       // 0x220
  u16 desired_yaw;           // 0x222
  u16 blend_start_roll;      // 0x224
  u16 desired_roll;          // 0x226
  u8 judder_reverse;         // 0x228
  u8 judder_axis;            // 0x229
  u8 reset_blend;            // 0x22a
  u8 blend_mode;             // 0x22b
  i8 mode;                   // 0x22c
  i8 previous_mode;          // 0x22d
  u8 previous_camera_mode;   // 0x22e
} GAMECAMERA;

void NuLightSpeedBlurOldCameraPos(struct numtx_s *camera);

extern GAMECAMERA *GameCam;

#include <stddef.h>

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {         // size 0xc
  f32 superstory_time_limit;   // 0x0
  i32 superstory_score_target; // 0x4

  union { // size 0x4
    u32 flags;

    struct {                  // size 0x4
      u8 superstory_complete; // 0x8
      u8 reserved_0x9[3];     // 0x9
    };
  }; // 0x8
};

void ReCalculateCompletionPoints(void);

extern struct EPISODESAVE_s *EpisodeSave;

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00436db0
void Episodes_CompleteAllSuperStories(void) {
  i32 i;

  if (EpisodeSave != NULL) {
    for (i = 0; i < EPISODECOUNT; i++) {
      EpisodeSave[i].superstory_complete = 1;
      if (EpisodeSave[i].superstory_score_target == 0) {
        EpisodeSave[i].superstory_score_target = 1234560;
      }
      if (EpisodeSave[i].superstory_time_limit <= 0.0f) {
        EpisodeSave[i].superstory_time_limit = 3598.76f;
      }
    }
    ReCalculateCompletionPoints();
  }
}

extern i32 g_unk009c5a64;

struct GIZMOBLOWUP_s {
  char pad0[0x58];
  nuvec_s mid_position;
  char pad64[0xfa - 0x64];
  u16 pickup_x_rotation;
  u16 pickup_y_rotation;
};
struct SplashWorldView;
struct BLOWUPOBJ_s {
  char pad0[0x54];
  struct {
    char pad0[0x3c];
    f32 model_scale;
  } *character_data;
  char pad58[0xa8 - 0x58];
  f32 origin_scale;
  char padac[0x152c - 0xac];
  f32 collision_scale;
  char pad1530[0x1560 - 0x1530];
  f32 collision_scale_override;
};
extern SplashWorldView *WORLD;
struct AIPATHINFO;
struct GameObject_s;
extern i32 g_unk009ca8e4;
extern i16 g_unk00936408;
struct NURAND_s;
extern NURAND_s GAMERAND;
extern nuvec_s g_unk0095fd20;
i16 GetGenericGoon(i32 a, i32 b);
i32 ReleaseHearts(void);
extern "C" f32 NuFloatRand(NURAND_s *rand);
extern "C" void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
GameObject_s *AddDynamicCreature(i32 type, nuvec_s *pos, i32 angle,
                                 char *script, AIPATHINFO *path_info,
                                 void *group, i32 set_on_surface, void *spline,
                                 nuvec_s *spline_offset, i32 spline_mode,
                                 i32 creature_set, void *item);
void AddPickups(i32 coins, i32 hearts, i32 torpedoes, i32 powerups,
                nuvec_s *position, nuvec_s *direction, f32 unused,
                i32 player_id, f32 speed, f32 lifetime, GameObject_s *owner,
                i32 random_types, i32 panel);

// FUNCTION: LEGOBATMAN 0x00436e50
// from saga-pc legogame/game.cpp
void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup) {
  i32 coins;
  nuvec_s direction;
  char script[32] = "GoonBox";
  i32 model = GetGenericGoon(0, 0);
  f32 choice;
  i32 i;
  i32 count;
  if (*(i32 *)((char *)WORLD + 0x130) == g_unk009ca8e4) {
    NuStrCpy(script, "PenguinBox");
    model = g_unk00936408;
  }
  choice = qrand() * (1.0f / 65535.0f) * 100.0f;
  if (choice < 50.0f) {
    coins = ((i32)(NuFloatRand(&GAMERAND) * 1000.0f) / 100) * 100;
    if (coins < 100) {
      coins = 100;
    }
    direction = g_unk0095fd20;
    NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
    NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
    AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction,
               0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
    return;
  }
  choice -= 50.0f;
  if (choice < 50.0f) {
    count = 1 - (i32)(NuFloatRand(&GAMERAND) * -3.0f);
    for (i = 0; i < count; ++i) {
      u16 angle = (u16)(NuFloatRand(&GAMERAND) * 65536.0f);
      BLOWUPOBJ_s *object = (BLOWUPOBJ_s *)AddDynamicCreature(
          model, &blowup->mid_position, angle, script, NULL, NULL, 1, NULL,
          NULL, 0, -1, NULL);
      if (object != NULL) {
        object->collision_scale_override = 0.0f;
        object->collision_scale = 0.0f;
        object->origin_scale = 0.0f * object->character_data->model_scale;
      } else {
        coins = ((i32)(NuFloatRand(&GAMERAND) * 1000.0f) / 100) * 100;
        if (coins < 100) {
          coins = 100;
        }
        direction = g_unk0095fd20;
        NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
        NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
        AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position,
                   &direction, 0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
      }
    }
    return;
  }
  choice -= 50.0f;
  if (choice < 0.0f) {
    return;
  }
  coins = ((i32)(NuFloatRand(&GAMERAND) * 1000.0f) / 100) * 100;
  if (coins < 100) {
    coins = 100;
  }
  direction = g_unk0095fd20;
  NuVecRotateX(&direction, &direction, blowup->pickup_x_rotation);
  NuVecRotateY(&direction, &direction, blowup->pickup_y_rotation);
  AddPickups(coins, ReleaseHearts(), 0, 0, &blowup->mid_position, &direction,
             0.0f, -1, 1.5f, 2000000.0f, NULL, 1, 1);
}

// FUNCTION: LEGOBATMAN 0x00437280
void FUN_00437280() { g_unk009c5a64 = 0; }

// FUNCTION: LEGOBATMAN 0x00437290
i32 Unk_00437290(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004372a0
i32 Unk_004372a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x004372b0
i32 Unk_004372b0(void) { return 0; }

struct GIZOBSTACLE_s {
  u8 pad0[0x58];
  f32 trigger_radius; // 0x58
  u8 pad5c[0xc0 - 0x5c];
  i16 start_sfx_id; // 0xc0
  u8 padc2[0xc5 - 0xc2];
  u8 mode; // 0xc5
};

i32 GetSfxId(const char *name);

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x004373d0
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle) {
  if (obstacle->mode == 2 && obstacle->trigger_radius < 0.25f) {
    obstacle->start_sfx_id = (i16)GetSfxId("SwPPad");
  }
}

// from saga-pc legogame/game.cpp
// FUNCTION: LEGOBATMAN 0x00437420
void SpeedBlur_Update(void) {
  static NUMTX cameraMtxs[2];
  static i32 lastCameraMtx = -1;
  if (lastCameraMtx < 0) {
    cameraMtxs[0] = cameraMtxs[1] = GameCam->render_mtx;
    lastCameraMtx = 0;
  }
  NuLightSpeedBlurOldCameraPos(&cameraMtxs[lastCameraMtx]);
  lastCameraMtx = 1 - lastCameraMtx;
  cameraMtxs[lastCameraMtx] = GameCam->render_mtx;
}
// FUNCTION: LEGOBATMAN 0x004374c0
void Unk004374c0(void) {}

// GLOBAL: LEGOBATMAN 0x00acad34
extern i32 g_unk00acad34;

// FUNCTION: LEGOBATMAN 0x004374d0
i32 Unk_004374d0(void) { return g_unk00acad34; }

struct GAMESAVE_s;

struct AreaView004374e0 {
  u8 pad0[0x7c];
  u32 flags; // 0x7c
};

struct WorldView004374e0 {
  u8 pad0[0x130];
  AreaView004374e0 *area; // 0x130
  u8 pad134[0x13c - 0x134];
  PARTDEBRISSYS *part_debris_sys; // 0x13c
};

struct BuildItView004374e0 {
  u8 pad0[0x34];
  NUVEC position; // 0x34
};

// GLOBAL: LEGOBATMAN 0x009c9fc0
extern void *g_9c9fc0;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *g_unk009c59cc;
// GLOBAL: LEGOBATMAN 0x009cdaa0
extern i16 g_unk009cdaa0;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;

void FUN_00434630();
void FUN_00434da0();
void FUN_005d40a0(char *text, f32 x, f32 y, f32 scale, f32 duration,
                  i32 message_id, u8 red, u8 green, u8 blue);
void AddPartDebris(PARTDEBRISSYS *sys, i32 index, NUVEC *position);

// Hub build-it finish callback (saga-pc GizBuildIt_FinishFn_Game).
// FUNCTION: LEGOBATMAN 0x004374e0
void FUN_004374e0(void *buildit) {
  if (((WorldView004374e0 *)WORLD)->area != NULL &&
      (((WorldView004374e0 *)WORLD)->area->flags & 0x40) != 0 &&
      buildit == g_9c9fc0 && (*((u8 *)g_unk009c59cc + 0x7bd8) & 0x80) == 0) {
    FUN_005d40a0(TTab[g_unk009cdaa0], 0.0f, 0.0f, 0.6f, 1.25f, 1, 255, 0, 0);
    FUN_00434da0();
    FUN_00434630();
    AddPartDebris(((WorldView004374e0 *)WORLD)->part_debris_sys, 2,
                  &((BuildItView004374e0 *)g_9c9fc0)->position);
  }
}

void FUN_00611730();

// FUNCTION: LEGOBATMAN 0x004375c0
static void FUN_004375c0() {
  if (g_unk00acad34 != 0) {
    FUN_00611730();
  }
}

// Keeps FUN_004375c0 alive and static until its caller is in this file.
void Unk_InlineUser_004375c0() { FUN_004375c0(); }

// FUNCTION: LEGOBATMAN 0x004395a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439660
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00439680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004395a0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// from saga-pc legogame/game_deb.cpp (exact there, same size)
extern i16 temp_xrot;
extern i16 temp_yrot;
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);

struct SplashPadView {
  void *pad;
};
struct SplashObjView {
  char pad0[0x80];
  nuvec_s pos80;
  char pad1[0x1e0 - 0x8c];
  f32 f1e0;
  char pad2[0x21c - 0x1e4];
  f32 f21c;
  f32 f220;
  char pad3[0x112c - 0x224];
  SplashPadView *p112c;
};
struct ShadowEd00439fd0;
struct SplashWorldView {
  char pad0[0x138];
  void *debris;
  char pad13c[0x2aec - 0x13c];
  void *burnset;
  char pad2af0[0x5284 - 0x2af0];
  ShadowEd00439fd0 *shadow_editor;
};
extern SplashWorldView *WORLD;
extern i32 g_unk009665f0;
i32 AddGameDebrisXYZ(void *system, i32 type, f32 x, f32 y, f32 z);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumble(void *pad, f32 strength, i32);
void NewBuzzFrames(void *pad, i32 frames, i32);

struct Fun4396c0Inner {
  char pad0[0x24];
  struct {
    char pad[0x13c];
    u32 f13c;
  } *c;
};
struct Fun4396c0Obj {
  char pad0[0x54];
  Fun4396c0Inner *a;
  char pad1[0x80 - 0x58];
  nuvec_s pos;
  char pad2[0xac - 0x8c];
  f32 f0ac;
  char pad3[0x1fc - 0xb0];
  u32 f1fc;
  char pad4[0x257 - 0x200];
  u8 f257;
  char pad5[0x1410 - 0x258];
  u32 f1410;
  char pad6[0x1534 - 0x1414];
  f32 f1534;
  f32 f1538;
  char pad7[0x154c - 0x153c];
  f32 f154c;
};
extern Fun4396c0Obj *Player[8];
extern f32 g_f50;
i32 DebrisPreCheckCollisions(void *position, f32 radius);
i32 DebrisCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 DebrisTorusCollisionCheck3(nuvec_s *position, f32 radius, f32 y_scale);
i32 CannotKill(void *obj);
i32 Player_HasInvincibility(void *object);
void ObjHitObj(void *a, void *target, i32 damage, i32 b, i32 c, i32 context);

struct Unk_004396b0_s {
  u8 unk_00[0x4];
  u8 value; // 0x4
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x004396b0
u8 Unk_004396b0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x004396c0
void FUN_004396c0(void) {
  DebrisPreCheckCollisions((char *)GameCam + 0x11c, 50.0f);
  f32 z = 0.0f;
  for (Fun4396c0Obj **pp = Player; (i32)pp < (i32)(Player + 8); pp++) {
    Fun4396c0Obj *p = *pp;
    if (p && (p->f1fc & 0x1000) && p->f257 == 0 && p->f154c <= z &&
        !(p->f1534 > z) && !(p->f1410 & 0x4000000) && CannotKill(p) == 0 &&
        Player_HasInvincibility(p) == 0 && !(p->a->c->f13c & 0x4008000)) {
      if (DebrisCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
        ObjHitObj(0, p, 1, 0, 0, 1);
      }
      if (DebrisTorusCollisionCheck3(&p->pos, p->f0ac, p->f1538) != -1) {
        ObjHitObj(0, p, 1, 0, 0, 1);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00851338
extern const f64 g_unk00851338;
// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x008539f8
extern const f64 g_unk008539f8;
// GLOBAL: LEGOBATMAN 0x008514b0
extern const f64 g_unk008514b0;
// GLOBAL: LEGOBATMAN 0x0096274c
extern i32 g_unk0096274c[];
extern f32 FRAMETIME;
char *WorldInfo_CurrentlyActive(void);
struct CHARACTERMODEL_s;
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 anim);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos,
                                                  i32 count, f32 time, i32 a,
                                                  i32 b, i32 c);
void AddVariableShotDebrisEffect(i32 effect, f32 *pos, i32 a, i32 b, i32 c);

// STUB: LEGOBATMAN 0x00439850
void FUN_00439850(char *obj) {
  char *world = WorldInfo_CurrentlyActive();
  if (*(i8 *)(obj + 0x257) != 0 || *(i8 *)(obj + 0x9db) == 0x2b) {
    return;
  }
  i8 c = *(i8 *)(obj + 0x24f);
  if (c != -1 && (g_unk0096274c[c * 7] & 1) != 0) {
    return;
  }
  if (*(f32 *)(obj + 0x21c) == g_unk00851338 || c != 4 ||
      !(*(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220))) {
    return;
  }
  f32 amount = *(f32 *)(obj + 0x22c);
  f32 speed = AnimSpeedZ(*(CHARACTERMODEL_s **)(obj + 0x50), 0xe0);
  f32 zero = 0.0f;
  if (speed <= zero) {
    speed = *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) *
            g_unk00851018;
  }
  f32 top = *(f32 *)(obj + 0x220);
  if (*(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c) == -1) {
    return;
  }
  if (!(speed <= zero)) {
    f32 scale = 1.0f;
    f32 rate = (amount / speed) * g_unk008539f8;
    if (rate < zero) {
      rate = zero;
    }
    rate *= scale;
    nuvec_s pos;
    if (g_unk00851338 != top) {
      pos.x = *(f32 *)(obj + 0x5c);
      pos.y = *(f32 *)(obj + 0x220);
      pos.z = *(f32 *)(obj + 0x64);
      AddVariableShotDebrisEffectTimed1(
          *(i32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x71c),
          (f32 *)&pos, (i32)rate, FRAMETIME, 0, 0, 0);
      return;
    }
    nuvec_s a;
    nuvec_s b;
    a.x = *(f32 *)(obj + 0x5c);
    a.y = *(f32 *)(obj + 0x21c);
    a.z = *(f32 *)(obj + 0x64);
    if (*(f32 *)(obj + 0x218) != g_unk00851338) {
      b.x = *(f32 *)(obj + 0x8c);
      b.y = *(f32 *)(obj + 0x218);
      b.z = *(f32 *)(obj + 0x94);
    } else {
      b = a;
    }
    i32 n = ParticlesPerSecond(rate, FRAMETIME);
    if (n > 0) {
      f64 dx = a.x - b.x;
      f64 dz = a.z - b.z;
      do {
        f32 r = qrand() * g_unk008514b0;
        pos.x = dx * r + b.x;
        if (top == g_unk00851338) {
          pos.y = b.y + r * (a.y - b.y);
        } else {
          pos.y = top;
        }
        pos.z = dz * r + b.z;
        AddVariableShotDebrisEffect(
            *(i32 *)(*(char **)(*(char **)(world + 0x138) + 8) + 0x71c),
            (f32 *)&pos, 1, 0, 0);
        n--;
      } while (n > 0);
    }
  }
}

// STUB: LEGOBATMAN 0x00439bf0
void FUN_00439bf0(SplashObjView *obj, nuvec_s *pos, i32 flag) {
  f32 diff = obj->f220 - obj->f21c;
  i32 c = diff >= 0.0f && diff < obj->f1e0 * 0.6666666865348816;
  i32 type = g_unk009665f0;
  i32 sfx;
  if (flag == 0) {
    sfx = (c != 0) * 2 + 0x61;
  } else {
    sfx = (c != 0) * 2 + 0x62;
  }
  i32 s2 = sfx;
  AddGameDebrisXYZ(WORLD->debris, type, pos->x, obj->f220, pos->z);
  GameAudio_PlaySfx(s2, &obj->pos80, 0, 0);
  NewRumble(obj->p112c->pad, 0.3f, 0);
  NewBuzzFrames(obj->p112c->pad, 1, 0);
}

struct GameObject_s;
struct EXPLOSION;
struct CHEAT_s;
extern CHEAT_s g_unk00937090;
i32 Cheat_IsOn(CHEAT_s *cheat);
void FUN_005cfc30(void *obj, f32 *p, f32 *out);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);

// FUNCTION: LEGOBATMAN 0x00439d10
void FUN_00439d10(char *obj) {
  f32 pos[3];
  f32 radius;
  f32 strength;
  i32 flags;
  i32 b;
  FUN_005cfc30(obj, pos, NULL);
  flags = 0x17;
  if ((obj[0x1fc] & 0x80) && Cheat_IsOn(&g_unk00937090)) {
    radius = 1.0f;
    flags = 0x37;
    b = flags - 0x35;
    strength = 0.5f;
  } else {
    radius = 0.6f;
    b = 1;
    strength = 0.3f;
  }
  char *e =
      (char *)AddExplosion((nuvec_s *)pos, radius, strength,
                           (GameObject_s *)obj, (i8)obj[0x132a], flags, -1);
  if (e != NULL) {
    e[0x32] = b;
  }
}

void PlayFootStepSfx(GameObject_s *object_);

// FUNCTION: LEGOBATMAN 0x00439de0
void FUN_00439de0(i32 unused, GameObject_s **object) {
  PlayFootStepSfx(*object);
}

struct MtlView439e00 {
  u8 pad0[0x40];
  u32 f40;
  u8 pad44[0x70 - 0x44];
  f32 f70;
  u16 s74;
};

MtlView439e00 *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(MtlView439e00 *mtl);
void NuMtlDestroy(MtlView439e00 *mtl);
i32 NuTexRead(char *path, i32 *cursor, void *tex);

// FUNCTION: LEGOBATMAN 0x00439e00
void MaterialCreateFromName(char *name, MtlView439e00 **out, i32 *cursor,
                            void **tex) {
  char path[0x40] = "stuff\\";
  if (name != NULL) {
    *out = NuMtlCreateEx3D(1, 1);
    (*out)->f40 &= 0xfffffcff;
    (*out)->f40 &= 0xfffff3ff;
    (*out)->f70 = 1.0f;
    (*out)->f40 = ((*out)->f40 & 0xffff7fff) | 0x4000;
    (*out)->f40 = ((*out)->f40 & 0xfffffff2) | 2;
    (*out)->f40 = ((*out)->f40 & 0xffffffdf) | 0x10;
    (*out)->f40 = ((*out)->f40 & 0xfffeffff) | 0x20000;
    NuStrCat(path, name);
    *cursor = (*cursor + 0xf) & 0xfffffff0;
    (*out)->s74 = (u16)NuTexRead(path, cursor, *tex);
    if ((*out)->s74 == 0) {
      NuMtlDestroy(*out);
      *out = NULL;
    } else {
      NuMtlUpdate(*out);
    }
    return;
  }
  *out = NULL;
}

// FUNCTION: LEGOBATMAN 0x00439f80
void BuildRippleMtx(numtx_s *matrix, nuvec_s *normal, nuvec_s *position, u16,
                    u16) {
  FindAnglesXY(normal, NULL, NULL);
  NuMtxSetRotationX(matrix, (u16)temp_xrot);
  NuMtxRotateY(matrix, (u16)temp_yrot);
  NuMtxTranslate(matrix, position);
}

struct BurnParams00439fd0 {
  i32 enabled;
  i32 w1, w2, w3, w4;
  f32 intensity;
  i32 w6, w7, w8, w9, w10, w11, w12, w13, w14, w15, w16, w17, w18, w19, w20;
};
struct CutStop00439fd0 {
  char pad0[0x50];
  u32 flags;
};
struct Light00439fd0 {
  char pad0[4];
  u8 enabled;
};
struct ShadowEd00439fd0 {
  char pad0[0x28];
  f32 c0, c1, c2;
};
extern CutStop00439fd0 *g_unk00acb71c;
extern f32 FRAMETIME;
extern Light00439fd0 *PCShadowCurrentLight;
extern char g_unk029f3d50[];
void edrtlCalculateBurnoutEx(void *set, BurnParams00439fd0 *parameters,
                             void *camera_position, f32 frame_time);
void Unk_SetPostBlock(void *unused, void *src);
i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value);
void UpdateShadowFlag(void);

// FUNCTION: LEGOBATMAN 0x00439fd0
void FUN_00439fd0(void *view) {
  BurnParams00439fd0 parameters;
  nuvec_s average;
  parameters.enabled = 0;
  memset(&parameters.w1, 0, 0x50);
  if ((g_unk00acb71c == NULL || (g_unk00acb71c->flags & 0x80) == 0) &&
      WORLD->burnset != NULL) {
    edrtlCalculateBurnoutEx(WORLD->burnset, &parameters, g_unk029f3d50,
                            FRAMETIME);
  }
  if (parameters.intensity > 0.0f) {
    Unk_SetPostBlock(view, &parameters);
  }
  if ((Players_AveragePos(&average, NULL) != 0 || netclient != 0) &&
      PCShadowCurrentLight->enabled != 0) {
    NuRndrSetShadowCoefficient(0, WORLD->shadow_editor->c0);
    NuRndrSetShadowCoefficient(1, WORLD->shadow_editor->c1);
    NuRndrSetShadowCoefficient(2, WORLD->shadow_editor->c2);
    UpdateShadowFlag();
  }
}

// STUB: LEGOBATMAN 0x0043a110
// does not compile yet: C2065: 'GAMEOBJECT' : undeclared identifier
#if 0
// from saga-pc legogame/game_deb.cpp
void AddSurfaceRipples(GAMEOBJECT *object) {
    NUVEC position;
    NUVEC normal;
    NUVEC seed;
    NUVEC velocity;
    NUMTX matrix;
    f32 rate;
    f32 size;
    f32 swap_y;
    f32 swap_x;
    i32 count;
    i32 i;
    if (WORLD->ripple_effects == NULL || object->dead != 0) {
        return;
    }
    if (object->contact_count == 1) {
        if (object->contact_material[0] == 13 || object->contact_material[0] == 12) {
            rate = object->player.pad->input_magnitude / object->character_data->game_character->run_speed * ForceFieldRippleRate;
            if (rate < .5f) {
                rate = .5f;
            }
            count = ParticlesPerSecond(rate, FRAMETIME);
            if (count > 0) {
                position = object->contact_position;
                normal = object->contact_normal;
                BuildRippleMtx(&matrix, &normal, &position, 0, 0);
                seed = normal;
                seed.x = FRAMETIME * seed.x;
                seed.y = FRAMETIME * seed.y;
                seed.z = FRAMETIME * seed.z;
                swap_y = seed.y;
                seed.y = -seed.z;
                swap_x = seed.x;
                seed.x = swap_y;
                seed.z = -swap_x;
                for (i = 0; i < count; ++i) {
                    u16 angle = (u16)qrand();
                    velocity = seed;
                    VecRotateAxis(&velocity, angle, &normal);
                    AddRipple(RippleSet, &matrix, WORLD->ripple_effects[WORLD->sabre_ripple_effect].initial_size,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].end_size,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].lifetime, 0.0f,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].start_color,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].end_color, 15,
                              WORLD->ripple_effects[WORLD->sabre_ripple_effect].material, &velocity);
                }
            }
            /* The sound position stays unwritten when no particles are emitted. */
            if (object->player.sabre_contact_sfx_timer <= 0) {
                PlaySfx("SabFField", &position);
                object->player.sabre_contact_sfx_timer = RippleSfxCooldown;
            }
        }
        if (object->player.sabre_contact_sfx_timer > 0) {
            object->player.sabre_contact_sfx_timer -= FRAMETIME;
        }
    } else {
        if (object->water_intersects == 0 || object->model_draw_result == 0) {
            return;
        }
        rate = (f32)(object->player.pad->input_magnitude / object->character_data->game_character->run_speed * 20.0);
        if (rate < 1.0f) {
            rate = 1.0f;
        }
        count = ParticlesPerSecond(rate, FRAMETIME);
        if (count <= 0) {
            return;
        }
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        BuildRippleMtx(&matrix, &v010, &position, 0, 0);
        size = (f32)(object->bounds_radius * .5);
        for (i = 0; i < count; ++i) {
            matrix.m30 = (f32)(((f64)qrand() * (f64)(1.0f / 65535.0f) - .5) * RipplePerturbation + object->collision_position.x);
            matrix.m31 = (f32)(object->water_height + (f64).001f);
            matrix.m32 = (f32)(((f64)qrand() * (f64)(1.0f / 65535.0f) - .5) * RipplePerturbation + object->collision_position.z);
            RippleRandomRadius = object->bounds_radius + object->bounds_radius + object->bounds_radius;
            AddRipple(RippleSet, &matrix, size, RippleRandomRadius, WORLD->ripple_effects[WORLD->water_ripple_effect].lifetime, 0.0f,
                      WORLD->ripple_effects[WORLD->water_ripple_effect].start_color,
                      WORLD->ripple_effects[WORLD->water_ripple_effect].end_color, 7,
                      WORLD->ripple_effects[WORLD->water_ripple_effect].material, NULL);
        }
    }
}
#endif

// FUNCTION: LEGOBATMAN 0x0043a810
void Unk_0043a810(void) {}
