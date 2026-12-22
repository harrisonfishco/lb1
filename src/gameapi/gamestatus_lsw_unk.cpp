// gameapi/gamestatus_lsw_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "gameapi_types.h"
#include "sfx_unk.h"
#include <stddef.h>
#include <stdio.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0064c3e0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x0064c4b0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0064c200
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0064c240
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0064c2e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0064c2f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0064c310
static void NuMtxRotateXInline(f32 *m, i32 a);

extern i32 g_unk00ad12b8;
extern i32 g_unk00ad12bc;

// FUNCTION: LEGOBATMAN 0x0064c5a0
char *Unk_0064c5a0(char *o) {
  i32 i = *(signed char *)(o + 0xc6);
  if (*(char *)(o + i + 0xfe) != 0) {
    o = *(char **)(o + 0x138);
    g_unk00ad12b8 = i;
    g_unk00ad12bc = *(i32 *)(o + 0x20);
  }
  return o;
}

struct numtx_s;
struct nuvec_s;
struct VUFNT;
void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);
void NuMtxSetIdentity(struct numtx_s *m);
void NuMtxSetRotationX(struct numtx_s *m, i32 a);
void NuMtxRotateY(struct numtx_s *m, i32 a);
void NuMtxRotateZ(struct numtx_s *m, i32 a);
void NuMtxTranslate(struct numtx_s *m, struct nuvec_s *v);
struct nuvec_s *NuCameraGetAxes2(void);
void NuMtxMul(struct numtx_s *m, struct numtx_s *m0, struct numtx_s *m1);
void NuQFntSet(VUFNT *font);
void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);
void NuQFntPushPrintMode(u32 mode);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntPopPrintMode(void);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
f32 NuQFntHeight(VUFNT *font);
f32 FUN_007105a0(VUFNT *font, u16 *text, f32 arg);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
void Text3DStringEncode(void *text, u16 *out);
extern u8 g_unk00ad1a18[];
extern VUFNT *g_unk00ad7444;
extern f32 g_unk0085d4ac;
extern f32 g_unk0085948c;
extern f32 g_unk00966b6c;
extern f32 g_unk00966b70;
extern f64 g_unk00851018;
extern f64 g_unk0086e388;
extern f64 g_unk0086e390;
extern u32 g_unk00850fe4;
extern char *Game_OptionsSave;

// STUB: LEGOBATMAN 0x0064c5d0
void FUN_0064c5d0(void *text, u16 angle, f32 x, f32 y, f32 scale, u32 colour,
                  i32 mode) {
  u16 encoded[512];
  f32 off[3];
  f32 pos[3];
  off[0] = 0.0f;
  off[1] = 0.0f;
  off[2] = g_unk0085d4ac;
  pos[0] = g_unk00966b6c * x;
  pos[1] = g_unk00966b70 * y;
  pos[2] = 0.0f;
  u32 b = (u8)(i32)((f64)((colour >> 16) & 0xff) * g_unk00851018);
  u32 a = (u32)(i32)((f64)(colour >> 24) * g_unk00851018);
  u32 g = (u8)(i32)((f64)((colour >> 8) & 0xff) * g_unk00851018);
  u32 r = (u8)(i32)(g_unk00851018 * (f64)(colour & 0xff));
  if (Game_OptionsSave[0xc] != 0) {
    pos[0] = (f32)(pos[0] * g_unk0086e390);
    pos[1] = (f32)(pos[1] * g_unk0086e388);
  }
  NuQFntSetJustifiedTolerances(g_unk0085948c, g_unk0085948c);
  NuMtxSetIdentity((struct numtx_s *)g_unk00ad1a18);
  NuMtxSetRotationX((struct numtx_s *)g_unk00ad1a18, 0);
  NuMtxRotateY((struct numtx_s *)g_unk00ad1a18, 0);
  NuMtxRotateZ((struct numtx_s *)g_unk00ad1a18, angle);
  NuMtxTranslate((struct numtx_s *)g_unk00ad1a18, (struct nuvec_s *)off);
  NuMtxTranslate((struct numtx_s *)g_unk00ad1a18, (struct nuvec_s *)pos);
  NuMtxMul((struct numtx_s *)g_unk00ad1a18, (struct numtx_s *)g_unk00ad1a18,
           (struct numtx_s *)NuCameraGetAxes2());
  NuQFntSet(g_unk00ad7444);
  NuQFntSetMtx(g_unk00ad7444, (struct numtx_s *)g_unk00ad1a18);
  NuQFntPushPrintMode(4);
  NuQFntSetCoordinateSystem(4);
  NuQFntSetColour(g_unk00ad7444, (((b | (a << 8)) << 8 | g) << 8) | r);
  NuQFntSetScale(g_unk00ad7444, scale, scale);
  Text3DStringEncode(text, encoded);
  f32 fx;
  f32 fy;
  if (mode == 2) {
    fy = (f32)(-NuQFntHeight(g_unk00ad7444) * g_unk00851018);
    fx = 0.0f;
  } else if (mode == 8) {
    fy = (f32)(-NuQFntHeight(g_unk00ad7444) * g_unk00851018);
    fx = -FUN_007105a0(g_unk00ad7444, encoded, fy);
  } else {
    fy = (f32)(-NuQFntHeight(g_unk00ad7444) * g_unk00851018);
    fx = (f32)(-FUN_007105a0(g_unk00ad7444, encoded, fy) * g_unk00851018);
  }
  NuQFntMove(g_unk00ad7444, fx, fy, 0.0f);
  NuQFntPrintW(g_unk00ad7444, encoded);
  NuQFntPopPrintMode();
  NuQFntSetCoordinateSystem(3);
}

// FUNCTION: LEGOBATMAN 0x0064c930
void FUN_0064c930(i32 current, i32 total, f32 x, f32 y, u16 angle, f32 scale,
                  u32 colour, f32 animation, f32 animation_duration) {
  char text[16];
  u16 encoded[64];
  NUMTX matrix;
  NUVEC origin = {0.0f, 0.0f, 800.0f};
  NUVEC position = {(f32)((f64)x * 400.0), (f32)((f64)y * 250.0), 0.0f};
  f32 height;
  f32 full_width;
  NuQFntSetJustifiedTolerances(1.2f, 1.2f);
  NuMtxSetIdentity((struct numtx_s *)&matrix);
  NuMtxSetRotationX((struct numtx_s *)&matrix, 0);
  NuMtxRotateY((struct numtx_s *)&matrix, 0);
  NuMtxRotateZ((struct numtx_s *)&matrix, angle);
  NuMtxTranslate((struct numtx_s *)&matrix, (struct nuvec_s *)&origin);
  NuMtxTranslate((struct numtx_s *)&matrix, (struct nuvec_s *)&position);
  NuMtxMul((struct numtx_s *)&matrix, (struct numtx_s *)&matrix,
           (struct numtx_s *)NuCameraGetAxes2());
  NuQFntSet(g_unk00ad7444);
  NuQFntSetMtx(g_unk00ad7444, (struct numtx_s *)&matrix);
  NuQFntPushPrintMode(4);
  NuQFntSetCoordinateSystem(4);
  NuQFntSetColour(g_unk00ad7444, colour);
  NuQFntSetScale(g_unk00ad7444, scale, scale);
  sprintf(text, "%i/%i", current, total);
  Text3DStringEncode(text, encoded);
  full_width = ((f32 (*)(VUFNT *, u16 *))FUN_007105a0)(g_unk00ad7444, encoded);
  height = NuQFntHeight(g_unk00ad7444);
  NuQFntMove(g_unk00ad7444, (f32)(-full_width * 0.5), (f32)(-height * 0.5),
             0.0f);
  if (animation > 0.0f) {
    f64 blend =
        1.0 -
        ((f64)NuSinApprox(0x4000 -
                          (i32)((animation / animation_duration) * -32768.0)) +
         1.0) *
            0.5;
    f64 wave = 1.0 - blend;
    f64 half_wave = wave * 0.5;
    f32 large_scale = (f32)(((f64)scale + 0.5) - half_wave);
    f32 small_scale = (f32)(((f64)scale - 0.5) + half_wave);
    f64 half_full_width;
    f64 current_center;
    sprintf(text, "/%i", total);
    Text3DStringEncode(text, encoded);
    half_full_width = full_width * 0.5;
    f32 suffix_x = (f32)((full_width - ((f32 (*)(VUFNT *, u16 *))FUN_007105a0)(
                                           g_unk00ad7444, encoded)) -
                         half_full_width);
    NuQFntMove(g_unk00ad7444, suffix_x,
               (f32)(-NuQFntHeight(g_unk00ad7444) * 0.5), 0.0f);
    NuQFntPrintW(g_unk00ad7444, encoded);
    sprintf(text, "%i", current);
    Text3DStringEncode(text, encoded);
    f32 current_width =
        ((f32 (*)(VUFNT *, u16 *))FUN_007105a0)(g_unk00ad7444, encoded);
    NuQFntSetScale(g_unk00ad7444, large_scale, large_scale);
    current_center = (f64)current_width * 0.5 - half_full_width;
    full_width = (f32)(current_center - ((f32 (*)(VUFNT *, u16 *))FUN_007105a0)(
                                            g_unk00ad7444, encoded) *
                                            0.5);
    NuQFntMove(g_unk00ad7444, full_width,
               (f32)(-NuQFntHeight(g_unk00ad7444) * 0.5), 0.0f);
    NuQFntPrintW(g_unk00ad7444, encoded);
    NuQFntSetScale(g_unk00ad7444, small_scale, small_scale);
    full_width = (f32)(current_center - ((f32 (*)(VUFNT *, u16 *))FUN_007105a0)(
                                            g_unk00ad7444, encoded) *
                                            0.5);
    NuQFntMove(g_unk00ad7444, full_width,
               (f32)(-NuQFntHeight(g_unk00ad7444) * 0.5), 0.0f);
    NuQFntPrintW(g_unk00ad7444, encoded);
  } else {
    Text3DStringEncode(text, encoded);
    NuQFntPrintW(g_unk00ad7444, encoded);
  }
  NuQFntPopPrintMode();
  NuQFntSetCoordinateSystem(3);
}

