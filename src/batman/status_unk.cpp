// batman/, file unknown: status screen stages (0x00481070).

#include "../gameapi/sfx_unk.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00478110
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 dat_009c61d8[4];
extern i32 dat_00ad1fd0[4];
extern char dat_0093d674[];
void edSpline_RegisterSplineTypes(char *);

// FUNCTION: LEGOBATMAN 0x00478140
void Status_LoadVec(void) {
  edSpline_RegisterSplineTypes(dat_0093d674);
  dat_00ad1fd0[3] = dat_009c61d8[1];
  dat_00ad1fd0[0] = dat_009c61d8[2];
  dat_00ad1fd0[2] = dat_009c61d8[0];
  dat_00ad1fd0[1] = dat_009c61d8[3];
}

// FUNCTION: LEGOBATMAN 0x00478190
void Unk_00478190(void) {}

// FUNCTION: LEGOBATMAN 0x004781a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x004781c0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00478210
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004782d0
static f32 NuCosApprox(i32 angle);

struct STATUS_STAGE_s {
  u8 pad0[0xc];
  i32 type; // 0x0c
  u8 pad10[0x20 - 0x10];
  i32 state;    // 0x20
  f32 timer;    // 0x24
  f32 duration; // 0x28
};

struct STATUSPACKET_s {
  u8 pad0[0x28];
  i32 *score; // 0x28
  u8 pad2c[0x6c - 0x2c];
  f32 f6c; // 0x6c
  u8 pad1[0x84 - 0x70];
  i32 reward_score; // 0x84
  u8 pad88[0xa8 - 0x88];
  u32 fa8; // 0xa8
  u8 pad2[0xb2 - 0xac];
  u8 mission_state;   // 0xb2
  u8 challenge_state; // 0xb3
  u8 padb4[0xc6 - 0xb4];
  char bc6; // 0xc6
  u8 padc7[0x138 - 0xc7];
  STATUS_STAGE_s *stage; // 0x138
};

void SetDrawGoldBrick(STATUSPACKET_s *packet, i32 draw);
void NextStatusStage(STATUSPACKET_s *packet);
void NewStatusRumbleBuzz(i32 pad, f32 duration, f32 delay, i32 mode);

void NextStatusStage(i32 a);

// FUNCTION: LEGOBATMAN 0x0047e790
void FUN_0047e790(i32 unused, i32 a) { NextStatusStage(a); }

struct IconDrawName;
struct nuhspecial_s;
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
#define FUN_0073c990(e) ((i32)(e))
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

struct Unk47ea60Name {
  i16 text;
};
struct Unk47ea60Table {
  char *items; // entries of 0x50 bytes
};

// GLOBAL: LEGOBATMAN 0x009c6210
static i32 g_unk009c6210;
// GLOBAL: LEGOBATMAN 0x009c61f8
static u32 g_unk009c61f8;
// GLOBAL: LEGOBATMAN 0x009c6214
extern i32 g_unk009c6214;
// GLOBAL: LEGOBATMAN 0x009c6218
extern i32 g_unk009c6218;
// GLOBAL: LEGOBATMAN 0x00965a14
extern Unk47ea60Table *g_unk00965a14;
// GLOBAL: LEGOBATMAN 0x009363bc
extern i16 g_unk009363bc;
// GLOBAL: LEGOBATMAN 0x009363c0
extern i16 g_unk009363c0;
// GLOBAL: LEGOBATMAN 0x0093dd60
extern f32 g_unk0093dd60;
// GLOBAL: LEGOBATMAN 0x00966b58
extern u8 g_unk00966b58;
// GLOBAL: LEGOBATMAN 0x00966b5c
extern u8 g_unk00966b5c;
// GLOBAL: LEGOBATMAN 0x00ad1a08
extern u8 g_unk00ad1a08;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **g_unk00a957f8;

// GLOBAL: LEGOBATMAN 0x00aca450
extern u32 g_unk00aca450;

