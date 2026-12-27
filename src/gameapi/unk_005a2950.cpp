// gameapi/unk_005a2950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamepads_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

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

// FUNCTION: LEGOBATMAN 0x005a2950
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005a2a20
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005a2950(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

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

i32 RotDiff(u16 current, u16 target);

struct PlayerObj005a2b30 {
  char pad0[0x112c];
  GAMEPAD_s *pad;
};
struct GameObject_s;
extern GameObject_s *Player[8];
extern f32 FRAMETIME;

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

extern f32 FRAMETIME;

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
