// nu2api/nu3d/nuspecial.h: the special handle (scene, legacy special, display
// special) that the NuSpecial* API works on. Names and layouts follow
// ref/saga/src/nu2api/nu3d/nuhspecial.h, nuspecial.h and nugscn.h; only
// evidenced fields declared.

#pragma once

#include "../numath/numath.h"
#include "nugscn_unk.h"
#include "nuhspecial.h"

struct NUGSPLINE;

struct nuinstanim_s {
  struct numtx_s mtx; // 0x00, matrix-first record
  float tfactor;      // 0x40, saved to 0x54 by SaveSceneObjectAnimTFactors
  unsigned char pad0[0x4c - 0x44];
  float ltime;           // 0x4c
  unsigned char flags50; // 0x50, bit 0: playing
  unsigned char pad1[0x54 - 0x51];
  float saved_tfactor;    // 0x54
  float prev_eval_time;   // 0x58 (EvalAnim2)
  unsigned short anim_ix; // 0x5c, index into nugscn_s::instance_animation_data
};

// Legacy scene instance, 0x50 bytes (saga NuLegacyInstanceLayout).
struct nuinstance_s {
  struct numtx_s mtx; // 0x00
  short object_index; // 0x40
  unsigned char pad0[2];
  union {
    unsigned int flags; // 0x44, bit 0 = visible
    struct {
      unsigned int visible : 1;            // bit 0
      unsigned int on_screen : 1;          // bit 1
      unsigned int bit2 : 1;               // bit 2
      unsigned int no_visibility_test : 1; // bit 3
    };
  };
  struct nuinstanim_s *animation; // 0x48
  unsigned char pad1[0x50 - 0x4c];
};

// Legacy scene special, 0x50 bytes (saga NuSpecialLegacyLayout).
struct nuspecial_s {
  unsigned char pad0[0x30];
  struct nuvec_s pos; // 0x30
  unsigned char pad1[0x40 - 0x3c];
  struct nuinstance_s *instance; // 0x40
  char *name;                    // 0x44
  unsigned int flags;            // 0x48, 0x200 = collision
  void *app_data;                // 0x4c
};

// Per-object bounds (saga NuSpecialLegacyObjectBoundsLayout).
struct numtllink_s {
  struct numtllink_s *next; // 0x00
  void *material;           // 0x04
};

struct nugobject_s {
  unsigned char pad0[0xc];
  struct numtllink_s *materials; // 0x0c
  unsigned char pad10[0x14 - 0x10];
  float origin_radius; // 0x14
  unsigned char pad18[0x1c - 0x18];
  struct nuvec_s min;    // 0x1c
  struct nuvec_s max;    // 0x28
  struct nuvec_s center; // 0x34
  float radius;          // 0x40
  unsigned char pad44[0x4c - 0x44];
  struct nugobject_s
      *next; // 0x4c, LOD chain (NuSpecialGetMtl walks to the end)
};

// 0xc bytes per display-special LOD (saga clip_objects).
struct nuclipobject_s {
  int f0;
  int *material_ids; // 0x04
  int f8;
};

// 0xc bytes per entry in nugscn_s::splines. length is signed (movsx), pts is
// read as NUVEC[] (PointAlongSpline, SplineLength).
struct nugspline_s {
  short length;        // 0x00
  short pt_size;       // 0x02, signed: MoveSplinePosition movsx
  char *name;          // 0x04
  struct nuvec_s *pts; // 0x08
};

// Display-list special, 0xd0 bytes (saga NUDISPLAYSPECIAL).
struct NUDISPLAYSPECIAL {
  struct numtx_s instance_mtx; // 0x00
  struct numtx_s draw_mtx;     // 0x40
  struct nuvec_s min;          // 0x80
  unsigned char pad8c[0x90 - 0x8c];
  struct nuvec_s max; // 0x90
  unsigned char pad0[0xa0 - 0x9c];
  struct nuvec_s center;               // 0xa0
  float radius;                        // 0xac
  struct nuclipobject_s *clip_objects; // 0xb0
  char *name;                          // 0xb4
  unsigned int flags; // 0xb8, 0x200 = collision, bit 1 = visible
  float *clip_range;  // 0xbc, LOD distances, 0-terminated
  int instance_ix;    // 0xc0
  struct nuinstanim_s *instance_animation; // 0xc4, -1 when unset
  unsigned char pad3[0xcc - 0xc8];
  void *app_data; // 0xcc
};

struct nudisplay_list_s {
  unsigned char pad0[0x48];
  unsigned char *visibility_flags; // 0x48, per instance, bit 0 = visible
  unsigned char pad4c[0x50 - 0x4c];
  void **mtls; // 0x50
  unsigned char pad54[0x6c - 0x54];
  int nspecials;                     // 0x6c
  struct NUDISPLAYSPECIAL *specials; // 0x70
  unsigned char pad74[0x76 - 0x74];
  unsigned char instance_visibility_enabled; // 0x76, bit 0
};