// FUNCTION: LEGOBATMAN 0x0047e7a0
void FUN_0047e7a0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  f32 previous = stage->timer;
  if (stage->state >= 0) {
    stage->timer = elapsed + stage->timer;
  }
  switch (stage->state) {
  case -1:
    return;
  case 0:
    g_unk009c6210 = 0;
    g_unk009c61f8 = packet->fa8;
    stage->duration = 0.15f;
    stage->state = 1;
    break;
  case 1:
    if (stage->timer >= stage->duration) {
      g_unk009c6210++;
      stage->timer = 0.0f;
    }
    if (g_unk009c6210 < 10) {
      break;
    }
    stage->timer = 0.0f;
    stage->duration = 3.0f;
    stage->state = 2;
    g_unk009c6210 = 0;
    do {
      if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 &&
          (g_unk00aca450 & (1 << g_unk009c6210)) != 0) {
        stage->timer = 0.0f;
        PlaySfx("LegoClicks", 0);
        g_unk009c6214 = 0;
        break;
      }
      g_unk009c6210++;
    } while (g_unk009c6210 < 10);
    if (g_unk009c6210 == 10) {
      stage->duration = 1.0f;
      stage->state = 3;
      stage->timer = 0.0f;
    }
    break;
  case 2:
    if (previous < 2.5f && stage->timer >= 2.5f) {
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    } else if (stage->timer > stage->duration) {
      g_unk009c61f8 |= 1 << g_unk009c6210;
      for (g_unk009c6210++; g_unk009c6210 < 10; g_unk009c6210++) {
        if ((g_unk009c61f8 & (1 << g_unk009c6210)) == 0 &&
            (g_unk00aca450 & (1 << g_unk009c6210)) != 0) {
          stage->timer = 0.0f;
          PlaySfx("LegoClicks", 0);
          g_unk009c6214 = 0;
          break;
        }
      }
    }
    if (g_unk009c6210 == 10) {
      stage->duration = 1.0f;
      stage->state = 3;
      stage->timer = 0.0f;
    }
    break;
  case 3:
    if (stage->timer > stage->duration) {
      NextStatusStage((i32)packet);
    }
    break;
  }
}

// GLOBAL: LEGOBATMAN 0x00ad1260
extern i16 g_unk00ad1260[];
i32 FUN_006409e0(i32 id);

// FUNCTION: LEGOBATMAN 0x0047f700
void FUN_0047f700(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
  if (stage->state <= 0) {
    stage->state = 1;
  }
  while (g_unk00ad1260[stage->state - 1] != -1) {
    FUN_006409e0(g_unk00ad1260[stage->state - 1]);
    stage->state++;
  }
  NextStatusStage((i32)packet);
}

