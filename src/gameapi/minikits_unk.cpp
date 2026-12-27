// gameapi/minikits_unk.cpp: placed by tools/new.py; file name unproven.
// from saga legoapi/items/collect/minikits.cpp

#include "../nu2api/nucore/common.h"
#include "gamemsg_unk.h"
#include <stddef.h>

#include "../nu2api/numath/nuvec.h"

#include "../nu2api/nu3d/nuspecial.h"

struct GAMEMESSAGE_s {
  char *text;
  char text_buffer[0x78];
  NUVEC position_a; // 0x7c
  NUVEC target_position;
  NUVEC position;
  NUVEC start_position;
  f32 field_0xac;
  f32 target_scale;
  f32 field_0xb4;
  f32 field_0xb8;
  f32 elapsed;
  f32 duration;
  f32 field_0xc4;
  f32 field_0xc8;
  f32 field_0xcc;
  f32 field_0xd0;
  f32 field_0xd4;
  u32 flags;
  u32 score;
  u16 field_0xe0;
  u16 rotation_y;
  u16 field_0xe4;
  u16 icon;
  union {
    NUVEC color;
    nuhspecial_s
        special; // model messages store a handle, not three float coordinates
    struct {
      u32 color1;
      u32 color2;
      u32 color3;
    };
  };
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  u8 active;
  u8 field_0xf9;
  u8 field_0xfa;
  u8 field_0xfb;
  u8 field_0xfc;
  i8 player_index;
  union {
    u8 field_0xfe;
    u8 target_type;
  };
  u8 field_0xff;
  void (*delay_fn)(GAMEMESSAGE_s *);
  void (*tick_fn)(GAMEMESSAGE_s *);
  void (*update_fn)(GAMEMESSAGE_s *);
  void (*draw_callback)(GAMEMESSAGE_s *, NUVEC *, f32);
  void (*end_fn)(GAMEMESSAGE_s *);
};

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

ADDGAMEMSG AddGameMsg_Default = {NULL, &v000, &v000, 1.0f, 1.0f, 0xff, 0xff,
                                 0xff, 0x80,  0,     1.0f, 0.0f, 0,    -1,
                                 NULL, 0,     0.0f,  0.0f, NULL, NULL, NULL,
                                 NULL, NULL,  -1,    0,    0xff};

// GLOBAL: LEGOBATMAN 0x00a9580c
extern char *LEGOASCII_BIGARROW;

// GLOBAL: LEGOBATMAN 0x0095eb6c
extern char *txt_UNKNOWN;

void GameMsg_Draw_MiniKitDetector(struct MiniKitMsg *message,
                                  struct nuvec_s *position, f32 scale);

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);

// FUNCTION: LEGOBATMAN 0x00635ab0
void MiniKitDetector(nuvec_s *position) {
  ADDGAMEMSG message = AddGameMsg_Default;
  message.text = LEGOASCII_BIGARROW != NULL ? LEGOASCII_BIGARROW : txt_UNKNOWN;
  message.position = position;
  message.flags = 0x40083;
  message.scale = 0.6f;
  message.b4f = 4;
  message.draw_fn = reinterpret_cast<void *>(GameMsg_Draw_MiniKitDetector);
  AddGameMsg(&message);
}
