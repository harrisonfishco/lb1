// gameapi/gamepads_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nusound/nusound_api.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <string.h>

typedef struct nugscn_s NUGSCN;
struct LEVELSFXENTRY_s {
  nuvec_s position; // 0x00
  i16 id;           // 0x0c
  u8 references;    // 0x0e
  u8 pad0f;
};

#include "../batman/leveldata_unk.h"

typedef struct WORLDINFO_s {
  u8 pad0[0x100];
  variptr_u buffer_start; // 0x100
  variptr_u buffer_ptr;   // 0x104
  variptr_u buffer_end;   // 0x108
  u8 pad10c[0x12c - 0x10c];
  LEVELDATA_s *current_level; // 0x12c
  u8 pad130[0x29cc - 0x130];
  struct SOCKSYS_s *sock_sys; // 0x29cc
  u8 pad29d0[0x4824 - 0x29d0];
  LEVELSFXENTRY_s level_sfx[64]; // 0x4824
  i32 level_sfx_count;           // 0x4c24
  u8 pad4c28[0x51ec - 0x4c28];
  struct TECHNO_s *technos; // 0x51ec
  i32 ntechnos;             // 0x51f0
  u8 pad51f4[0x53c8 - 0x51f4];
} WORLDINFO;
// GLOBAL: LEGOBATMAN 0x00a958c4
NUGSCN *vehicle_scene = 0;
// GLOBAL: LEGOBATMAN 0x00a958c8
NUGSCN *area_scene = 0;
// GLOBAL: LEGOBATMAN 0x00a958cc
NUGSCN *big_icon_scene = 0;
extern WORLDINFO_s *WORLD;

typedef struct nupad_s nupad_s;

#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include <stddef.h>
#include <stdlib.h>

// GLOBAL: LEGOBATMAN 0x00a96380
u16 g_unk00a96380[2] = {0}; // PlayerPadCurrentAngle
// GLOBAL: LEGOBATMAN 0x00a96384
FRAME_PAD **Game_NuPad = 0;
// GLOBAL: LEGOBATMAN 0x00a96388
GAMEPAD_s GamePad[64] = {0};
// GLOBAL: LEGOBATMAN 0x00a97b88
i32 g_unk00a97b88[2] = {0};
// GLOBAL: LEGOBATMAN 0x00a97b90
f32 g_unk00a97b90[2] = {0}; // PlayerPadPreviousSpeed
// GLOBAL: LEGOBATMAN 0x00a97b98
u16 g_unk00a97b98[2] = {0}; // PlayerPadPreviousAngle
// GLOBAL: LEGOBATMAN 0x00a97b9c
f32 g_unk00a97b9c[2] = {0}; // PlayerPadCurrentSpeed
// GLOBAL: LEGOBATMAN 0x00a97ba4
FRAME_PAD *g_unk00a97ba4 = 0;
// GLOBAL: LEGOBATMAN 0x00a97ba8
i32 readpads_always = 0;
// GLOBAL: LEGOBATMAN 0x00a97bac
f32 g_unk00a97bac[2] = {0};
// GLOBAL: LEGOBATMAN 0x00a97bb4
i32 (*g_unk00a97bb4)(void *) = 0;

i32 RotDiff(u16 current, u16 target);

struct PlayerObj005a2b30 {
  char pad0[0x112c];
  GAMEPAD_s *pad;
};
struct GameObject_s;

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x005a2950
static f32 NuFabs(f32 f);

struct GruntCharacterData_s;

