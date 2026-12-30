// gameapi/hubareainfo_unk.h: HUBAREAINFO_s and HUBEPISODEINFO_s, the doors and
// maps of the hub.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "area_unk.h"
#include "edata_unk.h"
#include "gizmo_unk.h"

struct nugspline_s;

typedef struct HUBAREAINFO_s {
  char *area;    // 0x00
  char *gizmo;   // 0x04
  char *special; // 0x08
  char *gizmo2;  // 0x0c
  char *camera;  // 0x10
  f32 minikit_y; // 0x14, how far up the minikit is moved
  f32 f18;       // 0x18
  u8 b1c;        // 0x1c
  u8 b1d;        // 0x1d
  u8 pad1e[0x20 - 0x1e];
  AREADATA_s *areadata;       // 0x20
  GIZMO_s *gizmo_ptr;         // 0x24
  nuhspecial_s sp;            // 0x28
  GIZMO_s *gizmo2_ptr;        // 0x34
  GIZMO_s *camera_gizmo;      // 0x38
  nugspline_s *camera_spline; // 0x3c
} HUBAREAINFO;
typedef struct HUBEPISODEINFO_s {
  i16 episode;    // 0x00
  u16 output;     // 0x02, of the gizmo
  char *gizmo;    // 0x04
  char *special;  // 0x08
  char *special2; // 0x0c
  char *spline;   // 0x10
  u8 open;        // 0x14
  u8 cursor;      // 0x15, the area picked in the menu
  u8 pad16[0x18 - 0x16];
  EDATA_s *level;          // 0x18
  GIZMO_s *gizmo_ptr;      // 0x1c
  nuhspecial_s sp;         // 0x20
  nuhspecial_s sp2;        // 0x2c
  nugspline_s *spline_ptr; // 0x38
} HUBEPISODEINFO;