// STUB: LEGOBATMAN 0x0047ea60
void FUN_0047ea60(STATUS_STAGE_s *stage, i32 unused, i32 draw) {
  i32 i;
  i32 off;
  i32 id;
  u32 mask;
  f32 x;
  f32 y;
  f32 q;
  f32 r;
  f32 s;
  f32 t;
  f64 a;
  f32 sc;
  IconDrawName *name;

  if (!draw)
    return;
  switch (stage->state) {
  case -1:
  case 0:
    return;
  case 1:
    if (g_unk009c6210 < 0)
      return;
    off = 0;
    for (i = 0; i <= g_unk009c6210; i++) {
      mask = (1 << i) & g_unk009c61f8;
      if (mask) {
        if (g_unk00965a14->items[off + 0x18] == 0x62)
          id = g_unk009363bc;
        else
          id = g_unk009363c0;
      } else {
        id = -1;
      }
      if (i == g_unk009c6210) {
        r = stage->timer / stage->duration;
        q = (1.0 - ((f64)NuSinApprox(0x4000 - FUN_0073c990((f64)r * -32768.0)) +
                    1.0) *
                       0.5) *
            g_unk0093dd60;
        a = (f64)i / 10.0;
        x = NuSinApprox(FUN_0073c990(a * 65536.0)) * q;
        y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * q;
        sc = (f32)((f64)r * (f64)0.2f);
      } else {
        a = (f64)i / 10.0;
        x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
        y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
        r = 1.0f;
        sc = 0.2f;
      }
      name = mask ? (IconDrawName *)(g_unk00965a14->items + off) : 0;
      FUN_0061f8f0(id, name, x, y, 0.0f, sc, 0x86, r, r, 1, 0);
      off += 0x50;
    }
    return;
  case 2:
    off = 0;
    for (i = 0; off < 0x320; i++, off += 0x50) {
      mask = (1 << i) & g_unk009c61f8;
      if (mask) {
        if (g_unk00965a14->items[off + 0x18] == 0x62)
          id = g_unk009363bc;
        else
          id = g_unk009363c0;
      } else {
        id = -1;
      }
      a = (f64)i / 10.0;
      x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
      y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
      if (i != g_unk009c6210 || stage->timer < 2.5f) {
        name = mask ? (IconDrawName *)(g_unk00965a14->items + off) : 0;
        FUN_0061f8f0(id, name, x, y, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      }
    }
    off = g_unk009c6210 * 0x50;
    name = (IconDrawName *)(g_unk00965a14->items + off);
    id = g_unk009363bc;
    if (g_unk00965a14->items[off + 0x18] != 0x62)
      id = g_unk009363c0;
    if (1.0f > stage->timer) {
      t = stage->timer;
      s = (f32)(NuSinApprox(FUN_0073c990(t * 16384.0 + 32768.0) + 0x4000) +
                1.0);
      FUN_0061f8f0(id, name, 0.0f, 0.0f, 0.0f, (f32)(t * (f64)0.2f), 0x86, s, s,
                   1, 0);
      SmartTextEx(
          g_unk00a957f8[(*(Unk47ea60Name **)(g_unk00965a14->items +
                                             g_unk009c6210 * 0x50 + 0x10))
                            ->text],
          0.0f, -0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c,
          g_unk00ad1a08, 1.7f, 1, 0, 0, (u16)(s * 128.0));
      return;
    }
    if (2.0f > stage->timer) {
      FUN_0061f8f0(id, name, 0.0f, 0.0f, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      SmartTextEx(
          g_unk00a957f8[(*(Unk47ea60Name **)(g_unk00965a14->items +
                                             g_unk009c6210 * 0x50 + 0x10))
                            ->text],
          0.0f, -0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c,
          g_unk00ad1a08, 1.7f, 1, 0, 0, 0x80);
      return;
    }
    if (2.5f > stage->timer) {
      f32 u = stage->timer - 2.0;
      f32 w = 2.0 * u;
      f32 px =
          (NuSinApprox(FUN_0073c990(w * 16384.0 + 32768.0) + 0x4000) + 1.0) *
          g_unk0093dd60;
      a = (f64)g_unk009c6210 / 10.0;
      y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * px;
      x = NuSinApprox(FUN_0073c990(a * 65536.0)) * px;
      FUN_0061f8f0(id, name, x, y, 0.0f, 0.2f, 0x86, 1.0f, 1.0f, 1, 0);
      u = (f32)(u / 0.375);
      if (u > 0.0f) {
        if (!(u <= 1.0f))
          u = 1.0f;
      } else {
        u = 0.0f;
      }
      s = (f32)(NuSinApprox(FUN_0073c990((1.0f - u) * 16384.0 + 32768.0) +
                            0x4000) +
                1.0);
      SmartTextEx(
          g_unk00a957f8[(*(Unk47ea60Name **)(g_unk00965a14->items +
                                             g_unk009c6210 * 0x50 + 0x10))
                            ->text],
          0.0f, -0.25f, 1.0f, 0.5f, 0.5f, 0.5f, 0, g_unk00966b58, g_unk00966b5c,
          g_unk00ad1a08, 1.7f, 1, 0, 0, (u16)(s * 128.0));
      if (!g_unk009c6218) {
        PlaySfx("Char_Icon_Slide", 0);
        g_unk009c6218 = 1;
      }
      return;
    }
    a = (f64)g_unk009c6210 / 10.0;
    x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
    y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
    r = stage->timer - 2.5;
    r = r + r;
    r = 1.0 - NuSinApprox(FUN_0073c990(r * 16384.0 + 49152.0) + 0x4000);
    r = r * (f64)0.1f + (f64)0.2f;
    if (!g_unk009c6214) {
      PlaySfx("Char_Icon_App", 0);
      g_unk009c6214 = 1;
    }
    name = (IconDrawName *)(g_unk00965a14->items + g_unk009c6210 * 0x50);
    FUN_0061f8f0(id, name, x, y, 0.0f, r, 0x86, 1.0f, 1.0f, 1, 0);
    return;
  case 3:
    off = 0;
    for (i = 0; off < 0x320; i++, off += 0x50) {
      mask = (1 << i) & g_unk009c61f8;
      if (mask) {
        if (g_unk00965a14->items[off + 0x18] == 0x62)
          id = g_unk009363bc;
        else
          id = g_unk009363c0;
      } else {
        id = -1;
      }
      r = 1.0f - stage->timer / stage->duration;
      a = (f64)i / 10.0;
      x = NuSinApprox(FUN_0073c990(a * 65536.0)) * g_unk0093dd60;
      y = NuSinApprox(0x4000 - FUN_0073c990(a * -65536.0)) * g_unk0093dd60;
      name = mask ? (IconDrawName *)(g_unk00965a14->items + off) : 0;
      FUN_0061f8f0(id, name, x, y, 0.0f, 0.2f, 0x86, r, r, 1, 0);
    }
    return;
  }
}

// GLOBAL: LEGOBATMAN 0x009c61fc
static u16 g_unk009c61fc;
// GLOBAL: LEGOBATMAN 0x009cca78
extern f32 g_unk009cca78;

// FUNCTION: LEGOBATMAN 0x0047ff80
void FUN_0047ff80(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
  if (stage->type == 0x1a && packet->challenge_state == 2) {
    *packet->score = packet->reward_score;
  }
  if (stage->type == 0x17 && packet->mission_state == 2) {
    *packet->score = packet->reward_score;
  }
  NextStatusStage((i32)packet);
}

// FUNCTION: LEGOBATMAN 0x0047ffe0
void FUN_0047ffe0(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    g_unk009c61fc = 0;
    stage->duration = 4.5f;
    break;
  case 1: {
    SetDrawGoldBrick(packet, 1);
    f32 previous = stage->timer;
    stage->timer += elapsed;
    if (stage->timer < 0.5f) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else if (stage->timer < 1.0f) {
      g_unk009c61fc = 0;
    } else if (stage->timer < 1.5f) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else if (stage->timer > stage->duration - 0.5) {
      g_unk009c61fc += (i16)((f64)elapsed * 65536.0 * 4.0);
    } else {
      g_unk009c61fc = 0;
    }
    if (stage->timer >= stage->duration) {
      if (packet->stage->type == 0x1a && packet->challenge_state == 2) {
        *packet->score = packet->reward_score;
      }
      if (packet->stage->type == 0x17 && packet->mission_state == 2) {
        *packet->score = packet->reward_score;
      }
      NextStatusStage((i32)packet);
      return;
    }
    if (previous < 0.5f && stage->timer >= 0.5f) {
      if (packet->stage->type == 0x17 && packet->mission_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      return;
    }
    if (previous < 1.5f && stage->timer >= 1.5f) {
      if (packet->stage->type == 0x17 && packet->mission_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else if (packet->stage->type == 0x1a && packet->challenge_state == 3) {
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      } else {
        GameAudio_PlaySfx(0x3e, 0, 0, 0);
      }
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
      return;
    }
    if ((packet->stage->type == 0x1a && packet->challenge_state == 2) ||
        (stage->type == 0x17 && packet->mission_state == 2)) {
      f32 reward_end = stage->duration - 0.75;
      if (previous < reward_end && stage->timer >= reward_end) {
        g_unk009cca78 = 1.5f;
        NewStatusRumbleBuzz(-1, 0.0f, 0.1f, 0);
        PlaySfx("Shop_BuyCheat", 0);
      } else if (stage->timer >= 0.75f && stage->timer < reward_end) {
        PlaySfx("PickupCoin", 0);
      }
    }
    break;
  }
  }
}

// FUNCTION: LEGOBATMAN 0x00481060
void Unk_00481060(void) {}

// FUNCTION: LEGOBATMAN 0x00481070
void BonusTime_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 dt) {
  f32 prev;
  f32 now;
  switch (stage->state) {
  case 0:
    stage->state = 1;
    stage->timer = 0.0f;
    stage->duration = 4.0f;
    break;
  case 1:
    SetDrawGoldBrick(packet, packet->bc6);
    prev = stage->timer;
    now = stage->timer + dt;
    stage->timer = now;
    if (stage->duration <= now) {
      NextStatusStage(packet);
      return;
    }
    if (prev < 0.5f && now >= 0.5f) {
      if (packet->f6c != 0.0f)
        PlaySfx("StatusAward", 0);
      else
        GameAudio_PlaySfx(0x45, 0, 0, 0);
      NewStatusRumbleBuzz(-1, 0.6f, 0.0f, 0);
    }
    break;
  }
}

struct GIZFLOW_s;
struct FLOWBOX_s;
struct GIZAIMESSAGESYS_s;

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, const char *name,
                                  GIZAIMESSAGE_s *def);

struct Unk0064cdd0Entry;
void FUN_006506c0(Unk0064cdd0Entry *entry, u32 *src);
extern char dat_0093d7b0[];
extern char dat_009c621c[];
extern f32 flt_00851120;

struct Unk4818e0Player {
  char pad0[0xb2];
  char b2;
  char b3;
  char pad4[0x8];
  u32 flags;
  char pad_c0[8];
  char c8;
};
struct Unk4818e0State {
  char pad0[0x20];
  i32 state;
  f32 t;
  f32 limit;
};
extern f32 flt_0085898c;
i32 MenuAutosaveBusyCheck(void);
i32 TriggerAutoSave(void);
void FUN_004f9aa0(void);
extern "C" void NewMenuBatte(i32 a, i32 b, i32 c);

// FUNCTION: LEGOBATMAN 0x004812f0
void Unk_004812f0(void) {}

// FUNCTION: LEGOBATMAN 0x004818e0
void FUN_004818e0(Unk4818e0State *s, Unk4818e0Player *p, f32 dt) {
  f32 x;
  switch (s->state) {
  case 0:
    s->state = 1;
    s->t = 0.0f;
    s->limit = flt_0085898c;
    return;
  case 1:
    x = dt + s->t;
    s->t = x;
    if (s->limit < x) {
      if (MenuAutosaveBusyCheck() == 0) {
        s->state = 2;
        FUN_004f9aa0();
        if (TriggerAutoSave() == 0) {
          s->state = 3;
          NewMenuBatte(1000, -1, -1);
        }
      }
    }
    return;
  case 2:
  case 3:
    if (MenuAutosaveBusyCheck() == 0) {
      s->state = 4;
      s->t = 0.0f;
      s->limit = 1.0f;
    }
    return;
  case 4:
    x = dt + s->t;
    s->t = x;
    if (s->limit <= x) {
      u32 f = p->flags;
      if (!(f & 0x400) && p->c8 == 0 && !(f & 0x40) && p->b3 == 0 &&
          p->b2 == 0) {
        p->flags = f | 0x1000;
      }
      NextStatusStage((i32)p);
    }
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x00481af0
void FUN_00481af0(void) {
  u32 buf[12];
  memset(buf, 0, sizeof(buf));
  *(f32 *)&buf[8] = flt_00851120;
  buf[0] = (u32)dat_009c621c;
  buf[1] = 0x4014e7;
  buf[3] = 0x4012da;
  buf[2] = 0x40191a;
  buf[5] = 0x401a41;
  buf[6] = 0x64f380;
  buf[7] = 0x64f480;
  buf[4] = 0x40287e;
  FUN_006506c0((Unk0064cdd0Entry *)dat_0093d7b0, buf);
}

// FUNCTION: LEGOBATMAN 0x00482ed0
void GizAction_SetAIMessage(GIZFLOW_s *flow, FLOWBOX_s *box, char **params,
                            int count) {
  f32 value = 0.0f;
  i32 mode = 0;
  char *name = 0;
  for (i32 index = 0; index < count; index++) {
    char *argument = NuStrIStr(params[index], "Name");
    if (argument != 0)
      name = argument + NuStrLen("Name") + 1;
    else if ((argument = NuStrIStr(params[index], "Val")) != 0) {
      argument += NuStrLen("Val") + 1;
      value = NuAToF(argument);
    } else if ((argument = NuStrIStr(params[index], "increment=")) != 0) {
      argument += NuStrLen("increment=");
      value = NuAToF(argument);
      mode = 1;
    } else if ((argument = NuStrIStr(params[index], "decrement=")) != 0) {
      argument += NuStrLen("decrement=");
      value = NuAToF(argument);
      mode = -1;
    }
  }
  GIZAIMESSAGE_s *message = CheckGizAIMessage(gizaimessagesys, name, 0);
  switch (mode) {
  case 0:
    message->value = value;
    break;
  case 1:
    message->value = message->value + value;
    break;
  case -1:
    message->value = message->value - value;
    break;
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_status_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