typedef struct GameObject_s {
  unsigned char pad0[0x54];
  GruntCharacterData_s *character; // 0x54
  unsigned char pad58[0x80 - 0x58];
  nuvec_s pos80; // 0x80
  unsigned char pad8c[0x19c - 0x8c];
  nuvec_s lower_position; // 0x19c
  unsigned char pad1a8[0x1fc - 0x1a8];
  u8 flags_low; // 0x1fc
  unsigned char pad1fd[0x252 - 0x1fd];
  u8 is_underwater;    // 0x252
  u8 intersects_water; // 0x253
  u8 b254;             // 0x254
  unsigned char pad255[0x257 - 0x255];
  u8 b257; // 0x257
  unsigned char pad258[0x871 - 0x258];
  char sock_id; // 0x871
  unsigned char pad872[0x896 - 0x872];
  u16 yrot; // 0x896
  unsigned char pad898[0x9db - 0x898];
  char b9db; // 0x9db
  unsigned char pad9dc[0x112c - 0x9dc];
  GAMEPAD_s *pad_gamepad; // 0x112c
  unsigned char pad1130[0x140c - 0x1130];
  u32 flags140c; // 0x140c
  unsigned char pad1410[0x1414 - 0x1410];
  u32 flags1414; // 0x1414
} GameObject_s;

// GLOBAL: LEGOBATMAN 0x00a95fec
extern f32 DEFAULTFPS;

// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00aca8a8
extern LEVELDATA_s *TITLES_LDATA;

struct GruntGameCharacter_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
  u8 pad150[0x1a0 - 0x150];
  i16 sfx_die;    // 0x1a0
  i16 sfx_hurt;   // 0x1a2
  i16 sfx_doomed; // 0x1a4
  i16 sfx_grunt;  // 0x1a6
  u8 pad1a8[0x1ba - 0x1a8];
  i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
  i16 s1bc; // 0x1bc
  i16 s1be; // 0x1be
  i16 s1c0; // 0x1c0
};

struct GruntCharacterData_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  GruntGameCharacter_s *game_character; // 0x24
};

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
__declspec(noinline) void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
__declspec(noinline) void NewRumbleAllPlayers(float strength, float duration,
                                              i32 frames, i32);
struct ClimbType_s;
// GLOBAL: LEGOBATMAN 0x009623b8
extern struct TERRSURFACE_s SurfaceTypes[32];
// GLOBAL: LEGOBATMAN 0x00acb714
extern i32 CUTSTOPGAME;

struct RepeatSfx {
  i16 sfx_id;           // 0x0
  char state;           // 0x2
  char plays_remaining; // 0x3
  f32 timer;            // 0x4
  f32 interval;         // 0x8
  nuvec_s *position;    // 0xc
};

#include "../nu2api/numath/nuvec4.h"

struct numtx_s;
// FUNCTION: LEGOBATMAN 0x005a2970
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a2a10
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005a2a20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2a40
GAMEPAD_s *GamePad_Allocate(void) {
  i32 index;
  for (index = 0; index < 64; ++index) {
    if ((GamePad[index].runtime_flags & 1) == 0) {
      GamePad[index].runtime_flags |= 1;
      return &GamePad[index];
    }
  }
  return NULL;
}

// TCS layout, from saga-pc gameapi/edtools/edui.h

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2a80
void GamePads_Init(void) {
  i32 i;

  memset(GamePad, 0, sizeof(GamePad));
  GamePad[0].bound_pad = Game_NuPad[0];
  if (GamePad[0].bound_pad != NULL) {
    GamePad[0].bound_pad->deadzone = 0x2a;
    GamePad[0].bound_pad->deadzone_max = 0x60;
    GamePad[0].bound_pad->button_threshold = 0x38;
  }

  GamePad[1].bound_pad = Game_NuPad[1];
  if (GamePad[1].bound_pad != NULL) {
    GamePad[1].bound_pad->deadzone = 0x2a;
    GamePad[1].bound_pad->deadzone_max = 0x60;
    GamePad[1].bound_pad->button_threshold = 0x38;
  }
}

// FUNCTION: LEGOBATMAN 0x005a2b00
void Unk_005a2b00(void) {}

// FUNCTION: LEGOBATMAN 0x005a2b10
void Unk_005a2b10(void) {}

