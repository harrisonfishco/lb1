#pragma once
// Gamepad state (nucore/nupad_gen.cpp).

// LB layout of NUPAD (saga nupad.h), from NuPadRead.
typedef struct nupad_s {
  int port;  // 0x00
  int slot;  // 0x04
  int stage; // 0x08
  unsigned char unknown_0c[0x10 - 0xc];
  int digital_left_x;
  int digital_left_y;
  int digital_right_x;
  int digital_right_y;
  float left_x_normal;
  float left_y_normal;
  float left_x_unknown;
  float left_y_unknown;
  float left_x_unknown2;
  float left_y_unknown2;
  float right_x_normal;
  float right_y_normal;
  float right_x_unknown;
  float right_y_unknown;
  float right_x_unknown2;
  float right_y_unknown2;
  unsigned char unknown_50[0x70 - 0x50];
  unsigned int digital_buttons;
  unsigned int digital_buttons_prev;
  unsigned int digital_buttons_pressed;
  unsigned int digital_buttons_released;
  int has_analog_sticks : 1;
  int has_analog_buttons : 1;
  int is_valid : 1;
  unsigned char unknown_84[0x88 - 0x84];
  char deadzone;
  unsigned char unknown_89[0x90 - 0x89];
  unsigned char analog_right_x;
  unsigned char analog_right_y;
  unsigned char analog_left_x;
  unsigned char analog_left_y;
  unsigned char analog_left_pad_right;
  unsigned char analog_left_pad_left;
  unsigned char analog_left_pad_up;
  unsigned char analog_left_pad_down;
  unsigned char unknown_98[0x9c - 0x98];
  unsigned char analog_l1;
  unsigned char analog_r1;
  unsigned char analog_l2;
  unsigned char analog_r2;
  unsigned char unknown_b0;
  unsigned char unknown_b1;
  unsigned char unknown_a2[0xa4 - 0xa2];
} NUPAD;
