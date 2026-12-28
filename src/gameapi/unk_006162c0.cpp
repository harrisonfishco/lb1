// gameapi/unk_006162c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuplane.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gizmo_unk.h"
#include "playerprogress_unk.h"
#include <stddef.h>
extern nuvec_s v000;
struct MINICAM_SUBTITLE_s {
  i16 id; // 0x00
  u8 b2;  // 0x02
  u8 b3;  // 0x03
  u8 b4;  // 0x04
  u8 b5;  // 0x05
  u8 b6;  // 0x06
  u8 pad7;
  f32 start;  // 0x08
  f32 end;    // 0x0c
  f32 f10[6]; // 0x10
};
// TCS layout, from saga-pc nu2api/nu3d/nuspline.h
typedef struct nugspline_s { // size 0xc
  i16 length;                // 0x0
  i16 pt_size;               // 0x2
  char *name;                // 0x4
  NUVEC *pts;                // 0x8
} NUGSPLINE;
// TCS layout, from saga-pc legoapi/cutscenes/minicamcut.h
typedef struct MINICAM_COMMAND { // size 0x1c
  i32 type;                      // 0x00
  f32 duration;                  // 0x04
  i32 argument;                  // 0x08
  NUVEC position;                // 0x0c
  NUVEC *target;                 // 0x18
} MINICAM_COMMAND;
// TCS layout, from saga-pc legoapi/cutscenes/minicamcut.h
typedef union MINICAM { // size 0x540

  struct {                           // size 0x540
    MINICAM_COMMAND commands[32];    // 0x000
    u8 command_count;                // 0x380
    u8 current_command;              // 0x381
    u8 mode;                         // 0x382
    u8 easing;                       // 0x383
    u8 borders;                      // 0x384
    u8 unknown_385_b[0x388 - 0x385]; // 0x385
    // The LB1 subtitles (Minicam_AddSubtitle) cover 0x388..0x4c9; TCS has
    // other members there.
    MINICAM_SUBTITLE_s subtitles[8]; // 0x388
    i8 subtitle_count;               // 0x4c8
    u8 unknown_4c9[0x4cc - 0x4c9];   // 0x4c9
    f32 distance;                    // 0x4cc
    u16 pitch;                       // 0x4d0
    u16 yaw;                         // 0x4d2
    u16 roll;                        // 0x4d4
    u8 unknown_4d6[0x2];             // 0x4d6
    f32 target_distance;             // 0x4d8
    u16 target_pitch;                // 0x4dc
    u16 target_yaw;                  // 0x4de
    u16 target_roll;                 // 0x4e0
    u8 unknown_4e2[0x2];             // 0x4e2
    NUVEC focus_velocity;            // 0x4e4
    NUVEC position_velocity;         // 0x4f0
    f32 start_distance;              // 0x4fc
    u16 start_pitch;                 // 0x500
    u16 start_yaw;                   // 0x502
    u16 start_roll;                  // 0x504
    u8 unknown_506[0x508 - 0x506];   // 0x506
    NUVEC *focus;                    // 0x508
    NUVEC focus_offset;              // 0x50c
    NUVEC target;                    // 0x518
    NUVEC position;                  // 0x524
    NUGSPLINE *position_spline;      // 0x530
    f32 delta_time;                  // 0x534
    f32 duration;                    // 0x538
    f32 elapsed_time;                // 0x53c
  };

  MINICAM_COMMAND duplicate_search[33];
} MINICAM;
struct Unk41a080Spline;
struct DoorCamState {
  i16 w0;
  i16 w2;
  i32 pad4;
  nuvec_s *pts;
  i32 v;
};
// GLOBAL: LEGOBATMAN 0x00acb108
f32 g_unk00acb108 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb10c
u16 ObstacleCamRotZ = 0;
// GLOBAL: LEGOBATMAN 0x00acb10e
u8 g_unk00acb10e = 0;
// GLOBAL: LEGOBATMAN 0x00acb110
i32 g_unk00acb110 = 0;
// GLOBAL: LEGOBATMAN 0x00acb114
Unk41a080Spline *ObstacleCamSpl = 0;
// GLOBAL: LEGOBATMAN 0x00acb118
f32 ObstacleCamEnd = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb11c
f32 ObstacleCamBlendOutTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb120
DoorCamState g_unk00acb120 = {0};
// GLOBAL: LEGOBATMAN 0x00acb130
MINICAM MiniCam = {0};
// GLOBAL: LEGOBATMAN 0x00acb670
nuvec_s g_unk00acb670[2] = {0};
// GLOBAL: LEGOBATMAN 0x00acb688
f32 g_unk00acb688 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb68c
i32 g_unk00acb68c = 0;
// GLOBAL: LEGOBATMAN 0x00acb690
f32 ObstacleCamTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00acb694
nuvec_s *g_unk00acb694p = 0;
// GLOBAL: LEGOBATMAN 0x00acb698
nuvec_s *g_unk00acb698p = 0;
// GLOBAL: LEGOBATMAN 0x00acb6a0
u16 g_unk00acb6a0[2] = {0};

