// gameapi/cutscene/cutload_unk.h: a cutscene as it is loaded (cut_scene_load_s)
// and its instances (instnugcutscene_s).

#pragma once

#include "../../nu2api/nu2api_types.h"
#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/nuvec.h"
#include "cutlocator_unk.h"

struct nugscn_s;

typedef struct state_anim_s { // size 0xc
  u16 count;
  u16 unknown_0002;
  f32 *times;
  u8 *values;
} STATE_ANIM;
typedef struct cut_load_bounds_s { // size 0x18
  NUVEC min;
  NUVEC max;
} CUT_LOAD_BOUNDS;
struct cut_load_character_s {             // size 0x64
  NUMTX matrix;                           // 0x00
  char *name;                             // 0x40
  struct NUANIMDATA2_SKELETAL *animation; // 0x44
  struct ANI3_HEADER *face_animation;     // 0x48
  struct NUANIMDATA2 *extra_animation;    // 0x4c
  void *model;                            // 0x50

  union { // size 0x4
    i32 index;
    CUT_LOAD_LOCATOR *pointer;
  } locator; // 0x54

  f32 animation_rate; // 0x58
  u8 flags;           // 0x5c
  u8 animation_index; // 0x5d
  u8 locator_count;   // 0x5e
  u8 unknown_5f;      // 0x5f
  u8 locator_index;   // 0x60
  u8 blend_time;      // 0x61
  u8 unknown_62;      // 0x62
  i8 start_frame;     // 0x63
};
typedef struct cut_load_character_s CUT_LOAD_CHARACTER;
/* A character's per-instance animation state; the draw blends from animation_a
 * to animation_b. */
