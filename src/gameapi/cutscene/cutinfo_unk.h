// gameapi/cutscene/cutinfo_unk.h: a level's cutscenes (cutsys_s) and what its
// config file says about each (CUTINFO_s).

#pragma once

#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nucore/common.h"

struct instnugcutscene_s;

struct CUTSCENEPLAYEROBJ_s {
  nuhspecial_s special; // 0x00
  u8 flags;             // 0x0c: 1 show, 2 hide, 4 anim end
  u8 padd[3];
};

struct CUTINFO_s {
  void *scene;                        // 0x00
  struct instnugcutscene_s *instance; // 0x04
  char name[0x40];                    // 0x08
  CUTSCENEPLAYEROBJ_s *state_entries; // 0x48
  u8 state_count;                     // 0x4c
  u8 unknown_4d;
  u8 pad4e;
  u8 end_flags;          // 0x4f
  u32 flags;             // 0x50
  f32 instance_frame;    // 0x54: the instance's frame at the last update
  f32 previous_frame;    // 0x58
  f32 current_frame;     // 0x5c
  f32 frames_per_second; // 0x60
  f32 burnout_threshold; // 0x64
  f32 burnout_intensity; // 0x68
  f32 burnout_flare;     // 0x6c
  f32 near_clip;         // 0x70
  struct {
    i16 id;   // 0x00
    u8 flags; // 0x02
    u8 pad3;
    f32 frame;           // 0x04
    f32 x, y, z;         // 0x08
  } sfx[6];              // 0x74
  u16 far_clip;          // 0xec
  u16 map_overlay_count; // 0xee
  struct CUTSCENEMAPOVERLAY_s {
    f32 start_time;         // 0x00
    f32 end_time;           // 0x04
    i32 start_location;     // 0x08
    i32 end_location;       // 0x0c
    f32 fade_time;          // 0x10
    f32 max_alpha;          // 0x14
  } *map_overlays;          // 0xf0
  i16 goto_level;           // 0xf4
  i16 skip_level;           // 0xf6
  i16 suit_character;       // 0xf8
  u8 linked_audio;          // 0xfa
  u8 blob_shadow_alpha;     // 0xfb
  u8 blob_shadow_fadenear;  // 0xfc
  u8 blob_shadow_fadefar;   // 0xfd
  u8 reflect_range;         // 0xfe
  i8 render_group;          // 0xff
  char door_name[0x10];     // 0x100
  char next_cutscene[0x40]; // 0x110
  struct CUTINFO_texanim_s {
    f32 frame;             // 0x00
    i32 index;             // 0x04
  } texture_animations[4]; // 0x150
  struct {
    f32 time, r, g, b;
  } fades[2];          // 0x170
  u8 fade_type[2];     // 0x190
  u16 subtitle_count;  // 0x192
  void *subtitle_data; // 0x194
  i32 music_handle;    // 0x198
  f32 stop_debris;     // 0x19c
  f32 unknown_1a0;     // 0x1a0, cleared on start, read by CS_fade_factor
  f32 fade_up_time;    // 0x1a4
  f32 fade_down_time;  // 0x1a8
};
typedef CUTINFO_s CUTINFO;

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct cutsys_s {      // size 0xc
  CUTINFO **records;   // 0x0
  i32 count;           // 0x4
  u32 *character_bits; // 0x8
};
typedef struct cutsys_s CUTSYS;
