#pragma once
// batman/shop_unk.h: SHOP_s, the hub's shop (WORLDINFO_s::shop).

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct nugspline_s;

struct shopitem_s { // size 0x74
  char name[0x40];
  char special_name[0x20]; // 0x40
  u16 item_id;             // 0x60
  u8 type;                 // 0x62, the shelf it is on
  u8 unlocked;             // 0x63
  u32 price;               // 0x64
  nuhspecial_s special;    // 0x68
};

// The shelves, in the order of categories: hints, characters, cheats, codes,
// cutscenes, suits.
struct SHOP_s { // size 0x1404
  u8 pad0[0xc];
  nuhspecial_s library_icon;        // 0x0c
  nuhspecial_s info_blank;          // 0x18
  nuhspecial_s fmv_blank;           // 0x24
  nuhspecial_s film_locked;         // 0x30
  nuhspecial_s film;                // 0x3c
  nuhspecial_s tool_blank;          // 0x48
  nuhspecial_s code_blank;          // 0x54
  nuhspecial_s question_icon;       // 0x60
  nuhspecial_s up_arrow;            // 0x6c
  nuhspecial_s cutscene_base;       // 0x78
  nuhspecial_s cutscene_digits[10]; // 0x84
  nugspline_s *codes_spline;        // 0xfc
  nugspline_s *codes_cam;           // 0x100
  nuhspecial_s code_symbols[36];    // 0x104, a to z, 0 to 9
  u16 codes_angle;                  // 0x2b4
  u16 pad2b6;                       // 0x2b6
  nuhspecial_s cheat_blanks[71];    // 0x2b8
  nugspline_s *cheats_spline;       // 0x60c
  nugspline_s *cheats_cam;          // 0x610
  nugspline_s *cheats_points;       // 0x614
  nuhspecial_s cheats_blank;        // 0x618
  u16 cheats_angle;                 // 0x624
  u16 pad626;                       // 0x626
  i32 cheat_count;                  // 0x628
  nugspline_s *characters_spline;   // 0x62c
  nugspline_s *characters_cam;      // 0x630
  nugspline_s *characters_points;   // 0x634
  u16 characters_angle;             // 0x638
  u16 pad63a;                       // 0x63a
  i32 character_count;              // 0x63c
  nugspline_s *cutscenes_spline;    // 0x640
  nugspline_s *cutscenes_cam;       // 0x644
  u8 pad648[4];                     // 0x648
  nuhspecial_s suit_blanks[71];     // 0x64c
  nugspline_s *suits_spline;        // 0x9a0
  nugspline_s *suits_cam;           // 0x9a4
  u16 suits_angle;                  // 0x9a8
  u16 pad9aa;                       // 0x9aa
  i32 suit_count;                   // 0x9ac
  nugspline_s *cam;                 // 0x9b0
  nuvec_s *cam_from;                // 0x9b4
  nuvec_s *cam_to;                  // 0x9b8
  shopitem_s categories[6];         // 0x9bc
  shopitem_s *cheats;               // 0xc74
  u16 *cheat_angles;                // 0xc78
  shopitem_s *characters;           // 0xc7c
  shopitem_s *hints;                // 0xc80
  shopitem_s *gold_bricks;          // 0xc84
  shopitem_s *cutscenes;            // 0xc88
  shopitem_s *suits;                // 0xc8c
  nugspline_s *shelf_top;           // 0xc90
  nugspline_s *shelf_bottom;        // 0xc94
  nugspline_s *shelf_codes;         // 0xc98
  u8 padc9c[4];                     // 0xc9c
  u32 codes[199];                 // 0xca0, checksums: characters, cheats, suits
  f32 hint_delay;                 // 0xfbc
  nuvec_s shelf_pos[6];           // 0xfc0
  nuvec_s sub_pos[7];             // 0x1008
  f32 f105c;                      // 0x105c
  f32 f1060;                      // 0x1060
  f32 f1064;                      // 0x1064
  f32 selected_push;              // 0x1068
  f32 normal_push;                // 0x106c
  f32 left_push;                  // 0x1070, of the items in the middle
  f32 middle_push;                // 0x1074
  f32 right_push;                 // 0x1078
  f32 category_selected_push[6];  // 0x107c
  f32 category_normal_push[6];    // 0x1094
  f32 category_push[6];           // 0x10ac
  f32 category_normal_scale[6];   // 0x10c4
  f32 category_selected_scale[6]; // 0x10dc
  f32 category_scale[6];          // 0x10f4
  f32 letter_lift[6];             // 0x110c
  nuvec_s hint_pos[7];            // 0x1124
  nuvec_s character_pos[7];       // 0x1178
  nuvec_s cheat_pos[7];           // 0x11cc
  nuvec_s letter_pos[7];          // 0x1220
  nuvec_s cutscene_pos[7];        // 0x1274
  nuvec_s suit_pos[7];            // 0x12c8
  struct CUT_PLAYER_ACTIVE *cutscene_player; // 0x131c
  char *unlocked_name;                       // 0x1320, of what a code gave
  f32 unlocked_timer;                        // 0x1324
  f32 move_time;                             // 0x1328, left of move_duration
  f32 move_duration;                         // 0x132c
  i32 move_direction;                        // 0x1330
  i32 mode;                                  // 0x1334, -1: not at a shelf
  i32 hint_ring[7];      // 0x1338, the items shown; 3 is chosen
  i32 character_ring[7]; // 0x1354
  i32 cheat_ring[7];     // 0x1370
  i32 letter_ring[7];    // 0x138c
  i32 cutscene_ring[7];  // 0x13a8
  i32 suit_ring[7];      // 0x13c4
  f32 saved_suit_scale;  // 0x13e0, over a cutscene
  f32 saved_suit_push;   // 0x13e4
  i32 fade_direction;    // 0x13e8
  i32 leaving;           // 0x13ec
  f32 bought_timer;      // 0x13f0, the new item spins
  u16 shelf_angle;       // 0x13f4
  u16 pad13f6;           // 0x13f6
  i32 characters_end;    // 0x13f8, of each kind's codes
  i32 cheats_end;        // 0x13fc
  i32 suits_end;         // 0x1400
};