struct cut_load_character_instance_s { // size 0x18
  void *model;                         // 0x00
  f32 blend_progress;                  // 0x04
  u8 unknown_08[4];                    // 0x08
  f32 frame_a;                         // 0x0c
  f32 frame_b;                         // 0x10
  u8 flags;                            // 0x14
  u8 current_animation;                // 0x15
  u8 animation_a;                      // 0x16
  u8 animation_b;                      // 0x17
};
typedef struct cut_load_character_instance_s CUT_LOAD_CHARACTER_INSTANCE;
typedef struct cut_load_locator_type_s { // size 0xc
  char *name;                            // 0x0
  u8 flags;                              // 0x4
  u8 unknown_05;                         // 0x5
  u16 function_index;                    // 0x6
  u32 unknown_08;                        // 0x8
} CUT_LOAD_LOCATOR_TYPE;
typedef struct cut_load_locator_system_s { // size 0xc
  CUT_LOAD_LOCATOR *locators;              // 0x0
  CUT_LOAD_LOCATOR_TYPE *types;            // 0x4
  u8 count;                                // 0x8
  u8 type_count;                           // 0x9
  u8 unknown_0a[2];                        // 0xa
} CUT_LOAD_LOCATOR_SYSTEM;
typedef struct cut_load_sound_state_s {
  u32 unknown_00[4];
} CUT_LOAD_SOUND_STATE;
typedef struct cut_load_focus_target_s { // size 0x18
  u32 unknown_00[5];                     // 0x00
  CUT_LOAD_LOCATOR *self;                // 0x14
} CUT_LOAD_FOCUS_TARGET;
typedef struct cut_load_locator_instance_s { // size 0x8
  f32 frame;                                 // 0x0

  union { // size 0x4
    i32 index;
    CUT_LOAD_FOCUS_TARGET *focus;
    CUT_LOAD_SOUND_STATE *sound;
  } effect; // 0x4
} CUT_LOAD_LOCATOR_INSTANCE;
typedef struct cut_load_trigger_entry_s { // size 0x34
  char *name;                             // 0x00
  u8 unknown_04[0x30];                    // 0x04
} CUT_LOAD_TRIGGER_ENTRY;
typedef struct cut_load_trigger_flag_s { // size 0x4
  u16 unknown_00;                        // 0x0
  u8 flags;                              // 0x2
  u8 unknown_03;                         // 0x3
} CUT_LOAD_TRIGGER_FLAG;
typedef struct cut_load_trigger_owner_s { // size 0x10
  u8 unknown_00[8];                       // 0x0
  i32 count;                              // 0x8

  union { // size 0x4
    CUT_LOAD_TRIGGER_ENTRY *entries;
    CUT_LOAD_TRIGGER_FLAG *trigger_states;
  }; // 0xc
} CUT_LOAD_TRIGGER_OWNER;
typedef struct cut_scene_load_s CUT_SCENE_LOAD;
typedef struct cut_load_locator_instance_system_s {
  CUT_LOAD_LOCATOR_INSTANCE *locators;
} CUT_LOAD_LOCATOR_INSTANCE_SYSTEM;
typedef struct cut_load_camera_state_s { // size 0x4
  u8 flags;                              // 0x0
  u8 event_index;                        // 0x1
  u8 unknown_02[2];                      // 0x2
} CUT_LOAD_CAMERA_STATE;
typedef struct cut_load_camera_target_s { // size 0x10
  NUVEC *target;                          // 0x0
  f32 start_frame;                        // 0x4
  f32 duration;                           // 0x8
  i8 target_index;                        // 0xc
  u8 unknown_0d[3];                       // 0xd
} CUT_LOAD_CAMERA_TARGET;
typedef struct cut_load_camera_instance_s { // size 0x10
  CUT_LOAD_CAMERA_TARGET *targets;          // 0x0
  CUT_LOAD_CAMERA_STATE *states;            // 0x4
  u8 state_index;                           // 0x8
  i8 camera_index;                          // 0x9
  u8 next_target_index;                     // 0xa
  u8 target_capacity;                       // 0xb
  u8 target_count;                          // 0xc
  u8 focus_state_index;                     // 0xd
  i8 focus_index;                           // 0xe
  u8 unknown_0f;                            // 0xf
} CUT_LOAD_CAMERA_INSTANCE;
typedef struct cut_load_rigid_instance_s { // size 0x10
  nuhspecial_s special;                    // 0x0
  u8 state_index;                          // 0xc
  u8 visible;                              // 0xd
  u8 unknown_0e[2];                        // 0xe
} CUT_LOAD_RIGID_INSTANCE;
typedef struct cut_load_rigid_instance_system_s {
  CUT_LOAD_RIGID_INSTANCE *rigids;
} CUT_LOAD_RIGID_INSTANCE_SYSTEM;
typedef struct cut_load_trigger_state_s { // size 0x4
  u8 state_index;                         // 0x0
  u8 unknown_01[3];                       // 0x1
} CUT_LOAD_TRIGGER_STATE;
typedef struct cut_load_trigger_instance_s {
  CUT_LOAD_TRIGGER_OWNER *owner;
  CUT_LOAD_TRIGGER_STATE *states;
} CUT_LOAD_TRIGGER_INSTANCE;
typedef struct cut_load_character_instance_system_s {
  CUT_LOAD_CHARACTER_INSTANCE *characters;
} CUT_LOAD_CHARACTER_INSTANCE_SYSTEM;
enum CutInstFlag_e {
  CUT_INST_ADVANCING = 0x1,
  CUT_INST_PLAYING = 0x2,
  CUT_INST_PAUSED = 0x4,
  CUT_INST_LOOP = 0x8,
  CUT_INST_PING_PONG = 0x10,
  CUT_INST_HOLD_FIRST_FRAME = 0x20,
  CUT_INST_AUTO_START = 0x40,
  CUT_INST_VISIBLE = 0x400,
  CUT_INST_SUSPENDED = 0x800,
  CUT_INST_ENDED = 0x1000,
  CUT_INST_REVERSE = 0x40000,
  CUT_INST_NEXT_STREAM_READY = 0x8000000,
  CUT_INST_STREAM_BUFFER_1 = 0x10000000,
  CUT_INST_STREAMED = 0x20000000,
  CUT_INST_SKIPPING = 0x40000000
};
enum CutPlayFlag_e {
  CUT_PLAY_SKIPPABLE = 0x10,
  CUT_PLAY_SFX_FIXUP = 0x20,
  CUT_PLAY_HOLD_LAST_FRAME = 0x40,
  CUT_PLAY_STREAM_LOADING = 0x80,
  CUT_PLAY_LOCK_PLAYER = 0x200,
  CUT_PLAY_STREAM_SKIP = 0x400,
  CUT_PLAY_CAMERA_CHANGED = 0x1000
};
typedef struct instnugcutscene_s {    // size 0xf8
  struct instnugcutscene_s *next;     // 0x00
  struct instnugcutscene_s *previous; // 0x04
  char name[16];                      // 0x08
  NUMTX matrix;                       // 0x18
  CUT_SCENE_LOAD *scene;              // 0x58
  CUT_SCENE_LOAD *saved_scene;        // 0x5c
  NUVEC center;                       // 0x60
  NUVEC bounds_min;                   // 0x6c
  NUVEC bounds_max;                   // 0x78
  f32 radius_squared;                 // 0x84

  union {
    u32 flags_88; // CutInstFlag_e
    struct {
      u32 advancing : 1;        // 0x1
      u32 playing : 1;          // 0x2
      u32 paused : 1;           // 0x4
      u32 loop : 1;             // 0x8
      u32 ping_pong : 1;        // 0x10
      u32 hold_first_frame : 1; // 0x20
      u32 auto_start : 1;       // 0x40
      u32 flags_88_bits_7_9 : 3;
      u32 visible : 1;              // 0x400
      u32 suspended : 1;            // 0x800
      u32 ended : 1;                // 0x1000
      i32 repeat_count : 5;         // 0x88:13
      u32 reverse : 1;              // 0x40000
      u32 synchro : 8;              // 0x88:19
      u32 next_stream_ready : 1;    // 0x8000000
      i32 active_stream_buffer : 1; // 0x88:28
      u32 streamed : 1;             // 0x20000000
      u32 skipping : 1;             // 0x40000000
      u32 flags_88_bit_31 : 1;
    };
  }; // 0x88

  union {
    u32 flags_8c; // CutPlayFlag_e
    struct {
      i32 skip_frames : 4;
      u32 skippable : 1;       // 0x10
      u32 sfx_fixup : 1;       // 0x20
      u32 hold_last_frame : 1; // 0x40
      u32 stream_loading : 1;  // 0x80
      u32 flags_8c_bit_8 : 1;
      u32 lock_player : 1; // 0x200
      u32 stream_skip : 1; // 0x400
      u32 flags_8c_bit_11 : 1;
      u32 camera_changed : 1; // 0x1000
      i32 flags_8c_bit_13 : 1;
      u32 flags_8c_bit_14 : 1;
    };
  }; // 0x8c

  f32 current_frame;                                           // 0x90
  f32 render_frame;                                            // 0x94
  f32 rate;                                                    // 0x98
  CUT_LOAD_CAMERA_INSTANCE *camera_instance;                   // 0x9c
  CUT_LOAD_RIGID_INSTANCE_SYSTEM *rigid_instance;              // 0xa0
  CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *character_instance;      // 0xa4
  struct cut_load_locator_instance_system_s *locator_instance; // 0xa8
  CUT_LOAD_TRIGGER_INSTANCE *trigger_instance;                 // 0xac
  struct instnugcutscene_s *chained_instance;                  // 0xb0
  void (*end_callback)(struct instnugcutscene_s *);            // 0xb4
  u32 unknown_b8;                                              // 0xb8

  union { // size 0x8

    struct {                 // size 0x8
      void *stream_buffer_0; // 0xbc
      void *stream_buffer_1; // 0xc0
    };

    void *stream_buffers[2];
  }; // 0xbc

  struct nugscn_s *scene_owner;                     // 0xc4
  CUT_LOAD_TRIGGER_OWNER *extra_scene_owner;        // 0xc8
  u8 unknown_cc[12];                                // 0xcc
  u16 skip_countdown;                               // 0xd8
  u8 unknown_da[5];                                 // 0xda
  u8 stream_index;                                  // 0xdf
  f32 accumulated_duration;                         // 0xe0
  f32 elapsed;                                      // 0xe4
  f32 alpha;                                        // 0xe8
  volatile VARIPTR pending_stream;                  // 0xec
  u32 allocation_size;                              // 0xf0
  struct instnugcutscene_s *queued_stream_instance; // 0xf4
} INSTNUGCUTSCENE;
/* A locator function by name (CutFindLocatorFunction): reset when its scene
 * restarts, update every frame. */
