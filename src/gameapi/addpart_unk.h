#pragma once
// The parameter block of AddPart (gameapi/unk_00584760.cpp).

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;
struct PART_s;
struct AddPartLightData;

typedef void (*PART_ACTION)(PART_s *part);
typedef void (*PART_MOVE)(PART_s *part, f32 elapsed);
typedef i32 (*PART_DRAW)(PART_s *part);
typedef void (*PART_KILL)(PART_s *part, i32 mode);

struct AddPartParams {             // size 0xd8
  NUMTX *matrix;                   // 0x00
  NUVEC *position;                 // 0x04
  NUVEC *velocity;                 // 0x08
  struct GameObject_s *owner;      // 0x0c
  struct GameObject_s *recipient;  // 0x10
  f32 start_radius;                // 0x14
  f32 end_radius;                  // 0x18
  f32 gravity;                     // 0x1c
  f32 bounce;                      // 0x20
  nuhspecial_s *special;           // 0x24
  i32 part_id;                     // 0x28
  u32 flags;                       // 0x2c
  PART_ACTION callback_30;         // 0x30
  PART_MOVE move_fn;               // 0x34
  PART_ACTION deflect_fn;          // 0x38
  PART_ACTION impact_fn;           // 0x3c
  PART_ACTION collision_fn;        // 0x40
  PART_KILL kill_fn;               // 0x44
  PART_ACTION unknown_fn_48;       // 0x48
  PART_ACTION update_fn;           // 0x4c
  PART_ACTION stop_fn;             // 0x50
  PART_ACTION destroy_fn;          // 0x54
  PART_DRAW draw_fn;               // 0x58
  i32 effect_id_5c;                // 0x5c
  i32 *debris_handle;              // 0x60
  i32 trail_effect_a;              // 0x64
  i32 trail_effect_b;              // 0x68
  f32 trail_rate_a;                // 0x6c
  f32 trail_rate_b;                // 0x70
  i32 impact_effect;               // 0x74
  i32 impact_part;                 // 0x78
  i32 kill_effect;                 // 0x7c
  f32 effect_scale;                // 0x80
  i32 word_84;                     // 0x84
  i32 word_88;                     // 0x88
  f32 float_8c;                    // 0x8c
  i32 *lighting_handle;            // 0x90
  i32 lighting_id;                 // 0x94
  f32 lifetime;                    // 0x98
  f32 time_step;                   // 0x9c
  u32 hostility_group;             // 0xa0
  AddPartLightData *lighting_data; // 0xa4
  f32 lighting_scale_x;            // 0xa8
  f32 lighting_scale_y;            // 0xac
  f32 lighting_scale_z;            // 0xb0
  f32 fade_time;                   // 0xb4
  u32 rotation_parameters[6];      // 0xb8
  f32 model_scale;                 // 0xd0
  u8 flicker_flags;                // 0xd4
};

extern AddPartParams Default_ADDPART;
PART_s *AddPart(AddPartParams *params);

// Callbacks more than one file passes (gameapi/unk_005f7760.cpp).
void PartStop_Flickerer(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
void PartCollide_2D(PART_s *part);
void PartCollide_3D(PART_s *part);
void PartImpact_Brick(PART_s *part);
