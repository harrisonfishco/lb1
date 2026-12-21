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

// STUB: LEGOBATMAN 0x0064c5a0
void Unk_0064c5a0(char *o) {
  i32 i = *(signed char *)(o + 0xc6);
  if (*(char *)(o + i + 0xfe) != 0) {
    g_unk00ad12b8 = i;
    i32 *p = *(i32 **)(o + 0x138);
    g_unk00ad12bc = p[8];
  }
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

// STUB: LEGOBATMAN 0x0064ce30
// heavy x87 (two rumble channels kept on the FPU stack); not attempted
#if 0
struct STATUSPACKET_s {
    STATUSPACKET_LSW_s *lsw_packet;                               // 0x00
    i32 (*init_callback)(WORLDINFO_s *, STATUSPACKET_s *);        // 0x04
    i32 (*finish_callback)(WORLDINFO_s *, STATUSPACKET_s *, i32); // 0x08
    void (*reset_callback)(STATUSPACKET_s *);                     // 0x0c
    void (*draw_background_callback)(STATUSPACKET_s *);           // 0x10
    AREADATA_s *area;                                             // 0x14
    EPISODEDATA *episode;                                         // 0x18
    u32 *score;                                                   // 0x1c
    struct MISSIONDATA_s *mission;                                // 0x20
    f32 player0_rumble_amount;                                    // 0x24
    f32 player0_rumble_time;                                      // 0x28
    f32 player0_rumble_duration;                                  // 0x2c
    f32 player0_buzz_amount;                                      // 0x30
    u8 player0_rumble_priority;                                   // 0x34
    undefined field_0x35[0x38 - 0x35];
    f32 player1_rumble_amount;   // 0x38
    f32 player1_rumble_time;     // 0x3c
    f32 player1_rumble_duration; // 0x40
    f32 player1_buzz_amount;     // 0x44
    u8 player1_rumble_priority;  // 0x48
    u8 field_0x49[3];
    f32 area_time;          // 0x4c
    f32 collected_score;    // 0x50
    f32 true_hero_target;   // 0x54
    f32 true_hero_percent;  // 0x58
    f32 previous_best_time; // 0x5c
    f32 new_best_time;      // 0x60
    f32 elapsed_time;       // 0x64
    f32 field_0x68;
    u32 previous_best_score; // 0x6c
    u32 new_best_score;      // 0x70
    u32 original_score;      // 0x74
    u32 reward_score;        // 0x78
    u32 time_reward_score;   // 0x7c
    u32 final_reward_score;  // 0x80
    u32 coins_remaining[2];  // 0x84
    u32 coins_collected[2];  // 0x8c
    i32 new_minikits;        // 0x94
    u32 field_0x98;
    u16 player0_model; // 0x9c
    u16 player1_model; // 0x9e
    i16 area_id;       // 0xa0
    i8 episode_id;     // 0xa2
    u8 field_0xa3;
    union {
        u8 player_active[2];
        struct {
            u8 player0_active;
            u8 player1_active;
        };
    };
    u8 challenge_state;   // 0xa6
    u8 mission_state;     // 0xa7
    f32 superstory_time;  // 0xa8
    u32 superstory_score; // 0xac
    union {
        u8 field_0xb0;
        struct {
            u8 : 2;
            u8 true_hero_complete : 1;
            u8 next_area_unlocked : 1;
            u8 new_minikit_complete : 1;
            u8 bonus_winner : 1;
            u8 free_play : 1;
            u8 vehicle_area : 1;
        };
    };
    union {
        u8 mode_flags; // 0xb1
        struct {
            u8 bonus_mode : 1;
            u8 super_bonus_mode : 1;
            u8 super_story_mode : 1;
            u8 saved_and_exited : 1;
            u8 continue_story : 1;
            u8 : 3;
        };
    };
    u8 status_flags;          // 0xb2
    u8 minikit_count;         // 0xb3
    u8 minikit_max;           // 0xb4
    u8 stage_count;           // 0xb5
    i8 current_gold_brick;    // 0xb6
    u8 save_state;            // 0xb7
    u8 prompt_choice;         // 0xb8
    u8 newly_completed;       // 0xb9
    u8 previous_completion;   // 0xba
    u8 previous_gold_bricks;  // 0xbb
    u8 displayed_gold_bricks; // 0xbc
    u8 field_0xbd;
    i8 field_0xbe;
    u8 field_0xbf[7];
    i8 stage_types[0xee - 0xc6]; // 0xc6
    u8 gold_brick_enabled[40];   // 0xee
    i16 next_area;               // 0x116
    i8 chapter;                  // 0x118
    u8 field_0x119[3];
    struct STATUS_STAGE_s *previous_stage_2; // 0x11c
    struct STATUS_STAGE_s *previous_stage;   // 0x120
    struct STATUS_STAGE_s *stage;            // 0x124
    struct STATUS_STAGE_s *next_stage;       // 0x128
    undefined field_0x12c[0x14c - 0x12c];
};

typedef uint8_t u8;
typedef u8 undefined;

STATUSPACKET_s StatusPacket;

// from saga legoapi/menus/screens/gamestatus_lsw.cpp
void NewStatusRumbleBuzz(i32 player, float amount, float buzz, i32 priority) {
    if (!(amount > 0.0f)) {
        if (StatusPacket.player0_active != 0 && (player == 0 || player == -1)) {
            goto player0_buzz;
        }
        if (StatusPacket.player1_active != 0 && (player == 1 || player == -1)) {
            goto player1_buzz;
        }
        return;
    }

    if (StatusPacket.player0_active != 0 && (player == 0 || player == -1)) {
        if (StatusPacket.player0_rumble_time <= 0.0f || amount > StatusPacket.player0_rumble_time /
                                                                     StatusPacket.player0_rumble_duration *
                                                                     StatusPacket.player0_rumble_amount) {
            StatusPacket.player0_rumble_amount = amount;
            StatusPacket.player0_rumble_duration = amount;
            StatusPacket.player0_rumble_time = amount;
        }
    player0_buzz:
        if (buzz > StatusPacket.player0_buzz_amount) {
            StatusPacket.player0_buzz_amount = buzz;
        }
        if (priority > 0) {
            const i32 old_priority = StatusPacket.player0_rumble_priority;
            ++priority;
            if (priority > old_priority) {
                StatusPacket.player0_rumble_priority = static_cast<u8>(priority);
            }
        }
    }

    if (StatusPacket.player1_active != 0 && (player == 1 || player == -1)) {
        if (StatusPacket.player1_rumble_time <= 0.0f || amount > StatusPacket.player1_rumble_time /
                                                                     StatusPacket.player1_rumble_duration *
                                                                     StatusPacket.player1_rumble_amount) {
            StatusPacket.player1_rumble_amount = amount;
            StatusPacket.player1_rumble_duration = amount;
            StatusPacket.player1_rumble_time = amount;
        }
    player1_buzz:
        if (buzz > StatusPacket.player1_buzz_amount) {
            StatusPacket.player1_buzz_amount = buzz;
        }
        if (priority > 0) {
            const i32 old_priority = StatusPacket.player1_rumble_priority;
            ++priority;
            if (priority > old_priority) {
                StatusPacket.player1_rumble_priority = static_cast<u8>(priority);
            }
        }
    }
}
#endif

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

void AddToGoldBricks();
extern i32 g_unk00ad12a8;

struct RumbleSlot64cf80 {
  f32 f0;
  f32 f1;
  f32 f2;
  f32 f3;
  u8 b;
  u8 pad[3];
};
struct PadSlot64cf80 {
  void *pad;
  char pad4[0x5c];
};
struct RUMBLE_PACKET_RESOURCE;
extern RumbleSlot64cf80 g_unk00ad18d8[];
extern u8 g_unk00ad1958[];
extern PadSlot64cf80 g_unk00a96388[];
extern char *Game_OptionsSave;
extern double g_unk00850fd8;
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet);
i32 FUN_0073c990(f32 v);
void NuPadSetMotors(void *pad, i32 a, i32 b);

