// batman/, file unknown: power-up pickups (0x0048d650).

#include "../gameapi/area_unk.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gamemsg_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "adaptivedifficulty_unk.h"
#include "batman_types.h"
#include "worldinfo_unk.h"
#include <string.h>

struct Unk0093e348 {
  char *name;
  char *model_name;
  char *appear_sfx;
  u8 code;
  u8 random_model_count;
  u8 flags;
  u8 disabled;
  i16 first_model_id;
  u16 score;
  f32 radius;
  f32 f18;
  f32 f1c;
  f32 f20;
  void *f24;
  void *collect;
  i16 f2c;
  i16 f2e;
  i16 f30;
  i16 pad32;
  f32 height;
  u32 f38;
};
struct Unk0093e5a4 {
  Unk0093e348 *types;
  u8 *tab;
  u16 count;
  u8 pada;
  i8 type_b;
  i8 type_c;
  i8 type_d;
  i8 type_e;
};
struct PupPickupView {
  char pad0[8];
  char position[14];
  unsigned char model_variant;
};
static void FUN_0048bd00(void *world, char *pickup, i32 type, char *object,
                         i32 flags);
static void FUN_0048bf10(void *unused, char *obj);
static void FUN_0048bf40(void *unused, char *obj);
static void FUN_0048e440(void *world, PupPickupView *pickup, int type,
                         void *object, int flags);
static void FUN_0048e4a0(void *world, PupPickupView *pickup, int type,
                         void *object, int flags);
void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object,
                     int flags);
static void Pup_CollectHeart(void *world, PupPickupView *pickup, int type,
                             void *object, int flags);
static void Pup_CollectPowerUp(void *world, char *pickup, i32 type,
                               char *object, i32 flags);
static void Pup_UpdatePowerUp(char *world, char *pickup);

// GLOBAL: LEGOBATMAN 0x0093e344
f32 g_unk0093e344 = 5.0f;
// GLOBAL: LEGOBATMAN 0x0093e348
Unk0093e348 g_unk0093e348[10] = {
    {"Silver Coin",
     0,
     0,
     's',
     4,
     0x40,
     0,
     150,
     10,
     0.045f,
     0.045f,
     1e+01f,
     0.0f,
     0,
     (void *)Pup_CollectCoin,
     -1,
     -1,
     -1,
     0,
     0.0f},
    {"Gold Coin", 0,      0,    'g', 4,
     0x40,        0,      158,  100, 0.045f,
     0.045f,      1e+01f, 0.0f, 0,   (void *)Pup_CollectCoin,
     -1,          -1,     -1,   0,   0.0f},
    {"Blue Coin",
     "PickupCoinB",
     0,
     'b',
     4,
     0x40,
     0,
     166,
     1000,
     0.045f,
     0.045f,
     6.0f,
     0.0f,
     (void *)FUN_0048bf10,
     (void *)Pup_CollectCoin,
     4,
     -1,
     -1,
     0,
     0.0f},
    {"Purple Coin",
     "PickupCoinB",
     0,
     'p',
     4,
     0x40,
     0,
     184,
     10000,
     0.045f,
     0.045f,
     6.0f,
     0.0f,
     (void *)FUN_0048bf40,
     (void *)Pup_CollectCoin,
     4,
     -1,
     -1,
     0,
     0.0f},
    {"Minikit", "MK-Appear", 0,     'm', 0,
     0x45,      0,           173,   0,   0.125f,
     0.15f,     2.0f,        0.05f, 0,   (void *)FUN_0048e440,
     13,        174,         175,   0,   0.0f},
    {"Heart", 0,    0,    'h', 0,
     0x82,    0,    170,  0,   0.1f,
     0.08f,   4.0f, 0.0f, 0,   (void *)Pup_CollectHeart,
     -1,      -1,   -1,   0,   0.0f},
    {"Red Brick", "MK-Appear", 0,    'r', 0,
     0x49,        0,           180,  0,   0.12f,
     0.06f,       2.0f,        0.1f, 0,   (void *)FUN_0048e4a0,
     9,           -1,          -1,   0,   0.0f},
    {"Charkit", "MK-Appear", "MK-Pickup", 'c', 0,
     0x21,      0,           177,         0,   0.125f,
     0.15f,     2.0f,        0.05f,       0,   (void *)FUN_0048bd00,
     13,        -1,          -1,          0,   0.0f},
    {"Torpedo", 0,    0,    't', 0, 0x2, 0,  108, 0, 0.1f,
     0.1f,      5.0f, 0.0f, 0,   0, -1,  -1, -1,  0, 0.0f},
    {"Power Up",
     "MK-Appear",
     0,
     'u',
     0,
     0x1,
     0,
     178,
     0,
     0.125f,
     0.125f,
     2.0f,
     0.05f,
     (void *)Pup_UpdatePowerUp,
     (void *)Pup_CollectPowerUp,
     -1,
     179,
     -1,
     0,
     0.0f}};
// GLOBAL: LEGOBATMAN 0x0093e5a0
u8 CoinTab[4] = {0, 1, 2, 3};
// GLOBAL: LEGOBATMAN 0x0093e5a4
Unk0093e5a4 g_unk0093e5a4 = {g_unk0093e348, CoinTab, 10, 4, 4, 2, 6, 3};
// GLOBAL: LEGOBATMAN 0x0093e5b4
f32 g_unk0093e5b4 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0093e5b8
f32 g_unk0093e5b8 = 3.0f;
// GLOBAL: LEGOBATMAN 0x0093e5bc
f32 g_unk0093e5bc = 5.0f;
// GLOBAL: LEGOBATMAN 0x009c8f2c
u16 g_unk009c8f2c[2] = {0};
// GLOBAL: LEGOBATMAN 0x009c8f30
f32 g_unk009c8f30 = 0.0f;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0048b650
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x0048b6a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0048b760
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0048b780
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;

extern struct nuvec_s g_unk009c59e4;

i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern f32 FRAMETIME;
extern i32 VehicleArea;

// FUNCTION: LEGOBATMAN 0x0048b7b0
void FUN_0048b7b0(char *world, nuvec_s *pos) {
  if (VehicleArea == 0) {
    if (ParticlesPerSecond(10.0f, FRAMETIME) > 0) {
      AddGameDebris((APIDEBRISSYS_s *)(*(void **)(world + 0x138)),
                    g_unk00960a2c[qrand() / (0xffff / g_unk00960a28 + 1)], pos);
    }
  }
}

void ConstantRumble(GameObject_s *obj, f32 a, f32 b);

extern WORLDINFO_s *WORLD;
extern ADDGAMEMSG AddGameMsg_Default;
// The game message callbacks (gameapi/carrying_unk.cpp).
struct Unk00647b60Obj;
struct Unk00647c10Msg;
void FUN_00647c10(Unk00647c10Msg *msg, NUVEC *pos, f32 scale);
struct Unk00647dd0Msg;
// GLOBAL: LEGOBATMAN 0x00943814
extern f32 ICONX;
extern f32 g_unk00851108;
extern const f32 g_unk00851124;
f32 FUN_004dbdd0(i32 index);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *m);

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048b840
static void Pup_UpdatePowerUp(char *world, char *pickup) {
  FUN_0048b7b0(world, (nuvec_s *)(pickup + 8));
  PlaySfx("Grv_GuardWeaponLp", (nuvec_s *)(pickup + 8));
}

// from saga-pc legogame/gizmopickup.cpp (PowerUp_UpdateMsg)
// FUNCTION: LEGOBATMAN 0x0048b870
static void FUN_0048b870(void *message) {
  *(u16 *)((char *)message + 0xe2) =
      (u16)(i32)(*(u16 *)((char *)message + 0xe2) + 16384.0 * FRAMETIME);
  if (*(i8 *)((char *)message + 0x101) == 0 ||
      *(i8 *)((char *)message + 0x101) == 1) {
    *(f32 *)((char *)message + 0x8c) =
        FUN_004dbdd0(*(i8 *)((char *)message + 0x101)) + STATSPOSY;
  }
}

// FUNCTION: LEGOBATMAN 0x0048b910
static void FUN_0048b910(i32 flag) {
  nuvec_s v;
  ADDGAMEMSG msg;
  v.x = flag ? ICONX : -ICONX;
  v.y = FUN_004dbdd0(flag) + STATSPOSY;
  WORLDINFO_s *w = WORLD;
  msg = AddGameMsg_Default;
  v.z = 1.0f;
  *(i16 *)((char *)&msg + 0x26) = 0x23;
  msg.special = (nuhspecial_s *)&w->lev_objs[0x23].special;
  msg.scale = 0.6f;
  msg.target_scale = 0.0f;
  msg.duration = 0.3f;
  msg.position = &v;
  msg.flags = 0x20;
  AddGameMsg(&msg);
}

