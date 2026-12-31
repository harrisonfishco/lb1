#pragma once
// gameapi/securitydoor_unk.h: SECURITYDOOR_s, a security door, or anything else
// a guard behind it opens (SecurityDoors_*). Its matrices are in the order of
// SECURITYDOORTYPE_s::parts. Names ours.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "anim_unk.h"

struct GameObject_s;

typedef struct SECURITYDOOR_s { // size 0x1d0
  numtx_s parts[5];             // 0x00
  char name[0x10];              // 0x140
  nuvec_s position;             // 0x150
  GameObject_s *visitor;        // 0x15c, who stands in front of it
  i16 plats[5];                 // 0x160, -1 = none
  i16 y_rotation;               // 0x16a
  union {
    u16 flags; // 0x16c
    struct {
      u16 active : 1;  // bit 0
      u16 visible : 1; // bit 1
      u16 open : 1;    // bit 2
      u16 drawn : 1;   // bit 3
      u16 b4 : 1;
      u16 b5 : 1;
      u16 target_effect : 1;  // bit 6
      u16 b7 : 1;             // bit 7, cleared every frame
      u16 b8 : 1;             // bit 8, cleared every frame
      u16 player_visitor : 1; // bit 9, a player opened it
    };
  };
  u16 state;             // 0x16e, 0 = shut, 8 = fully open
  u16 target_y_rotation; // 0x170
  u16 pad172;
  nuvec_s target_position;    // 0x174, where the visitor stands
  nuvec_s guard_head;         // 0x180
  u16 target_x_rotation;      // 0x18c
  u16 target_z_rotation;      // 0x18e
  f32 frame;                  // 0x190
  MINIANIMPACKET_s animation; // 0x194, of the guard
  i16 guard_id;               // 0x1b8, a character, -1: none
  i8 type;                    // 0x1ba, into SecurityDoorTypes
  u8 pad1bb;
  f32 target_alpha;     // 0x1bc
  f32 target_frame;     // 0x1c0
  nuhspecial_s special; // 0x1c4
} SECURITYDOOR;
