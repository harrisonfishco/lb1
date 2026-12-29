#pragma once

#include "../nu2api/numath/nuvec.h"

struct GIZMOBLOWUP;
struct GIZTURRET_s;
struct gizobstacle_s;

// TCS layout, from saga-pc legoapi/items/base/apiobject.h
struct TORPEDOPACKET_s {       // size 0x88
  u8 count;                    // 0x00
  u8 flags;                    // 0x01
  u8 ricochet_count;           // 0x02
  u8 pickup_state;             // 0x03
  u8 target_type;              // 0x04
  u8 unknown_05[3];            // 0x05
  f32 pickup_timer;            // 0x08
  f32 ricochet_time;           // 0x0c
  f32 steal_timer;             // 0x10
  u32 pickup_data[5];          // 0x14
  u32 pickup_flags[5];         // 0x28
  nuvec_s pickup_positions[5]; // 0x3c
  nuvec_s ricochet_position;   // 0x78

  union { // size 0x4 by target_type (TORPEDO_TARGET_*)
    void *target;
    struct GIZMOBLOWUP *target_blowup;
    struct GIZTURRET_s *target_turret;
    struct gizobstacle_s *target_obstacle;
  }; // 0x84
};