int FindGameMsgs(int type, int unused, int clear, int player,
                 struct GAMEMESSAGE_s *exclude, struct GAMEMESSAGE_s **out);

// from saga-pc legogame/gizmopickup.cpp (PowerUp_EndMsg)
// FUNCTION: LEGOBATMAN 0x0048b9d0
static void FUN_0048b9d0(void *message) {
  GameAudio_PlaySfx(0x39, 0, 0, 0);
  if (FindGameMsgs(7, 0, 0, *(i8 *)((char *)message + 0x101),
                   (GAMEMESSAGE_s *)message, 0)) {
    FUN_0048b910(*(i8 *)((char *)message + 0x101));
  }
}

extern i32 ONEPLAYERPOWERUPS;
// GLOBAL: LEGOBATMAN 0x009437d4
extern f32 g_unk009437d4;
u16 FUN_005a28f0(GAMECAMERA_s *camera);
i32 RotDiff(u16 current, u16 target);
struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);
void Cheat_StartPowerUp(nuvec_s *position, GameObject_s *object);
static void FUN_0048b9d0(void *);

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048ba20
void FUN_0048ba20(char *object, nuvec_s *position, u16 rotation, i32 flags) {
  nuvec_s target;
  ADDGAMEMSG msg;
  u16 panel_rotation;
  if (object == 0 ||
      (*(i8 *)(object + 0x24c) != 0 && *(i8 *)(object + 0x24c) != 1)) {
    return;
  }
  if (ONEPLAYERPOWERUPS != 0) {
    panel_rotation = (u16)(rotation - RotDiff(0, FUN_005a28f0(0)));
    target.x = *(i8 *)(object + 0x24c) != 0 ? ICONX : -ICONX;
    target.y = FUN_004dbdd0(*(i8 *)(object + 0x24c)) + STATSPOSY;
    target.z = 1.0f;
    if (*(f32 *)(object + 0x1278) > 0.0f) {
      FUN_0048b910(*(i8 *)(object + 0x24c));
    }
    msg = AddGameMsg_Default;
    *(i16 *)((char *)&msg + 0x26) = 0xb2;
    msg.special = (nuhspecial_s *)&WORLD->lev_objs[0xb2].special;
    msg.scale = AreaPickupScale;
    msg.target_scale = g_unk009437d4;
    msg.position = position;
    msg.duration = 1.0f;
    msg.target_position = &target;
    *(void **)((char *)&msg + 0x3c) = (void *)FUN_0048b870;
    *(void **)((char *)&msg + 0x48) = (void *)FUN_0048b9d0;
    *(u8 *)((char *)&msg + 0x4d) = 1;
    msg.flags = 0x2112d;
    *(u8 *)((char *)&msg + 0x4c) = *(u8 *)(object + 0x24c);
    *(u8 *)((char *)&msg + 0x4e) = 7;
    char *queued = (char *)AddGameMsg(&msg);
    if (queued != 0) {
      *(u16 *)(queued + 0xe2) = panel_rotation;
      g_unk009c8f2c[*(i8 *)(object + 0x24c)] = panel_rotation;
    }
  }
  Cheat_StartPowerUp(position, (GameObject_s *)object);
  NewRumble(**(nupad_s ***)(object + 0x112c), 1.0f, 0);
  NewBuzz(**(nupad_s ***)(object + 0x112c), 0.2f, 0);
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048bc20
static void Pup_CollectPowerUp(void *world, char *pickup, i32 type,
                               char *object, i32 flags) {
  FUN_0048ba20(object, (nuvec_s *)(pickup + 8), *(u16 *)(pickup + 0x26), flags);
}

// FUNCTION: LEGOBATMAN 0x0048bc50
void PowerupTimerTick(char *obj) {
  if (*(f32 *)(obj + 0x1278) > 0.0f) {
    f32 t = *(f32 *)(obj + 0x1278) - FRAMETIME;
    *(f32 *)(obj + 0x1278) = t;
    if (t <= 0.0f) {
      GameAudio_PlaySfx(0x75, 0, 0, 0);
      return;
    }
    GameAudio_PlaySfx(0x74, 0, 0, 0);
    ConstantRumble((GameObject_s *)obj,
                   (f32)((qrand() * (f64)(1.0f / 65535.0f)) * 0.5), 0.0f);
  }
}
struct Unk0048d210Obj {
  char pad0[0x100];
  f32 f100;
  char pad104[0x148 - 0x104];
  u32 flags148;
  char pad14c[4];
  char special150[4];
};
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern WORLDINFO_s *WORLD;
struct Unk48be60Tbl {
  char pad0[8];
  i32 *ids;
};
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);

extern f32 g_unk0096681c, g_unk00966820, g_unk00966830, g_unk0096682c;
extern f32 DrawMiniKitTime;
extern i32 g_unk00aca434;
void MiniKit_Tick(Unk00647b60Obj *o);
void MiniKit_End(Unk00647dd0Msg *message);

