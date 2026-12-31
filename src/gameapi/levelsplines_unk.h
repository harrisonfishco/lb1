#pragma once

// The splines every level may have, in the order of g_unk009371d8.
struct LEVELSPLINES_s {
  struct nugspline_s *start;           // 0x00
  struct nugspline_s *start_cam;       // 0x04
  struct nugspline_s *point_cam;       // 0x08
  struct nugspline_s *finish_line;     // 0x0c
  struct nugspline_s *cam_start;       // 0x10
  struct nugspline_s *split;           // 0x14
  struct nugspline_s *map_cam;         // 0x18
  struct nugspline_s *map_look;        // 0x1c
  struct nugspline_s *e_entrances[6];  // 0x20
  struct nugspline_s *jabba_entrance1; // 0x38
  struct nugspline_s *custom_cam;      // 0x3c
  struct nugspline_s *turn_around_1;   // 0x40
  struct nugspline_s *turn_around_2;   // 0x44
  struct nugspline_s *custard;         // 0x48
  struct nugspline_s *bonus_zones[5];  // 0x4c
  struct nugspline_s *mission_cam;     // 0x60
};
