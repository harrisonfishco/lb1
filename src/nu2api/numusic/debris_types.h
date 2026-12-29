#pragma once

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"
#include "numusic_types.h"

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
struct debris_particle_s { // size 0x20
  NUVEC position;          // 0x00
  f32 start_time;          // 0x0c
  NUVEC momentum;          // 0x10
  f32 inverse_lifetime;    // 0x1c
};

typedef struct debris_particle_s DEBRISPARTICLE;

// TCS layout, from saga-pc legoapi/items/objects/objectsall.h
typedef struct debris_info_s { // size 0x428
  char name[16];               // 0x000
  u8 category;                 // 0x010
  u8 page;                     // 0x011
  u8 cutscene_only;            // 0x012
  u8 disabled;                 // 0x013
  i16 max_particles;           // 0x014
  i16 frequency;               // 0x016
  f32 emission_start_offset;   // 0x018
  f32 emission_period;         // 0x01c
  f32 emission_period_random;  // 0x020
  f32 emission_pause;          // 0x024
  f32 emission_pause_random;   // 0x028
  i8 generator_type;           // 0x02c
  i8 momentum_adjustment_type; // 0x02d
  i8 particle_type;            // 0x02e
  u8 status;                   // 0x02f
  f32 fade_delay;              // 0x030
  f32 cut_on;                  // 0x034
  f32 clip_extent;             // 0x038
  f32 sound_range;             // 0x03c
  f32 sound_range_override;    // 0x040
  f32 camera_cutoff_radius;    // 0x044
  f32 momentum_base;           // 0x048
  f32 momentum_random_x;       // 0x04c
  f32 rotor_speed_x;           // 0x050
  f32 rotor_speed_y;           // 0x054
  NUVEC emitter_random_extent; // 0x058
  NUVEC emitter_velocity;      // 0x064

  f32 file_parameters[12]; // 0x070

  f32 gravity;           // 0x0a0
  f32 particle_lifetime; // 0x0a4
  i16 texture_frames;    // 0x0a8
  i8 texture_rows;       // 0x0aa
  i8 frame_divisor;      // 0x0ab

  union { // size 0x4
    f32 rate;
    u32 packed_rate;
  } animation_rate; // 0x0ac

  f32 jib_x_frequency;                      // 0x0b0
  f32 jib_x_amplitude;                      // 0x0b4
  f32 jib_y_frequency;                      // 0x0b8
  f32 jib_y_amplitude;                      // 0x0bc
  DEBRIS_COLOUR_KEY colour_keys[8];         // 0x0c0
  DEBRIS_FLOAT_KEY alpha_keys[8];           // 0x100
  f32 particle_parameter_a;                 // 0x140
  f32 particle_parameter_b;                 // 0x144
  f32 min_size;                             // 0x148
  f32 max_size;                             // 0x14c
  DEBRIS_FLOAT_KEY width_keys[8];           // 0x150
  DEBRIS_FLOAT_KEY height_keys[8];          // 0x190
  f32 min_rotation;                         // 0x1d0
  f32 max_rotation;                         // 0x1d4
  DEBRIS_FLOAT_KEY rotation_keys[8];        // 0x1d8
  DEBRIS_FLOAT_KEY scale_keys[8];           // 0x218
  DEBRIS_FLOAT_KEY extra_keys[8];           // 0x258
  f32 texture_u0;                           // 0x298
  f32 texture_v0;                           // 0x29c
  f32 texture_u1;                           // 0x2a0
  f32 texture_v1;                           // 0x2a4
  struct debris_part_header_s *native_data; // 0x2a8
  f32 last_render_time;                     // 0x2ac
  DEBRIS_FLOAT_KEY collision_keys[8];       // 0x2b0
  i8 process_spheres;                       // 0x2f0
  i8 time_group;                            // 0x2f1
  u8 collision_flags;                       // 0x2f2
  u8 use_explicit_clip_box;                 // 0x2f3
  f32 thinning;                             // 0x2f4
  NUVEC particle_box;                       // 0x2f8
  f32 torus_radius1;                        // 0x304
  f32 torus_radius2;                        // 0x308
  f32 torus_lifetime;                       // 0x30c
  DEBRIS_FLOAT_KEY torus_keys1[8];          // 0x310
  DEBRIS_FLOAT_KEY torus_keys2[8];          // 0x350
  DEBRIS_FLOAT_KEY torus_keys3[8];          // 0x390
  i16 particle_keys[8];                     // 0x3d0
  i32 sound_data[12];                       // 0x3e0
  i8 trail_count;                           // 0x410
  i8 radial_segments;                       // 0x411
  i8 camera_facing;                         // 0x412
  u8 unknown_413;                           // 0x413
  f32 trail_time;                           // 0x414
  f32 scale_in_time;                        // 0x418
  f32 radial_floor;                         // 0x41c
  f32 scale;                                // 0x420
  i32 base_effect_index;                    // 0x424
} DEBRIS_INFO;

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct debris_key_s DEBRISKEY;