// from saga-pc legogame/gizmopickup.cpp (_Pup_CollectCharKit)
// FUNCTION: LEGOBATMAN 0x0048bd00
static void FUN_0048bd00(void *world, char *pickup, i32 type, char *object,
                         i32 flags) {
  NewBuzz(**(nupad_s ***)(object + 0x112c), 0.2f, 0);
  AddGameDebris(WORLD->debris_sys, 0xc, (nuvec_s *)(pickup + 8));
  if (WORLD->lev_objs[0xb1].active != 0) {
    nuvec_s target;
    ADDGAMEMSG msg;
    char *queued;
    target.x = g_unk0096681c;
    target.y = g_unk00966820 + g_unk00966830;
    target.z = 1.0f;
    msg = AddGameMsg_Default;
    msg.position = (nuvec_s *)(pickup + 8);
    msg.target_position = &target;
    msg.scale = AreaPickupScale;
    msg.target_scale = g_unk0096682c;
    msg.flags = 0x2112d;
    msg.duration = 1.0f;
    msg.icon = 0xb1;
    msg.special = (nuhspecial_s *)&WORLD->lev_objs[0xb1].special;
    msg.tick_fn = (void (*)(GAMEMESSAGE_s *))MiniKit_Tick;
    msg.end_fn = (void (*)(GAMEMESSAGE_s *))MiniKit_End;
    msg.allow_temp = 1;
    queued = (char *)AddGameMsg(&msg);
    if (queued != 0) {
      *(u8 *)(queued + 0x102) = 6;
    }
    DrawMiniKitTime = 2.0f;
    if (g_unk00aca434 < 10) {
      ++g_unk00aca434;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0048be60
static void FUN_0048be60(i32 index, nuvec_s *position) {
  i32 effect = ((Unk48be60Tbl *)WORLD->debris_sys)->ids[index * 5];
  i32 count;
  if (effect == -1) {
    return;
  }
  count = ParticlesPerSecond(WORLD->area != NULL &&
                                     (WORLD->area->flags & 0x104) == 4
                                 ? g_unk0093e344 * 0.5
                                 : g_unk0093e344,
                             FRAMETIME);
  if (count > 0) {
    AddVariableShotDebrisEffect(effect, position, count, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0048bf10
static void FUN_0048bf10(void *unused, char *obj) {
  u16 f = *(u16 *)(obj + 0x18);
  if ((f & 0x10) && (f & 0x20)) {
    FUN_0048be60(0x16, (nuvec_s *)(obj + 8));
  }
}

// FUNCTION: LEGOBATMAN 0x0048bf40
static void FUN_0048bf40(void *unused, char *obj) {
  u16 f = *(u16 *)(obj + 0x18);
  if ((f & 0x10) && (f & 0x20)) {
    FUN_0048be60(0x17, (nuvec_s *)(obj + 8));
  }
}

// GLOBAL: LEGOBATMAN 0x0094381c
extern f32 REDBRICKPOSX;
// GLOBAL: LEGOBATMAN 0x00943820
extern f32 REDBRICKPOSY;
// GLOBAL: LEGOBATMAN 0x00943818
extern f32 PANEL_REDBRICKSCALE;
// GLOBAL: LEGOBATMAN 0x009cca80
extern f32 DrawRedBrickTime;
extern i32 g_unk00aca420;
struct GAMESAVE_s;
// GLOBAL: LEGOBATMAN 0x009c59cc
extern GAMESAVE_s *Game_;
extern f32 RedBrickScale;
struct GAMECAMERA_s;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);

struct Unk48bf70Msg {
  char pad0[0xdc];
  u32 score;
  char pade0[0xe6 - 0xe0];
  u16 icon;
  char pade8[0x101 - 0xe8];
  i8 player_index;
};
struct Unk48bf70Packet {
  u32 coins;
  f32 scale;
  i16 last_coin;
};
struct Unk48bf70Obj {
  char pad0[0xb88];
  Unk48bf70Packet *packet;
};
struct MENU;
struct menu_s;
menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
void IncreaseScore(u32 *total, unsigned __int64 amount, i32 apply_multiplier);
void SetBonusWinner(i32 player);
void ResetGameMessages(void);
void FUN_00648850(i32 player_index, u32 *score, u32 previous_score);
void PlayRepeatSfx(char *name, i32 sfx_id, f32 initial_delay, char play_count,
                   f32 interval, nuvec_s *position);
void PlaySfx(char *name, nuvec_s *position);
i32 CoinsGoToMainTotal(void);
// GLOBAL: LEGOBATMAN 0x00aca430
extern i32 g_unk00aca430;
// GLOBAL: LEGOBATMAN 0x00965318
extern i32 g_unk00965318[];
// GLOBAL: LEGOBATMAN 0x009cca78
extern f32 CoinTotalScale;
// GLOBAL: LEGOBATMAN 0x00ab0898
extern i32 SuperStory;
// GLOBAL: LEGOBATMAN 0x00ab0858
extern i32 SuperStoryScore;
// GLOBAL: LEGOBATMAN 0x00ab0870
extern i32 g_unk00ab0870;
// GLOBAL: LEGOBATMAN 0x00ab0880
extern u32 g_unkab0880;
// GLOBAL: LEGOBATMAN 0x00ab088c
extern i32 BonusWinFlag;
// GLOBAL: LEGOBATMAN 0x00960314
extern i32 BonusWinner;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00ab0854
extern i32 g_unk00ab0854;
// GLOBAL: LEGOBATMAN 0x00ab0874
extern f32 BuildUpScale;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x00a96008
extern f32 DoubleScoreTime;

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048bf70
void EndScoreMessage(Unk48bf70Msg *message) {
  g_unk00aca430++;
  if (CoinsGoToMainTotal()) {
    if (message->icon != 0xffff) {
      i32 icon = (i16)message->icon;
      if ((u32)(icon - 0x96) <= 3) {
        icon -= 4;
      } else if ((u32)(icon - 0x9e) <= 3) {
        icon -= 4;
      } else if ((u32)(icon - 0xa6) <= 3) {
        icon -= 4;
      } else if ((u32)(icon - 0xb8) <= 3) {
        icon += 4;
      }
      g_unk00965318[message->player_index] = icon;
    }
    CoinTotalScale = 1.5f;
    if (SuperStory != 0) {
      IncreaseScore((u32 *)&SuperStoryScore, message->score, 0);
    } else {
      WORLDINFO_s *world = WorldInfo_CurrentlyActive();
      if (world->area != NULL && (world->area->flags & 0x100)) {
        if ((u32)g_unk00ab0870 < g_unkab0880) {
          IncreaseScore((u32 *)&g_unk00ab0870, message->score, 0);
          if ((u32)g_unk00ab0870 >= g_unkab0880) {
            g_unk00ab0870 = g_unkab0880;
            SetBonusWinner(message->player_index);
            BonusWinFlag = 0;
            NewMenuBatte(0x16, -1, -1);
            GameAudio_PlaySfx(0x39, 0, 0, 0);
            ResetGameMessages();
          }
        }
      } else {
        IncreaseScore((u32 *)((u8 *)Game_ + 0x7bd0), message->score, 1);
      }
    }
  } else if (message->player_index == 0 || message->player_index == 1) {
    Unk48bf70Obj *player = (Unk48bf70Obj *)Player[message->player_index];
    if (player != NULL && player->packet != NULL) {
      u32 old_coins = player->packet->coins;
      if ((i16)message->icon != -1) {
        player->packet->last_coin = (i16)message->icon;
      }
      if (BonusWinner == -1) {
        IncreaseScore(&player->packet->coins, message->score, 1);
        player->packet->scale = 1.5f;
      }
      if (g_unk00ab0854 == 0) {
        BuildUpScale = 1.5f;
      }
      if (Arcade != 0) {
        FUN_00648850(message->player_index, &player->packet->coins, old_coins);
      } else if (BonusArea != 0 && BonusWinner == -1 &&
                 player->packet->coins >= 1000000u) {
        player->packet->coins = 1000000;
        SetBonusWinner(message->player_index);
        BonusWinFlag = 0;
        NewMenuBatte(0x15, -1, -1);
        GameAudio_PlaySfx(0x39, 0, 0, 0);
        ResetGameMessages();
      }
    }
  }
  if (DoubleScoreTime > 0.0f) {
    PlayRepeatSfx("Counter", -1, 0.0f, 2, 0.1f, NULL);
  } else {
    PlaySfx("Counter", NULL);
  }
}
struct CoinPlayerView {
  char pad0[0x1fc];
  u8 flags_1fc;
};
struct CoinMultPacket {
  char pad0[0xa];
  u8 multiplier;
};
struct CoinObjView {
  char pad0[0x24c];
  i8 player_index;
  char pad24d[0xb88 - 0x24d];
  CoinMultPacket *packet;
};

extern f32 DoubleScoreTime;
extern f32 g_unk00acd9c4[2];
// GLOBAL: LEGOBATMAN 0x009437fc
extern f32 g_unk009437fc;

// GLOBAL: LEGOBATMAN 0x009437f0
extern f32 PANEL_COINX;
// GLOBAL: LEGOBATMAN 0x009437f4
extern f32 PANEL_COINY;
// GLOBAL: LEGOBATMAN 0x00943800
extern f32 PANEL_COINSCALE_END;
extern f32 g_unk009652c8;
extern f32 g_unk0096530c;
// GLOBAL: LEGOBATMAN 0x009cca7c
extern f32 DrawCoinTotalTime;
// GLOBAL: LEGOBATMAN 0x00ab0848
extern f32 DrawBuildUpTime;

extern i32 g_unk009cca68;
extern i32 g_unk009c5a04, g_unk009c5a00, g_unk00960b0c;
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
void NewBuzz(nupad_s *pad, f32 duration, i32 mode);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
i32 Cheat_IsOn(CHEAT_s *cheat);
void PlaySfx(char *name, nuvec_s *position);
i32 CoinsGoToMainTotal(void);
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time);
void GameMsg_DrawAdjustNewPos_CoinToTotal(struct Unk00636060Msg *msg);

// FUNCTION: LEGOBATMAN 0x0048c2e0
void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position,
                             i32 type_index, i32 model_variant,
                             GameObject_s *object, i32 ignored) {
  i32 player_index;
  i32 player0_active;
  i32 player1_active;
  i32 main_total;
  i32 model_id;
  i32 multiplier;
  nuvec_s target;
  f32 target_scale;
  ADDGAMEMSG message;
  if (object != 0) {
    player_index = ((CoinObjView *)object)->player_index;
  } else {
    player0_active = ((CoinPlayerView **)Player)[0] != 0 &&
                     (((CoinPlayerView **)Player)[0]->flags_1fc & 0x80) != 0;
    player1_active = ((CoinPlayerView **)Player)[1] != 0 &&
                     (((CoinPlayerView **)Player)[1]->flags_1fc & 0x80) != 0;
    if (player0_active && player1_active) {
      player_index = qrand() / 32768;
    } else if (player0_active) {
      player_index = 0;
    } else if (player1_active) {
      player_index = 1;
    } else {
      return;
    }
  }
  if (player_index != 0 && player_index != 1) {
    return;
  }
  switch (type_index) {
  case 2:
  case 3:
    if (object != 0) {
      if (world->area != 0 && (world->area->flags & 0x104) == 4) {
        NewBuzzFrames((nupad_s *)(**(void ***)((char *)object + 0x112c)), 1, 0);
      } else {
        NewBuzz((nupad_s *)(**(void ***)((char *)object + 0x112c)), 0.1f, 0);
      }
    }
    break;
  }
  if (DoubleScoreTime > 0.0f || type_index == 2 || type_index == 3) {
    PlaySfx("PickupCoinB", position);
  } else {
    PlaySfx("PickupCoin", position);
  }
  if (CoinsGoToMainTotal()) {
    target.x = g_unk00acd9c4[player_index];
    main_total = 1;
    target.y = STATSPOSY;
    DrawCoinTotalTime = (f32)(g_unk009652c8 + 1.0);
    target_scale = g_unk0096530c;
  } else {
    target.x = player_index == 1 ? PANEL_COINX : -PANEL_COINX;
    main_total = 0;
    target.y = PANEL_COINY + STATSPOSY;
    DrawBuildUpTime = (f32)(g_unk009652c8 + 1.0);
    target_scale = PANEL_COINSCALE_END;
  }
  target.z = 1.0f;
  model_id = g_unk0093e348[type_index].first_model_id + model_variant;
  if (model_id == -1 || world->lev_objs[model_id].active == 0) {
    return;
  }
  multiplier = 0;
  message = AddGameMsg_Default;
  message.icon = (i16)model_id;
  message.special = &world->lev_objs[message.icon].special;
  message.player = (i8)player_index;
  message.score = g_unk0093e348[type_index].score;
  if (object != 0 && ((CoinObjView *)object)->packet != 0) {
    i32 req = 0;
    if (g_unk009cca68 & (1 << player_index)) {
      req = ((CoinObjView *)object)->packet->multiplier > 5
                ? ((CoinObjView *)object)->packet->multiplier
                : 5;
    } else if (g_unk00960b0c != -1 &&
               Cheat_IsOn(&g_unk00936f10[g_unk00960b0c])) {
      req = ((CoinObjView *)object)->packet->multiplier > 3
                ? ((CoinObjView *)object)->packet->multiplier
                : 3;
    } else if (((CoinObjView *)object)->packet->multiplier > 1) {
      req = ((CoinObjView *)object)->packet->multiplier;
    }
    if (req > 0) {
      if (g_unk009c5a04 == 0 && g_unk009c5a00 == 0) {
        multiplier = ((CoinObjView *)object)->packet->multiplier;
        message.score *= ((CoinObjView *)object)->packet->multiplier;
        ScoreMultiplier_IncrementMultiplier(object, 1, req, 0.5f);
      } else {
        message.score = message.score + message.score;
      }
    }
    if (*(f32 *)((char *)object + 0x1278) > 0.0f) {
      message.score = message.score + message.score;
    }
  }
  if (main_total) {
    message.update_fn =
        (void (*)(GAMEMESSAGE_s *))GameMsg_DrawAdjustNewPos_CoinToTotal;
  }
  message.scale = g_unk009437fc * AreaPickupScale;
  message.position = position;
  message.target_position = &target;
  message.target_scale = target_scale;
  message.flags = 0x2012d;
  message.duration = g_unk009652c8;
  message.end_fn = (void (*)(GAMEMESSAGE_s *))EndScoreMessage;
  AddGameMsg(&message);
  if (multiplier > 0) {
    char text[8];
    nuvec_s tp;
    NuSPrintf(text, "x%i", multiplier);
    message = AddGameMsg_Default;
    message.scale = 1.5f;
    tp.x = ((nuvec_s *)position)->x;
    tp.y = (f32)(((nuvec_s *)position)->y + 0.1f);
    tp.z = ((nuvec_s *)position)->z;
    message.duration = 0.25f;
    message.text = text;
    message.position = position;
    message.target_position = &tp;
    message.flags = 0x8057;
    if (type_index == 3) {
      message.red = 0xff;
      message.green = 0x5f;
      message.blue = 0xff;
    } else if (type_index == 2) {
      message.red = 0x5f;
      message.green = 0x7f;
      message.blue = 0xff;
    } else if (type_index == 1) {
      message.red = 0xff;
      message.green = 0xdf;
      message.blue = 0;
    } else {
      message.red = 0xdf;
      message.green = 0xdf;
      message.blue = 0xdf;
    }
    AddGameMsg(&message);
  }
}

// from saga-pc legogame/gizmopickup.cpp (EndRedBrickMessage)
// FUNCTION: LEGOBATMAN 0x0048c8e0
static void FUN_0048c8e0(void *message) {
  if (g_unk00aca420 != 0) {
    g_unk00aca420 = 2;
  }
  RedBrickScale = 2.0f;
  GameAudio_PlaySfx(0x39, 0, 0, 0);
  NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
  GameCam_Judder((GAMECAMERA_s *)GameCam, -0.2f, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x0048c970
static void FUN_0048c970(nuvec_s *pos) {
  AddGameDebris((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)),
                (VehicleArea != 0) + 9, pos);
  GameAudio_PlaySfx(0x38, pos, 3, 0);
  i32 i = *(i32 *)((char *)WORLD + 0x124);
  if (i == -1 || !(((u8 *)Game_)[i * 12 + 0x77df] & 1)) {
    nuvec_s v;
    ADDGAMEMSG msg;
    v.x = REDBRICKPOSX;
    v.y = REDBRICKPOSY;
    v.z = 1.0f;
    msg = AddGameMsg_Default;
    *(i16 *)((char *)&msg + 0x26) = 0xb4;
    *(void **)((char *)&msg + 0x28) = &WORLD->lev_objs[0xb4].special;
    msg.scale = AreaPickupScale;
    msg.target_scale = PANEL_REDBRICKSCALE;
    *(f32 *)((char *)&msg + 0x1c) = 1.0f;
    msg.position = pos;
    msg.target_position = &v;
    *(u32 *)((char *)&msg + 0x3c) = (u32)MiniKit_Tick;
    *(void **)((char *)&msg + 0x48) = (void *)FUN_0048c8e0;
    *(u8 *)((char *)&msg + 0x4d) = 1;
    *(u32 *)((char *)&msg + 0x18) = 0x2112d;
    AddGameMsg(&msg);
    DrawRedBrickTime = 2.0f;
    if (*(i32 *)((char *)WORLD + 0x124) != -1)
      g_unk00aca420 = 1;
  }
}

struct Unk48cae0Piece {
  char name[8];
  i16 level;
  i16 pad;
};
extern TIMER g_unk00a95ff0;
struct SC_MINI;
extern SC_MINI g_unk00ad10e0[];
extern i32 g_unk00aca428, g_unk00aca424, GAMEDEMO;
f32 NuFmod(f32 a, f32 b);
void Hint_SetHintFromId(i32 id, i32 force, i32 allow_completed);
i32 RotDiff(u16 current, u16 target);
extern const f64 g_unk00851bb8;
extern i32 GAMEDEMO;

struct CoinPartViewImpact {
  char pad0[0x30];
  nuvec_s position; // 0x30
  char pad3c[0x80 - 0x3c];
  nuvec_s velocity; // 0x80
  char pad8c[0x142 - 0x8c];
  i16 part_id; // 0x142
};

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048cae0
void FUN_0048cae0(nuvec_s *position, char *name, u16 rotation) {
  ADDGAMEMSG msg;
  nuvec_s target;
  i32 area_id;
  if (WORLD->lev_objs[0xad].active == 0) {
    return;
  }
  target.x = g_unk0096681c;
  target.y = g_unk00966820 + g_unk00966830;
  target.z = 1.0f;
  area_id = *(i32 *)((char *)WORLD + 0x124);
  msg = AddGameMsg_Default;
  msg.position = position;
  msg.target_position = &target;
  msg.scale = AreaPickupScale;
  msg.target_scale = g_unk0096682c;
  msg.flags = 0x2112d;
  msg.duration = 1.0f;
  *(i16 *)((char *)&msg + 0x26) = 0xad;
  msg.special = (nuhspecial_s *)&WORLD->lev_objs[0xad].special;
  *(u32 *)((char *)&msg + 0x3c) = (u32)MiniKit_Tick;
  *(u32 *)((char *)&msg + 0x44) = (u32)FUN_00647c10;
  *(u32 *)((char *)&msg + 0x48) = (u32)MiniKit_End;
  *(u8 *)((char *)&msg + 0x4d) = 1;
  char *queued = (char *)AddGameMsg(&msg);
  if (queued != 0) {
    *(u8 *)(queued + 0x102) = 5;
    *(u16 *)(queued + 0xe2) =
        RotDiff(*(u16 *)((char *)GameCam + 0x1fc), rotation);
    *(u16 *)(queued + 0xfa) = RotDiff(
        *(u16 *)(queued + 0xe2),
        (u16)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0));
  }
  DrawMiniKitTime = 2.0f;
  if (area_id != -1 && ((u8 *)Game_)[area_id * 12 + 0x77dd] < 10) {
    if (NuStrLen(name) <= 8) {
      NuStrCpy(((Unk48cae0Piece *)g_unk00ad10e0)[g_unk00aca428].name, name);
    } else {
      ((Unk48cae0Piece *)g_unk00ad10e0)[g_unk00aca428].name[0] = 0;
    }
    ((Unk48cae0Piece *)g_unk00ad10e0)[g_unk00aca428].level =
        *(i16 *)((char *)WORLD + 0x120);
    ++g_unk00aca428;
    ++g_unk00aca424;
    if (GAMEDEMO != 0) {
      if (g_unk00aca424 == 1) {
        Hint_SetHintFromId(0x26d, 0, 0);
      } else if (g_unk00aca424 == 10) {
        Hint_SetHintFromId(0x26e, 0, 0);
      }
    }
  }
  AddGameDebris((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 0xc,
                position);
  GameAudio_PlaySfx(0x38, position, 3, 0);
}

GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude,
                                    u32 required_flags, f32 radius,
                                    f32 extra_radius, i32 animation,
                                    i32 character_id, i32 player_index,
                                    f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *));
f32 SeekValF(f32 current, f32 target, f32 rate);

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048cdc0
static void PartImpact_Coin(PART_s *part) {
  CoinPartViewImpact *p = (CoinPartViewImpact *)part;
  if (g_unk009c8f30 <= 0.0f) {
    f32 speed = NuVecMag(&p->velocity);
    if (speed > 0.0f) {
      if (speed > 1.5f) {
        speed = 1.5f;
      }
      speed = NuCosApprox(
          -(i32)((g_unk00851bb8 - speed) / g_unk00851bb8 * -16384.0));
      if (GAMEDEMO != 0) {
        PlaySfxAndSetVolume("PickupCoin", &p->position, speed);
        g_unk009c8f30 = 0.1f;
      } else if (p->part_id >= 0x96 && p->part_id <= 0x99) {
        PlaySfxAndSetVolume("CoinDropS", &p->position, speed);
      } else {
        PlaySfxAndSetVolume("CoinDropG", &p->position, speed);
      }
    }
  }
  NuVecAdd(&p->velocity, &g_unk009c59e4, &p->velocity);
}

// FUNCTION: LEGOBATMAN 0x0048cf20
static void FUN_0048cf20(char *part) {
  if (*(u32 *)(part + 0x148) & 0x200) {
    FUN_0048be60(0x16, (nuvec_s *)(part + 0x30));
  }
}

// FUNCTION: LEGOBATMAN 0x0048cf50
static void FUN_0048cf50(char *part) {
  if (*(u32 *)(part + 0x148) & 0x200) {
    FUN_0048be60(0x17, (nuvec_s *)(part + 0x30));
  }
}

// from saga-pc legogame/gizmopickup.cpp (PartMove_VehiclePickup)
// FUNCTION: LEGOBATMAN 0x0048cf80
static void FUN_0048cf80(PART_s *part, f32 timestep) {
  f32 gain;
  if (*(f32 *)((char *)part + 0x104) == 0.0f) {
    gain = 0.0f;
  } else {
    gain = 1.0f - NuFdiv(*(f32 *)((char *)part + 0xfc),
                         *(f32 *)((char *)part + 0x104));
  }
  if (gain <= 0.0f) {
    part->flags148 |= 2;
    if (part->stop_callback != NULL) {
      part->stop_callback(part);
    }
    return;
  }
  GameObject_s *object = FindNearestGameObject(&part->pos, NULL, 0, 0.0f, 0.0f,
                                               -1, -1, 99, NULL, 0, NULL);
  if (object != NULL) {
    f32 target =
        (f32)((f64)(*(f32 *)((char *)object + 0x84) - part->pos.y) * 3.0);
    part->v80.y = SeekValF(part->v80.y, target, 3.0f);
  }
  part->pos.x += part->v80.x * gain * FRAMETIME;
  part->pos.y += part->v80.y * gain * FRAMETIME;
  part->pos.z += part->v80.z * gain * FRAMETIME;
}

// FUNCTION: LEGOBATMAN 0x0048d120
static void FUN_0048d120(char *o) {
  char *t = *(char **)(o + 0xd8);
  f32 s = 1.0f - *(f32 *)(o + 0x100) / g_unk0093e5b4;
  nuvec_s a = *(nuvec_s *)(o + 0xc8);
  *(f32 *)(o + 0x30) = a.x + (*(f32 *)(t + 0x80) - a.x) * s;
  *(f32 *)(o + 0x34) = a.y + (*(f32 *)(t + 0x84) - a.y) * s +
                       NuSinApprox((i32)(s * 32768.0)) * g_unk0093e5b8;
  *(f32 *)(o + 0x38) = a.z + (*(f32 *)(t + 0x88) - a.z) * s;
}

// FUNCTION: LEGOBATMAN 0x0048d210
static i32 FUN_0048d210(Unk0048d210Obj *o) {
  nuvec_s v;
  v.x = (1.0f - o->f100 / g_unk0093e5b4) * g_unk0093e5bc;
  if (v.x > 0.0f) {
    numtx_s m = *(numtx_s *)o;
    v.z = v.x;
    v.y = v.x;
    NuMtxPreScale(&m, &v);
    if (NuSpecialDrawAt((nuhspecial_s *)o->special150, &m)) {
      o->flags148 |= 0x600;
    }
  }
  return 0;
}

struct Unk48d2c0Add {
  u32 pad0;
  void *matrix;
  void *velocity;
  u32 padc[(0x14 - 0xc) / 4];
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  void *special;
  i32 f28;
  u32 flags;
  u32 f30;
  u32 f34;
  u32 pad38;
  void *f3c;
  void *f40;
  u32 pad44[(0x4c - 0x44) / 4];
  u32 f4c;
  void *f50;
  u32 f54;
  void *f58;
  u32 pad5c[(0x98 - 0x5c) / 4];
  f32 f98;
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8[(0xd0 - 0xb8) / 4];
  f32 fd0;
  u32 padd4;
};
struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;
extern f32 AreaPickupGravity;
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
void PartStop_Flickerer(PART_s *part);
void PartCollide_2D(PART_s *part);
void PartCollide_3D(PART_s *part);
int Unk_004fdf00(numtx_s *mtx);

// FUNCTION: LEGOBATMAN 0x0048d2c0
void FUN_0048d2c0(void *a, void *b, f32 c, f32 d, i32 unused) {
  Unk48d2c0Add p;
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  p = (*(Unk48d2c0Add *)&Default_ADDPART);
  p.f14 = g_unk0093e348[8].radius * 4.0;
  p.f18 = 4.0 * g_unk0093e348[8].height;
  p.matrix = a;
  p.velocity = b;
  p.f28 = 0x6c;
  p.special = &w->lev_objs[0x6c].special;
  p.gravity = AreaPickupGravity;
  if (p.gravity == 0.0f) {
    p.fade_time = 5.0f;
  } else {
    p.f50 = (void *)PartStop_Flickerer;
  }
  p.f98 = d;
  p.f40 = (void *)PartCollide_2D;
  if (VehicleArea == 0) {
    p.f40 = (void *)PartCollide_3D;
  }
  p.f58 = (void *)Unk_004fdf00;
  p.f4c = 0;
  p.flags = 0x256;
  if (p.gravity == 0.0f) {
    p.f34 = (u32)FUN_0048cf80;
  }
  p.time_step = FRAMETIME;
  p.fd0 = c;
  char *r = (char *)AddPart((AddPartParams *)&p);
  if (r != 0) {
    *(u16 *)(r + 0x13e) = qrand();
    *(u8 *)(r + 0x216) = 3;
    *(f32 *)(r + 0x224) = NuSinApprox(0x4000) * 4.0;
  }
}

// FUNCTION: LEGOBATMAN 0x0048d460
void AddOffsetToVec80(char *obj) {
  struct nuvec_s *v = (struct nuvec_s *)(obj + 0x80);
  NuVecAdd(v, &g_unk009c59e4, v);
}

struct numtx_s;
struct PART_s;
void PartStop_Flickerer(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
void AddOffsetToVec80(char *obj);
void PartUpdate_Heart(struct Unk00636080Obj *o);
i32 FUN_006338d0(struct PickV *o);

// FUNCTION: LEGOBATMAN 0x0048d480
void FUN_0048d480(void *a, void *b, void *c, f32 d, f32 e, i32 unused) {
  Unk48d2c0Add p;
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  if (a == 0) {
    return;
  }
  p = (*(Unk48d2c0Add *)&Default_ADDPART);
  p.f14 = g_unk0093e348[5].radius * d;
  p.f18 = d * g_unk0093e348[5].height;
  p.gravity = AreaPickupGravity;
  p.matrix = b;
  p.velocity = c;
  p.f28 = 0xaa;
  p.special = &w->lev_objs[0xaa].special;
  p.f98 = e;
  p.f40 = (void *)PartCollide_2D;
  if (VehicleArea == 0) {
    p.f40 = (void *)PartCollide_3D;
  }
  p.f4c = (u32)PartUpdate_Heart;
  p.f3c = (void *)AddOffsetToVec80;
  p.flags = 0x256;
  if (FUN_006338d0((struct PickV *)w) != 0 &&
      (VehicleArea != 0 ||
       !(*(u32 *)(*(char **)((char *)w + 0x130) + 0x7c) & 0x100))) {
    p.flags |= 0x400;
    p.f34 = (u32)FUN_0048d120;
    *(void **)((char *)&p + 0x10) = a;
    p.fade_time = g_unk0093e5b4;
    p.f58 = (void *)FUN_0048d210;
  } else {
    p.f50 = (void *)PartStop_Flickerer;
    p.f58 = (void *)PartDraw_Flickerer;
    if (p.gravity == 0.0f) {
      p.f34 = (u32)FUN_0048cf80;
    }
  }
  p.time_step = FRAMETIME;
  p.fd0 = d;
  char *r = (char *)AddPart((AddPartParams *)&p);
  if (r != 0) {
    *(u16 *)(r + 0x13e) = qrand();
  }
}

// FUNCTION: LEGOBATMAN 0x0048d650
// The early returns are written as !(mag >= lo) / !(vol > 0.0f): the
// NaN-aware `test ah, 0x41/5; jp` forms.
static void PowerUp_ImpactPart(PART_s *part) {
  f32 lo = AreaPickupScale * 0.1f;
  f32 hi = AreaPickupScale * 2.5f;
  f32 mag = NuVecMag(&part->v80);
  f32 vol;
  if (mag >= hi) {
    vol = 1.0f;
  } else {
    if (!(mag >= lo))
      return;
    vol = (mag - lo) / (hi - lo);
    if (!(vol > 0.0f))
      return;
  }
  PlaySfxAndSetVolume("Gungan_BlueOrbBounce", &part->pos, vol);
}

struct Unk0048dd90Obj {
  char pad0[0x16];
  u8 v16;
  char pad17[0x25 - 0x17];
  u8 v25;
};

i32 PartDraw_Flickerer(PART_s *m);

struct Unk0048d720Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x13e - 0x3c];
  u16 f13e;
};

// FUNCTION: LEGOBATMAN 0x0048d720
static void FUN_0048d720(Unk0048d720Obj *o) {
  nuvec_s pos = o->pos;
  o->f13e = (u16)(i32)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
  NuMtxSetRotationY((numtx_s *)o, o->f13e);
  NuMtxTranslate((numtx_s *)o, &pos);
  FUN_0048b7b0((char *)WorldInfo_CurrentlyActive(), &pos);
  PlaySfx("Grv_GuardWeaponLp", &pos);
}

// FUNCTION: LEGOBATMAN 0x0048d800
static i32 FUN_0048d800(numtx_s *m) {
  i32 r = PartDraw_Flickerer((PART_s *)m);
  if (r != 0) {
    if (WORLD->lev_objs[0xb3].active != 0) {
      numtx_s tmp = *m;
      NuSpecialDrawAt((nuhspecial_s *)&WORLD->lev_objs[0xb3].special, &tmp);
    }
  }
  return r;
}

u32 GizmoPickups_TotalScore(void *world);
u32 GizmoBlowups_TotalScore(void *world);
u32 GizBuildIts_TotalScore(void *world);
u32 GizForce_TotalScore(void *world);
i32 FUN_005b9aa0(struct Unk5b9aaObj *obj);
i32 GizTurrets_TotalScore(struct TurretOwnerView *owner);
i32 FUN_00449f70(void);

// FUNCTION: LEGOBATMAN 0x0048d870
void FUN_0048d870(void *a, void *b, f32 c, f32 d, i32 unused) {
  Unk48d2c0Add p;
  WORLDINFO_s *w = WorldInfo_CurrentlyActive();
  p = (*(Unk48d2c0Add *)&Default_ADDPART);
  p.f14 = g_unk0093e348[9].radius * c;
  p.f18 = g_unk0093e348[9].height * c;
  p.gravity = AreaPickupGravity;
  p.matrix = a;
  p.velocity = b;
  p.f28 = 0xb2;
  p.special = &w->lev_objs[0xb2].special;
  p.f98 = d;
  p.f40 = (void *)PartCollide_2D;
  if (VehicleArea == 0) {
    p.f40 = (void *)PartCollide_3D;
  }
  p.f4c = (u32)FUN_0048d720;
  p.f3c = (void *)PowerUp_ImpactPart;
  p.flags = 0x256;
  p.f50 = (void *)PartStop_Flickerer;
  p.f58 = (void *)FUN_0048d800;
  if (p.gravity == 0.0f) {
    p.f34 = (u32)FUN_0048cf80;
  }
  p.time_step = FRAMETIME;
  p.fd0 = c;
  char *r = (char *)AddPart((AddPartParams *)&p);
  if (r != 0) {
    *(u16 *)(r + 0x13e) =
        (u16)(i32)(NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
  }
}

// FUNCTION: LEGOBATMAN 0x0048da20
i32 FUN_0048da20(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5,
                 i32 *o6, i32 *o7) {
  i32 total = GizmoPickups_TotalScore(world);
  if (o1)
    *o1 = total;
  i32 v = GizmoBlowups_TotalScore(world);
  total += v;
  if (o2)
    *o2 = v;
  v = GizBuildIts_TotalScore(world);
  total += v;
  if (o3)
    *o3 = v;
  v = GizForce_TotalScore(world);
  total += v;
  if (o4)
    *o4 = v;
  v = FUN_005b9aa0((struct Unk5b9aaObj *)world);
  total += v;
  if (o5)
    *o5 = v;
  v = GizTurrets_TotalScore((struct TurretOwnerView *)world);
  total += v;
  if (o6)
    *o6 = v;
  char *w = *(char **)(world + 0x130);
  v = (w && (*(u32 *)(w + 0x7c) & 0x100)) ? FUN_00449f70() : 0;
  total += v;
  if (o7)
    *o7 = v;
  return total;
}

struct PowerObjView {
  char pad0[0x54];
  char *p54;
  char pad58[0x68 - 0x58];
  nuvec_s v68;
  char pad74[0x1322 - 0x74];
  u8 b1322;
  char pad1323[0x15c6 - 0x1323];
  u8 b15c6;
  i8 b15c7;
};
i32 AddGameDebrisMom(APIDEBRISSYS_s *system, i32 type, nuvec_s *position, i32 a,
                     nuvec_s *b);
void NewBuzz(nupad_s *pad, f32 duration, i32);

// FUNCTION: LEGOBATMAN 0x0048db00
void FUN_0048db00(PowerObjView *obj, nuvec_s *pos) {
  nuvec_s tmp;
  if ((obj->b15c7 > 0 && obj->b15c7 < obj->b15c6) ||
      (obj->b15c7 > 0 && obj->b15c7 < obj->b15c6)) {
    obj->b15c7++;
  }
  if (obj->b1322 < 4) {
    obj->b1322++;
  }
  if (*(u32 *)(obj->p54 + 4) & 0x2000) {
    NuVecScale(&tmp, &obj->v68, 0.5f);
    AddGameDebrisMom((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 10,
                     pos, 15, &tmp);
  } else {
    AddGameDebris((APIDEBRISSYS_s *)(*(void **)((char *)WORLD + 0x138)), 9,
                  pos);
  }
  GameAudio_PlaySfx(0x3a, pos, 0, 0);
  NewBuzz((nupad_s *)(**(void ***)((char *)obj + 0x112c)), 0.1f, 0);
}

extern PART_s *Part;
extern i32 MAXPARTS;

extern i8 (*g_unk00936e68)[4];
i32 Cheat_IsOn(CHEAT_s *cheat);

struct HeartPlayerView {
  u8 pad0[0x257];
  u8 dead; // 0x257
  u8 pad258[0x15c6 - 0x258];
  u8 max_hitpoints; // 0x15c6
  i8 current_hp;    // 0x15c7
};
struct HeartPartView {
  u8 pad0[0x142];
  u16 part_id; // 0x142
  u8 pad144[0x148 - 0x144];
  u32 active; // 0x148
  u8 pad14c[0x250 - 0x14c];
};

// FUNCTION: LEGOBATMAN 0x0048dc20
i32 ReleaseHearts(void) {
  HeartPlayerView *player = (HeartPlayerView *)Player[0];
  i32 missing_hitpoints = 0;
  i32 total_hitpoints = 0;
  i32 i;
  i32 hitpoints;
  i32 chance;
  i32 adjustment;
  if (player != NULL && player->dead == 0) {
    hitpoints = player->max_hitpoints;
    if (hitpoints > 0) {
      missing_hitpoints = hitpoints - player->current_hp;
      total_hitpoints = hitpoints;
    }
  }
  player = (HeartPlayerView *)Player[1];
  if (player != NULL && player->dead == 0) {
    hitpoints = player->max_hitpoints;
    if (hitpoints > 0) {
      missing_hitpoints += hitpoints - player->current_hp;
      total_hitpoints += hitpoints;
    }
  }
  if (total_hitpoints == 0) {
    return 0;
  }
  if (missing_hitpoints > 0 && MAXPARTS > 0) {
    for (i = 0; i < MAXPARTS; ++i) {
      if ((((HeartPartView *)Part)[i].active & 1) &&
          ((HeartPartView *)Part)[i].part_id == 0xaa) {
        --missing_hitpoints;
      }
    }
  }
  if (((u8 *)Game_)[1] <= 5) {
    missing_hitpoints += 8 - ((u8 *)Game_)[1];
  } else {
    missing_hitpoints += 9 - ((u8 *)Game_)[1];
  }
  if (missing_hitpoints > total_hitpoints) {
    missing_hitpoints = total_hitpoints;
  } else if (missing_hitpoints < 0) {
    missing_hitpoints = 0;
  }
  chance = (missing_hitpoints << 16) / total_hitpoints;
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY])) {
    adjustment = ((i8(*)[4])g_unk00936e68)[(*(i32 *)&adaptivedifficulty)][1];
    if (adjustment == 1) {
      chance /= 2;
    } else if (adjustment == -1) {
      chance += chance;
    }
  }
  return qrand() < chance;
}

