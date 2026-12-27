// Objects of the display list system (saga-pc nu2api/nu3d_includes.cpp) that
// several files share; file name unproven.
#pragma once

#include "../nucore/common.h"

typedef struct NUDISPLAY_LIST_VIEW { // size 0x84
  u8 pad0[4];
  i32 item_count;                    // 0x04
  struct nudisplaylistitem_s *items; // 0x08
  u8 padc[4];
  u32 clip_count; // 0x10
  u8 pad14[0x14];
  f32 *fade_levels;     // 0x28
  f32 *far_clip_ranges; // 0x2c
  void *clip_used[2];   // 0x30
  u8 pad38[0x10];
  i8 *material_flags;                      // 0x48
  u32 material_count;                      // 0x4c
  struct numtl_s **display_materials;      // 0x50
  struct nudisplaylist_s **material_lists; // 0x54
  void *material_used[2];                  // 0x58
  i32 sort_count;                          // 0x60
  struct nusortpri_s *sort_pris;           // 0x64
  u8 pad68[0xc];
  u32 render_flags; // 0x74
  u8 pad78[4];
  i32 unknown_7c;    // 0x7c
  void *local_state; // 0x80
} NUDISPLAY_LIST_VIEW;

struct UnkAnimSceneList { // size 0x404
  i32 count;
  NUDISPLAY_LIST_VIEW *scenes[256];
};

// The display list of particle groups whose material has none.
struct PartList_s {                // size 0x44
  struct PartScene_s *scene;       // 0x00
  i32 material_id;                 // 0x04
  struct Unk6eaf10 *state;         // 0x08
  u8 *mtl_item;                    // 0x0c
  struct DynItem732a40 *first;     // 0x10
  struct Unk006f16d0Cmd *mtl_last; // 0x14
  u8 *dynamic_geometry;            // 0x18
  u8 pad1c[8];
  u8 *items; // 0x24
  u8 pad28[0x44 - 0x28];
};

// GLOBAL: LEGOBATMAN 0x029f441c
extern NUDISPLAY_LIST_VIEW g_unk029f441c;