struct nugspline_s;

struct MINICAM_ADDSUBTITLE_s {
  i16 id;     // 0x00
  u8 b2;      // 0x02
  u8 b3;      // 0x03
  u8 b4;      // 0x04
  u8 b5;      // 0x05
  u8 b6;      // 0x06
  u8 flags;   // 0x07, 1/2: start/end times are relative
  f32 start;  // 0x08
  f32 end;    // 0x0c
  f32 f10[6]; // 0x10
};

#define MINICAM_COMMAND_SPLINE 17

#define MINICAM_COMMAND_ROLL_RATE 15

#define MINICAM_COMMAND_YAW_RATE 14

#define MINICAM_COMMAND_PITCH_RATE 13

#define MINICAM_COMMAND_POSITION 16

#define MINICAM_COMMAND_ROLL 12

#define MINICAM_COMMAND_YAW 11

#define MINICAM_COMMAND_PITCH 10

#define MINICAM_COMMAND_DISTANCE 9

#define MINICAM_COMMAND_FOCUS 8

#define MINICAM_COMMAND_HOLD 5

#define MINICAM_COMMAND_BLEND 4

#define MINICAM_COMMAND_END_TIME 3

#define MINICAM_COMMAND_START 1 /* blend in */

#define MINICAM_COMMAND_EASING 7

#define MINICAM_COMMAND_MODE 6

#define MINICAM_MODE_SPLINE 2

#define MINICAM_MODE_STATIC 1

#define MINICAM_MODE_FOLLOW 0

void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;

float SeekLinearF(float current, float target, float step);
i32 RotDiff(u16 current, u16 target);
u16 SeekRot(u16 current, u16 target, f32 rate);
void PointAlongSpline(nugspline_s *spline, f32 along, NUVEC *position,
                      u16 *angle, u16 *pitch, i32 looping);
extern f32 FRAMETIME;

extern i32 VehicleArea;
void Hint_CancelCurrent(void);

extern i32 MiniCutCam;

#include <string.h>
union MINICAM;
// GLOBAL: LEGOBATMAN 0x00acb130
extern MINICAM MiniCam;
// FUNCTION: LEGOBATMAN 0x00616280
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x006162c0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00616360
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00616370
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x00616390
void FUN_00616390(void) { memset(((char *)&MiniCam), 0, 0x540); }

