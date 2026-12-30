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

// One message on the screen, GameMsgs[128].
struct GAMEMESSAGE_s {
  char *text;              // 0x00, NULL: text_buffer
  char text_buffer[0x78];  // 0x04
  nuvec_s position_a;      // 0x7c
  nuvec_s target_position; // 0x88
  nuvec_s position;        // 0x94
  nuvec_s start_position;  // 0xa0
  f32 scale_initial;       // 0xac
  f32 target_scale;        // 0xb0
  f32 scale_start;         // 0xb4
  f32 scale_current;       // 0xb8
  f32 elapsed;             // 0xbc
  f32 duration;            // 0xc0
  f32 c4;                  // 0xc4
  f32 c8;                  // 0xc8
  f32 scale_multiplier;    // 0xcc
  f32 delay;               // 0xd0
  f32 clamp;               // 0xd4, how far from the centre it may be drawn
  u32 flags;               // 0xd8
  u32 score;               // 0xdc
  u16 rotation_x;          // 0xe0
  u16 rotation_y;          // 0xe2
  u16 rotation_z;          // 0xe4
  u16 icon;                // 0xe6
  nuhspecial_s special;    // 0xe8
  u8 red;                  // 0xf4
  u8 green;                // 0xf5
  u8 blue;                 // 0xf6
  u8 alpha;                // 0xf7
  u8 start_alpha;          // 0xf8
  u8 pad_f9;
  u16 rotation_speed; // 0xfa
  u8 active;          // 0xfc
  u8 has_start;       // 0xfd
  u8 expired;         // 0xfe
  u8 behind_camera;   // 0xff
  u8 alignment;       // 0x100
  i8 player_index;    // 0x101, 0/1 = that player's pad, else all players
  i8 type;            // 0x102
  u8 temporary;       // 0x103
  void (*delay_fn)(GAMEMESSAGE_s *);                // 0x104
  void (*tick_fn)(GAMEMESSAGE_s *);                 // 0x108
  void (*update_fn)(GAMEMESSAGE_s *);               // 0x10c
  void (*draw_fn)(GAMEMESSAGE_s *, nuvec_s *, f32); // 0x110
  void (*end_fn)(GAMEMESSAGE_s *);                  // 0x114
};
