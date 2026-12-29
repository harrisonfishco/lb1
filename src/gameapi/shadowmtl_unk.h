// gameapi/shadowmtl_unk.h: the shadow material.

#pragma once

#include "../nu2api/nu2api_types.h"

struct SHADOWMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 1;
  u32 attrib20 : 3;
  u32 attrib23 : 9;
  u8 pad44[0x54 - 0x44];
  f32 f54; // 0x54
  f32 f58; // 0x58
  f32 f5c; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u16 w76; // 0x76
  u8 pad78[0x270 - 0x78];
  u32 flags270; // 0x270
};