struct Unk0064cdd0Entry {
  char pad0[0xc];
  i32 id;
  char pad1[0x2c - 0x10];
};
extern Unk0064cdd0Entry *g_unk00ad1880;

// FUNCTION: LEGOBATMAN 0x0064cdd0
Unk0064cdd0Entry *Unk_0064cdd0(i32 id) {
  i32 i = 0;
  if (g_unk00ad1880->id != -1) {
    do {
      if (g_unk00ad1880[i].id == id) {
        return g_unk00ad1880 + i;
      }
      i++;
    } while (g_unk00ad1880[i].id != -1);
  }
  return 0;
}

struct RumbleSlot64cf80 {
  f32 f0; // amount
  f32 f1; // time left
  f32 f2; // duration
  f32 f3; // buzz time
  u8 b;   // buzz frames
  u8 pad[3];
};
// GLOBAL: LEGOBATMAN 0x00ad18d8
extern RumbleSlot64cf80 g_unk00ad18d8[];
// GLOBAL: LEGOBATMAN 0x00ad1958
extern u8 g_unk00ad1958[];

// FUNCTION: LEGOBATMAN 0x0064ce30
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 buzz, i32 priority) {
  if (g_unk00ad1958[0] && (pad == -1 || pad == 0)) {
    if (duration > 0.0f) {
      if (g_unk00ad18d8[0].f1 <= 0.0f ||
          g_unk00ad18d8[0].f1 / g_unk00ad18d8[0].f2 * g_unk00ad18d8[0].f0 <
              duration) {
        g_unk00ad18d8[0].f1 = g_unk00ad18d8[0].f2 = g_unk00ad18d8[0].f0 =
            duration;
      }
    }
    if (g_unk00ad18d8[0].f3 < buzz) {
      g_unk00ad18d8[0].f3 = buzz;
    }
    if (priority > 0 && ++priority > g_unk00ad18d8[0].b) {
      g_unk00ad18d8[0].b = (u8)priority;
    }
  }
  if (g_unk00ad1958[1] && (pad == -1 || pad == 1)) {
    if (duration > 0.0f) {
      if (g_unk00ad18d8[1].f1 <= 0.0f ||
          g_unk00ad18d8[1].f1 / g_unk00ad18d8[1].f2 * g_unk00ad18d8[1].f0 <
              duration) {
        g_unk00ad18d8[1].f1 = g_unk00ad18d8[1].f2 = g_unk00ad18d8[1].f0 =
            duration;
      }
    }
    if (g_unk00ad18d8[1].f3 < buzz) {
      g_unk00ad18d8[1].f3 = buzz;
    }
    if (priority > 0 && ++priority > g_unk00ad18d8[1].b) {
      g_unk00ad18d8[1].b = (u8)priority;
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gamestatus_lsw_unk(f32 *v, f32 a, i32 i) {
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_gamestatus_lsw_unk(f32 *v, f32 a, i32 i) {
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_0064c310(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

// Status stage and packet, at the offsets this file's functions use.
struct StatusStage64 {
  char pad0[0xc];
  i32 type;
  char pad10[0x1c - 0x10];
  u8 shown;
  char pad1d[0x20 - 0x1d];
  i32 step;
  f32 step_time;
  f32 f28;
};
struct RUMBLE_PACKET_RESOURCE;
struct StatusPacket64 {
  char pad0[0x20];
  void *area;
  char pad24[0x30 - 0x24];
  char rumble0[0x14];
  char rumble1[0x14];
  char pad58[0x68 - 0x58];
  f32 previous_best;
  f32 new_best;
  f32 elapsed;
  f32 stage_delay;
  char pad78[0xb2 - 0x78];
  u8 challenge;
  u8 mission;
  char padb4[0xbc - 0xb4];
  u32 flags;
  char padc0[0xc2 - 0xc0];
  u8 minikit_current; // 0xc2
  u8 minikit_max;
  u8 minikit_count; // 0xc4
  u8 stage_count;
  i8 current;
  char padc7[0xc9 - 0xc7];
  u8 newly_completed;
  char padca[0xd6 - 0xca];
  i8 stage_types[0x128 - 0xd6];
  i16 area_id;
  i16 next_area;
  char pad12c[0x130 - 0x12c];
  StatusStage64 *previous2;
  StatusStage64 *previous;
  StatusStage64 *stage;
  StatusStage64 *next;
};
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
void FUN_00401c71(void);
// GLOBAL: LEGOBATMAN 0x00ad1884
extern i32 g_unk00ad1884;

static inline void StatusStage_Reset64(StatusStage64 *stage) {
  if (stage != 0) {
    stage->step = -1;
    stage->step_time = 0.0f;
    stage->shown = 0;
    stage->f28 = 1.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0064d030
void FUN_0064d030(StatusPacket64 *packet) {
  if (packet->stage != 0 && packet->stage->step == -1 &&
      packet->stage->step_time < packet->stage_delay) {
    packet->flags |= 2;
    return;
  }
  if (packet->stage != 0) {
    packet->stage->shown = 1;
  }
  packet->previous2 = packet->previous;
  packet->current++;
  packet->previous = packet->stage;
  packet->stage = packet->next;
  packet->next =
      (StatusStage64 *)Unk_0064cdd0(packet->stage_types[packet->current + 1]);
  while (packet->stage == 0 || packet->next == 0) {
    if (packet->stage == 0 && packet->next != 0) {
      packet->stage = packet->next;
      packet->next = 0;
    }
    if (packet->current + 1 >= packet->stage_count) {
      packet->next = (StatusStage64 *)Unk_0064cdd0(10);
    } else {
      packet->current++;
      packet->next = (StatusStage64 *)Unk_0064cdd0(
          packet->stage_types[packet->current + 1]);
    }
  }
  StatusStage_Reset64(packet->stage);
  packet->flags &= ~2;
  g_unk00ad1884 = 0;
  if ((packet->stage != 0 && packet->stage->type == 11) ||
      packet->stage->type == 10) {
    ResetRumble((RUMBLE_PACKET_RESOURCE *)packet->rumble0);
    ResetRumble((RUMBLE_PACKET_RESOURCE *)packet->rumble1);
  }
  if (packet->stage != 0 && packet->stage->type == 11) {
    FUN_00401c71();
  }
}

void AddToGoldBricks();
extern i32 g_unk00ad12a8;

struct PadSlot64cf80 {
  void *pad;
  char pad4[0x5c];
};
extern PadSlot64cf80 g_unk00a96388[];
extern char *Game_OptionsSave;
extern double g_unk00850fd8;
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
i32 FUN_0073c990(f32 v);
void NuPadSetMotors(void *pad, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x0064cf80
void Unk_UpdateAllRumble() {
  RumbleSlot64cf80 *packet = g_unk00ad18d8;
  i32 player;
  for (player = 0; player < 2; ++player, ++packet) {
    i32 motor1;
    UpdateRumble((RUMBLE_PACKET_RESOURCE *)packet);
    if (Game_OptionsSave[player] != 0 && g_unk00ad1958[player] != 0) {
      if (packet->f1 > 0.0f) {
        motor1 = (i32)((packet->f0 * packet->f1) * 255.0f / packet->f2);
      } else {
        motor1 = 0;
      }
      NuPadSetMotors(g_unk00a96388[player].pad,
                     packet->f3 > 0.0f || packet->b > 0, motor1);
    } else {
      NuPadSetMotors(g_unk00a96388[player].pad, 0, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0064d1c0
i32 Unk_AddBrickEntry(char *obj, i16 val) {
  i32 n = g_unk00ad12a8;
  if (n < 16) {
    *(i16 *)(obj + n * 2 + 0x140) = val;
    g_unk00ad12a8 = n + 1;
  }
  AddToGoldBricks();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0064d1f0
void Unk_PushPair(char *obj, u8 a, u8 b) {
  *(u8 *)(obj + *(u8 *)(obj + 0xc5) + 0xd6) = a;
  *(u8 *)(obj + *(u8 *)(obj + 0xc5) + 0xfe) = b;
  *(u8 *)(obj + 0xc5) += 1;
}

extern const f32 g_unk008510a4;
extern const f32 g_unk00966b48, g_unk00966b4c;
extern int g_unk00ad1274;
extern f32 g_unk00ad1278, g_unk00ad1280;

struct Unk0064d220Obj {
  int f0, f4, f8;
  void (*cb)(Unk0064d220Obj *);
  int f10, f14, f18, f1c;
  char pad20[0x74 - 0x20];
  f32 f74;
  char pad78[0x160 - 0x78];
};

// FUNCTION: LEGOBATMAN 0x0064d220
void Unk_ResetObj(Unk0064d220Obj *o) {
  int f0 = o->f0, f4 = o->f4, f8 = o->f8;
  struct {
    int f10, f14, f18, f1c;
    f32 f74;
  } s;
  s.f74 = o->f74;
  s.f10 = o->f10;
  s.f14 = o->f14;
  s.f18 = o->f18;
  s.f1c = o->f1c;
  void (*cb)(Unk0064d220Obj *) = o->cb;
  if (cb != 0)
    cb(o);
  memset(o, 0, 0x160);
  o->f74 = s.f74;
  o->f8 = f8;
  o->f10 = s.f10;
  o->cb = cb;
  o->f0 = f0;
  o->f4 = f4;
  o->f14 = s.f14;
  o->f18 = s.f18;
  o->f1c = s.f1c;
}

struct Obj64e720 {
  char pad0[0xac];
  i16 anim[2];
  u8 flags[2];
};
extern f32 g_unk00943810;
extern f32 g_unk00943814;
extern i32 g_unk00967724;
extern i32 g_unk00967728;
extern const f32 g_unk008510d4;
void FUN_0061f8f0(i32 id, void *name, f32 x, f32 y, f32 z, f32 scale, i32 c,
                  f32 d, f32 e, i32 f, i32 g);

// FUNCTION: LEGOBATMAN 0x0064e720
void FUN_0064e720(Obj64e720 *o, f32 a, f32 b) {
  for (i32 i = 0; i < 2; i++) {
    f32 x;
    i32 c;
    if (i == 0) {
      x = -g_unk00943814;
      c = g_unk00967724;
    } else {
      x = g_unk00943814;
      c = g_unk00967728;
    }
    f32 k;
    if (o->flags[i] != 0) {
      k = 1.0f;
    } else {
      k = g_unk008510d4;
    }
    FUN_0061f8f0(o->anim[i], 0, x, a, 0.0f, g_unk00943810, c, k * b, k * b, 1,
                 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0064e810
int FUN_0064e810(int unused, f32 *p) {
  if (p[9] > p[10]) {
    p[9] = 0.0f;
    g_unk00ad1274 += 1;
    g_unk00ad1278 = g_unk008510a4;
    g_unk00ad1280 = 1.0f;
    return 1;
  }
  if (p[9] > p[10] - g_unk00966b48 - g_unk00966b4c &&
      p[9] <= p[10] - g_unk00966b48) {
    g_unk00ad1280 = (p[10] - p[9] - g_unk00966b48) / g_unk00966b4c;
  }
  return 0;
}

struct nuhspecial_s;
struct StatusMtx64 {
  f32 m[4][4];
};
struct StatusPiece64 {
  char pad0[0xc];
  StatusMtx64 matrix; // 0x0c
  char pad4c[0x64 - 0x4c];
  i8 direction; // 0x64
  u8 pad65[2];
  u8 direction_index; // 0x67
};
struct StatusMiniKitCache64 {
  StatusMtx64 matrix;
  StatusPiece64 *piece;
  i32 active;
};
struct StatusObject64 {
  char pad0[0xe];
  u8 exists;
  u8 padf;
};
struct StatusWorldMiniKit64 {
  char pad0[0x297c];
  void *scene;
  StatusPiece64 *pieces;
  u8 piece_count;
  char pad2985[0x2b04 - 0x2985];
  StatusObject64 *objects;
};
struct StatusWorld64;
// GLOBAL: LEGOBATMAN 0x00960894
extern StatusWorld64 *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00ad15b0
extern StatusMiniKitCache64 g_unk00ad15b0[];
// GLOBAL: LEGOBATMAN 0x00ab056c
extern NUVEC v000;
// GLOBAL: LEGOBATMAN 0x00ad1274
extern i32 g_unk00ad1274;
// GLOBAL: LEGOBATMAN 0x00ad1280
extern f32 g_unk00ad1280;
// GLOBAL: LEGOBATMAN 0x00966b74
extern f32 g_unk00966b74;
// GLOBAL: LEGOBATMAN 0x009cca74
extern f32 g_unk009cca74;
// GLOBAL: LEGOBATMAN 0x009ccac4
extern f32 g_unk009ccac4;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00967730
extern i32 g_unk00967730;
void NuMtxScale(numtx_s *m, nuvec_s *s);
i32 DrawPanel3DObjectMtxNoAlpha(nuhspecial_s *special, numtx_s *matrix);

// FUNCTION: LEGOBATMAN 0x0064e8a0
void FUN_0064e8a0(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale,
                  i32 max_pieces, StatusPacket64 *packet, f32 phase) {
  if (((StatusWorldMiniKit64 *)g_unk00960894)->scene == 0 ||
      ((StatusWorldMiniKit64 *)g_unk00960894)->pieces == 0) {
    return;
  }
  NUVEC offset = v000;
  NUVEC done;
  done.x = done.y = done.z = scale;
  NUVEC growing;
  growing.x = growing.y = growing.z = collected_scale;
  switch (((StatusWorldMiniKit64 *)g_unk00960894)
              ->pieces[g_unk00ad1274]
              .direction) {
  case 0:
    offset.x += NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 1:
    offset.x -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 2:
    offset.y += NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 3:
    offset.y -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 4:
    offset.z -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 5:
    offset.z += NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  }
  for (i32 index = 0; index < packet->minikit_max; index++) {
    if (index >= ((StatusWorldMiniKit64 *)g_unk00960894)->piece_count ||
        index >= max_pieces) {
      break;
    }
    StatusMtx64 matrix =
        ((StatusWorldMiniKit64 *)g_unk00960894)->pieces[index].matrix;
    if (index >= g_unk00ad1274) {
      NuMtxScale((numtx_s *)&matrix, &growing);
      f32 reveal = index == g_unk00ad1274 ? g_unk00ad1280 : 1.0f;
      reveal = NuCosApprox((i32)(reveal * 16384.0 + 49152.0));
      StatusPiece64 *piece =
          &((StatusWorldMiniKit64 *)g_unk00960894)->pieces[index];
      switch (piece->direction) {
      case 0:
        matrix.m[3][0] -= (piece->direction_index * 0.025f + 0.25) * reveal;
        break;
      case 1:
        matrix.m[3][0] += (piece->direction_index * 0.025f + 0.25) * reveal;
        break;
      case 2:
        matrix.m[3][1] -= (piece->direction_index * 0.025f + 0.25) * reveal;
        break;
      case 3:
        matrix.m[3][1] += (piece->direction_index * 0.025f + 0.25) * reveal;
        break;
      case 4:
        matrix.m[3][2] += (piece->direction_index * 0.025f + 0.25) * reveal;
        break;
      case 5:
        matrix.m[3][2] -= (((StatusWorldMiniKit64 *)g_unk00960894)
                                   ->pieces[index]
                                   .direction_index *
                               0.025f +
                           0.25) *
                          reveal;
        break;
      }
    } else {
      NuMtxScale((numtx_s *)&matrix, &done);
    }
    if (index <= g_unk00ad1274) {
      matrix.m[3][0] -= offset.x;
      matrix.m[3][1] -= offset.y;
      matrix.m[3][2] -= offset.z;
    }
    NuMtxRotateYInline(&matrix.m[0][0],
                       (u16)(NuFmod(g_unk00a96020, 2.0f) * 0.5 * 65536.0));
    NuMtxRotateZInline(&matrix.m[0][0],
                       (u16)(NuSinApprox((u16)(NuFmod(g_unk00a96020, 2.24f) /
                                               2.24f * 65536.0)) *
                             2730.0));
    NuMtxRotateXInline(&matrix.m[0][0],
                       (u16)(NuSinApprox((u16)(NuFmod(g_unk00a96020, 1.87f) /
                                               1.87f * 65536.0)) *
                                 2730.0 -
                             5461.0));
    matrix.m[3][0] += g_unk009cca74 * x;
    matrix.m[3][1] += g_unk009ccac4 * y;
    matrix.m[3][2] += z;
    if (index < 10) {
      g_unk00ad15b0[index].matrix = matrix;
      g_unk00ad15b0[index].piece =
          &((StatusWorldMiniKit64 *)g_unk00960894)->pieces[index];
      g_unk00ad15b0[index].active = 1;
    }
    if (((StatusWorldMiniKit64 *)g_unk00960894)
            ->objects[g_unk00967730]
            .exists != 0) {
      DrawPanel3DObjectMtxNoAlpha(
          (nuhspecial_s *)&((StatusWorldMiniKit64 *)g_unk00960894)
              ->pieces[index],
          (numtx_s *)&matrix);
    }
  }
}

struct Unk0064f380Entry {
  char pad0[8];
  u8 flags;
};
extern i16 g_unk00aca274[];
extern i16 g_unk00ad1260[];
extern Unk0064f380Entry *g_unk00ad0bd8;
extern u16 g_unk00ad0bde;
extern u32 g_unk00ab08d0;
i32 Unk_00401b68(void *a);
struct CollectEntry_s;
i32 Collection_FindIndex(i32 id, CollectEntry_s *list, i32 count);
void AddToCompletionPoints(u32 points);

struct StatusLighting64 {
  char pad0[0xb0];
  NUVEC colour[3];
  NUVEC direction[3];
  NUVEC ambient;
};
struct StatusPart64 {
  void *matrix;    // 0x00
  u32 pad4[2];     // 0x04
  NUVEC *velocity; // 0x0c
  u32 pad10[3];    // 0x10
  f32 gravity;     // 0x1c
  u32 pad20[2];    // 0x20
  void *special;   // 0x28
  u32 pad2c;       // 0x2c
  u32 flags;       // 0x30
  u32 pad34[(0x9c - 0x34) / 4];
  f32 time_step; // 0x9c
  u32 pada0[2];
  void *lighting; // 0xa8
  u32 padac[(0xd8 - 0xac) / 4];
};
struct StatusWorldObjects64 {
  char pad0[0x138];
  void *debris;
  char pad13c[0x2b04 - 0x13c];
  StatusObject64 *objects;
};
struct StatusMessage64 {
  char *text;              // 0x00
  NUVEC *position;         // 0x04
  NUVEC *target;           // 0x08
  f32 scale;               // 0x0c
  f32 target_scale;        // 0x10
  u32 colour;              // 0x14
  u32 flags;               // 0x18
  f32 duration;            // 0x1c
  f32 delay;               // 0x20
  u16 pad24;               // 0x24
  i16 icon;                // 0x26
  StatusObject64 *special; // 0x28
  i32 score;               // 0x2c
  u32 pad30[2];            // 0x30
  void (*end_fn)(void);    // 0x38
  u32 pad3c;               // 0x3c
  void (*draw_fn)(void);   // 0x40
  u32 pad44;               // 0x44
  void (*update_fn)(void); // 0x48
  i8 player;               // 0x4c
  u8 pad4d;
  u8 to_coin_total; // 0x4e
  u8 pad4f;
};
struct StatusMiniKitRow64 {
  i16 icon;
  u16 score;
  char pad4[0x3c - 4];
};
// GLOBAL: LEGOBATMAN 0x00ad12c0
extern StatusLighting64 g_unk00ad12c0;
// GLOBAL: LEGOBATMAN 0x009657e8
extern NUVEC g_unk009657e8[3];
// GLOBAL: LEGOBATMAN 0x0096580c
extern NUVEC g_unk0096580c[3];
// GLOBAL: LEGOBATMAN 0x00965830
extern NUVEC g_unk00965830;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0095e070
extern StatusPart64 g_unk0095e070;
// GLOBAL: LEGOBATMAN 0x00960c98
extern StatusMessage64 g_unk00960c98;
// GLOBAL: LEGOBATMAN 0x0093e358
extern StatusMiniKitRow64 g_unk0093e358[];
// GLOBAL: LEGOBATMAN 0x00acd9c4
extern f32 g_unk00acd9c4[];
// GLOBAL: LEGOBATMAN 0x0096530c
extern f32 g_unk0096530c;
// GLOBAL: LEGOBATMAN 0x009652c8
extern f32 g_unk009652c8;
// GLOBAL: LEGOBATMAN 0x00966618
extern i32 g_unk00966618;
extern f32 FRAMETIME;
struct StatusWorld64;
extern StatusWorld64 *g_unk00960894;
i32 qrand(void);
void NuVecRotateZ(NUVEC *out, NUVEC *input, i32 angle);
void *AddPart(StatusPart64 *part);
void *AddGameMsg(StatusMessage64 *message);
extern "C" i32 AddGameDebris(void *system, i32 type, NUVEC *position);
void FUN_0063e140(f32 intensity);
void FUN_0064eea0(void);
void Unk_00636060(void);
void Unk_004020b3(void);

static inline void StatusRumbleBuzz64(i32 pad, f32 duration, f32 buzz,
                                      i32 priority) {
  for (i32 i = 0; i < 2; ++i) {
    if (g_unk00ad1958[i] != 0 && (pad == -1 || pad == i)) {
      if (duration > 0.0f &&
          (g_unk00ad18d8[i].f1 <= 0.0f || duration > g_unk00ad18d8[i].f1 /
                                                         g_unk00ad18d8[i].f2 *
                                                         g_unk00ad18d8[i].f0)) {
        g_unk00ad18d8[i].f0 = duration;
        g_unk00ad18d8[i].f2 = duration;
        g_unk00ad18d8[i].f1 = duration;
      }
      if (buzz > g_unk00ad18d8[i].f3) {
        g_unk00ad18d8[i].f3 = buzz;
      }
      if (priority > 0 && ++priority > g_unk00ad18d8[i].b) {
        g_unk00ad18d8[i].b = (u8)priority;
      }
    }
  }
}

// STUB: LEGOBATMAN 0x0064ef10
void FUN_0064ef10(i32 count, i32 id) {
  i32 icon;
  f32 delay = 0.0f;
  NUVEC target = {0.0f, STATSPOSY, 1.0f};
  g_unk00ad12c0.colour[0] = g_unk009657e8[0];
  g_unk00ad12c0.direction[0] = g_unk0096580c[0];
  g_unk00ad12c0.colour[1] = g_unk009657e8[1];
  g_unk00ad12c0.direction[1] = g_unk0096580c[1];
  g_unk00ad12c0.colour[2] = g_unk009657e8[2];
  g_unk00ad12c0.direction[2] = g_unk0096580c[2];
  g_unk00ad12c0.ambient = g_unk00965830;
  for (i32 i = 0; i < count; ++i) {
    if (g_unk00ad15b0[i].active == 0 && count <= 10) {
      continue;
    }
    if (i < 10 && count >= 10) {
      NUVEC velocity;
      velocity.x = velocity.z = 0.0f;
      velocity.y = (f32)qrand() * (1.0f / 65535.0f) * 0.25f + 0.25f;
      NuVecRotateZ(&velocity, &velocity, qrand());
      StatusPart64 part = g_unk0095e070;
      part.matrix = &g_unk00ad15b0[i];
      part.velocity = &velocity;
      part.lighting = &g_unk00ad12c0;
      part.special = g_unk00ad15b0[i].piece;
      part.flags = 0x480;
      part.gravity = 0.0f;
      part.time_step = FRAMETIME;
      AddPart(&part);
    }
    if (id != -1) {
      icon = qrand() / 0x4000 + g_unk0093e358[id].icon;
    }
    if (icon == -1 ||
        ((StatusWorldObjects64 *)g_unk00960894)->objects[icon].exists == 0) {
      continue;
    }
    for (i32 coin = 0; coin < 5; ++coin) {
      NUVEC position = {
          0.0f, (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.1f), 1.0f};
      NuVecRotateZ(&position, &position, qrand());
      StatusMessage64 message = g_unk00960c98;
      message.position = &position;
      message.target_scale = 0.75f;
      message.player = (i8)(qrand() / 0x8000);
      target.x = g_unk00acd9c4[message.player];
      message.target = &target;
      message.target_scale = g_unk0096530c;
      message.icon = icon;
      message.special =
          &((StatusWorldObjects64 *)g_unk00960894)->objects[message.icon];
      message.flags = 0x112d;
      message.duration = g_unk009652c8;
      message.score = g_unk0093e358[id].score;
      message.to_coin_total = 1;
      message.end_fn = FUN_0064eea0;
      message.delay = delay;
      if (!(delay > 0.0f)) {
        message.end_fn = 0;
      }
      message.update_fn = Unk_004020b3;
      message.draw_fn = Unk_00636060;
      AddGameMsg(&message);
      if (delay == 0.0f) {
        StatusRumbleBuzz64(-1, 0.0f, 0.0f, 1);
        AddGameDebris(((StatusWorldObjects64 *)g_unk00960894)->debris,
                      g_unk00966618, &position);
      }
      delay = (f64)delay + (f64)0.1f;
    }
  }
  FUN_0063e140(1.0f);
}

// FUNCTION: LEGOBATMAN 0x0064f380
int FUN_0064f380(u8 *p) {
  int n = 0;
  if (g_unk00aca274[0] != -1) {
    i16 *src = g_unk00aca274;
    for (; *src != -1; src++) {
      if (n >= 7)
        break;
      i32 id = *src;
      int k = 0;
      if (n > 0) {
        for (; k < n; k++) {
          if (g_unk00ad1260[k] == id)
            break;
        }
      }
      if (k == n) {
        if (Game_CharacterSave == 0 || (Game_CharacterSave[id] & 1) == 0 ||
            Unk_00401b68(p) != 0) {
          i32 idx = Collection_FindIndex(id, (CollectEntry_s *)g_unk00ad0bd8,
                                         g_unk00ad0bde);
          if (idx != -1) {
            u8 *fl = (u8 *)g_unk00ad0bd8 + idx * 28 + 8;
            if ((*fl & 2) == 0) {
              g_unk00ad1260[n++] = (i16)id;
              if (*fl & 4)
                AddToCompletionPoints(g_unk00ab08d0);
            }
          }
        }
      }
    }
  }
  g_unk00ad1260[n] = -1;
  if (n != 0) {
    p[p[0xc5] + 0xd6] = 0x23;
    p[p[0xc5] + 0xfe] = 0;
    p[0xc5] += 1;
  }
  return n;
}

struct StatusArea64 {
  char pad0[0x60];
  i16 level;
  char pad62[0x7c - 0x62];
  u8 flags;
  char pad7d[0x84 - 0x7d];
  u8 index;
  char pad85[0x8e - 0x85];
  u8 episode;
  u8 area_index;
  char pad90[0xbc - 0x90];
};
// GLOBAL: LEGOBATMAN 0x00aca554
extern StatusArea64 *g_unk00aca554;
struct TextFontView;
struct TextResetView;
// GLOBAL: LEGOBATMAN 0x00a95854
extern i16 *g_unk00a95854;
// GLOBAL: LEGOBATMAN 0x00a95830
extern i16 *g_unk00a95830;
// GLOBAL: LEGOBATMAN 0x00a95824
extern i16 *g_unk00a95824;
// GLOBAL: LEGOBATMAN 0x00a9582c
extern i16 *g_unk00a9582c;
// GLOBAL: LEGOBATMAN 0x00a9584c
extern i16 *g_unk00a9584c;
// GLOBAL: LEGOBATMAN 0x00966b80
extern f32 g_unk00966b80;
// GLOBAL: LEGOBATMAN 0x00966b78
extern f32 g_unk00966b78;
// GLOBAL: LEGOBATMAN 0x00966b7c
extern f32 g_unk00966b7c;
// GLOBAL: LEGOBATMAN 0x00960e58
extern i32 g_unk00960e58;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 g_unk00ad11c4;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern u8 *g_unk00ad11c0;
// GLOBAL: LEGOBATMAN 0x00aca594
extern u8 *g_unk00aca594;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 g_unk00ad6974;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 g_unk00ad7314;
extern u8 g_unk00966b58;
extern u8 g_unk00966b5c;
extern u8 g_unk00ad1a08;
extern u8 g_unk00ad7351;
extern u8 g_unk00ad7355;
extern u8 g_unk00ad7356;
extern u8 g_unk0099e3d2;
extern u8 g_unk0099e3d3;
extern u8 g_unk0099e3d7;
extern u8 g_unk0099e3d8;
extern u8 g_unk0099e3d9;
extern u8 g_unk0099e3da;
extern char **TTab;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);
void FUN_00499f20(i32 unused, i32 *a, i32 *b);
void Hint_SetHintFromId(i32 hint_id, i32 force, i32 allow_completed);
void Hint_Draw(i32 viewport);
i32 Text_SelectFont(TextFontView *t);
void TextResetState_0059ef00(TextResetView *view);
struct StatusWorld64;
extern StatusWorld64 *g_unk00960894;

// FUNCTION: LEGOBATMAN 0x0064f500
void FUN_0064f500(StatusPacket64 *packet, i32 selected, f32 alpha) {
  i32 locked = 0;
  i32 prompt;
  FUN_00499f20((i32)packet->area, &prompt, 0);
  i32 label_a = g_unk00a95854 ? *g_unk00a95854 : -1;
  i32 label_b = g_unk00a95830 ? *g_unk00a95830 : -1;
  i32 label_c = g_unk00a95824 ? *g_unk00a95824 : -1;
  i32 labels[2];
  labels[1] = -1;
  u32 flags = packet->flags;
  StatusArea64 *areas = g_unk00aca554;
  if ((flags & 0x100) != 0) {
    labels[0] = label_a;
    labels[1] = prompt;
  } else if (packet->challenge != 0) {
    labels[0] = label_a;
    labels[1] = prompt;
  } else if (packet->mission != 0) {
    labels[0] = label_a;
    labels[1] = prompt;
  } else if ((flags & 0x40) != 0) {
    labels[0] = prompt;
  } else if (packet->area_id != -1 && areas[packet->area_id].episode == 0xff) {
    labels[0] = prompt;
  } else {
    u32 chapter = (flags >> 3) & 1;
    if (chapter != 0 && packet->next_area != -1 &&
        (areas[packet->next_area].flags & 2) == 0 &&
        g_unk00aca594[packet->next_area * 12 + 2] == 0) {
      labels[0] = prompt;
      locked = 1;
    } else {
      if (packet->next_area != -1 &&
          (areas[packet->next_area].flags & 2) == 0) {
        labels[0] = label_c;
      } else {
        labels[0] = label_b;
      }
      if (chapter != 0) {
        labels[1] = prompt;
      }
    }
  }
  i32 count;
  f32 step = g_unk00966b80;
  f32 y;
  if (labels[1] == -1) {
    y = g_unk00966b78;
    count = 1;
    if (locked != 0 && g_unk00a9582c != 0 && g_unk00a9584c != 0) {
      i16 label = areas[packet->next_area].area_index == 5 ? *g_unk00a9582c
                                                           : *g_unk00a9584c;
      SmartTextEx(TTab[label], 0.0f, 0.325f, 1.0f, 0.5f, 0.5f, 0.5f, 0, 255, 63,
                  0, 1.7f, 1, 0, 0, (i32)((f64)alpha * 128.0));
    }
  } else {
    y = 0.0f;
    if (g_unk00960e58 != -1 && packet->newly_completed != 0 &&
        g_unk00ad11c4 > 0 && packet->area_id == *(i16 *)(g_unk00ad11c0 + 4)) {
      Hint_SetHintFromId(g_unk00960e58, 0, 1);
      Hint_Draw(-1);
      y = g_unk00966b7c;
    }
    count = 2;
    y = (f64)y - (f64)step * 0.5;
  }
  if ((packet->flags & 0x100) != 0) {
    y = (f64)y + (f64)0.075f;
  }
  if (Text_SelectFont((TextFontView *)g_unk00960894)) {
    for (i32 row = 0; row < count; ++row) {
      i32 shade;
      if (selected != 0 && g_unk00ad1884 == row) {
        shade = g_unk00ad6974 ? 0x80 : 0x50;
      } else {
        shade = 0x40;
      }
      SmartTextEx(TTab[labels[row]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0,
                  g_unk00966b58, g_unk00966b5c, g_unk00ad1a08, 1.7f, 1, 0, 0,
                  (i32)(shade * alpha));
      y = y + step;
    }
    TextResetState_0059ef00((TextResetView *)g_unk00960894);
  } else {
    for (i32 row = 0; row < count; ++row) {
      i32 red;
      i32 green;
      i32 blue;
      if (selected != 0 && g_unk00ad1884 == row) {
        if (g_unk00ad6974 != 0) {
          red = g_unk00ad7355;
          green = g_unk0099e3d7;
          blue = g_unk0099e3d8;
        } else {
          red = g_unk0099e3d9;
          green = g_unk00ad7356;
          blue = g_unk0099e3da;
        }
        if (g_unk00ad7314 > 0.0f) {
          f64 inverse = 1.0 - (f64)g_unk00ad7314;
          red = (i32)((f64)(u32)g_unk00ad7355 * (f64)g_unk00ad7314 +
                      (f64)(u32)g_unk0099e3d9 * inverse);
          green = (i32)((f64)(u32)g_unk0099e3d7 * (f64)g_unk00ad7314 +
                        (f64)(u32)g_unk00ad7356 * inverse);
          blue = (i32)((f64)(u32)g_unk0099e3d8 * (f64)g_unk00ad7314 +
                       (f64)(u32)g_unk0099e3da * inverse);
        }
      } else {
        red = g_unk00ad7351;
        green = g_unk0099e3d2;
        blue = g_unk0099e3d3;
      }
      SmartTextEx(TTab[labels[row]], 0.0f, y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red,
                  green, blue, 1.7f, 1, 0, 0, (i32)((f64)alpha * 128.0));
      y = y + step;
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00966b84
extern f32 g_unk00966b84;
// GLOBAL: LEGOBATMAN 0x00a95848
extern i16 *g_unk00a95848;
// GLOBAL: LEGOBATMAN 0x00a95850
extern i16 *g_unk00a95850;
void FUN_006c2fd0(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
void Text_MakeTime(f32 time, i32 show_hours, i32 show_minutes, i32 show_seconds,
                   char *out);
void NuStrCat(char *dst, const char *src);
int NuStrCpy(char *dst, const char *src);

// FUNCTION: LEGOBATMAN 0x0064fa60
void FUN_0064fa60(StatusPacket64 *packet, f32 position, i32 alpha) {
  f32 y = g_unk00966b84 * position;
  char time[256];
  char previous[256];
  char *title;
  i32 red;
  i32 green;
  if (packet->new_best != 0.0f) {
    title = g_unk00a95848 ? TTab[*g_unk00a95848] : TTab[-1];
    red = 0;
    green = 255;
  } else {
    title = g_unk00a95850 ? TTab[*g_unk00a95850] : TTab[-1];
    red = 255;
    green = 0;
  }
  {
    f32 title_y = (f64)y + (f64)0.15f;
    SmartTextEx(title, 0.0f, title_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, red, green, 0,
                1.7f, 1, 0, 0, (u8)alpha);
  }
  {
    f32 value = packet->new_best != 0.0f ? packet->new_best : packet->elapsed;
    Text_MakeTime(value, 1, 1, 1, time);
  }
  {
    f32 time_y = (f64)y + 0.0;
    FUN_006c2fd0(time, 0.0f, time_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255, 255, 255,
                 alpha);
  }
  Text_MakeTime(packet->previous_best, 1, 1, 1, time);
  NuStrCpy(previous, "(");
  NuStrCat(previous, time);
  NuStrCat(previous, ")");
  {
    f32 previous_y = (f64)y - (f64)0.15f;
    FUN_006c2fd0(previous, 0.0f, previous_y, 1.0f, 0.7f, 0.7f, 0.7f, 0, 255,
                 255, 255, (u8)alpha >> 1);
  }
}

struct StatusLevel64 {
  char pad0[0x64];
  u32 flags;
  char pad68[0xab - 0x68];
  i8 area;
  char padac[0x150 - 0xac];
};
struct StatusWorld64 {
  char pad0[0x12c];
  i32 f12c;
};
struct StatusMission64 {
  char pad0[2];
  i16 level;
  char pad4[0x12 - 4];
  i8 index;
};
struct MISSIONSYS {
  char pad0[4];
  StatusMission64 *active;
};
struct FadeSystem {
  i32 SetFade(FADETYPE const &type, u32 frames);
};
extern StatusWorld64 *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00ad18c8
extern StatusArea64 *g_unk00ad18c8;
// GLOBAL: LEGOBATMAN 0x00ad1954
extern i16 g_unk00ad1954;
// GLOBAL: LEGOBATMAN 0x00ad1956
extern i16 g_unk00ad1956;
// GLOBAL: LEGOBATMAN 0x00ad195a
extern u8 g_unk00ad195a;
// GLOBAL: LEGOBATMAN 0x00ad195b
extern u8 g_unk00ad195b;
// GLOBAL: LEGOBATMAN 0x00ad19d2
extern i16 g_unk00ad19d2;
// GLOBAL: LEGOBATMAN 0x00aca894
extern StatusLevel64 *g_unk00aca894;
// GLOBAL: LEGOBATMAN 0x00acd7f8
extern MISSIONSYS *g_unk00acd7f8;
// GLOBAL: LEGOBATMAN 0x009638a0
extern i32 g_unk009638a0;
// GLOBAL: LEGOBATMAN 0x009638ac
extern StatusLevel64 *(*g_unk009638ac)(i32);
// GLOBAL: LEGOBATMAN 0x009441a0
extern i32 (*g_unk009441a0)(void);
// GLOBAL: LEGOBATMAN 0x009ca990
extern i32 g_unk009ca990;
// GLOBAL: LEGOBATMAN 0x00a97d3c
extern i32 g_unk00a97d3c;
// GLOBAL: LEGOBATMAN 0x00a97d5c
extern i32 g_unk00a97d5c;
// GLOBAL: LEGOBATMAN 0x00a97d6c
extern FadeSystem g_unk00a97d6c;
// GLOBAL: LEGOBATMAN 0x00ab0840
extern u32 g_unk00ab0840;
// GLOBAL: LEGOBATMAN 0x00ab0844
extern u32 g_unk00ab0844;
// GLOBAL: LEGOBATMAN 0x00ab0878
extern u32 g_unk00ab0878;
// GLOBAL: LEGOBATMAN 0x00ab087c
extern u32 g_unk00ab087c;
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 g_unk00ab089c;
// GLOBAL: LEGOBATMAN 0x00aca570
extern i32 g_unk00aca570;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern StatusLevel64 *g_unk00aca89c_level;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern StatusLevel64 *g_unk00aca8c0;
// GLOBAL: LEGOBATMAN 0x00acb6e0
extern StatusLevel64 *g_unk00acb6e0;
void RememberPlayerIDs(i32 a, i32 b, i32 c);
StatusLevel64 *Area_FindNextPlayLevel(i32 level);
void NeedScreenGrab(i32 needed);
void FUN_005a57d0(void);
void InitChallenge(i32 area);
void InitMission(MISSIONSYS *system, i32 index);
void FUN_00535b70(void);
extern u32 g_unk00ad18a8, g_unk00ad18b0, g_unk00ad1964;

// FUNCTION: LEGOBATMAN 0x00650410
void FUN_00650410(i32 choice) {
  RememberPlayerIDs(1, g_unk00ad1954, g_unk00ad1956);
  if (g_unk00ad18b0 != 0 && ((i32 (*)(void *, void *, i32))g_unk00ad18b0)(
                                g_unk00960894, &g_unk00ad18a8, choice)) {
    return;
  }
  g_unk00aca89c_level = g_unk009638ac(g_unk00960894->f12c);
  i16 next = g_unk00ad19d2;
  if (choice == 0 && ((g_unk00ad1964 & 0x100) != 0 || g_unk00ad195a != 0 ||
                      g_unk00ad195b != 0)) {
    g_unk00aca89c_level =
        Area_FindNextPlayLevel(g_unk00aca554[g_unk00ad18c8->index].level);
    g_unk00ab089c = 0xffffffbf;
    g_unk00aca570 = 1;
    FADETYPE fade;
    fade.type = g_unk009441a0();
    g_unk00a97d6c.SetFade(fade, 0);
    NeedScreenGrab(1);
    FUN_005a57d0();
    if (g_unk00ad195a != 0) {
      InitChallenge(g_unk00ad18c8->index);
    }
    if (g_unk00ad195b != 0) {
      InitMission(g_unk00acd7f8, g_unk00acd7f8->active->index);
      g_unk00aca89c_level = &g_unk00aca894[g_unk00acd7f8->active->level];
    }
  } else if (choice == 0 && next != -1) {
    if ((g_unk00ad1964 & 0x40) == 0) {
      g_unk00acb6e0 = g_unk00aca89c_level;
    }
    g_unk00aca89c_level = &g_unk00aca894[g_unk00aca554[next].level];
    if ((g_unk00aca554[next].flags & 2) != 0) {
      g_unk00a97d5c = 1;
    } else {
      g_unk009ca990 = 1;
      if ((g_unk00ad1964 & 0x400) != 0) {
        g_unk00a97d3c = 1;
      }
    }
  } else if ((g_unk00ad1964 & 0x400) != 0 ||
             (((g_unk00ad18c8->flags & 4) != 0 || next == -1) &&
              (g_unk00ad1964 & 0x40) == 0)) {
    g_unk00acb6e0 = g_unk00aca89c_level;
    g_unk00aca89c_level = g_unk00aca8c0;
  }
  if ((g_unk00ad1964 & 0x800) != 0) {
    g_unk00aca89c_level = g_unk009638ac(g_unk00960894->f12c);
  }
  if (g_unk00aca89c_level->area != -1 &&
      (g_unk00aca554[g_unk00aca89c_level->area].flags & 0x40) != 0 &&
      g_unk00ad195b != 0 && g_unk00acd7f8->active != 0) {
    g_unk009638a0 = g_unk00acd7f8->active->index;
  }
  if ((g_unk00aca89c_level->flags & 0x1000000) != 0) {
    g_unk00ab0840 = g_unk00ab0844 = 0;
  } else {
    g_unk00ab0840 = g_unk00ab0878;
    g_unk00ab0844 = g_unk00ab087c;
  }
  FUN_00535b70();
}

// FUNCTION: LEGOBATMAN 0x006506b0
void Unk_006506b0(void) {}

extern u32 g_unk00ad18a8, g_unk00ad18ac, g_unk00ad18b0, g_unk00ad18b4;
extern u32 g_unk00ad18b8, g_unk00ad18bc, g_unk00ad18c0, g_unk00ad18c4;
extern f32 g_unk00ad191c;

// FUNCTION: LEGOBATMAN 0x006506c0
void FUN_006506c0(Unk0064cdd0Entry *entry, u32 *src) {
  g_unk00ad1880 = entry;
  g_unk00ad18a8 = src[0];
  g_unk00ad18ac = src[1];
  g_unk00ad18b0 = src[2];
  g_unk00ad18b4 = src[3];
  g_unk00ad18b8 = src[4];
  g_unk00ad18bc = src[5];
  g_unk00ad18c0 = src[6];
  g_unk00ad18c4 = src[7];
  g_unk00ad191c = ((f32 *)src)[8];
}

// One minikit model set of the world, 0x18 each from 0x2994.
struct StatusMiniKitSet64 {
  void *scene;
  StatusPiece64 *pieces;
  u8 piece_count;
  char pad9[0x18 - 9];
};
struct StatusWorldMiniKitSets64 {
  char pad0[0x2994];
  StatusMiniKitSet64 minikit[1];
};
// GLOBAL: LEGOBATMAN 0x00ad15ac
extern i32 g_unk00ad15ac;
float NuFmod(float a, float b);
struct Unk47e300Player;

// FUNCTION: LEGOBATMAN 0x00650790
void FUN_00650790(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale,
                  i32 max_pieces, Unk47e300Player *player, f32 phase,
                  i32 area) {
  StatusPacket64 *packet = (StatusPacket64 *)player;
  if (((StatusWorldMiniKitSets64 *)g_unk00960894)->minikit[area].scene == 0 ||
      ((StatusWorldMiniKitSets64 *)g_unk00960894)->minikit[area].pieces == 0) {
    return;
  }
  NUVEC offset = v000;
  NUVEC done;
  done.x = done.y = done.z = scale;
  NUVEC growing;
  growing.x = growing.y = growing.z = collected_scale;
  switch (((StatusWorldMiniKitSets64 *)g_unk00960894)
              ->minikit[area]
              .pieces[g_unk00ad15ac]
              .direction) {
  case 0:
    offset.x += NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 1:
    offset.x -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 2:
    offset.y += NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 3:
    offset.y -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 4:
    offset.z -= NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  case 5:
    offset.z += NuSinApprox((i32)(phase * 32768.0)) * g_unk00966b74;
    break;
  }
  for (i32 index = 0; index < packet->minikit_count; index++) {
    if (index >= ((StatusWorldMiniKitSets64 *)g_unk00960894)
                     ->minikit[area]
                     .piece_count ||
        index >= max_pieces) {
      break;
    }
    StatusMtx64 matrix = ((StatusWorldMiniKitSets64 *)g_unk00960894)
                             ->minikit[area]
                             .pieces[index]
                             .matrix;
    if (index >= packet->minikit_current) {
      NuMtxScale((numtx_s *)&matrix, (nuvec_s *)&growing);
      f32 reveal = index == packet->minikit_current ? g_unk00ad1280 : 1.0f;
      reveal = NuCosApprox((i32)(reveal * 16384.0 + 49152.0));
      switch (((StatusWorldMiniKitSets64 *)g_unk00960894)
                  ->minikit[area]
                  .pieces[index]
                  .direction) {
      case 0:
        matrix.m[3][0] -= (((StatusWorldMiniKitSets64 *)g_unk00960894)
                                   ->minikit[area]
                                   .pieces[index]
                                   .direction_index *
                               0.025f +
                           0.25) *
                          reveal;
        break;
      case 1:
        matrix.m[3][0] += (((StatusWorldMiniKitSets64 *)g_unk00960894)
                                   ->minikit[area]
                                   .pieces[index]
                                   .direction_index *
                               0.025f +
                           0.25) *
                          reveal;
        break;
      case 2:
        matrix.m[3][1] -= (((StatusWorldMiniKitSets64 *)g_unk00960894)
                                   ->minikit[area]
                                   .pieces[index]
                                   .direction_index *
                               0.025f +
                           0.25) *
                          reveal;
        break;
      case 3:
        matrix.m[3][1] += (((StatusWorldMiniKitSets64 *)g_unk00960894)
                                   ->minikit[area]
                                   .pieces[index]
                                   .direction_index *
                               0.025f +
                           0.25) *
                          reveal;
        break;
      case 4:
        matrix.m[3][2] += (((StatusWorldMiniKitSets64 *)g_unk00960894)
                                   ->minikit[area]
                                   .pieces[index]
                                   .direction_index *
                               0.025f +
                           0.25) *
                          reveal;
        break;
      case 5:
        matrix.m[3][2] -= (((StatusWorldMiniKitSets64 *)g_unk00960894)
                                   ->minikit[area]
                                   .pieces[index]
                                   .direction_index *
                               0.025f +
                           0.25) *
                          reveal;
        break;
      }
    } else {
      NuMtxScale((numtx_s *)&matrix, (nuvec_s *)&done);
    }
    if (index <= g_unk00ad15ac) {
      matrix.m[3][0] += offset.x;
      matrix.m[3][1] += offset.y;
      matrix.m[3][2] += offset.z;
    }
    NuMtxRotateYInline(&matrix.m[0][0],
                       (u16)(NuFmod(g_unk00a96020, 2.0f) * 0.5 * 65536.0));
    NuMtxRotateZInline(&matrix.m[0][0],
                       (u16)(NuSinApprox((u16)(NuFmod(g_unk00a96020, 2.24f) /
                                               2.24f * 65536.0)) *
                             2730.0));
    NuMtxRotateXInline(&matrix.m[0][0],
                       (u16)(NuSinApprox((u16)(NuFmod(g_unk00a96020, 1.87f) /
                                               1.87f * 65536.0)) *
                                 2730.0 -
                             5461.0));
    StatusWorldMiniKitSets64 *world = (StatusWorldMiniKitSets64 *)g_unk00960894;
    matrix.m[3][0] += g_unk009cca74 * x;
    matrix.m[3][1] += g_unk009ccac4 * y;
    matrix.m[3][2] += z;
    if (index < 10) {
      g_unk00ad15b0[index].matrix = matrix;
      g_unk00ad15b0[index].piece = &world->minikit[area].pieces[index];
      g_unk00ad15b0[index].active = 1;
    }
    if (((StatusWorldObjects64 *)world)->objects[g_unk00967730].exists != 0) {
      DrawPanel3DObjectMtxNoAlpha(
          (nuhspecial_s *)&world->minikit[area].pieces[index],
          (numtx_s *)&matrix);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00a96024
extern f32 g_unk00a96024;
// GLOBAL: LEGOBATMAN 0x00ab0950
extern i32 g_unk00ab0950;
// GLOBAL: LEGOBATMAN 0x00a97d70
extern f32 g_unk00a97d70;
// GLOBAL: LEGOBATMAN 0x0085ad44
extern i32 g_unk0085ad44;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern i32 g_unk00aca89c;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern i32 g_unk00aca8a8;
// GLOBAL: LEGOBATMAN 0x009cca78
extern f32 g_unk009cca78;
// GLOBAL: LEGOBATMAN 0x00ad12b8
extern i32 g_unk00ad12b8;
// GLOBAL: LEGOBATMAN 0x0096030c
extern i32 g_unk0096030c;
// GLOBAL: LEGOBATMAN 0x00ad31c4
extern void *g_hwnd_0ad31c4;
// GLOBAL: LEGOBATMAN 0x02a17b80
extern i32(__stdcall *g_unk02a17b80)(void *, i32, i32, i32);
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x00ad1a10
extern i32 g_unk00ad1a10;
// GLOBAL: LEGOBATMAN 0x00ad1968
extern u8 g_unk00ad1968;
// GLOBAL: LEGOBATMAN 0x00ad1971
extern u8 g_unk00ad1971;
// GLOBAL: LEGOBATMAN 0x00ad19d4
extern u8 g_unk00ad19d4;
// GLOBAL: LEGOBATMAN 0x00ad19d0
extern u16 g_unk00ad19d0;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern u8 *g_unk00ad11c0;
// GLOBAL: LEGOBATMAN 0x00ad1964
extern u32 g_unk00ad1964;
// GLOBAL: LEGOBATMAN 0x00ad1958
extern u8 g_unk00ad1958[];
// GLOBAL: LEGOBATMAN 0x00ad19e0
extern void *g_unk00ad19e0;
// GLOBAL: LEGOBATMAN 0x00ad1270
extern i32 g_unk00ad1270;
// GLOBAL: LEGOBATMAN 0x00ad127c
extern f32 g_unk00ad127c;
// GLOBAL: LEGOBATMAN 0x00ad1258
extern f32 g_unk00ad1258;
// GLOBAL: LEGOBATMAN 0x00943808
extern f32 STATSPOSY;
// GLOBAL: LEGOBATMAN 0x0094380c
extern f32 g_unk0094380c;
extern i32 Text_Language;
f32 SeekLinearF(f32 current, f32 target, f32 step);
void FUN_00650410(i32 a);
void Unk_UpdateAllRumble();

// STUB: LEGOBATMAN 0x00650df0
void FUN_00650df0(void) {
  f32 dt = FRAMETIME;
  i32 up = 0;
  i32 down = 0;
  i32 confirm = 0;
  i32 i = 0;
  if (g_unk0085ad44 != 0) {
    g_unk00aca89c = g_unk00aca8a8;
  }
  g_unk009cca78 = SeekLinearF(g_unk009cca78, 1.0f, dt * 3.0);
  g_unk00ad12bc = -1;
  g_unk00ad12b8 = -1;
  i32 state = g_unk00ab0950;
  if (state != 0) {
    if (g_unk0096030c != 0) {
      u32 *e;
      switch (state) {
      case 2:
        if (8.0f <= g_unk00a96020) {
          g_unk02a17b80(g_hwnd_0ad31c4, 0x10, 0, 0);
        }
        return;
      case 1:
        if (g_unk00a97d70 != 0.0f)
          return;
        if (g_unk00aca89c != 0)
          return;
        e = (u32 *)&g_unk00a96390;
        do {
          if (confirm != 0)
            break;
          if (up != 0)
            break;
          if (down != 0)
            break;
          if (g_unk00ad1958[i] != 0) {
            if ((g_unk0095f778 & e[0]) != 0) {
              confirm = 1;
            } else if ((g_unk0095f740 & e[2]) != 0 ||
                       (g_unk0095f740 & e[0]) != 0) {
              up = 1;
            } else if ((g_unk0095f744 & e[2]) != 0 ||
                       (g_unk0095f744 & e[0]) != 0) {
              down = 1;
            }
          }
          e += 0x18;
          i++;
        } while ((i32)e < (i32)((u32 *)&g_unk00a96390 + 0x30));
        if (confirm != 0) {
          GameAudio_PlaySfx(0x43, 0, 0, 0);
          if (g_unk00ad1a10 == 1)
            g_unk02a17b80(g_hwnd_0ad31c4, 0x10, 0, 0);
          return;
        }
        if (up != 0) {
          if (g_unk00ad1a10 <= 0)
            return;
          g_unk00ad1a10--;
        } else {
          if (down == 0)
            return;
          if (g_unk00ad1a10 >= 1)
            return;
          g_unk00ad1a10++;
        }
        GameAudio_PlaySfx(0x42, 0, 0, 0);
        return;
      default:
        return;
      }
    }
    if (g_unk00a96024 < 8.0f && g_unk00a96020 >= 8.0f) {
      music_man.SetFader(0.0f, 1.75f);
    }
    if (g_unk00a96020 >= 10.0f) {
      g_unk00aca89c = g_unk00aca8a8;
    }
    return;
  }
  if (g_unk00ad1968 == 0) {
    if (!(g_unk00a96020 >= 15.0))
      return;
    FUN_00650410(0);
    if (g_unk00ad1968 == 0)
      return;
  }
  bool skip = false;
  if (g_unk00ad1971 != 0 && g_unk00ad19d4 == 0 && g_unk00ad11c0 != 0 &&
      g_unk00ad19d0 == *(u16 *)(g_unk00ad11c0 + 4)) {
    skip = true;
  }
  if (!skip) {
    u32 mask = Text_Language == 0 ? g_unk0095f778 : g_unk0095f728;
    u32 fl = g_unk00ad1964;
    if ((g_unk00ad1958[0] != 0 && (((u32 *)&g_unk00a96390)[0] & mask) != 0) ||
        (g_unk00ad1958[1] != 0 &&
         (((u32 *)&g_unk00a96390)[0x18] & mask) != 0) ||
        (fl & 2) != 0) {
      if ((fl & 0x2000) == 0) {
        u8 *p = (u8 *)g_unk00ad19e0;
        if (p != 0 && *(void **)(p + 8) != 0) {
          ((void (*)(void *, void *)) * (void **)(p + 8))(p, &g_unk00ad18a8);
        }
      }
    }
  }
  u8 *p = (u8 *)g_unk00ad19e0;
  g_unk00ad1270 = 0;
  f32 v;
  if (p != 0 && *(void **)(p + 4) != 0) {
    f32 arg = (g_unk00ad1964 & 0x2000) ? 0.0f : dt;
    ((void (*)(void *, void *, f32)) * (void **)(p + 4))(p, &g_unk00ad18a8,
                                                         arg);
    if (g_unk00ad1270 != 0) {
      g_unk00ad127c = g_unk00ad127c + dt;
      if (g_unk00ad127c > 1.0f)
        g_unk00ad127c = 1.0f;
      v = g_unk00ad127c;
      goto done;
    }
  }
  g_unk00ad127c = g_unk00ad127c - dt;
  if (g_unk00ad127c < 0.0f)
    g_unk00ad127c = 0.0f;
  v = g_unk00ad127c;
done:
  g_unk00ad1258 = g_unk0094380c + (STATSPOSY - g_unk0094380c) *
                                      NuSinApprox(FUN_0073c990(v * 16384.0));
  Unk_UpdateAllRumble();
}

// FUNCTION: LEGOBATMAN 0x006511f0
void Unk_006511f0(void) {}
