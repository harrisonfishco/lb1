#pragma once
// The sock (camera path) system (gamelib/unk_0067e270.cpp).

#include "sock_unk.h"

struct nugspline_s;

typedef struct SOCKSEGMENT_s { // size 0x80
  NUVEC min;                   // 0x00
  NUVEC max;                   // 0x0c
  NUVEC planes[6];             // 0x18
  NUVEC midpoint;              // 0x60
  NUVEC next_midpoint;         // 0x6c
  f32 length;                  // 0x78
  f32 distance_from_start;     // 0x7c
} SOCKSEGMENT;

// LB1 layout: 0x184 bytes, 32 per system. Offsets up to 0xd8 follow saga-pc
// socksys.h; from 0xdc LB1 has a single overlap mask dword.
struct SockObject {
  u8 pad[0xc];
};

typedef struct SOCK_s {
  struct nugspline_s *cam;     // 0x00
  struct nugspline_s *a;       // 0x04
  struct nugspline_s *b;       // 0x08
  struct nugspline_s *c;       // 0x0c
  struct nugspline_s *d;       // 0x10
  struct nugspline_s *mid;     // 0x14
  struct nugspline_s *left;    // 0x18
  struct nugspline_s *right;   // 0x1c
  struct nugspline_s *look;    // 0x20
  struct nugspline_s *lateral; // 0x24
  struct nugspline_s *trackin; // 0x28
  struct nugspline_s *limit;   // 0x2c
  u16 length;                  // 0x30
  u8 valid;                    // 0x32
  union {
    u8 looped;
    u8 looping; // 0x33
  };
  SOCKSEGMENT *segments;          // 0x34
  SOCKROT *cam_rotations;         // 0x38
  SOCKROT *mid_rotations;         // 0x3c
  NUVEC min;                      // 0x40
  NUVEC max;                      // 0x4c
  NUVEC center;                   // 0x58
  f32 extent;                     // 0x64
  u16 flags;                      // 0x68 (0x100 = turned off)
  u16 player_flags;               // 0x6a, 1 = one player only, 2 = two only
  u8 pad6c;                       // 0x6c
  u8 look_ahead_segments;         // 0x6d
  u16 input_yaw;                  // 0x6e
  u8 pad70[0x74 - 0x70];          // 0x70
  f32 mid_force_inner_radius;     // 0x074, saga-pc socksys.h
  f32 mid_force_outer_radius;     // 0x078, saga-pc socksys.h
  f32 look_scale;                 // 0x07c
  f32 look_width;                 // 0x080
  f32 look_height;                // 0x084
  f32 look_ratio_xz;              // 0x088
  f32 look_ratio_y;               // 0x08c
  f32 camera_position_seek;       // 0x090
  f32 camera_angle_seek;          // 0x094
  f32 loop_length;                // 0x098
  f32 camera_local_x_ratio;       // 0x09c
  f32 camera_vertical_ratio;      // 0x0a0
  f32 camera_lateral_ratio;       // 0x0a4
  NUVEC camera_arena_offset;      // 0x0a8, saga-pc socksys.h
  f32 camera_rail_offset;         // 0x0b4, saga-pc socksys.h
  NUVEC camera_arena_blend;       // 0x0b8, saga-pc socksys.h
  f32 camera_distance_to_target;  // 0x0c4
  f32 camera_pullback_ratio;      // 0x0c8
  f32 single_player_pullback;     // 0x0cc
  f32 two_player_pullback;        // 0x0d0
  f32 camera_height_above_ground; // 0x0d4
  f32 camera_shake;               // 0x0d8
  u32 overlap_exclusion_mask[1];  // 0xdc
  char name[0x10];                // 0xe0
  f32 overlap_blend_ratio;        // 0xf0
  struct SockObject *objects;     // 0xf4
  u16 object_count;               // 0xf8
  u8 pad3[0xfc - 0xfa];
  struct {
    u8 value;
    i8 edge;
  } blend_entries[4]; // 0xfc
  i32 blend_count;    // 0x104
  f32 f108;
  f32 f10c;
  f32 f110;
  f32 f114;
  f32 f118;
  f32 f11c;
  f32 camera_tilt_angle_change; // 0x120, saga-pc socksys.h
  f32 camera_tilt_angle_rate;   // 0x124, saga-pc socksys.h
  f32 f128;
  i32 f12c;
  f32 f130;
  i32 f134;
  i32 f138;
  u8 pad4[0x184 - 0x13c];
} SOCK;

typedef struct SOCKSYS_s {
  SOCK *socks; // 0x00
  i32 count;   // 0x04
} SOCKSYS;

void MoveSockPosition(SOCKSYS *system, SOCKPOSITION *source, f32 distance,
                      SOCKPOSITION *result);
void ComplexSockAngles(SOCKROT *angles);
void SetSockPostion(SOCKSYS *system, SOCKPOSITION *position, u32 index,
                    i32 segment, f32 fraction);
f32 MidDistanceFromSockStart(SOCKSYS *system, SOCKPOSITION *position);
void ComplexSockPosition(SOCKSYS *sock_sys, NUVEC *position, i32 prior_sock,
                         i32 prior_segment, SOCKPOSITION *result);
i32 SockSysCamera(SOCKSYS *sock_sys, NUVEC *fallback_camera_position,
                  i32 socket_changed, NUVEC *player_camera_positions,
                  NUVEC *player_positions, i32 player_count,
                  SOCKPOSITION *camera_socket_position, NUVEC *camera_position,
                  NUVEC *camera_target, f32 *overlap_blend, f32 *position_seek,
                  f32 *angle_seek, f32 *camera_shake, f32 *separation_scale);