// FUNCTION: LEGOBATMAN 0x0048dd90
void FUN_0048dd90(i32 id, Unk0048dd90Obj *o) {
  if ((u32)(id - 0x96) <= 3) {
    o->v25 = 0;
    o->v16 = (u8)(id - 0x96);
  } else if ((u32)(id - 0x9e) <= 3) {
    o->v25 = 1;
    o->v16 = (u8)(id - 0x9e);
  } else if ((u32)(id - 0xa6) <= 3) {
    o->v25 = 2;
    o->v16 = (u8)(id - 0xa6);
  } else {
    o->v25 = 3;
    o->v16 = (u8)(id - 0xb8);
  }
  u8 n = g_unk0093e348[o->v25].random_model_count;
  if (n > 0) {
    o->v16 = (u8)(o->v16 % n);
  } else {
    o->v16 = 0;
  }
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048de30
i32 GetRandomCoinType() { return CoinTab[qrand() / 16384]; }

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048de50
extern "C" i32 IsACoinType(i32 type) {
  i32 i;
  for (i = 0; i < 4; ++i) {
    if (CoinTab[i] == type) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0048de90
void FUN_0048de90(i32 coins, u8 *counts) {
  i32 i;
  i32 type;
  i32 score;
  if (counts != 0) {
    for (i = 3; coins > 0; --i) {
      type = CoinTab[i];
      while (coins - (score = g_unk0093e348[type].score) >= 0) {
        ++counts[type];
        coins -= score;
      }
    }
  }
}

extern f32 DoubleScoreTime;
extern i8 (*g_unk00936e68)[4];

i32 Player_HasInvincibility(GameObject_s *object);
i32 Cheat_IsOn(CHEAT_s *cheat);
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);

struct Unk0048df00Obj {
  char pad0[0x54];
  struct {
    char pad0[0x24];
    struct {
      char pad0[0x13c];
      u32 flags;
    } *p24;
  } *p54;
  char pad58[0xb88 - 0x58];
  u32 *pb88;
};

// FUNCTION: LEGOBATMAN 0x0048df00
u32 FUN_0048df00(Unk0048df00Obj *obj, i32 type) {
  if (Player_HasInvincibility((GameObject_s *)obj) != 0) {
    return 0;
  }
  if (obj->p54->p24->flags & 0x8000) {
    return 0;
  }
  if (obj->pb88 == 0) {
    return 0;
  }
  i32 half = FUN_006338d0((PickV *)WORLD);
  u32 amount;
  switch (type) {
  case 1:
    amount = 0x7d0 + (BonusArea != 0 ? 0x59d8 : 0);
    break;
  case 2:
    amount = 0x3e8 + (BonusArea != 0 ? 0x2cec : 0);
    break;
  default:
    amount = 0;
    break;
  }
  if (Cheat_IsOn(&g_unk00936f10[CHEAT_ADAPTIVEDIFFICULTY])) {
    i32 m = g_unk00936e68[(*(i32 *)&adaptivedifficulty)][0];
    if (m == 1) {
      amount += amount;
    } else if (m == -1) {
      amount >>= 1;
    }
  }
  if (half != 0) {
    amount >>= 1;
  }
  i32 rem = (i32)(amount - amount / 10 * 10);
  if (rem > 0) {
    amount -= rem;
  }
  if (amount > *obj->pb88) {
    amount = *obj->pb88;
    *obj->pb88 = 0;
  } else if (amount > 0) {
    *obj->pb88 -= amount;
  }
  if (Cheats_CheckFlags(0x7c) != 0 || DoubleScoreTime > 0.0f) {
    amount = 0;
  }
  if (half != 0) {
    amount = 0;
  }
  return amount;
}

extern i32 ChallengeMode;
i32 Arcade_GetMode(u32 *flags);

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048e060
void FUN_0048e060(void) {
  u32 arcade_flags;
  i32 index;
  i32 off;
  Arcade_GetMode(&arcade_flags);
  for (index = 0; index < 10; ++index) {
    if (index == 7) {
      off = ChallengeMode != 0;
    } else if (ChallengeMode != 0) {
      off = 0;
    } else {
      off = 1;
      if (index == 6 && *(i32 *)((char *)WORLD + 0x124) != -1 &&
          (((u8 *)Game_)[*(i32 *)((char *)WORLD + 0x124) * 12 + 0x77df] & 1)) {
        off = 0;
      } else if (index == 4 && SuperStory != 0) {
        off = 0;
      } else if (index == 9 && WORLD->area != 0 &&
                 (WORLD->area->flags & 0x100) != 0) {
        off = 0;
      } else if ((arcade_flags & 0x10) != 0 && index != 5 && index != 9) {
        off = 0;
      }
    }
    g_unk0093e348[index].disabled = off == 0;
  }
}
void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *pos, i32 type,
                             i32 variant, GameObject_s *object, i32 flags);

// FUNCTION: LEGOBATMAN 0x0048e400
void Pup_CollectCoin(void *world, PupPickupView *pickup, int type, void *object,
                     int flags) {
  GizmoPickup_CollectCoin((WORLDINFO_s *)world, (nuvec_s *)&pickup->position,
                          type, pickup->model_variant, (GameObject_s *)object,
                          flags);
}

// FUNCTION: LEGOBATMAN 0x0048e440
static void FUN_0048e440(void *world, PupPickupView *pickup, int type,
                         void *object, int flags) {
  ((void (*)(nuvec_s *, char *, u16, i32))FUN_0048cae0)(
      (nuvec_s *)&pickup->position, (char *)pickup,
      *(u16 *)((char *)pickup + 0x26), flags);
  if (object != 0) {
    NewBuzz(**(nupad_s ***)((char *)object + 0x112c), 0.2f, 0);
  }
}

// from saga-pc legogame/gizmopickup.cpp (Pup_CollectRedBrick)
// FUNCTION: LEGOBATMAN 0x0048e4a0
static void FUN_0048e4a0(void *world, PupPickupView *pickup, int type,
                         void *object, int flags) {
  FUN_0048c970((nuvec_s *)&pickup->position);
  NewBuzz(**(nupad_s ***)((char *)object + 0x112c), 0.2f, 0);
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048e4e0
static void Pup_CollectHeart(void *world, PupPickupView *pickup, int type,
                             void *object, int flags) {
  ((void (*)(PowerObjView *, nuvec_s *, i32))FUN_0048db00)(
      (PowerObjView *)object, (nuvec_s *)&pickup->position, flags);
}

void MakePartVector(nuvec_s *out, nuvec_s *a, f32 f);
void FUN_0048e780(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime,
                  f32 scale, i32 unused);

void FUN_0048dd90(i32 id, Unk0048dd90Obj *o);

// FUNCTION: LEGOBATMAN 0x0048e510
static void FUN_0048e510(char *obj) {
  char buf[0x2c];
  if (netclient == 0 && (*(u32 *)(obj + 0x148) & 0x200)) {
    char *p = (char *)Player[0];
    i32 ea = p && (p[0x1fc] & 0x80);
    i32 eb = ((char *)Player[1]) && (((char *)Player[1])[0x1fc] & 0x80);
    if (ea) {
      if (eb) {
        p = (char *)Player[qrand() / 0x8000];
      }
    } else if (eb) {
      p = (char *)Player[1];
    } else {
      return;
    }
    if (p) {
      FUN_0048dd90(*(i16 *)(obj + 0x142), (Unk0048dd90Obj *)buf);
      GizmoPickup_CollectCoin(WORLD, (nuvec_s *)(obj + 0x30),
                              *(u8 *)(buf + 0x25), *(u8 *)(buf + 0x16),
                              (GameObject_s *)p, 1);
    }
  }
}

struct CoinRuntimeView {
  char pad0[8];
  nuvec_s position; // 0x8
  char pad14[2];
  u8 model_variant; // 0x16
  char pad17;
  u16 flags; // 0x18
  char pad1a[2];
  f32 floor;              // 0x1c
  u16 shadow_x, shadow_z; // 0x20
  u8 room;                // 0x24
  u8 type_index;          // 0x25
  u16 rotation;           // 0x26
  f32 timer;              // 0x28
};
struct CoinRuntimeSysView {
  i32 pad0;
  CoinRuntimeView *temporary; // 0x4
  i32 pad8;
  i32 cursor; // 0xc
};
struct CoinPartView {
  char pad0[0x30];
  nuvec_s position; // 0x30
  char pad3c[0x142 - 0x3c];
  i16 part_id; // 0x142
  char pad144[4];
  u32 active; // 0x148
};
struct nugscn_s;
struct nugscn_s;
i16 NuPortalWhichRoom(nugscn_s *scene, nuvec_s *position);

// from saga-pc legogame/gizmopickup.cpp (PartStop_Coin)
// FUNCTION: LEGOBATMAN 0x0048e620
void FUN_0048e620(CoinPartView *part) {
  if (netclient != 0) {
    part->active &= ~1;
    return;
  }
  CoinRuntimeSysView *system = *(CoinRuntimeSysView **)((char *)WORLD + 0x5220);
  CoinRuntimeView *pickup = &system->temporary[system->cursor];
  ++system->cursor;
  if ((*(CoinRuntimeSysView **)((char *)WORLD + 0x5220))->cursor >= 64) {
    (*(CoinRuntimeSysView **)((char *)WORLD + 0x5220))->cursor = 0;
  }
  if (pickup->flags & 1) {
    GizmoPickup_CollectCoin(WORLD, &pickup->position, pickup->type_index,
                            pickup->model_variant, 0, 1);
  }
  FUN_0048dd90(part->part_id, (Unk0048dd90Obj *)pickup);
  pickup->flags = (pickup->flags & 0xfff7) | 0x17;
  pickup->position = part->position;
  pickup->rotation = 0;
  pickup->room = WORLD->current_gscn != 0
                     ? NuPortalWhichRoom((nugscn_s *)WORLD->current_gscn,
                                         &pickup->position)
                     : -1;
  pickup->floor = 2000000.0f;
  pickup->timer = 5.0f;
  pickup->shadow_x = 0;
  pickup->shadow_z = 0;
  pickup->flags = (pickup->flags | 0x20) & ~0x40;
  part->active &= ~1;
}

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048e780
void FUN_0048e780(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime,
                  f32 scale, i32 unused) {
  Unk48d2c0Add params;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  Unk0093e348 *type = &g_unk0093e348[type_id];
  i32 model = type->first_model_id;
  if (type->random_model_count > 0) {
    model += qrand() / (0xffff / type->random_model_count + 1);
  }
  if (world->lev_objs[model].active == 0) {
    return;
  }
  params = (*(Unk48d2c0Add *)&Default_ADDPART);
  params.matrix = position;
  params.velocity = velocity;
  params.f28 = model;
  params.f14 = type->radius * scale;
  params.f18 = type->height * scale;
  params.gravity = AreaPickupGravity;
  params.special = &world->lev_objs[model].special;
  params.flags = 0x56;
  if (params.f28 >= 0xb8 && params.f28 <= 0xbb) {
    params.flags = 0x256;
  } else if (params.f28 >= 0xa6 && params.f28 <= 0xa9) {
    params.flags = 0x256;
    params.f30 = (u32)FUN_0048cf20;
  } else if (params.f28 >= 0xb8 && params.f28 <= 0xbb) {
    params.flags = 0x256;
    params.f30 = (u32)FUN_0048cf50;
  } else {
    params.f54 = (u32)FUN_0048e510;
  }
  params.f98 = lifetime;
  params.f40 = (void *)PartCollide_2D;
  if (VehicleArea == 0) {
    params.f40 = (void *)PartCollide_3D;
  }
  params.time_step = FRAMETIME;
  params.f50 = (void *)FUN_0048e620;
  params.fd0 = scale;
  params.f3c = (void *)PartImpact_Coin;
  char *part = (char *)AddPart((AddPartParams *)&params);
  if (part != 0) {
    *(f32 *)(part + 0x100) = 30.0f;
    if (params.gravity == 0.0f) {
      *(u32 *)(part + 0x1b4) = (u32)FUN_0048cf80;
      *(f32 *)(part + 0x104) = (f32)(qrand() * (f64)(1.0f / 65535.0f) + 4.0);
    }
  }
}

struct MISSIONSYS_s;
struct MISSIONDATA_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
extern f32 g_unk00acd9a0[];

// from saga-pc legogame/gizmopickup.cpp
// FUNCTION: LEGOBATMAN 0x0048e9e0
void FUN_0048e9e0(i32 coins, nuvec_s *position, i32 player, f32 unused,
                  void *owner, i32 random_types, i32 panel) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  i32 remainder;
  i32 remaining;
  i32 left;
  i32 type;
  i32 score;
  i32 i;
  i32 base_model;
  i32 model;
  i32 main_total;
  i32 j;
  u8 counts[10];
  nuvec_s target;
  f32 target_scale;
  Unk0093e348 *pickup;
  ADDGAMEMSG message;
  if (coins == 0) {
    return;
  }
  if (ChallengeMode != 0 || Mission_Active(NULL) != NULL) {
    coins = 0;
  }
  memset(counts, 0, sizeof(counts));
  remainder = coins % 10;
  if (remainder > 0) {
    coins -= remainder;
  }
  if (coins > 512000) {
    coins = 512000;
  }
  if (coins > 0) {
    PlaySfx("CoinsLand", position);
  }
  remaining = coins;
  if (random_types) {
    while (remaining > 0) {
      do {
        type = CoinTab[qrand() / 16384];
        score = g_unk0093e348[type].score;
      } while (remaining - score < 0);
      ++counts[type];
      remaining -= score;
    }
  } else if (remaining > 0) {
    for (i = 3; remaining > 0; --i) {
      type = CoinTab[i];
      score = g_unk0093e348[type].score;
      for (left = remaining - score; left >= 0; left -= score) {
        remaining = left;
        ++counts[type];
      }
    }
  }
  if (player != 0 && player != 1) {
    player = -1;
  }
  target.x = player == 1 ? PANEL_COINX : -PANEL_COINX;
  if (CoinsGoToMainTotal()) {
    main_total = 1;
    target.y = STATSPOSY;
    target_scale = g_unk0096530c;
  } else {
    main_total = 0;
    target.y = STATSPOSY + PANEL_COINY;
    target_scale = PANEL_COINSCALE_END;
  }
  target.z = 1.0f;
  DrawBuildUpTime = (f32)(g_unk009652c8 + 1.0);
  for (i = 0; i < 4; ++i) {
    type = CoinTab[i];
    pickup = &g_unk0093e348[type];
    base_model = pickup->first_model_id;
    for (j = 0; j < counts[type]; ++j) {
      model = base_model;
      if (pickup->random_model_count > 0) {
        model += qrand() / (0xffff / pickup->random_model_count + 1);
      }
      if (world->lev_objs[model].active == 0 || player == -1) {
        continue;
      }
      message = AddGameMsg_Default;
      message.scale = AreaPickupScale;
      message.target_scale = target_scale;
      message.position = position;
      message.target_position = &target;
      *(i16 *)((char *)&message + 0x26) = model;
      message.special =
          (nuhspecial_s *)&world->lev_objs[*(i16 *)((char *)&message + 0x26)]
              .special;
      *(u8 *)((char *)&message + 0x4c) = player;
      *(u32 *)((char *)&message + 0x2c) = pickup->score;
      *(void **)((char *)&message + 0x48) = (void *)EndScoreMessage;
      *(u8 *)((char *)&message + 0x4d) = 1;
      *(f32 *)((char *)&message + 0x20) = g_unk00acd9a0[player];
      message.flags = 0x12d;
      message.duration = g_unk009652c8;
      if (main_total) {
        *(u8 *)((char *)&message + 0x4e) = 1;
        *(void **)((char *)&message + 0x40) =
            (void *)GameMsg_DrawAdjustNewPos_CoinToTotal;
      }
      AddGameMsg(&message);
      g_unk00acd9a0[player] =
          (f32)(g_unk00acd9a0[player] + 0.10000000149011612);
    }
  }
}

static void Unk_0048eed0(void);

// FUNCTION: LEGOBATMAN 0x0048ee10
void FUN_0048ee10(unsigned char *counts, int a2, int a3, float f4, float f5,
                  float f6) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_0048eed0();
  }
  for (int i = 0; i < 4; i++) {
    int idx = CoinTab[i];
    for (int j = 0; j < counts[idx]; j++) {
      nuvec_s v;
      MakePartVector(&v, (nuvec_s *)a2, f4);
      ((void (*)(int, int, nuvec_s *, float, float, int))FUN_0048e780)(
          idx, a3, &v, f5, f6, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0048eed0
static void Unk_0048eed0(void) {}