// FUNCTION: LEGOBATMAN 0x006163b0
void Minicam_AddSubtitle(const MINICAM_ADDSUBTITLE_s *add) {
  if (add != 0 && add->id != -1 && MiniCam.subtitle_count < 8) {
    MINICAM_SUBTITLE_s *sub = &MiniCam.subtitles[MiniCam.subtitle_count];
    sub->id = add->id;
    sub->b2 = add->b2;
    sub->b3 = add->b3;
    sub->b4 = add->b4;
    sub->b5 = add->b5;
    sub->b6 = add->b6;
    sub->id = add->id;
    if (add->flags & 1)
      sub->start = add->start + MiniCam.elapsed_time;
    else
      sub->start = add->start;
    if (add->flags & 2)
      sub->end = add->end + MiniCam.elapsed_time;
    else
      sub->end = add->end;
    sub->f10[0] = add->f10[0];
    sub->f10[1] = add->f10[1];
    sub->f10[2] = add->f10[2];
    sub->f10[3] = add->f10[3];
    sub->f10[4] = add->f10[4];
    sub->f10[5] = add->f10[5];
    MiniCam.subtitle_count++;
  }
}

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616470
void Minicam_AddCommand(i32 type, f32 duration, i32 argument, void *target,
                        NUVEC position) {
  if (type == MINICAM_COMMAND_MODE || type == MINICAM_COMMAND_EASING) {
    i32 i;
    for (i = MiniCam.command_count; i >= 0; --i) {
      if (MiniCam.duplicate_search[i].type == type) {
        if (MiniCam.duplicate_search[i].argument == argument) {
          return;
        }
        i = -1;
      }
    }
  }
  if (MiniCam.command_count == 32) {
    return;
  }
  switch (type) {
  case MINICAM_COMMAND_START:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_START;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_END_TIME:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_END_TIME;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_BLEND:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_BLEND;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_HOLD:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_HOLD;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_MODE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_MODE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_EASING:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_EASING;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_FOCUS:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_FOCUS;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
    break;
  case MINICAM_COMMAND_DISTANCE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_DISTANCE;
    MiniCam.commands[MiniCam.command_count].duration = duration;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_PITCH:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_YAW:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_ROLL:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_POSITION:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_POSITION;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = position;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_PITCH_RATE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_PITCH_RATE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_YAW_RATE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_YAW_RATE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_ROLL_RATE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_ROLL_RATE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = argument;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = NULL;
    break;
  case MINICAM_COMMAND_SPLINE:
    MiniCam.commands[MiniCam.command_count].type = MINICAM_COMMAND_SPLINE;
    MiniCam.commands[MiniCam.command_count].duration = 0.0f;
    MiniCam.commands[MiniCam.command_count].argument = 0;
    MiniCam.commands[MiniCam.command_count].position = v000;
    MiniCam.commands[MiniCam.command_count].target = (NUVEC *)target;
    break;
  }
  ++MiniCam.command_count;
}

