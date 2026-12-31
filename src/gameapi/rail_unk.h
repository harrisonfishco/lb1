// gameapi/rail_unk.h: the creatures that ride on rails
// (WORLDINFO_s::rail_sys), e.g. the minecarts.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "anim_unk.h"

struct GameObject_s;
struct nugspline_s;
struct WORLDINFO_s;

struct RAILCREATURE_s {      // size 0xa84
  nuhspecial_s special;      // 0x000, the track, its animation moves the cart
  nuhspecial_s last_special; // 0x00c, the track before it
  MINIANIMPACKET_s mini_anims[2]; // 0x018, driver, passenger
  numtx_s poi_mtx[2][20];         // 0x060, points of interest of the same two
  struct nugspline_s *spline;     // 0xa60, "rail_<n>"
  i32 object;                     // 0xa64, index in Obj, -1 = none
  i32 character_ids[2];           // 0xa68, driver, passenger
  f32 side;                       // 0xa70, -1..1
  f32 side_target;                // 0xa74
  f32 speed;                      // 0xa78
  f32 speed_target;               // 0xa7c
  union {
    u32 flags; // 0xa80
    struct {
      u32 in_use : 1;
      u32 jump : 1;
      u32 in_air : 1;
    };
  };
};

struct RAILSYS_s { // size 0x8
  RAILCREATURE_s *creatures;
  i16 max;   // 0x4, LEVELDATA_s::max_railcreatures
  i16 count; // 0x6
};

i32 RailSys_CreateRailCreature(RAILSYS_s *sys, GameObject_s *object,
                               i32 passenger);
void Rail_Reset(RAILSYS_s *sys);
void RailSys_Update(RAILSYS_s *sys, f32 blend);
void Rail_ClearRailSpecials(RAILSYS_s *sys, i32 index);
void Rail_SetRailSpecial(RAILSYS_s *sys, i32 index, nuhspecial_s *special);
void Rail_SetJump(RAILSYS_s *sys, i32 index, i32 on);
i32 Rail_GetRailId(RAILSYS_s *sys, GameObject_s *object);
