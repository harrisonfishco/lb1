// Gamepads: dead zones, mapping to players, recording and playing back.

#include "../numath/nufloat.h"
#include "common.h"
#include "nuapi_unk.h"
#include "nufile.h"
#include "numem.h"
#include "nupad.h"

#include <string.h>

// 16 pads, 0x84 bytes each (memset(g_nuPads, 0, 0x840) at 0x006d5e60).
struct NuPad {
  unsigned char connected;
  unsigned char pad0[3];
  int i4;
  unsigned char pad1[0x10 - 8];
  int i10;
  int i14;
  unsigned char pad2[0x1c - 0x18];
  int i1c;
  unsigned char pad3[0x84 - 0x20];
};

// GLOBAL: LEGOBATMAN 0x00af8870
NuPad g_nuPads[16] = {0};

// Player -> pad mapping (saga g_nupadMapping): 3 entries of 12 bytes.
struct NuPadUnk0aecb64 {
  int pad;
  int value; // port
  int valid; // is_active
};

// GLOBAL: LEGOBATMAN 0x00aecb60
NuPadUnk0aecb64 g_nuPadUnk0aecb64[3] = {0};

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
  float x;
  float y;
};

// GLOBAL: LEGOBATMAN 0x0099f2b0
extern NuPadCurvePoint g_nuPadCurve[5];

// GLOBAL: LEGOBATMAN 0x0099f2dc
int g_nuPadUnk099f2dc = 2;

extern "C" void NuPadOpenPS(NUPAD *pad);
extern "C" void NuPadSetMotorsPS(int);

// GLOBAL: LEGOBATMAN 0x0099f2d8
int g_nuPadUnk099f2d8 = -1;

// GLOBAL: LEGOBATMAN 0x00b038f4
int g_nuPadUnk0b038f4 = 0;

// GLOBAL: LEGOBATMAN 0x00b038f8
int g_nuPadUnk0b038f8 = 0;

extern "C" void NuPadClosePS(NUPAD *pad);

typedef struct _nugenericpad_s {
  unsigned char is_valid;
  int mapped_to_pad;
  unsigned char analog_left_x;
  unsigned char analog_left_y;
  unsigned char analog_right_x;
  unsigned char analog_right_y;
  unsigned char analog_l1;
  unsigned char analog_l2;
  unsigned char analog_r1;
  unsigned char analog_r2;
  unsigned int digital_buttons;
  unsigned int digital_buttons_pressed;
  unsigned int digital_buttons_released;
  unsigned int digital_buttons_prev;
  int analog_button_flags;
  int digital_left_x;
  int digital_left_y;
  int digital_right_x;
  int digital_right_y;
  int deadzone;
  float left_x_normal;
  float left_y_normal;
  float left_x_unknown;
  float left_y_unknown;
  float left_x_unknown2;
  float left_y_unknown2;
  float right_x_unknown2;
  float right_y_unknown2;
  float right_x_normal;
  float right_y_normal;
  float right_x_unknown;
  float right_y_unknown;
  float left_up_ramp;
  float left_down_ramp;
  float left_left_ramp;
  float left_right_ramp;
  unsigned char analog_left_pad_left;
  unsigned char analog_left_pad_right;
  unsigned char analog_left_pad_up;
  unsigned char analog_left_pad_down;
  unsigned char unknown_7c;
  unsigned char unknown_7d;
  unsigned char unknown_7e;
  unsigned char unknown_7f;
  unsigned char unknown_80;
  unsigned char unknown_81;
  unsigned char unknown_82;
  unsigned char unknown_83;
} NUGENERICPAD;

#define ANALOG_CENTER 0x80
#define NUPAD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define NUPAD_MAX(a, b) ((a) > (b) ? (a) : (b))

// GLOBAL: LEGOBATMAN 0x0099f2ac
float ramp_rate = 0.1f;

extern "C" void PcInput_DisableAllKeyboards(void);
void PcInput_EnableKeyboards(const i16 *data, i32 size);

// GLOBAL: LEGOBATMAN 0x0099f2e0
short PlayerLastPort[4] = {-1, -1, -1, -1};

void NuPadInitPS(NuPad *pad);
extern "C" int NuPad_Interface_GetMaxDevices(void);
int GetUnk009d08d0(void);

extern "C" unsigned char
NuPadReadOutputs(int port, unsigned char *lx, unsigned char *ly,
                 unsigned char *rx, unsigned char *ry, unsigned char *l1,
                 unsigned char *l2, unsigned char *r1, unsigned char *r2,
                 unsigned int *buttons, unsigned char *analog_pad,
                 int *analog_button_flags);