// Draws the active minicam subtitles (saga-pc CutScene_DrawSubtitles shape).
// FUNCTION: LEGOBATMAN 0x00616870
void FUN_00616870(void) {
  for (i32 i = 0; i < MiniCam.subtitle_count; ++i) {
    MINICAM_SUBTITLE_s *sub = &MiniCam.subtitles[i];
    if (sub->id != -1 && MiniCam.elapsed_time >= sub->start &&
        MiniCam.elapsed_time <= sub->end) {
      f32 alpha = 1.0f;
      if (sub->f10[5] > 0.0f) {
        f32 fade = sub->start + sub->f10[5];
        if (MiniCam.elapsed_time < fade) {
          alpha = (MiniCam.elapsed_time - sub->start) / (fade - sub->start);
        } else {
          fade = sub->end - sub->f10[5];
          if (MiniCam.elapsed_time > fade) {
            alpha = 1.0f - (MiniCam.elapsed_time - fade) / (sub->end - fade);
          }
        }
      }
      SmartTextEx(TTab[sub->id], sub->f10[0], sub->f10[1], 1.0f, sub->f10[2],
                  sub->f10[3], 1.0f, sub->b6, sub->b2, sub->b3, sub->b4,
                  sub->f10[4], 1, 0, 0, (i32)((f32)sub->b5 * alpha));
    }
  }
}

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x006169d0
void MiniCam_ChangeMode(i32 mode) {
  if (mode == MINICAM_MODE_FOLLOW) {
    NUVEC delta;
    MiniCam.distance = NuVecDist(&MiniCam.target, &MiniCam.position, &delta);
    FindAnglesXY(&delta, &MiniCam.pitch, &MiniCam.yaw);
    MiniCam.yaw += 0x8000;
    MiniCam.pitch = -MiniCam.pitch;
    MiniCam.mode = MINICAM_MODE_FOLLOW;
  } else if (mode == MINICAM_MODE_STATIC) {
    MiniCam.mode = MINICAM_MODE_STATIC;
  } else if (mode == MINICAM_MODE_SPLINE) {
    MiniCam.mode = MINICAM_MODE_SPLINE;
  }
}

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616a50
void Minicam_AddDeltas(float duration) {
  f32 fraction = NuFdiv(MiniCam.delta_time, duration);
  if (fraction < 0.0f) {
    fraction = 0.0f;
  } else if (fraction > 1.0f) {
    fraction = 1.0f;
  }
  switch (MiniCam.easing) {
  case 1:
    fraction = NuCosApprox((i32)(fraction * 16384.0f + 32768.0f)) + 1.0f;
    break;
  case 2:
    fraction =
        1.0f -
        (NuSinApprox(0x4000 - (i32)(fraction * -32768.0f)) + 1.0f) * 0.5f;
    break;
  case 3:
    fraction = NuCosApprox((i32)(fraction * 16384.0f + 49152.0f));
    break;
  case 4:
    if (fraction < 0.5f) {
      fraction = fraction + fraction;
      fraction = NuSinApprox((i32)(fraction * 16384.0f)) * 0.5f;
    } else if (fraction > 0.5f) {
      fraction = (fraction - 0.5f) * 2.0f;
      fraction =
          (1.0f - NuSinApprox((i32)(fraction * 16384.0f + 16384.0f))) * 0.5f +
          0.5f;
    } else {
      fraction = 0.5f;
    }
    break;
  }
  if (MiniCam.mode == MINICAM_MODE_FOLLOW) {
    i32 pitch_delta = RotDiff(MiniCam.start_pitch, MiniCam.target_pitch);
    i32 yaw_delta = RotDiff(MiniCam.start_yaw, MiniCam.target_yaw);
    i32 roll_delta = RotDiff(MiniCam.start_roll, MiniCam.target_roll);
    MiniCam.pitch = SeekRot(
        MiniCam.pitch, (u16)(i32)(MiniCam.start_pitch + pitch_delta * fraction),
        10.0f);
    MiniCam.yaw =
        SeekRot(MiniCam.yaw,
                (u16)(i32)(MiniCam.start_yaw + yaw_delta * fraction), 10.0f);
    MiniCam.roll =
        SeekRot(MiniCam.roll,
                (u16)(i32)(MiniCam.start_roll + roll_delta * fraction), 10.0f);
    MiniCam.distance =
        (MiniCam.target_distance - MiniCam.start_distance) * fraction +
        MiniCam.start_distance;
  } else if (MiniCam.mode == MINICAM_MODE_STATIC) {
    MiniCam.position.x += MiniCam.position_velocity.x * FRAMETIME;
    MiniCam.position.y += MiniCam.position_velocity.y * FRAMETIME;
    MiniCam.position.z += MiniCam.position_velocity.z * FRAMETIME;
  } else if (MiniCam.mode == MINICAM_MODE_SPLINE) {
    PointAlongSpline(MiniCam.position_spline, fraction, &MiniCam.position, NULL,
                     NULL, 0);
  }
  MiniCam.focus_offset.x -= MiniCam.focus_velocity.x * FRAMETIME;
  MiniCam.focus_offset.y -= MiniCam.focus_velocity.y * FRAMETIME;
  MiniCam.focus_offset.z -= MiniCam.focus_velocity.z * FRAMETIME;
  if (MiniCam.focus != NULL) {
    NUVEC target;
    NuVecAdd(&target, MiniCam.focus, &MiniCam.focus_offset);
    MiniCam.target.x = SeekLinearF(MiniCam.target.x, target.x, 10.0f);
    MiniCam.target.y = SeekLinearF(MiniCam.target.y, target.y, 10.0f);
    MiniCam.target.z = SeekLinearF(MiniCam.target.z, target.z, 10.0f);
  }
}

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616ed0
void Minicam_ClearDeltas(void) {
  MiniCam.start_distance = MiniCam.target_distance = MiniCam.distance;
  MiniCam.start_pitch = MiniCam.target_pitch = MiniCam.pitch;
  MiniCam.start_yaw = MiniCam.target_yaw = MiniCam.yaw;
  MiniCam.start_roll = MiniCam.target_roll = MiniCam.roll;
  MiniCam.focus_offset = MiniCam.focus_velocity = v000;
}

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00616f50
void Minicam_ResetForNextCommand(void) {
  i32 i;
  Minicam_ClearDeltas();
  for (i = 0; MiniCam.current_command + i + 1 < MiniCam.command_count; i++) {
    MiniCam.commands[i] = MiniCam.commands[MiniCam.current_command + i + 1];
  }
  MiniCam.command_count = (u8)i;
  memset(&MiniCam.commands[MiniCam.command_count], 0,
         (32 - MiniCam.command_count) * sizeof(MINICAM_COMMAND));
  MiniCam.current_command = 0;
  MiniCam.delta_time = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00617010
void FUN_00617010(void) { memset(&MiniCam, 0, sizeof(MiniCam)); }

// from saga-pc legoapi/minicamcut.cpp
// FUNCTION: LEGOBATMAN 0x00617030
void Minicam_CalcCamPos(void) {
  if (MiniCam.mode == MINICAM_MODE_FOLLOW) {
    MiniCam.position.y = MiniCam.position.x = 0.0f;
    MiniCam.position.z = MiniCam.distance;
    NuVecRotateX(&MiniCam.position, &MiniCam.position, MiniCam.pitch);
    NuVecRotateY(&MiniCam.position, &MiniCam.position, MiniCam.yaw);
    ObstacleCamRotZ = MiniCam.roll;
    NuVecAdd(&MiniCam.position, &MiniCam.position, &MiniCam.target);
  }
}

// FUNCTION: LEGOBATMAN 0x006170b0
void FUN_006170b0(i32 a0, f32 a1, f32 a2, f32 a3, f32 a4, i32 a5, i32 a6) {
  if (a0 != 0) {
    g_unk00acb688 = a1;
    ObstacleCamEnd = a2;
    i32 v = VehicleArea != 0 ? 0 : a6;
    ObstacleCamTime = 0.0f;
    (*(i32 *)&ObstacleCamSpl) = a0;
    g_unk00acb108 = a3;
    ObstacleCamRotZ = 0;
    ObstacleCamBlendOutTime = a4;
    g_unk00acb694p = 0;
    g_unk00acb698p = 0;
    g_unk00acb110 = a5;
    g_unk00acb68c = v;
    if (a5 != 0 && a1 == 0.0f && a3 <= 0.0f) {
      g_unk00a97d4c = 1.0f;
    }
    if (a1 <= 0.0f && a3 <= 0.0f) {
      GameCam->mode = 0xff;
      GameCam->blend_time = GameCam->blend_duration;
    }
    Hint_CancelCurrent();
    g_unk00acb10e = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006171a0
void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 target_guid,
                      f32 start, f32 end, f32 blend_in, f32 blend_out,
                      i32 follow_target, i32 follow_camera, i32 borders) {
  g_unk00acb120.w0 = 2;
  g_unk00acb120.w2 = 0xc;
  g_unk00acb120.pts = g_unk00acb670;
  g_unk00acb120.v = target_guid;
  memset(&MiniCam, 0, sizeof(MiniCam));
  if (camera != NULL) {
    g_unk00acb670[0] = *camera;
  }
  if (target != NULL) {
    g_unk00acb670[1] = *target;
  }
  FUN_006170b0((i32)&g_unk00acb120, start, end, blend_in, blend_out, borders,
               0);
  if (target != NULL && follow_target != 0) {
    g_unk00acb694p = target;
  }
  if (camera != NULL && follow_camera != 0) {
    g_unk00acb698p = camera;
  }
}

// TCS Minicam_Update.
// FUNCTION: LEGOBATMAN 0x00617280
void Minicam_Update(void) {
  f32 distance = MiniCam.distance;
  i32 pitch = MiniCam.pitch;
  i32 yaw = MiniCam.yaw;
  i32 roll = MiniCam.roll;
  i32 pitch_rate = 0;
  i32 yaw_rate = 0;
  i32 roll_rate = 0;
  NUVEC *focus = MiniCam.focus;
  NUVEC position = MiniCam.position;
  f32 command_duration = 0.0f;
  i32 type;
  i32 done = 0;

  while (!done && MiniCam.current_command < MiniCam.command_count) {
    switch (MiniCam.commands[MiniCam.current_command].type) {
    case 0:
      return;
    case 1:
    case 3:
    case 4:
      command_duration = MiniCam.commands[MiniCam.current_command].duration;
      done = 1;
      break;
    case 2:
      done = 1;
      break;
    case 5:
      command_duration = MiniCam.commands[MiniCam.current_command].duration;
      Minicam_ClearDeltas();
      done = 1;
      break;
    case 6: {
      i32 target_pitch;
      i32 old_yaw;
      i32 old_roll;
      f32 old_distance;
      MiniCam_ChangeMode(MiniCam.commands[MiniCam.current_command].argument);
      MiniCam.target_pitch = pitch_rate == 0 ? pitch : (i32)(pitch_rate * 0.0);
      MiniCam.start_pitch = MiniCam.pitch;
      old_yaw = MiniCam.target_yaw;
      old_roll = MiniCam.target_roll;
      old_distance = MiniCam.target_distance;
      target_pitch = MiniCam.target_pitch;
      Minicam_ClearDeltas();
      if (target_pitch == pitch) {
        pitch = MiniCam.target_pitch;
      }
      if (old_yaw == yaw) {
        yaw = MiniCam.target_yaw;
      }
      if (old_roll == roll) {
        roll = MiniCam.target_roll;
      }
      if (old_distance == distance) {
        distance = MiniCam.target_distance;
      }
      ++MiniCam.current_command;
      break;
    }
    case 7:
      MiniCam.easing = MiniCam.commands[MiniCam.current_command].argument;
      ++MiniCam.current_command;
      break;
    case 8:
      focus = MiniCam.commands[MiniCam.current_command].target;
      ++MiniCam.current_command;
      break;
    case 9:
      distance = MiniCam.commands[MiniCam.current_command].duration;
      ++MiniCam.current_command;
      break;
    case 10:
      pitch = MiniCam.commands[MiniCam.current_command].argument;
      ++MiniCam.current_command;
      break;
    case 11:
      yaw = MiniCam.commands[MiniCam.current_command].argument;
      ++MiniCam.current_command;
      break;
    case 12:
      roll = MiniCam.commands[MiniCam.current_command].argument;
      ++MiniCam.current_command;
      break;
    case 13:
      pitch_rate = MiniCam.commands[MiniCam.current_command].argument;
      ++MiniCam.current_command;
      break;
    case 14:
      yaw_rate = MiniCam.commands[MiniCam.current_command].argument;
      ++MiniCam.current_command;
      break;
    case 15:
      roll_rate = MiniCam.commands[MiniCam.current_command].argument;
      ++MiniCam.current_command;
      break;
    case 16:
      position = MiniCam.commands[MiniCam.current_command].position;
      ++MiniCam.current_command;
      break;
    case 17:
      MiniCam.position_spline =
          (NUGSPLINE *)MiniCam.commands[MiniCam.current_command].target;
      ++MiniCam.current_command;
      break;
    default:
      ++MiniCam.current_command;
      return;
    }
  }

  MiniCam.elapsed_time += FRAMETIME;
  if (MiniCam.duration != 0.0f && MiniCam.elapsed_time > MiniCam.duration) {
    Minicam_AddDeltas(command_duration);
    Minicam_CalcCamPos();
    ObstacleCamEnd = 0.0f;
    if (ObstacleCamBlendOutTime == 0.0f) {
      GameCam->mode = 0xff;
      Minicam_ResetForNextCommand();
    }
    if (MiniCutCam == 0) {
      Minicam_ResetForNextCommand();
    }
    return;
  }
  if (MiniCam.current_command >= MiniCam.command_count) {
    Minicam_AddDeltas(1000000000.0f);
    Minicam_CalcCamPos();
    return;
  }
  type = MiniCam.commands[MiniCam.current_command].type;
  if (type == 1) {
    if (MiniCam.delta_time < command_duration) {
      MiniCam.delta_time += FRAMETIME;
    } else {
      NUVEC delta;
      MiniCam.distance =
          NuVecDist((nuvec_s *)&GameCam->render_mtx.m30, MiniCam.focus, &delta);
      MiniCam.start_distance = MiniCam.distance;
      MiniCam.pitch = GameCam->pitch + 0x8000;
      MiniCam.start_pitch = MiniCam.pitch;
      MiniCam.yaw = GameCam->input_yaw;
      MiniCam.start_yaw = MiniCam.yaw;
      MiniCam.position = GameCam->position;
      Minicam_ResetForNextCommand();
    }
    return;
  }
  if (type == 3) {
    if (MiniCam.delta_time < command_duration) {
      MiniCam.delta_time += FRAMETIME;
      Minicam_AddDeltas(command_duration);
      Minicam_CalcCamPos();
      return;
    }
    g_unk00acb10e = 0;
    Minicam_CalcCamPos();
    ObstacleCamEnd = ObstacleCamTime;
    if (ObstacleCamBlendOutTime == 0.0f) {
      GameCam->mode = 0xff;
      Minicam_ResetForNextCommand();
    }
    Minicam_ResetForNextCommand();
    return;
  }
  if (type == 4 && MiniCam.delta_time == 0.0f) {
    if (command_duration == 0.0f) {
      MiniCam.focus = focus;
      MiniCam.distance = distance;
      MiniCam.focus_offset = v000;
      MiniCam.position = position;
      MiniCam.pitch = pitch;
      MiniCam.yaw = yaw;
      MiniCam.roll = roll;
      Minicam_ClearDeltas();
      GameCam->mode = 0xff;
    } else {
      if (pitch_rate == 0) {
        MiniCam.target_pitch = pitch;
      } else {
        MiniCam.target_pitch = (i32)(pitch_rate * command_duration);
      }
      MiniCam.start_pitch = MiniCam.pitch;
      if (yaw_rate == 0) {
        MiniCam.target_yaw = yaw;
      } else {
        MiniCam.target_yaw = (i32)(yaw_rate * command_duration);
      }
      MiniCam.start_yaw = MiniCam.yaw;
      if (roll_rate == 0) {
        MiniCam.target_roll = roll;
      } else {
        MiniCam.target_roll = (i32)(roll_rate * command_duration);
      }
      MiniCam.target_distance = distance;
      MiniCam.start_roll = MiniCam.roll;
      MiniCam.start_distance = MiniCam.distance;
      if (focus != MiniCam.focus) {
        NuVecSub(&MiniCam.focus_offset, MiniCam.focus, focus);
        NuVecScale(&MiniCam.focus_velocity, &MiniCam.focus_offset,
                   1.0f / command_duration);
        MiniCam.focus = focus;
      }
      NuVecSub(&MiniCam.position_velocity, &position, &MiniCam.position);
      NuVecScale(&MiniCam.position_velocity, &MiniCam.position_velocity,
                 1.0f / command_duration);
    }
  }
  MiniCam.delta_time += FRAMETIME;
  if (MiniCam.delta_time >= command_duration) {
    Minicam_AddDeltas(command_duration);
    Minicam_ResetForNextCommand();
  } else {
    Minicam_AddDeltas(command_duration);
  }
  Minicam_CalcCamPos();
}

// TCS GameCameraMakeMiniCut3.
// FUNCTION: LEGOBATMAN 0x00617a60
void GameCameraMakeMiniCut3(i32 flags, f32 distance, i32 pitch, i32 yaw,
                            i32 roll, nuvec_s *focus, i32 target_guid,
                            nuvec_s *position, f32 start_time,
                            f32 blend_in_time, f32 end_time, f32 blend_out_time,
                            f32 blend_time, f32 hold_time, f32 max_time,
                            i32 borders, i32 spline, i8 mode, i8 easing) {
  f32 remaining;
  GameCam->blend_time = GameCam->blend_duration;
  MiniCam.borders = borders;
  if (flags & 0x200) {
    if ((flags & 0x80) && focus != NULL) {
      Door_SetCamState(&MiniCam.position, &MiniCam.target, target_guid,
                       start_time, 1000000000.0f, blend_in_time, 0.0f, 1, 1,
                       MiniCam.borders);
      MiniCam.focus = focus;
      MiniCam.focus_offset = v000;
      MiniCam.target = *focus;
      MiniCam.position = *position;
    } else {
      Door_SetCamState(&MiniCam.position, NULL, target_guid, start_time,
                       1000000000.0f, blend_in_time, 0.0f, 1, 1,
                       MiniCam.borders);
      MiniCam.focus = &MiniCam.target;
      MiniCam.focus_offset = v000;
      MiniCam.target = v000;
      MiniCam.position = *position;
    }
    MiniCam.duration = max_time;
    Minicam_AddCommand(MINICAM_COMMAND_START, blend_in_time, 0, NULL, v000);
  }
  if ((flags & 0x1c00) == 0) {
    blend_time = 0.0f;
    flags |= 0x800;
  }
  if (flags & 0x80) {
    Minicam_AddCommand(MINICAM_COMMAND_FOCUS, 0.0f, 0, focus, v000);
  }
  if (flags & 0x100) {
    Minicam_AddCommand(MINICAM_COMMAND_POSITION, 0.0f, 0, NULL, *position);
  } else if (flags & 0x2000) {
    Minicam_AddCommand(17, 0.0f, 0, (void *)spline, v000);
  } else if (flags & 1) {
    Minicam_AddCommand(MINICAM_COMMAND_DISTANCE, distance, 0, NULL, v000);
  }
  if (flags & 0x10) {
    Minicam_AddCommand(MINICAM_COMMAND_PITCH_RATE, 0.0f, pitch, NULL, v000);
  } else if (flags & 2) {
    Minicam_AddCommand(MINICAM_COMMAND_PITCH, 0.0f, pitch, NULL, v000);
  }
  if (flags & 0x20) {
    Minicam_AddCommand(14, 0.0f, yaw, NULL, v000);
  } else if (flags & 4) {
    Minicam_AddCommand(MINICAM_COMMAND_YAW, 0.0f, yaw, NULL, v000);
  }
  if (flags & 0x40) {
    Minicam_AddCommand(15, 0.0f, roll, NULL, v000);
  }
  if (flags & 8) {
    Minicam_AddCommand(MINICAM_COMMAND_ROLL, 0.0f, roll, NULL, v000);
  }
  if (mode != -1) {
    Minicam_AddCommand(MINICAM_COMMAND_MODE, 0.0f, mode, NULL, v000);
  }
  if (easing != -1) {
    Minicam_AddCommand(MINICAM_COMMAND_EASING, 0.0f, easing, NULL, v000);
  }
  if ((flags & 1) && (flags & 4) && blend_in_time > 0.0f &&
      blend_time == 0.0f) {
    blend_time = 0.01f;
  }
  if ((flags & 0x800) && (flags & 0x1000)) {
    if (hold_time > blend_time) {
      Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
      Minicam_AddCommand(MINICAM_COMMAND_HOLD, hold_time - blend_time, 0, NULL,
                         v000);
    } else {
      Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
    }
  } else if (flags & 0x800) {
    Minicam_AddCommand(MINICAM_COMMAND_BLEND, blend_time, 0, NULL, v000);
  } else if (flags & 0x1000) {
    Minicam_AddCommand(MINICAM_COMMAND_HOLD, hold_time, 0, NULL, v000);
  }
  if (flags & 0x400) {
    remaining = end_time;
    if ((flags & 0x800) && (flags & 0x1000)) {
      if (hold_time > blend_time) {
        remaining = end_time - hold_time;
      } else {
        remaining = end_time - blend_time;
      }
    } else if (flags & 0x800) {
      remaining = end_time - blend_time;
    } else if (flags & 0x1000) {
      remaining = end_time - hold_time;
    }
    if (remaining < 0.0f) {
      remaining = 0.0f;
    }
    Minicam_AddCommand(MINICAM_COMMAND_END_TIME, remaining, 0, NULL, v000);
    ObstacleCamBlendOutTime = blend_out_time;
  }
}

// FUNCTION: LEGOBATMAN 0x00618060
void Unk_00618060(void) {}
