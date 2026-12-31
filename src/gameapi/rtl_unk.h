// gameapi/rtl_unk.h: The realtime lights: one light, and the lights that reach
// one object.

#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_LIGHT { // size 0x8c
  NUVEC position;          // 0x00
  NUVEC direction;         // 0x0c
  NUVEC ambient;           // 0x18
  NUVEC colour;            // 0x24
  NUVEC secondary_colour;  // 0x30
  f32 inner_radius;        // 0x3c
  f32 outer_radius;        // 0x40
  f32 parameters[4];       // 0x44
  f32 phase_timer;         // 0x54
  u8 type;                 // 0x58

  union { // size 0x1
    u8 flags;

    struct {                 // size 0x1
      u8 disabled : 1;       // 0x59:0
      u8 cast_shadow : 1;    // 0x59:1
      u8 has_specular : 1;   // 0x59:2
      u8 reserved_flags : 5; // 0x59:3
    };
  }; // 0x59

  i16 pitch;                      // 0x5a
  i16 yaw;                        // 0x5c
  i16 association_mask;           // 0x5e
  i16 exclusion_mask;             // 0x60
  u8 unknown_62[2];               // 0x62
  f32 blend_period;               // 0x64
  u16 user_id;                    // 0x68
  u16 uid;                        // 0x6a
  f32 intensity;                  // 0x6c
  f32 blend_rate;                 // 0x70
  f32 blend;                      // 0x74
  u8 group_id;                    // 0x78
  i8 next_index;                  // 0x79
  i8 previous_index;              // 0x7a
  i8 modifier;                    // 0x7b
  struct RTL_LIGHT *chain_lights; // 0x7c
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x80
  u8 unknown_82[2];                                          // 0x82
  f32 cone_cosine;                                           // 0x84
  u8 unknown_88[4];                                          // 0x88
} RTL_LIGHT;

typedef struct RTL_DATA {                  // size 0x2ec
  struct RTL_LIGHT *directional_lights[3]; // 0x000
  f32 directional_strengths[3];            // 0x00c
  struct RTL_LIGHT *ambient_lights[3];     // 0x018
  f32 ambient_strengths[3];                // 0x024
  struct RTL_LIGHT *anti_lights[3];        // 0x030
  f32 anti_strengths[3];                   // 0x03c
  i32 anti_light_count;                    // 0x048
  struct RTL_LIGHT *point_lights[5];       // 0x04c
  f32 point_strengths[5];                  // 0x060
  i32 point_light_count;                   // 0x074
  struct RTL_LIGHT *spot_lights[1];        // 0x078
  f32 spot_strengths[1];                   // 0x07c
  i32 spot_light_count;                    // 0x080
  struct RTL_LIGHT *cached_light;          // 0x084
  NUVEC shadow_direction;                  // 0x088
  f32 cached_value;                        // 0x094
  NUVEC previous_shadow_direction;         // 0x098
  f32 previous_shadow_value;               // 0x0a4
  f32 shadow_blend;                        // 0x0a8
  u16 cached_light_uid;                    // 0x0ac
  u16 unknown_ae;                          // 0x0ae
  NUVEC intensity_vectors[3];              // 0x0b0
  NUVEC direction[3];                      // 0x0d4
  NUVEC ambient;                           // 0x0f8
  NUVEC point_colours[5];                  // 0x104
  NUVEC4 point_positions[5];               // 0x140
  NUVEC spot_colours[1];                   // 0x190
  NUVEC4 spot_positions[1];                // 0x19c
  NUVEC4 spot_directions[1];               // 0x1ac
  u32 unknown_1bc[0x44];                   // 0x1bc
  NUVEC blended_shadow_direction;          // 0x2cc
  f32 blended_shadow_value;                // 0x2d8
  NUVEC specular_direction;                // 0x2dc
  f32 specular_value;                      // 0x2e8
} RTL_DATA;

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct rtl_fog_migration_s { // size 0x4c
  f32 start;                         // 0x00
  f32 end;                           // 0x04

  union { // size 0x4
    u32 colour;
    u8 colour_bytes[4]; /* r, g, b and the fog alpha (against 128) */
  }; // 0x08

  i32 low_quality_density; // 0x0c

  union { // size 0x4
    u32 low_quality_colour;
    u8 low_quality_colour_bytes[4]; /* r, g, b and the haze density (against
                                       128) */
  }; // 0x10

  i32 type;                // 0x14
  u8 depth_of_field_fstop; // 0x18
  u8 unknown_19[3];        // 0x19
  f32 radius;              // 0x1c
  NUVEC position;          // 0x20
  f32 density;             // 0x2c
  f32 start_psp;           // 0x30
  f32 end_psp;             // 0x34
  i16 led_file;
  /* Placeable::CurrentLedFile when the editor creates it */ // 0x38
  u8 unknown_3a[2];                                          // 0x3a
  f32 density_wii;                                           // 0x3c
  u8 unknown_40[0xc];                                        // 0x40
} RTL_FOG_MIGRATION;
// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_SET { // size 0x4f84
  u32 header;            // 0x0000

  union { // size 0x4600
    RTL_LIGHT lights[128];

    /* Version 2 and 3 files kept their fog table in the light slots from 64
     * onwards. */
    struct {                            // size 0x2c80
      RTL_LIGHT low_lights[64];         // 0x0004
      RTL_FOG_MIGRATION legacy_fog[32]; // 0x2304
    };
  }; // 0x0004

  RTL_FOG_MIGRATION fog[32]; // 0x4604
} RTL_SET;

// Lights a cutscene or a script changed, to put them back when the level
// resets (WORLDINFO_s::lighting_set).
typedef struct LIGHTINGSET_s { // size 0x6c
  NUVEC ambient[4];            // 0x00
  NUVEC colour[4];             // 0x30
  i8 disabled[4];              // 0x60
  i8 ids[4];                   // 0x64, RTL_LIGHT::user_id
  i32 count;                   // 0x68
} LIGHTINGSET_s;

#ifdef __cplusplus
extern "C" i32 rtlFindByUserId(RTL_SET *set, u32 user_id);
extern "C" i32 rtlGetDirection(RTL_SET *set, u32 index, NUVEC **out);
#endif
