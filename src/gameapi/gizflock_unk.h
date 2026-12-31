#pragma once
// gameapi/gizflock_unk.h: sGizFlock, a flock of creatures (GizFlock_*): birds,
// rats and the bats of the sonar suit. sGizFlock, sGizFlockAntinode and
// sGizFlockSys are the original's names, the members ours.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "anim_unk.h"

struct nugscn_s;
struct nugspline_s;

typedef struct GIZFLOCKCREATURE_s { // size 0x38
  nuvec_s pos;                      // 0x00
  nuvec_s dir;                      // 0x0c
  f32 angle;                        // 0x18
  f32 speed;                        // 0x1c
  f32 dist2;                        // 0x20, to the creature being moved
  f32 frac;                         // 0x24, along the spline segment
  u8 flags;                         // 0x28, 1 alive, 2 finished
  u8 segment;                       // 0x29
  u8 pad2a[2];
  f32 turn;       // 0x2c
  f32 climb;      // 0x30
  f32 rest_timer; // 0x34
} GIZFLOCKCREATURE;

// A place a flock keeps away from, placed in the editor or added by the game.
typedef struct sGizFlockAntinode { // size 0x60
  nuvec_s pos;                     // 0x00
  nuvec_s v0c;                     // 0x0c
  f32 radius;                      // 0x18
  u8 type;                         // 0x1c
  u8 flags;                        // 0x1d, 1 moved to the end, 4 active
  u16 pad1e;
  u32 name[0x10]; // 0x20, characters (a char array gives its copies a cookie)
} GIZFLOCKANTINODE;

typedef struct GIZFLOCKSPLINE_s {
  nugspline_s *spline; // 0x00
  f32 *lengths;        // 0x04, of its segments
} GIZFLOCKSPLINE;

typedef struct sGizFlock {     // size 0x1d4
  char name[0x10];             // 0x00
  GIZFLOCKCREATURE *creatures; // 0x10
  u16 creature_count;          // 0x14
  u16 pad16;
  union {
    u32 flags; // 0x18
    struct {
      u32 flags_lo : 16;
      u32 extra_special : 1; // bit 16
      u32 char_special : 1;  // bit 17
      u32 flags_hi : 14;
    };
  };
  nuvec_s position; // 0x1c
  nuvec_s center;   // 0x28
  f32 turn_rate;    // 0x34
  f32 turn_max;     // 0x38
  f32 climb_rate;   // 0x3c
  f32 climb_max;    // 0x40
  f32 rest_min;     // 0x44
  f32 rest_max;     // 0x48
  f32 f4c;
  f32 f50;
  u16 crowd_count; // 0x54
  u16 pad56;
  f32 cohesion;             // 0x58
  f32 cohesion_radius;      // 0x5c
  f32 away_radius;          // 0x60
  f32 alignment;            // 0x64
  f32 alignment_radius;     // 0x68
  f32 max_speed;            // 0x6c
  f32 slow_factor;          // 0x70
  f32 scared_factor;        // 0x74
  f32 look_time;            // 0x78
  f32 radius;               // 0x7c
  f32 spawn_interval;       // 0x80
  f32 spawn_timer;          // 0x84
  u32 spawned_count;        // 0x88
  u32 finished_count;       // 0x8c
  f32 area_radius;          // 0x90
  nuvec_s area_size;        // 0x94
  f32 center_pull;          // 0xa0
  GIZFLOCKANTINODE *points; // 0xa4
  u16 point_count;          // 0xa8
  u16 padaa;
  GIZFLOCKSPLINE spline; // 0xac
  f32 spline_speed;      // 0xb4
  f32 spline_radius;     // 0xb8
  nuhspecial_s special;  // 0xbc
  f32 anim_speed;        // 0xc8
  f32 anim_time;         // 0xcc
  u16 char_id;           // 0xd0
  u16 padd2;
  MINIANIMPACKET_s packets[5]; // 0xd4
  f32 f188;
  f32 f18c;
  u8 trigger_type; // 0x190, 0: always on
  u8 trigger_mask; // 0x191, who triggers it
  u8 pad192[2];
  nuvec_s trigger_offset; // 0x194
  f32 trigger_radius;     // 0x1a0
  union {
    nuvec_s trigger_size; // 0x1a4
    struct {
      f32 trigger_size_x;
      f32 trigger_size_y;
      f32 trigger_size_z;
    };
  };
  nuvec_s trigger_position; // 0x1b0
  u16 hit_count;            // 0x1bc
  u16 pad1be;
  f32 min_dist;    // 0x1c0
  nuvec_s min_pos; // 0x1c4
  union {
    u16 state_flags; // 0x1d0
    struct {
      u16 visible : 1;
      u16 active : 1;      // bit 1
      u16 triggered : 1;   // bit 2
      u16 finished : 1;    // bit 3
      u16 has_trigger : 1; // bit 4
    };
  };
  u16 pad1d2;
} GIZFLOCK;

typedef struct GIZFLOCKEXTRASCENE_s {
  nugscn_s *scene; // 0x00
  f32 anim_speed;  // 0x04
} GIZFLOCKEXTRASCENE;

struct sGizFlockSys {
  GIZFLOCK *flocks; // 0x00
  u16 count;        // 0x04
  u16 pad6;
  GIZFLOCKCREATURE *creatures; // 0x08
  GIZFLOCK *dyn_flocks;        // 0x0c
  u16 dyn_count;               // 0x10
  u16 pad12;
  GIZFLOCKCREATURE *dyn_creatures; // 0x14
  GIZFLOCKANTINODE *points;        // 0x18
  u16 point_count;                 // 0x1c
  u16 pad1e;
  GIZFLOCKANTINODE *points_end; // 0x20
  u16 moved_count;              // 0x24
  u16 pad26;
  GIZFLOCKANTINODE *dyn_antinodes; // 0x28
  u16 dyn_antinode_count;          // 0x2c
  u16 pad2e;
  void *p30;                    // 0x30
  GIZFLOCKEXTRASCENE extras[5]; // 0x34
  u8 extra_count;               // 0x5c
  u8 pad5d;
  u16 dyn_flock_cap;    // 0x5e
  u16 dyn_creature_cap; // 0x60
  u16 dyn_antinode_cap; // 0x62
};