// TCS layout, from saga-pc gameapi/edptl.h
typedef struct debris_render_chunk_s {            // size 0x64
  struct debris_particle_chunk_s *particle_chunk; // 0x00
  struct debris_info_s *effect;                   // 0x04
  DEBRISKEY *key;                                 // 0x08
  NUMTX effect_orientation;                       // 0x0c
  NUVEC position;                                 // 0x4c
  struct debris_render_chunk_s *previous;         // 0x58
  struct debris_render_chunk_s *next;             // 0x5c
  u16 render_priority;                            // 0x60
  u8 fields_062[2];                               // 0x62
} DEBRIS_RENDER_CHUNK;

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct debris_chunk_control_s {           // size 0x2c
  struct debris_particle_chunk_s *particle_chunk; // 0x00
  f32 expiry_time;                                // 0x04
  i32 active;                                     // 0x08
  struct debris_key_s *owner;                     // 0x0c
  struct debris_chunk_control_s *next;            // 0x10
  i32 particle_index;                             // 0x14
  f32 collision_time;                             // 0x18
  i16 effect_index;                               // 0x1c
  i16 frame;                                      // 0x1e
  i16 rotation_y;                                 // 0x20
  i16 unknown_022;                                // 0x22
  f32 collision_plane;                            // 0x24
  f32 restitution;                                // 0x28
} DEBRIS_CHUNK_CONTROL;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef void (*DEBRISMOMENTUMADJUSTER)(struct debris_key_s *,
                                       struct debris_info_s *,
                                       struct debris_particle_s *);

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct debris_particle_s *(*DEBRISGENERATOR)(struct debris_key_s *,
                                                     struct debris_info_s *,
                                                     f32);

// TCS layout, from saga-pc gameapi/edptl.h
struct debris_key_s {                                  // size 0x330
  NUMTX clip_matrix;                                   // 0x000
  NUMTX effect_orientation;                            // 0x040
  NUMTX emitter_orientation;                           // 0x080
  NUMTX particle_orientation;                          // 0x0c0
  struct debris_particle_chunk_s *particle_chunks[32]; // 0x100
  i16 allocated_chunk_count;                           // 0x180
  i16 effect_index;                                    // 0x182
  u8 finite;                                           // 0x184
  u8 allocation_locked;                                // 0x185
  i16 particle_count;                                  // 0x186
  i16 controlled_chunk_count;                          // 0x188
  i16 particle_cursor;                                 // 0x18a
  i16 previous_allocated_chunk_count;                  // 0x18c
  i16 previous_particle_count;                         // 0x18e
  NUVEC position;                                      // 0x190
  NUVEC emission_position;                             // 0x19c
  NUVEC momentum;                                      // 0x1a8
  NUVEC emitter_momentum;                              // 0x1b4
  DEBRISGENERATOR generator;                           // 0x1c0
  DEBRISMOMENTUMADJUSTER momentum_adjuster;            // 0x1c4
  DEBRISKEY *previous;                                 // 0x1c8
  DEBRISKEY *next;                                     // 0x1cc
  i16 emitter_rotation_x;                              // 0x1d0
  i16 emitter_rotation_y;                              // 0x1d2
  i32 finite_count;                                    // 0x1d4
  i16 emission_disabled;                               // 0x1d8
  u8 orientation_flags;                                // 0x1da
  u8 unknown_1db;                                      // 0x1db
  f32 previous_emission_time;                          // 0x1dc
  f32 emission_time;                                   // 0x1e0
  f32 emission_end_time;                               // 0x1e4
  DEBRIS_PROCESS_SPHERE process_spheres[8];            // 0x1e8
  i16 sphere_index;                                    // 0x2c8
  i16 sphere_skip_count;                               // 0x2ca
  f32 sphere_next_time;                                // 0x2cc
  i32 trigger_first;                                   // 0x2d0
  i32 trigger_second;                                  // 0x2d4
  f32 switch_variable;                                 // 0x2d8
  i16 reflection_x;                                    // 0x2dc
  i16 reflection_y;                                    // 0x2de
  f32 collision_plane;                                 // 0x2e0
  f32 reflection_scale;                                // 0x2e4
  i16 collision_timers[4];                             // 0x2e8
  i16 render_group;                                    // 0x2f0
  i16 portal_room;                                     // 0x2f2
  u8 status;                                           // 0x2f4
  u8 process_collision_sound;                          // 0x2f5
  u8 visible;                                          // 0x2f6
  u8 draw_enabled;                                     // 0x2f7
  i8 timed_flags;                                      // 0x2f8
  u8 runtime_created;                                  // 0x2f9
  u8 custom_facing;                                    // 0x2fa
  u8 unknown_2fb;                                      // 0x2fb
  struct nugscn_s *gscene;                             // 0x2fc

  union { // size 0x4
    f32 orientation_dirty;
    f32 clip_radius;
  }; // 0x300

  NUVEC clip_min;       // 0x304
  NUVEC clip_max;       // 0x310
  f32 cutoff_distance;  // 0x31c
  f32 last_update_time; // 0x320
  f32 emission_epoch;   // 0x324
  u16 render_priority;  // 0x328
  i16 allocation_index; // 0x32a
  void *user_data;      // 0x32c
};

struct debris_particle_chunk_s {
  char pad0[0x20];
  DEBRISPARTICLE particles[32];
};