// STUB: LEGOBATMAN 0x0064cf80
void Unk_UpdateAllRumble() {
  i32 i;
  for (i = 0; i < 2; i++) {
    RumbleSlot64cf80 *r = &g_unk00ad18d8[i];
    UpdateRumble((RUMBLE_PACKET_RESOURCE *)r);
    if (Game_OptionsSave[i] && g_unk00ad1958[i]) {
      i32 v = 0;
      if (r->f1 > 0.0f)
        v = FUN_0073c990(r->f1 * r->f0 * 255.0 / r->f2);
      if (0.0f != r->f3 && r->b <= 0)
        NuPadSetMotors(g_unk00a96388[i].pad, 0, v);
      else
        NuPadSetMotors(g_unk00a96388[i].pad, 1, v);
    } else {
      NuPadSetMotors(g_unk00a96388[i].pad, 0, 0);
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

// STUB: LEGOBATMAN 0x0064d220
void Unk_ResetObj(Unk0064d220Obj *o) {
  int f0 = o->f0, f4 = o->f4, f8 = o->f8;
  f32 f74 = o->f74;
  int f10 = o->f10, f14 = o->f14, f18 = o->f18, f1c = o->f1c;
  void (*cb)(Unk0064d220Obj *) = o->cb;
  if (cb != 0)
    cb(o);
  memset(o, 0, 0x160);
  o->f74 = f74;
  o->f8 = f8;
  o->f10 = f10;
  o->cb = cb;
  o->f0 = f0;
  o->f4 = f4;
  o->f14 = f14;
  o->f18 = f18;
  o->f1c = f1c;
}

struct V4_64e720 {
  f32 x, y, z, w;
};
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
void FUN_0061f8f0(i32 a, i32 b, V4_64e720 v, i32 c, f32 d, f32 e, i32 f, i32 g);

// STUB: LEGOBATMAN 0x0064e720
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
    V4_64e720 v;
    v.x = x;
    v.y = a;
    v.z = 0.0f;
    v.w = g_unk00943810;
    FUN_0061f8f0(o->anim[i], 0, v, c, k * b, k * b, 1, 0);
  }
}

// STUB: LEGOBATMAN 0x0064e810
int FUN_0064e810(int unused, f32 *p) {
  if (p[9] > p[10]) {
    p[9] = 0.0f;
    g_unk00ad1274 += 1;
    g_unk00ad1278 = g_unk008510a4;
    g_unk00ad1280 = 1.0f;
    return 1;
  }
  f32 l = p[10] - g_unk00966b48;
  if (!(l - g_unk00966b4c > p[9]) && p[9] <= l) {
    g_unk00ad1280 = (p[10] - p[9] - g_unk00966b48) / l;
  }
  return 0;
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
i32 Collection_FindIndex(i32 id, void *list, i32 count);
void AddToCompletionPoints(u32 points);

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
          i32 idx = Collection_FindIndex(id, g_unk00ad0bd8, g_unk00ad0bde);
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
