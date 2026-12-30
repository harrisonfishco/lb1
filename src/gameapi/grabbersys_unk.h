// gameapi/grabbersys_unk.h: GRABBERSYS_s, a level's grabber crane.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "anim_unk.h"

struct CHARACTERMODEL_s;
struct GIZMOBLOWUP_s;
struct GIZOBSTACLE_s;
struct GameObject_s;

struct GRABBERSYS_s {
  numtx_s matrix;      // 0x000
  numtx_s grab_matrix; // 0x040, of the model's locator it grabs with
  u8 pad080[0x540 - 0x80];
  numtx_s carried_matrix;       // 0x540
  NUVEC initial_position;       // 0x580
  NUVEC position;               // 0x58c
  NUVEC velocity;               // 0x598
  NUVEC target_velocity;        // 0x5a4
  CHARACTERMODEL_s *model;      // 0x5b0
  ANIMPACKET_s anim;            // 0x5b4
  nuhspecial_s special;         // 0x5fc
  nuhspecial_s shadow_special;  // 0x608
  char grab_sound_effect[0x20]; // 0x614
  GameObject_s *victim;         // 0x634
  GIZOBSTACLE_s *act;           // 0x638, the pad that grabs
  GIZOBSTACLE_s *dir[4];        // 0x63c, the pads that move it
  GIZMOBLOWUP_s *blowup;        // 0x64c, carried
  f32 scale;                    // 0x650
  f32 speed;                    // 0x654
  f32 radius;                   // 0x658
  f32 stuck_timer;              // 0x65c
  f32 floor_h;                  // 0x660
  f32 carried_height_offset;    // 0x664
  f32 shadow_h;                 // 0x668
  f32 animation_timer;          // 0x66c
  f32 timer;                    // 0x670
  i32 grab_effect;              // 0x674
  u16 shadow_z_angle;           // 0x678
  u16 shadow_x_angle;           // 0x67a
  i16 character;                // 0x67c
  i16 platform_id;              // 0x67e
  i16 min_rot;                  // 0x680
  i16 max_rot;                  // 0x682
  i16 rot_min_cur;              // 0x684
  i16 rot_max_cur;              // 0x686
  u16 yaw;                      // 0x688
  u16 target_yaw;               // 0x68a
  u16 start_ang;                // 0x68c
  u8 state;                     // 0x68e
  u8 move;                      // 0x68f, 1 = zy, 2 = x
  u8 invert_x;                  // 0x690
  u8 pad691;
  u8 active;       // 0x692
  u8 show_grabber; // 0x693
  union {
    u32 flags; // 0x694
    struct {
      u32 : 1;
      u32 lifted : 1;             // 0x2
      u32 latched : 1;            // 0x4
      u32 held : 1;               // 0x8
      u32 rotate : 1;             // 0x10
      u32 shadow : 1;             // 0x20
      u32 can_bounce : 1;         // 0x40
      u32 seek_to_plug : 1;       // 0x80
      u32 can_bounce_heavy : 1;   // 0x100
      u32 crane : 1;              // 0x200
      u32 swap_blowup : 1;        // 0x400
      u32 magnet : 1;             // 0x800
      u32 drop_when_disabled : 1; // 0x1000
    } bits;
  };
  i16 sfx[7]; // 0x698: idle, move, down, grab, drop, up, magnetattach
};