// FUNCTION: LEGOBATMAN 0x005a2b20
void Unk_005a2b20(void) {}

// FUNCTION: LEGOBATMAN 0x005a2b30
f32 FUN_005a2b30(PlayerObj005a2b30 *object) {
  GAMEPAD_s *pad;
  i32 index;
  i32 current_delta;
  i32 previous_delta;
  if (object == (PlayerObj005a2b30 *)Player[0]) {
    index = 0;
  } else if (object == (PlayerObj005a2b30 *)Player[1]) {
    index = 1;
  } else {
    return 0.0f;
  }
  pad = object->pad;
  if (pad->input_magnitude != 0.0f && g_unk00a97b9c[index] != 0.0f &&
      g_unk00a97b90[index] != 0.0f) {
    current_delta = RotDiff(g_unk00a96380[index], pad->input_angle);
    previous_delta = RotDiff(g_unk00a97b98[index], g_unk00a96380[index]);
    i32 limit = pad->input_mode == 1 ? 0x6aaa : 0x2000;
    if ((current_delta < 0 && previous_delta < 0 && current_delta > -limit &&
         previous_delta > -limit) ||
        (current_delta > 0 && previous_delta > 0 && current_delta < limit &&
         previous_delta < limit)) {
      return (f32)(((f64)current_delta * (1.0 / 65536.0)) / FRAMETIME);
    }
  }
  return 0.0f;
}

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2c30
i32 GamePad_Waggle(GAMEPAD_s *pad) {
  if (pad->input_magnitude != 0.0f &&
      abs(RotDiff(pad->previous_input_angle, pad->input_angle)) > 0x2000) {
    return 1;
  }
  if (pad->input_magnitude != 0.0f && pad->previous_input_magnitude == 0.0f) {
    return 1;
  }
  if (pad->input_magnitude == 0.0f && pad->previous_input_magnitude != 0.0f) {
    return 1;
  }
  return 0;
}

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2cb0
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet) {
  packet->duration = 0.0f;
  packet->amount = 0.0f;
  packet->active = 0;
}

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a2cd0
void UpdateRumble(RUMBLE_PACKET_RESOURCE *packet) {
  if (packet->duration > 0.0f) {
    packet->duration -= FRAMETIME;
  }
  if (packet->amount > 0.0f) {
    packet->amount -= FRAMETIME;
  }
  if (packet->active > 0) {
    --packet->active;
  }
}

// FUNCTION: LEGOBATMAN 0x005a2d10
void NewRumble(nupad_s *pad, float strength, i32) {
  if (pad != 0) {
    i32 amount = (i32)(strength * 255.0f);
    if (amount > 255)
      amount = 255;
    NuSoundAddRumble(pad, 0.0f, amount, 0.0f, strength);
  }
}