extern "C" int NuPadGetDeadzoneByPortPS(int port);

// GLOBAL: LEGOBATMAN 0x00b03940
int g_nuPadUnk0b03940 = 0;

#define SCANNED ((NUGENERICPAD *)g_nuPads)

// GLOBAL: LEGOBATMAN 0x0099f2b0
NuPadCurvePoint g_nuPadCurve[5] = {
    {0.0f, 0.0f}, {0.5f, 0.1f}, {0.75f, 0.25f}, {0.85f, 0.5f}, {1.0f, 1.0f}};

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);
unsigned int NuFileWriteUnsignedInt(int file, unsigned int value);
void Unk006ddca0(char *filepath);

// FUNCTION: LEGOBATMAN 0x006d55b0
static void DeadZoneValueXYProper(int *x_value, int *y_value, int deadzone) {
  int inverse;
  int cur_value;

  inverse = ANALOG_CENTER - deadzone;

  cur_value = *x_value;
  if (cur_value >= deadzone) {
    cur_value++;
    *x_value = ((cur_value - deadzone) * 0x7f) / inverse;
  } else if (cur_value < -deadzone) {
    *x_value = ((cur_value + deadzone) * 0x7f) / inverse;
  } else {
    *x_value = 0;
  }

  cur_value = *y_value;
  if (cur_value >= deadzone) {
    cur_value++;
    *y_value = ((cur_value - deadzone) * 0x7f) / inverse;
  } else if (cur_value < -deadzone) {
    *y_value = ((cur_value + deadzone) * 0x7f) / inverse;
  } else {
    *y_value = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d5620
static void DeadZoneValueXY(int *x_value, int *y_value, int deadzone) {
  float x_normal;
  float y_normal;
  float deadzone_normal;
  float magnitude;

  if (UseCorrectDeadZoning) {
    DeadZoneValueXYProper(x_value, y_value, deadzone);
    return;
  }

  x_normal = *x_value / 127.0f;
  y_normal = *y_value / 127.0f;
  deadzone_normal = deadzone / 127.0f;

  if (x_normal > 1.0f)
    x_normal = 1.0f;
  if (x_normal < -1.0f)
    x_normal = -1.0f;
  if (y_normal > 1.0f)
    y_normal = 1.0f;
  if (y_normal < -1.0f)
    y_normal = -1.0f;

  magnitude = NuFsqrt(x_normal * x_normal + y_normal * y_normal);

  if (magnitude < deadzone_normal) {
    *x_value = 0;
    *y_value = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d5700
NUPAD *NuPadOpen(int port, int slot) {
  NUPAD *pad;

  pad =
      (NUPAD *)NuMemAllocFn(sizeof(NUPAD) + 0x800,
                            SOURCE_DIR "\\nu2api\\nucore\\nupad_gen.cpp", 0xb4);

  if (pad != 0) {
    memset(pad, 0, sizeof(NUPAD));

    pad->port = port;
    pad->slot = slot;
    pad->stage = 0;

    pad->analog_right_x = pad->analog_right_y = pad->analog_left_x =
        pad->analog_left_y = 0x80;
  }

  NuPadOpenPS(pad);

  return pad;
}

// FUNCTION: LEGOBATMAN 0x006d5770
void NuPadClose(NUPAD *pad) {
  NuPadClosePS(pad);
  NuMemFreeFn(pad, SOURCE_DIR "\\nu2api\\nucore\\nupad_gen.cpp", 0xcc);
}

// FUNCTION: LEGOBATMAN 0x006d5790
float NuPadApplyCurve(float x) {
  if (!(x < 1.0f))
    x = 1.0f;
  int i = 0;
  while (g_nuPadCurve[i].x < x)
    i++;
  return g_nuPadCurve[i].y;
}

// FUNCTION: LEGOBATMAN 0x006d57e0
void NuPadSetStatus(int slot, int state) {
  int pad = g_nuPadUnk0aecb64[slot].value;
  if (pad >= 0) {
    if (state)
      g_nuPads[pad].i4 = slot;
    else
      g_nuPads[pad].i4 = -1;
  }
  if (state == 1) {
    if (!g_nuPadUnk0b038f8)
      g_nuPadUnk099f2d8 = pad;
    g_nuPadUnk0b038f8 = 1;
  }
  g_nuPadUnk0aecb64[slot].valid = state;
}

// FUNCTION: LEGOBATMAN 0x006d5850
void NuPadSetConnected(int pad, char connected) {
  g_nuPads[pad].connected = connected;
}

// FUNCTION: LEGOBATMAN 0x006d5870
int NuPadGetFirstActivePad(void) { return g_nuPadUnk099f2d8; }

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d5880
void NuPadProcessReadData(NUGENERICPAD *pad) {
  float ramp_rate_normal;

  pad->digital_buttons_pressed =
      (pad->digital_buttons ^ pad->digital_buttons_prev) & pad->digital_buttons;
  pad->digital_buttons_released =
      (pad->digital_buttons ^ pad->digital_buttons_prev) &
      pad->digital_buttons_prev;
  pad->digital_buttons_prev = pad->digital_buttons;

  pad->digital_left_x = pad->analog_left_x - ANALOG_CENTER;
  pad->digital_left_y = ANALOG_CENTER - pad->analog_left_y;
  pad->digital_right_x = pad->analog_right_x - ANALOG_CENTER;
  pad->digital_right_y = ANALOG_CENTER - pad->analog_right_y;

  if (pad->deadzone != 0) {
    DeadZoneValueXY(&pad->digital_left_x, &pad->digital_left_y, pad->deadzone);
    DeadZoneValueXY(&pad->digital_right_x, &pad->digital_right_y,
                    pad->deadzone);
    pad->analog_left_x = pad->digital_left_x + ANALOG_CENTER;
    pad->analog_left_y = ANALOG_CENTER - pad->digital_left_y;
    pad->analog_right_x = pad->digital_right_x + ANALOG_CENTER;
    pad->analog_right_y = ANALOG_CENTER - pad->digital_right_y;
  }

  pad->left_x_normal = (float)pad->digital_left_x;
  pad->left_y_normal = (float)pad->digital_left_y;
  pad->left_x_normal /= 128.0f;
  pad->left_y_normal /= 128.0f;

  if (pad->left_x_normal > 0.0f)
    pad->left_x_normal =
        NUPAD_MAX(0.0f, pad->left_x_normal - pad->left_x_unknown2);
  if (pad->left_x_normal < 0.0f)
    pad->left_x_normal =
        NUPAD_MIN(0.0f, pad->left_x_normal + pad->left_x_unknown2);
  if (pad->left_y_normal > 0.0f)
    pad->left_y_normal =
        NUPAD_MAX(0.0f, pad->left_y_normal - pad->left_y_unknown2);
  if (pad->left_y_normal < 0.0f)
    pad->left_y_normal =
        NUPAD_MIN(0.0f, pad->left_y_normal + pad->left_y_unknown2);

  pad->right_x_normal = (float)pad->digital_right_x;
  pad->right_y_normal = (float)pad->digital_right_y;
  pad->right_x_normal /= 128.0f;
  pad->right_y_normal /= 128.0f;

  if (pad->right_x_normal > 0.0f)
    pad->right_x_normal =
        NUPAD_MAX(0.0f, pad->right_x_normal - pad->right_x_unknown2);
  if (pad->right_x_normal < 0.0f)
    pad->right_x_normal =
        NUPAD_MIN(0.0f, pad->right_x_normal + pad->right_x_unknown2);
  if (pad->right_y_normal > 0.0f)
    pad->right_y_normal =
        NUPAD_MAX(0.0f, pad->right_y_normal - pad->right_y_unknown2);
  if (pad->right_y_normal < 0.0f)
    pad->right_y_normal =
        NUPAD_MIN(0.0f, pad->right_y_normal + pad->right_y_unknown2);

  if ((pad->analog_button_flags & 1) != 0) {
    pad->analog_left_pad_left = pad->unknown_7c;
    pad->analog_left_pad_right = pad->unknown_7d;
    pad->analog_left_pad_up = pad->unknown_7e;
    pad->analog_left_pad_down = pad->unknown_7f;
  } else {
    ramp_rate_normal = ramp_rate / 30.0f;

    if ((pad->digital_buttons & 0x1000) != 0)
      pad->left_up_ramp = NUPAD_MIN(1.0f, pad->left_up_ramp + ramp_rate_normal);
    else
      pad->left_up_ramp = 0.0f;
    if ((pad->digital_buttons & 0x4000) != 0)
      pad->left_down_ramp =
          NUPAD_MIN(1.0f, pad->left_down_ramp + ramp_rate_normal);
    else
      pad->left_down_ramp = 0.0f;
    if ((pad->digital_buttons & 0x8000) != 0)
      pad->left_left_ramp =
          NUPAD_MIN(1.0f, pad->left_left_ramp + ramp_rate_normal);
    else
      pad->left_left_ramp = 0.0f;
    if ((pad->digital_buttons & 0x2000) != 0)
      pad->left_right_ramp =
          NUPAD_MIN(1.0f, pad->left_right_ramp + ramp_rate_normal);
    else
      pad->left_right_ramp = 0.0f;

    pad->analog_left_pad_left = NuPadApplyCurve(pad->left_left_ramp) * 255.0f;
    pad->analog_left_pad_right = NuPadApplyCurve(pad->left_right_ramp) * 255.0f;
    pad->analog_left_pad_up = NuPadApplyCurve(pad->left_up_ramp) * 255.0f;
    pad->analog_left_pad_down = NuPadApplyCurve(pad->left_down_ramp) * 255.0f;
  }

  if ((pad->analog_button_flags & 2) != 0) {
    pad->unknown_82 = pad->unknown_80;
    pad->unknown_83 = pad->unknown_81;
  } else {
    pad->unknown_82 = 0x7f;
    pad->unknown_83 = 0x7f;
  }
}

// FUNCTION: LEGOBATMAN 0x006d5c90
int NuPadGetMaxGamePads(void) { return g_nuPadUnk099f2dc; }

// FUNCTION: LEGOBATMAN 0x006d5ca0
void NuPadUnk006d5ca0(int value) { g_nuPadUnk099f2dc = value; }

// FUNCTION: LEGOBATMAN 0x006d5cb0
void NuPadMapPortToPS2Port(int pad, int port) {
  if (g_nuPadUnk0aecb64[pad].value >= 0)
    g_nuPads[g_nuPadUnk0aecb64[pad].value].i4 = -1;
  g_nuPadUnk0aecb64[pad].value = port;
  g_nuPads[port].i4 = pad;
  g_nuPads[port].i14 = 0;
}

// FUNCTION: LEGOBATMAN 0x006d5d00
void NuPadMapPlayerToPort(int player, int port) {
  if (port >= 0) {
    PcInput_DisableAllKeyboards();
    NuPadSetStatus(player, 0);
    NuPadMapPortToPS2Port(player, port);
    NuPadSetStatus(player, 1);
    PlayerLastPort[player] = port;
    PcInput_EnableKeyboards(PlayerLastPort, 8);
  } else {
    NuPadSetStatus(player, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006d5df0
int NuPadGetPort(int i) {
  if (g_nuPadUnk0aecb64[i].valid)
    return g_nuPadUnk0aecb64[i].value;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006d5e10
int NuPadGetPlayer(int pad) {
  int result = -1;
  if (g_nuPads[pad].connected)
    result = g_nuPads[pad].i4;
  return result;
}

// FUNCTION: LEGOBATMAN 0x006d5e30
int NuPadPortUsedByPlayer(int port) {
  int i;
  for (i = 0; i < 3; i++) {
    if (g_nuPadUnk0aecb64[i].valid && g_nuPadUnk0aecb64[i].value == port)
      return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d5e60
void NuPadInit(void) {
  int i;

  memset(g_nuPads, 0, sizeof(g_nuPads));
  for (i = 0; i < 16; i++) {
    g_nuPads[i].i4 = -1;
    NuPadInitPS(&g_nuPads[i]);
  }
  for (i = 0; i < 3; i++) {
    g_nuPadUnk0aecb64[i].valid = 0;
    g_nuPadUnk0aecb64[i].pad = -1;
    g_nuPadUnk0aecb64[i].value = -1;
  }
  g_nuPadUnk0b038f8 = 0;
}

// FUNCTION: LEGOBATMAN 0x006d5ee0
void NuPadSetDirectMappingState(int state) { g_nuPadUnk0b038f4 = state; }

// FUNCTION: LEGOBATMAN 0x006d5ef0
int NuPadRead(NUPAD *pad) {
  int port;

  if (g_nuPadUnk0aecb64[pad->port].value != -1 ||
      (g_nuPadUnk0b038f4 && ((NUGENERICPAD *)g_nuPads)[pad->port].is_valid)) {
    if (g_nuPadUnk0b038f4 != 0)
      port = pad->port;
    else
      port = g_nuPadUnk0aecb64[pad->port].value;

    pad->analog_left_x = ((NUGENERICPAD *)g_nuPads)[port].analog_left_x;
    pad->analog_left_y = ((NUGENERICPAD *)g_nuPads)[port].analog_left_y;
    pad->analog_right_x = ((NUGENERICPAD *)g_nuPads)[port].analog_right_x;
    pad->analog_right_y = ((NUGENERICPAD *)g_nuPads)[port].analog_right_y;
    pad->analog_l1 = ((NUGENERICPAD *)g_nuPads)[port].analog_l1;
    pad->analog_l2 = ((NUGENERICPAD *)g_nuPads)[port].analog_l2;
    pad->analog_r1 = ((NUGENERICPAD *)g_nuPads)[port].analog_r1;
    pad->analog_r2 = ((NUGENERICPAD *)g_nuPads)[port].analog_r2;
    pad->digital_buttons = ((NUGENERICPAD *)g_nuPads)[port].digital_buttons;
    pad->digital_buttons_pressed =
        ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_pressed;
    pad->digital_buttons_released =
        ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_released;
    pad->digital_buttons_prev =
        ((NUGENERICPAD *)g_nuPads)[port].digital_buttons_prev;
    pad->has_analog_buttons =
        ((NUGENERICPAD *)g_nuPads)[port].analog_button_flags;
    pad->deadzone = ((NUGENERICPAD *)g_nuPads)[port].deadzone;
    pad->digital_left_x = ((NUGENERICPAD *)g_nuPads)[port].digital_left_x;
    pad->digital_left_y = ((NUGENERICPAD *)g_nuPads)[port].digital_left_y;
    pad->digital_right_x = ((NUGENERICPAD *)g_nuPads)[port].digital_right_x;
    pad->digital_right_y = ((NUGENERICPAD *)g_nuPads)[port].digital_right_y;
    pad->left_x_normal = ((NUGENERICPAD *)g_nuPads)[port].left_x_normal;
    pad->left_y_normal = ((NUGENERICPAD *)g_nuPads)[port].left_y_normal;
    pad->left_x_unknown = ((NUGENERICPAD *)g_nuPads)[port].left_x_unknown;
    pad->left_y_unknown = ((NUGENERICPAD *)g_nuPads)[port].left_y_unknown;
    pad->left_x_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].left_x_unknown2;
    pad->left_y_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].left_y_unknown2;
    pad->right_x_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].right_x_unknown2;
    pad->right_y_unknown2 = ((NUGENERICPAD *)g_nuPads)[port].right_y_unknown2;
    pad->right_x_normal = ((NUGENERICPAD *)g_nuPads)[port].right_x_normal;
    pad->right_y_normal = ((NUGENERICPAD *)g_nuPads)[port].right_y_normal;
    pad->right_x_unknown = ((NUGENERICPAD *)g_nuPads)[port].right_x_unknown;
    pad->right_y_unknown = ((NUGENERICPAD *)g_nuPads)[port].right_y_unknown;
    pad->analog_left_pad_left =
        ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_left;
    pad->analog_left_pad_right =
        ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_right;
    pad->analog_left_pad_up =
        ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_up;
    pad->analog_left_pad_down =
        ((NUGENERICPAD *)g_nuPads)[port].analog_left_pad_down;
    pad->unknown_b0 = ((NUGENERICPAD *)g_nuPads)[port].unknown_82;
    pad->unknown_b1 = ((NUGENERICPAD *)g_nuPads)[port].unknown_83;
    pad->is_valid = ((NUGENERICPAD *)g_nuPads)[port].is_valid;
    return pad->is_valid;
  }

  pad->is_valid = 0;
  pad->digital_buttons = 0;
  pad->digital_buttons_pressed = 0;
  pad->digital_buttons_released = 0;
  pad->digital_buttons_prev = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d6100
void NuPadSetMotors(int *slot) {
  if (g_nuPadUnk0b038f4) {
    int pad = *slot;
    if (g_nuPads[pad].connected) {
      NuPadSetMotorsPS(pad);
      return;
    }
  }
  int pad = g_nuPadUnk0aecb64[*slot].value;
  if (pad != -1)
    NuPadSetMotorsPS(pad);
}

// FUNCTION: LEGOBATMAN 0x006d6150
void NuPadResetState(int keep) {
  g_nuPadUnk0b038f8 = 0;
  g_nuPadUnk099f2d8 = -1;
  g_nuPadUnk0aecb64[0].value = -1;
  g_nuPadUnk0aecb64[1].value = -1;
  if (!keep) {
    g_nuPads[0].i14 = 0;
    g_nuPads[0].i1c = 0;
    g_nuPads[0].i10 = 0;
    g_nuPads[1].i14 = 0;
    g_nuPads[1].i1c = 0;
    g_nuPads[1].i10 = 0;
    g_nuPads[2].i14 = 0;
    g_nuPads[2].i1c = 0;
    g_nuPads[2].i10 = 0;
    g_nuPads[3].i14 = 0;
    g_nuPads[3].i1c = 0;
    g_nuPads[3].i10 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d61b0
void NuPadRecordStart(void) { nuapi.pad_record.is_recording = 1; }

// FUNCTION: LEGOBATMAN 0x006d61c0
void NuPadRecordEndFrame(void) {
  if (nuapi.pad_record.is_recording)
    nuapi.pad_record.is_recording = 0;
  switch (nuapi.pad_record.mode) {
  case 1:
    *nuapi.pad_record.record.f32_ptr = nuapi.frametime;
    nuapi.pad_record.record.f32_ptr++;
    if (nuapi.pad_record.record.f32_ptr >
        ((f32 *)nuapi.pad_record.buf_end) - 0x610)
      nuapi.pad_record.mode = 0;
    break;
  case 2:
    if (nuapi.pad_record.record.f32_ptr == ((f32 *)nuapi.pad_record.buf_end)) {
      nuapi.pad_record.mode = 0;
    } else {
      nuapi.frametime = *nuapi.pad_record.record.f32_ptr;
      nuapi.pad_record.record.f32_ptr++;
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006d6230
void NuPadRecordPlay(NUGENERICPAD *pad) {
  VARIPTR *record_ptr;

  if (pad->is_valid && nuapi.pad_record.mode == 2 &&
      (pad->digital_buttons & nuapi.pad_record.end_play_buttons) != 0) {
    nuapi.pad_record.mode = 0;
  }

  if (pad->is_valid && nuapi.pad_record.mode == 1 &&
      (pad->digital_buttons & nuapi.pad_record.end_record_buttons) != 0) {
    nuapi.pad_record.should_end = 1;
  }

  record_ptr = (VARIPTR *)&nuapi.pad_record.record.f32_ptr;

  switch (nuapi.pad_record.mode) {
  case 1:
    *record_ptr->u32_ptr++ = pad->is_valid;
    if (pad->is_valid) {
      *record_ptr->u8_ptr++ = pad->analog_left_x;
      *record_ptr->u8_ptr++ = pad->analog_left_y;
      *record_ptr->u8_ptr++ = pad->analog_right_x;
      *record_ptr->u8_ptr++ = pad->analog_right_y;
      *record_ptr->u8_ptr++ = pad->analog_l1;
      *record_ptr->u8_ptr++ = pad->analog_l2;
      *record_ptr->u8_ptr++ = pad->analog_r1;
      *record_ptr->u8_ptr++ = pad->analog_r2;
      *record_ptr->u32_ptr++ = pad->digital_buttons;
    }
    break;
  case 2:
    pad->is_valid = *record_ptr->u32_ptr++;
    if (pad->is_valid) {
      pad->analog_left_x = *record_ptr->u8_ptr++;
      pad->analog_left_y = *record_ptr->u8_ptr++;
      pad->analog_right_x = *record_ptr->u8_ptr++;
      pad->analog_right_y = *record_ptr->u8_ptr++;
      pad->analog_l1 = *record_ptr->u8_ptr++;
      pad->analog_l2 = *record_ptr->u8_ptr++;
      pad->analog_r1 = *record_ptr->u8_ptr++;
      pad->analog_r2 = *record_ptr->u8_ptr++;
      pad->digital_buttons = *record_ptr->u32_ptr++;
    }
    break;
  default:
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006d6430
void NuPadRecordSetPlayEndButtons(int buttons) {
  nuapi.pad_record.end_play_buttons = buttons;
}

// FUNCTION: LEGOBATMAN 0x006d6440
void NuPadRecordSetRecordEndButtons(int buttons) {
  nuapi.pad_record.end_record_buttons = buttons;
}

// FUNCTION: LEGOBATMAN 0x006d6450
void SavePadRecord(void) {}

// FUNCTION: LEGOBATMAN 0x006d6460
void SetPadRecPtr(void) {}

// FUNCTION: LEGOBATMAN 0x006d6470
void InitPadPlayRecord(void) {}

// FUNCTION: LEGOBATMAN 0x006de440
void NuPadUpdatePads(void) {
  int max_interface_devices;
  int max_game_pads;
  int i;
  int j;
  int has_active_pad;
  int prev;

  max_interface_devices = NuPad_Interface_GetMaxDevices();
  max_game_pads = NuPadGetMaxGamePads();

  if (GetUnk009d08d0() == g_nuPadUnk0b03940)
    return;
  g_nuPadUnk0b03940 = GetUnk009d08d0();

  for (i = 0; i < max_interface_devices; i++) {
    SCANNED[i].is_valid = NuPadReadOutputs(
        i, &SCANNED[i].analog_left_x, &SCANNED[i].analog_left_y,
        &SCANNED[i].analog_right_x, &SCANNED[i].analog_right_y,
        &SCANNED[i].analog_l1, &SCANNED[i].analog_l2, &SCANNED[i].analog_r1,
        &SCANNED[i].analog_r2, &SCANNED[i].digital_buttons,
        &SCANNED[i].unknown_7c, &SCANNED[i].analog_button_flags);
    NuPadRecordPlay(SCANNED + i);
    if (SCANNED[i].is_valid)
      SCANNED[i].deadzone = NuPadGetDeadzoneByPortPS(i);
    NuPadProcessReadData(SCANNED + i);
  }

  if (nuapi.pad_record.should_end == 1) {
    switch (nuapi.pad_record.mode) {
    case 1:
      Unk006ddca0(nuapi.pad_record.filepath);
      break;
    case 2:
      nuapi.pad_record.mode = 0;
      nuapi.pad_record.record.f32_ptr = (float *)nuapi.pad_record.buf_start;
      break;
    }
    nuapi.pad_record.should_end = 0;
  }

  for (i = 0; i < max_interface_devices; i++) {
    has_active_pad = 0;
    for (j = 0; j < max_game_pads; j++) {
      if (g_nuPadUnk0aecb64[j].valid && i == g_nuPadUnk0aecb64[j].value)
        has_active_pad = 1;
    }
    if (has_active_pad)
      continue;
    SCANNED[i].mapped_to_pad = -1;
  }

  if (!g_nuPadUnk0b038f8) {
    g_nuPadUnk0aecb64[0].value = -1;
    for (j = 0; j < max_interface_devices; j++) {
      if (SCANNED[j].is_valid) {
        if (g_nuPadUnk0aecb64[0].value == -1) {
          g_nuPadUnk0aecb64[0].value = j;
          SCANNED[j].mapped_to_pad = 0;
        }
        if (SCANNED[j].digital_buttons != 0 ||
            SCANNED[j].analog_left_x != ANALOG_CENTER ||
            SCANNED[j].analog_left_y != ANALOG_CENTER ||
            SCANNED[j].analog_right_x != ANALOG_CENTER ||
            SCANNED[j].analog_right_y != ANALOG_CENTER) {
          g_nuPadUnk0aecb64[0].value = j;
          SCANNED[j].mapped_to_pad = 0;
          if ((SCANNED[j].digital_buttons_pressed & 0x840) != 0)
            return;
        }
      }
    }
  } else {
    for (i = 0; i < max_game_pads; i++) {
      if (g_nuPadUnk0aecb64[i].valid == 1 &&
          !SCANNED[g_nuPadUnk0aecb64[i].value].is_valid) {
        for (j = 0; j < max_interface_devices; j++) {
          if (SCANNED[j].is_valid &&
              (SCANNED[j].digital_buttons_pressed & 0x800) != 0 &&
              (SCANNED[j].mapped_to_pad == -1 ||
               !g_nuPadUnk0aecb64[SCANNED[j].mapped_to_pad].valid)) {
            g_nuPadUnk0aecb64[i].value = j;
            SCANNED[j].mapped_to_pad = i;
            SCANNED[j].digital_buttons_pressed = 0;
            goto next;
          }
        }
      }

      if (!g_nuPadUnk0aecb64[i].valid) {
        g_nuPadUnk0aecb64[i].value = -1;
        if (g_nuPadUnk0aecb64[0].valid + g_nuPadUnk0aecb64[1].valid == 0) {
          if (i == 0) {
            for (j = 0; j < max_interface_devices; j++) {
              if (SCANNED[j].mapped_to_pad != -1 &&
                  g_nuPadUnk0aecb64[SCANNED[j].mapped_to_pad].valid == 1)
                continue;
              SCANNED[j].mapped_to_pad = -1;
            }
          }
        } else {
          for (j = 0; j < max_interface_devices; j++) {
            if (SCANNED[j].mapped_to_pad != -1 &&
                g_nuPadUnk0aecb64[SCANNED[j].mapped_to_pad].valid == 1)
              continue;
            SCANNED[j].mapped_to_pad = -1;
          }
        }

        prev = -1;
        for (j = 0; j < max_interface_devices; j++) {
          if (SCANNED[j].mapped_to_pad == -1 && SCANNED[j].is_valid) {
            g_nuPadUnk0aecb64[i].value = j;
            SCANNED[j].mapped_to_pad = i;
            if (prev >= 0)
              SCANNED[prev].mapped_to_pad = -1;
            prev = j;
            if (SCANNED[j].digital_buttons != 0 ||
                SCANNED[j].analog_left_x != ANALOG_CENTER ||
                SCANNED[j].analog_left_y != ANALOG_CENTER ||
                SCANNED[j].analog_right_x != ANALOG_CENTER ||
                (SCANNED[j].digital_buttons_pressed & 0x840) != 0)
              break;
          }
        }
      }
    next:;
    }
  }
}

// Saves a finished pad recording (size, data, 0xe0f trailer) to filepath.
// FUNCTION: LEGOBATMAN 0x006ddca0
void Unk006ddca0(char *filepath) {
  if (nuapi.pad_record.mode == 1 &&
      nuapi.pad_record.record.u8_ptr != nuapi.pad_record.buf_start) {
    if (filepath != 0) {
      int file = NuFileOpen(filepath, 1);
      if (file != 0) {
        int size = nuapi.pad_record.record.u8_ptr - nuapi.pad_record.buf_start;
        unsigned char *start = nuapi.pad_record.buf_start;
        NuFileWriteInt(file, size);
        NuFileWrite(file, start, size);
        NuFileWriteUnsignedInt(file, 0xe0f);
        NuFileClose(file);
      }
    }
    nuapi.pad_record.should_end = 0;
    nuapi.pad_record.mode = 0;
  }
}

// Ends recording (saving it) or playback.
// FUNCTION: LEGOBATMAN 0x006ddd30
void Unk006ddd30(void) {
  switch (nuapi.pad_record.mode) {
  case 1:
    Unk006ddca0(nuapi.pad_record.filepath);
    break;
  case 2:
    nuapi.pad_record.mode = 0;
    nuapi.pad_record.record.u8_ptr = nuapi.pad_record.buf_start;
    break;
  }
  nuapi.pad_record.should_end = 0;
}

// FUNCTION: LEGOBATMAN 0x006e0530
void NuPadRecordLoad(char *filepath, VARIPTR *buffer, VARIPTR end) {
  nuapi.pad_record.mode = 0;
  if (filepath != 0) {
    int file = NuFileOpenDF(filepath, 0, curr_dat, 0);
    if (file != 0) {
      int size;
      {
        int value;
        NuFileRead(file, &value, 4);
        size = value;
      }
      nuapi.pad_record.record.u8_ptr = (unsigned char *)NuMemAllocFn(
          size + 4, SOURCE_DIR "\\nu2api\\nucore\\nupad_gen.cpp", 0x433);
      nuapi.pad_record.record.u8_ptr =
          (unsigned char *)(((unsigned int)nuapi.pad_record.record.u8_ptr + 3) &
                            ~3);
      if (nuapi.pad_record.record.u8_ptr == 0) {
        Unk006d24b0();
        return;
      }
      nuapi.pad_record.buf_start = nuapi.pad_record.record.u8_ptr;
      NuFileRead(file, nuapi.pad_record.record.u8_ptr, size);
      NuFileClose(file);
      nuapi.pad_record.buf_end = nuapi.pad_record.record.u8_ptr + size;
      nuapi.pad_record.mode = 2;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e05d0
void NuPadRecordInit(int mode, char *filepath, VARIPTR *buffer, VARIPTR end,
                     int size) {
  switch (mode) {
  default:
    nuapi.pad_record.mode = 0;
    break;
  case 1:
    nuapi.pad_record.mode = 1;
    nuapi.pad_record.record.u8_ptr = (unsigned char *)NuMemAllocFn(
        size + 4, SOURCE_DIR "\\nu2api\\nucore\\nupad_gen.cpp", 0x462);
    nuapi.pad_record.record.u8_ptr =
        (unsigned char *)(((unsigned int)nuapi.pad_record.record.u8_ptr + 3) &
                          ~3);
    nuapi.pad_record.buf_start = nuapi.pad_record.record.u8_ptr;
    nuapi.pad_record.buf_end = nuapi.pad_record.record.u8_ptr + size;
    nuapi.pad_record.filepath = filepath;
    break;
  case 2:
    NuPadRecordLoad(filepath, buffer, end);
    nuapi.pad_record.filepath = filepath;
    break;
  }
}
