#pragma once
// The parameter block of AddGameMsg (gameapi/gamemessages_unk.cpp).

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GAMEMESSAGE_s;

typedef struct ADDGAMEMSG_s {
  char *text;                        // 0x00
  nuvec_s *position;                 // 0x04
  nuvec_s *target_position;          // 0x08
  f32 scale;                         // 0x0c
  f32 target_scale;                  // 0x10
  u8 red;                            // 0x14
  u8 green;                          // 0x15
  u8 blue;                           // 0x16
  u8 alpha;                          // 0x17
  u32 flags;                         // 0x18
  f32 duration;                      // 0x1c
  f32 delay;                         // 0x20
  u16 field_0x24;                    // 0x24
  i16 icon;                          // 0x26
  nuhspecial_s *special;             // 0x28
  u32 score;                         // 0x2c
  f32 c4;                            // 0x30
  f32 c8;                            // 0x34
  void (*delay_fn)(GAMEMESSAGE_s *); // 0x38, called when the delay expires
  void (*tick_fn)(GAMEMESSAGE_s *);  // 0x3c, called by UpdateGameMessages
  void (*update_fn)(
      GAMEMESSAGE_s *);            // 0x40, position adjustment during drawing
  void *draw_fn;                   // 0x44
  void (*end_fn)(GAMEMESSAGE_s *); // 0x48
  i8 player;                       // 0x4c
  u8 allow_temp;
  u8 b4e;
  u8 b4f;
} ADDGAMEMSG;
