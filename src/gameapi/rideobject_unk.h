// gameapi/rideobject_unk.h: RIDEOBJECT_s, an obstacle a character can get on
// and control.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "gizobstacle_unk.h"

struct GameObject_s;

struct RIDEOBJECT_s {
  GIZOBSTACLE_s *obstacle;   // 0x00
  GIZOBSTACLE_s *controlled; // 0x04, what it moves, may be NULL
  GameObject_s *rider;       // 0x08
  f32 fc;                    // 0x0c
  f32 radius_sqr;            // 0x10
  nuhspecial_s *special;     // 0x14, where the rider is
  i32 ride_action;           // 0x18
  i32 get_on_action;         // 0x1c
  i32 get_off_action;        // 0x20
  u8 active;                 // 0x24
  u8 for_players;            // 0x25
  i16 rotation;              // 0x26
  u8 get_off_when_done;      // 0x28
  u8 pad29[3];
  nuvec_s offset; // 0x2c, from the special
};