// FUNCTION: LEGOBATMAN 0x005a2d60
void NewBuzz(nupad_s *pad, float duration, i32) {
  if (pad != 0)
    NuSoundAddRumble(pad, duration, 0, 0.0f, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x005a2d90
void NewBuzzFrames(nupad_s *pad, i32 frames, i32) {
  if (pad != 0)
    NuSoundAddRumble(pad, (f32)frames / DEFAULTFPS, 0, 0.0f, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x005a2dd0
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32) {
  if (frames > 0) {
    f32 frame_duration = (f32)frames / DEFAULTFPS;
    if (frame_duration > duration)
      duration = frame_duration;
  }
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *object = Player[i];
    if (object != 0 && (object->flags_low & 0x80)) {
      if ((nupad_s *)object->pad_gamepad->bound_pad != 0) {
        NuSoundAddRumble((nupad_s *)object->pad_gamepad->bound_pad, duration,
                         (i32)(strength * 255.0f), 0.0f, strength);
      }
    }
  }
}

// sine of a 16-bit angle (polynomial)
f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005a2e70
void PlayerRumblePulse(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble((nupad_s *)object->pad_gamepad->bound_pad, 1.0f, 0);
    nupad_s *pad = (nupad_s *)object->pad_gamepad->bound_pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 0.1f, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a2ed0
void KillRumble(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble((nupad_s *)object->pad_gamepad->bound_pad, 0.5f, 0);
    nupad_s *pad = (nupad_s *)object->pad_gamepad->bound_pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 2.0 / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a2f40
void HitRumble(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble((nupad_s *)object->pad_gamepad->bound_pad, 0.25f, 0);
    nupad_s *pad = (nupad_s *)object->pad_gamepad->bound_pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 1.0f / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a2fb0
void TakeHitRumble(GameObject_s *object) {
  if (object != 0 && (object->flags_low & 0x80)) {
    NewRumble((nupad_s *)object->pad_gamepad->bound_pad, 0.5f, 0);
    nupad_s *pad = (nupad_s *)object->pad_gamepad->bound_pad;
    if (pad != 0) {
      NuSoundAddRumble(pad, 1.0f / DEFAULTFPS, 0, 0.0f, 0.0f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a3020
void ConstantRumble(GameObject_s *object, float strength, float phase) {
  phase = NuFmod(phase + GameTimer.time_elapsed, 1.25f);
  f32 weight;
  if (phase < 1.0f) {
    weight = 1.0f - NuFabs(NuCosApprox(-(i32)(phase * -32768.0f)));
  } else {
    weight = 0.0f;
  }
  strength = weight * strength;
  if (object != 0) {
    if (object->flags_low & 0x80)
      NewRumble((nupad_s *)object->pad_gamepad->bound_pad, strength, 0);
  } else {
    NewRumbleAllPlayers(strength, 0.0f, 0, 0);
  }
}

typedef struct TECHNO_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0xb8 - 0x84];
  GameObject_s *controlled_object; // 0xb8
  u8 padbc[0xcc - 0xbc];
} TECHNO;

// GLOBAL: LEGOBATMAN 0x00a97ba8
extern i32 readpads_always;

i32 ReadPad(i32 port);

i32 GetMenuID();

// GLOBAL: LEGOBATMAN 0x00963088
extern i32 g_unk00963088;
// GLOBAL: LEGOBATMAN 0x00963094
extern i32 g_unk00963094;

// FUNCTION: LEGOBATMAN 0x005a3100
i32 GamePad_InputAllowed(i32 player, i32 check_active) {
  i32 menu = GetMenuID();
  if (!check_active || GamePad[player].input_ready) {
    if (!(GamePad[player].bound_pad->flags & 4)) {
      if (g_unk00963088 == -1 || menu != g_unk00963088) {
        if (g_unk00963094 == -1 || menu != g_unk00963094) {
          return 1;
        }
      }
    }
  }
  return 0;
}

extern i32 g_unk00963088;
extern i32 g_unk00963094;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData;
#include "fadesys_unk.h"
extern i32 (*g_unk00a97bb4)(void *);
extern i32 MiniCutCam;

struct PlrA {
  char pad0[0x7c];
  u32 flags7c;
};
struct PlrB {
  char pad0[0x64];
  u32 flags64;
};
struct PlrView {
  char pad0[0x12c];
  PlrB *b;
  PlrA *a;
};
i32 GetMenuID();
void PauseGame(i32 pad_index);

// FUNCTION: LEGOBATMAN 0x005a3160
void FUN_005a3160(i32 pad, PlrView *plr) {
  if (Paused != 0)
    return;
  i32 menu = GetMenuID();

  if (GamePad[pad].input_ready == 0)
    return;
  if ((GamePad[pad].bound_pad->flags & 4) != 0)
    return;
  if (g_unk00963088 != -1 && menu == g_unk00963088)
    return;
  if (g_unk00963094 != -1 && menu == g_unk00963094)
    return;
  if (NewMode != 0 || NewLData != 0)
    return;
  if (FadeSys.fade != 0.0f)
    return;
  if (g_unk00a97bb4 != 0 && g_unk00a97bb4(plr) != 0)
    return;
  if (MiniCutCam != 0 && MiniCutCam != 3)
    return;
  if (plr->a != 0 && (plr->a->flags7c & 2) != 0)
    return;
  if ((plr->b->flags64 & 0xe0) != 0)
    return;
  if (GetMenuID() != -1 || CUTSTOPGAME != 0 || g_unk00acb788 != 0)
    return;
  PauseGame(pad);
}

struct PadPlayerView {
  u8 pad0[0x1fc];
  u8 flags1fc;
};
i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);
// GLOBAL: LEGOBATMAN 0x00ab3988
extern i32 g_unk00ab3988;
// GLOBAL: LEGOBATMAN 0x00aca8c0
extern LEVELDATA_s *CREDITS_LDATA;
// GLOBAL: LEGOBATMAN 0x00a97ba4
extern FRAME_PAD *g_unk00a97ba4;
// GLOBAL: LEGOBATMAN 0x0095f724
extern u32 g_unk0095f724;
// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;

// FUNCTION: LEGOBATMAN 0x005a3260
void Unk_005a3260(void) {}

// FUNCTION: LEGOBATMAN 0x005a3270
void FUN_005a3270(f32 *v) {
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x005a3280
i32 Unk_005a3280(void) { return 0; }

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a3290
i32 ReadPad(i32 port) {
  GAMEPAD_s *gamepad = &GamePad[port];
  FRAME_PAD *pad = gamepad->bound_pad;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  i32 mode;
  f32 axis_x;
  f32 axis_y;
  if (g_unk00a97bb4 != 0 && g_unk00a97bb4(world) != 0) {
    mode = 1;
  } else if (readpads_always != 0 || world == 0 || world->current_level == 0 ||
             world->current_level == TITLES_LDATA ||
             world->current_level == CREDITS_LDATA ||
             (world->current_level->flags & 0x400) != 0) {
    mode = 2;
  } else {
    mode = 1;
    if (port < g_unk00ab3988 && Player[port] != 0) {
      mode = 2;
      if ((((PadPlayerView *)Player[port])->flags1fc & 0x80) == 0) {
        mode = 3;
      }
    }
  }

  gamepad->left_held = 0;
  gamepad->left_pressed = 0;
  gamepad->right_held = 0;
  gamepad->right_pressed = 0;
  gamepad->buttons_held = 0;
  gamepad->buttons_pressed = 0;
  if (pad == 0 || GamePadReadBackend(pad, 0) == 0) {
    if (mode != 1) {
      mode = 0;
    }
  } else if (mode != 1) {
    if (mode == 3) {
      gamepad->buttons_pressed |= pad->digital_buttons_pressed & g_unk0095f724;
    } else {
      gamepad->left_held = 0;
      axis_x = pad->analog_left_x - 127.5;
      if (axis_x < -85.0f) {
        gamepad->left_held = g_unk0095f748;
      } else if (axis_x > 85.0f) {
        gamepad->left_held = g_unk0095f74c;
      }
      axis_y = pad->analog_left_y - 127.5;
      if (axis_y < -85.0f) {
        gamepad->left_held |= g_unk0095f740;
      } else if (axis_y > 85.0f) {
        gamepad->left_held |= g_unk0095f744;
      }
      gamepad->left_pressed =
          (gamepad->left_previous ^ gamepad->left_held) & gamepad->left_held;
      gamepad->left_previous = gamepad->left_held;
      gamepad->right_held = 0;
      axis_x = pad->analog_right_x - 127.5;
      if (axis_x < -85.0f) {
        gamepad->right_held = g_unk0095f748;
      } else if (axis_x > 85.0f) {
        gamepad->right_held = g_unk0095f74c;
      }
      axis_y = pad->analog_right_y - 127.5;
      if (axis_y < -85.0f) {
        gamepad->right_held |= g_unk0095f740;
      } else if (axis_y > 85.0f) {
        gamepad->right_held |= g_unk0095f744;
      }
      gamepad->right_pressed =
          (gamepad->right_previous ^ gamepad->right_held) & gamepad->right_held;
      gamepad->right_previous = gamepad->right_held;
      gamepad->input_ready = 1;
      gamepad->buttons_held = pad->digital_buttons;
      gamepad->buttons_pressed = pad->digital_buttons_pressed;
      g_unk00a97ba4 = gamepad->bound_pad;
    }
  }
  return mode;
}

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a34f0
void ReadPads(void) {
  i32 port;
  for (port = 0; port < 2; ++port) {
    ReadPad(port);
  }
  readpads_always = 0;
}

struct DoInputCharData {
  u8 pad0[0xb0];
  f32 fb0; // 0xb0
};
struct DoInputCharModel {
  u8 pad0[0x24];
  DoInputCharData *data; // 0x24
};
struct DoInputPlayer {
  u8 pad0[0x54];
  DoInputCharModel *model; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  u8 pad68[0x8c - 0x68];
  nuvec_s previous; // 0x8c
  u8 pad98[0x1fc - 0x98];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0x257 - 0x1fd];
  u8 dead; // 0x257
  u8 pad258[0x9db - 0x258];
  i8 context; // 0x9db
  u8 pad9dc[0x112c - 0x9dc];
  GAMEPAD_s *gamepad; // 0x112c
  u8 pad1130[0x120c - 0x1130];
  f32 f120c; // 0x120c
  u8 pad1210[0x1534 - 0x1210];
  f32 f1534; // 0x1534
};
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
int NuPadGetPort(int i);
i32 NuKeyboard_db(i32 key);
i32 PlayersDropInOut(void);
void ResumeGame(i32 play_sound);
void RestoreOptions(void);
// GLOBAL: LEGOBATMAN 0x00acb7a4
extern i32 g_unk00acb7a4;
// GLOBAL: LEGOBATMAN 0x00ab399c
extern f32 g_unk00ab399c[2];
// GLOBAL: LEGOBATMAN 0x00960484
extern i32 g_unk00960484;
// GLOBAL: LEGOBATMAN 0x009cae30
extern "C" i32 g_unk009cae30;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 editor_active;
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x00ad7394
extern i32 memcard_autosavestarted;
// GLOBAL: LEGOBATMAN 0x00ad739c
extern f32 memcard_autosavepostdelay;
// GLOBAL: LEGOBATMAN 0x00ad7398
extern f32 memcard_autosavepredelay;
// GLOBAL: LEGOBATMAN 0x00ab0940
extern i32 NetPaused;
// GLOBAL: LEGOBATMAN 0x00960308
extern i32 pause_i_pad;

// from saga-pc legoapi/gamepads.cpp
// FUNCTION: LEGOBATMAN 0x005a3510
void DoInput(WORLDINFO_s *world) {
  i32 input[2];
  i32 keyboard_port;
  i32 changed;
  i32 index;
  if (world == 0) {
    world = WorldInfo_CurrentlyActive();
  }
  for (index = 0; index < 2; ++index) {
    input[index] = ReadPad(index);
  }
  keyboard_port = -1;
  if (PcInput_PortIsKeyboard(NuPadGetPort(0))) {
    keyboard_port = 0;
  }
  if (PcInput_PortIsKeyboard(NuPadGetPort(1))) {
    keyboard_port = 1;
  }
  changed = PlayersDropInOut();
  for (index = 0; index < 2; ++index) {
    DoInputPlayer *player = (DoInputPlayer *)Player[index];
    FRAME_PAD *pad = GamePad[index].bound_pad;
    if (CUTSTOPGAME == 0 &&
        (g_unk00ab39d0.current == -1 || g_unk00acb7a4 == 0) &&
        MiniCutCam == 0) {
      if (world != 0 && (world->current_level == TITLES_LDATA ||
                         world->current_level == CREDITS_LDATA ||
                         (world->current_level->flags & 0x4e0) ||
                         !(world->current_level->flags & 2))) {
        g_unk00ab399c[index] = 0.0f;
      } else if (Paused == 0 && GetMenuID() != -1) {
        g_unk00ab399c[index] = 0.0f;
      } else if (player != 0 && (player->flags1fc & 0x80)) {
        if (input[index] == 1 || player->dead || player->f1534 > 0.0f ||
            player->f120c > 0.0f ||
            NuVecDist(&player->position, &player->previous, 0) / FRAMETIME >
                player->model->data->fb0 * 0.05f) {
          g_unk00ab399c[index] = 0.0f;
        } else if (input[index] != 0 &&
                   (pad->digital_buttons != 0 ||
                    GamePad[index].left_held != 0 ||
                    player->gamepad->input_magnitude != 0.0f)) {
          g_unk00ab399c[index] = 0.0f;
        } else {
          g_unk00ab399c[index] += FRAMETIME;
        }
      } else {
        g_unk00ab399c[index] += FRAMETIME;
      }
    } else {
      g_unk00ab399c[index] = 0.0f;
    }

    if (g_unk00a97bb4 != 0 && g_unk00a97bb4(world) != 0) {
      continue;
    }
    if (input[index] == 0 || input[index] == 1) {
      if (player != 0 && (player->flags1fc & 0x80) &&
          (MiniCutCam == 0 || MiniCutCam == 3)) {
        FUN_005a3160(index, (PlrView *)world);
      }
      continue;
    }
    if (changed) {
      continue;
    }
    if (player != 0) {
      if (!(player->flags1fc & 0x80)) {
        continue;
      }
      if (g_unk00960484 != -1 && player->context == g_unk00960484) {
        continue;
      }
    }
    i32 start = pad->digital_buttons_pressed & g_unk0095f724;
    if (!start && GetMenuID() == -1) {
      if (keyboard_port >= 0) {
        if (NuKeyboard_db(1)) {
          start = 1;
          g_unk009cae30 = 1;
        }
      } else if (NuKeyboard_db(1) || NuKeyboard_db(14) || NuKeyboard_db(197)) {
        start = 1;
        g_unk009cae30 = 1;
      }
    }
    if (!start) {
      continue;
    }
    if (player == 0 || NewMode != 0 || NewLData != 0 || FadeSys.fade != 0.0f ||
        editor_active != 0 || !(GameTimer.time_elapsed > 0.0f) || world == 0 ||
        world->current_level == TITLES_LDATA) {
      continue;
    }
    if (Paused == 0 && GameMenu[g_unk0099e384].menu == -1 &&
        g_unk00acb788 == 0 && CUTSTOPGAME == 0 && MiniCutCam == 0 &&
        memcard_autosavestarted == 0 && !(memcard_autosavepostdelay > 0.0f) &&
        !(memcard_autosavepredelay > 0.0f) && GameTimer.update_count > 0) {
      PauseGame(player->gamepad - GamePad);
      changed = 1;
    } else if ((Paused != 0 || NetPaused != 0) &&
               (pause_i_pad == -1 || index == pause_i_pad)) {
      ResumeGame(1);
      RestoreOptions();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a3940
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad) {
  if ((object->flags_low & 0x80) == 0 || object->sock_id == -1) {
    goto camera_relative;
  }
  if ((((WORLDINFO *)WORLD)->sock_sys->socks[object->sock_id].flags & 0x40) !=
      0) {
    goto socket_relative;
  }

camera_relative:
  return pad->input_angle + GameCam->input_yaw;

socket_relative:
  return ((WORLDINFO *)WORLD)->sock_sys->socks[object->sock_id].input_yaw +
         object->yrot + pad->input_angle;
}

i32 PcInput_ScanForAnyInput(u32 mask, u8 flags, i32 *out1, i32 *out2,
                            i32 check);
void NudxInput_Clearflags(void);
i32 NuKeyboard_db(i32 key);
extern i32 GAMEDEMO;
extern i32 g_unk00a97ba8;

// FUNCTION: LEGOBATMAN 0x005a39b0
i32 FUN_005a39b0(void) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  i32 skipped = 0;
  i32 pressed_device = 0;
  i32 kind;
  i32 value;
  i32 port;
  for (port = 0; port < 2; ++port) {
    ReadPad(port);
  }
  readpads_always = 0;
  if ((world == 0 && GAMEDEMO != 0) ||
      (world != 0 && world->current_level == TITLES_LDATA)) {
    if (PcInput_ScanForAnyInput(0, 0x1a, &kind, &value, 1) >= 0) {
      pressed_device = 1;
    }
  }
  if ((GamePad[0].buttons_held & g_unk0095f750) != 0 || pressed_device != 0 ||
      (GamePad[1].buttons_held & g_unk0095f750) != 0) {
    skipped = 1;
  }
  NudxInput_Clearflags();
  if (NuKeyboard_db(0x1c) != 0 || NuKeyboard_db(0x39) != 0) {
    skipped = 1;
  } else if (0 != NuKeyboard_db(1)) {
    skipped = 1;
  }
  if (skipped != 0) {
    for (port = 0; port < 2; ++port) {
      GamePad[port].buttons_held = GamePad[port].buttons_pressed = 0;
    }
  }
  return skipped;
}
struct nugscn_s;

// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00a958b0
extern void *things_terrain;
// GLOBAL: LEGOBATMAN 0x00a958b4
extern nugscn_s *g_unk00a958b4;
// GLOBAL: LEGOBATMAN 0x0095f724
u32 g_unk0095f724 = 2048;
// GLOBAL: LEGOBATMAN 0x0095f728
u32 g_unk0095f728 = 64;
// GLOBAL: LEGOBATMAN 0x0095f72c
u32 g_unk0095f72c = 128;
// GLOBAL: LEGOBATMAN 0x0095f730
u32 g_unk0095f730 = 32;
// GLOBAL: LEGOBATMAN 0x0095f734
u32 g_unk0095f734 = 16;
// GLOBAL: LEGOBATMAN 0x0095f738
u32 GAMEPAD_TOGGLELEFT = 5;
// GLOBAL: LEGOBATMAN 0x0095f73c
u32 g_unk0095f73c = 10;
// GLOBAL: LEGOBATMAN 0x0095f740
u32 g_unk0095f740 = 4096;
// GLOBAL: LEGOBATMAN 0x0095f744
u32 g_unk0095f744 = 16384;
// GLOBAL: LEGOBATMAN 0x0095f748
u32 g_unk0095f748 = 32768;
// GLOBAL: LEGOBATMAN 0x0095f74c
u32 g_unk0095f74c = 8192;
// GLOBAL: LEGOBATMAN 0x0095f750
i32 g_unk0095f750 = 2128;
// GLOBAL: LEGOBATMAN 0x0095f754
u32 g_unk0095f754 = 256;
// GLOBAL: LEGOBATMAN 0x0095f770
u32 GAMEPAD_LIFT = 8;
// GLOBAL: LEGOBATMAN 0x0095f778
u32 g_unk0095f778 = 64;
// GLOBAL: LEGOBATMAN 0x0095f77c
u32 g_unk0095f77c = 16;
// GLOBAL: LEGOBATMAN 0x0095f780
f32 g_unk0095f780 = 0.4f;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00a958b0
void *things_terrain = 0;
// GLOBAL: LEGOBATMAN 0x00a958b4
extern nugscn_s *g_unk00a958b4;