struct cut_locator_function_entry_s { // size 0x14
  char *name;                         // 0x00
  u32 unknown_04;                     // 0x04
  void (*reset)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *,
                CUT_LOAD_LOCATOR_INSTANCE *,
                CUT_LOAD_LOCATOR *); // 0x08
  u32 unknown_0c;                    // 0x0c
  void (*update)(struct instnugcutscene_s *, CUT_LOAD_LOCATOR_SYSTEM *,
                 CUT_LOAD_LOCATOR_INSTANCE *, CUT_LOAD_LOCATOR *, f32, NUMTX *,
                 i32); // 0x10
};
typedef struct cut_locator_function_entry_s CUT_LOCATOR_FUNCTION_ENTRY;
typedef struct cut_load_rigid_s {         // size 0x5c
  NUMTX matrix;                           // 0x00
  char *name;                             // 0x40
  struct nugscn_s *scene;                 // 0x44
  void *special;                          // 0x48
  struct NUANIMDATA2_SKELETAL *animation; // 0x4c
  STATE_ANIM *state_animation;            // 0x50

  union { // size 0x4
    i32 index;
    CUT_LOAD_LOCATOR *pointer;
  } locator; // 0x54

  u8 flags;         // 0x58
  u8 uses_locator;  // 0x59
  u8 locator_index; // 0x5a
  u8 unknown_5b;    // 0x5b
} CUT_LOAD_RIGID;
typedef struct cut_load_rigid_system_s {
  CUT_LOAD_RIGID *rigids;
  u16 count;
  u16 unused;
} CUT_LOAD_RIGID_SYSTEM;
typedef struct cut_load_character_system_s {
  CUT_LOAD_CHARACTER *characters;
  u16 count;
} CUT_LOAD_CHARACTER_SYSTEM;
typedef struct cut_load_camera_s { // size 0x50
  NUMTX matrix;                    // 0x00
  u8 flags;                        // 0x40
  u8 unknown_41;                   // 0x41
  u8 animation_node;               // 0x42
  u8 focus_flags;                  // 0x43
  f32 focal_length;                // 0x44
  f32 f_stop;                      // 0x48
  u8 unknown_4c[4];                // 0x4c
} CUT_LOAD_CAMERA;
typedef struct cut_load_camera_system_s { // size 0x24
  i32 count;                              // 0x00
  CUT_LOAD_CAMERA *cameras;               // 0x04
  void *animation;                        // 0x08
  STATE_ANIM *state_animation;            // 0x0c
  i8 starting_camera;                     // 0x10
  i8 target_camera_map[11];               // 0x11
  void *focus_animation;                  // 0x1c
  STATE_ANIM *focus_state_animation;      // 0x20
} CUT_LOAD_CAMERA_SYSTEM;
typedef struct cut_load_trigger_event_s { // size 0xc
  i16 index;                              // 0x0
  u16 unknown_02;                         // 0x2
  char *name;                             // 0x4
  STATE_ANIM *state_animation;            // 0x8
} CUT_LOAD_TRIGGER_EVENT;
typedef struct cut_load_trigger_system_s {
  i32 count;
  CUT_LOAD_TRIGGER_EVENT *events;
} CUT_LOAD_TRIGGER_SYSTEM;
struct cut_scene_load_s {                                      // size 0x5c
  i32 version;                                                 // 0x00
  i32 string_delta;                                            // 0x04
  f32 duration;                                                // 0x08
  char *strings;                                               // 0x0c
  CUT_LOAD_CAMERA_SYSTEM *camera_system;                       // 0x10
  CUT_LOAD_RIGID_SYSTEM *rigid_system;                         // 0x14
  CUT_LOAD_CHARACTER_SYSTEM *character_system;                 // 0x18
  CUT_LOAD_LOCATOR_SYSTEM *locator_system;                     // 0x1c
  CUT_LOAD_BOUNDS *bounds;                                     // 0x20
  CUT_LOAD_TRIGGER_SYSTEM *trigger_system;                     // 0x24
  i32 relocation_delta;                                        // 0x28
  char *filename;                                              // 0x2c
  void *stream_buffer_0;                                       // 0x30
  void *stream_buffer_1;                                       // 0x34
  u32 flags;                                                   // 0x38
  i32 stream_buffer_size;                                      // 0x3c
  u8 last_stream;                                              // 0x40
  u8 unknown_41;                                               // 0x41
  u16 total_stream_frames;                                     // 0x42
  struct nugscn_s *scene;                                      // 0x44
  void *extra_scene;                                           // 0x48
  u32 stream_buffer_offset;                                    // 0x4c
  struct cut_load_character_animation_s *character_animations; // 0x50
  u16 *focus_indices;                                          // 0x54
  i32 loaded_size;                                             // 0x58
};
typedef struct cut_load_character_animation_s { // size 0x10
  u32 character_id;                             // 0x0
  void *animation;                              // 0x4
  u8 unknown_08[8];                             // 0x8
} CUT_LOAD_CHARACTER_ANIMATION;
