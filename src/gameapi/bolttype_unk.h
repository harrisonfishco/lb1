// gameapi/bolttype_unk.h: the bolt type table.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;
struct bolt_s;

// The keyword parsers' view of a bolt type (PC layout).
struct BoltTypeKw_s {
  char name[16];                  // 0x00
  f32 speed;                      // 0x10
  f32 duration;                   // 0x14
  f32 gravity;                    // 0x18
  f32 radius;                     // 0x1c
  f32 scale;                      // 0x20
  f32 scaletime;                  // 0x24
  i16 debris_shoot;               // 0x28
  i16 debris_hit[3];              // 0x2a
  i16 debris_moving[2];           // 0x30
  u16 debris_moving_count[2];     // 0x34
  i16 part_hit;                   // 0x38
  u8 damage;                      // 0x3a
  i8 reflect_type;                // 0x3b
  i32 rand_angle;                 // 0x3c
  void (*fn[5])(struct bolt_s *); // 0x40, callbacks (BoltSys_FixUpBoltTypes)
  u8 pad54[0x58 - 0x54];
  unsigned __int64 flags; // 0x58
  i16 sfx_shoot;          // 0x60
  i16 sfx_hit;            // 0x62
  f32 target_dist_near;   // 0x64, squared
  f32 target_dist_mid;    // 0x68, squared
  u16 target_deg_near;    // 0x6c
  u16 target_deg_mid;     // 0x6e
  u16 target_deg_far;     // 0x70
  u8 pad72[0x74 - 0x72];
  nuhspecial_s obj;          // 0x74
  nuhspecial_s glow_obj;     // 0x80
  nuhspecial_s ref_obj;      // 0x8c
  nuhspecial_s ref_glow_obj; // 0x98
  nuhspecial_s shadow_obj;   // 0xa4
};

// The callbacks of a named bolt type, patched in by BoltSys_FixUpBoltTypes.
struct BTFixUp_s {
  char *name;                     // 0x00
  i32 *id;                        // 0x04, receives the type id
  void (*fn[5])(struct bolt_s *); // 0x08, copied to the type at 0x40
};

// The bolt types and the callbacks that a game installs.
struct GizForceBoltSys {
  BoltTypeKw_s *types; // 0x00
  BTFixUp_s *fixups;   // 0x04
  i32 count;           // 0x08
  void (*stop_targeting)(GameObject_s *object, nuvec_s *points,
                         i32 flag); // 0x0c
  void (*debris)(struct bolt_s *bolt, nuvec_s *points, i32 point,
                 nuvec_s *normal, i32 count);                  // 0x10
  void (*shoot_origin)(GameObject_s *object, nuvec_s *origin); // 0x14
  i32 (*shoot_direction)(GameObject_s *object, nuvec_s *direction,
                         BoltTypeKw_s *bolt);            // 0x18
  i32 (*hit_part)(struct bolt_s *bolt, void *part);      // 0x1c
  i32 (*alternate_fire)(GameObject_s *object, i32 flag); // 0x20
};
extern GizForceBoltSys *BoltSys;
