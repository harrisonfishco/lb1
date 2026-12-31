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

// The display list of particle groups whose material has none.
struct PartList_s {                // size 0x44
  struct PartScene_s *scene;       // 0x00
  i32 material_id;                 // 0x04
  struct Unk6eaee0 *state;         // 0x08
  u8 *mtl_item;                    // 0x0c
  struct DynItem7329f0 *first;     // 0x10
  struct Unk006f16a0Cmd *mtl_last; // 0x14
  u8 *dynamic_geometry;            // 0x18
  u8 pad1c[8];
  u8 *items; // 0x24
  u8 pad28[0x44 - 0x28];
};

// The scenes to draw, and their materials.
struct UnkAnimSceneList { // size 0x518
  i32 count;
  NUDISPLAY_LIST_VIEW *scenes[256];
  NUDISPLAY_LIST_VIEW dynamic_scene; // 0x404
  u8 pad488[0x494 - 0x488];
  i32 new_material_count;                  // 0x494
  struct NUMTL_PS **new_materials;         // 0x498
  u32 deleted_material_count;              // 0x49c
  struct Unk71fe40Obj **deleted_materials; // 0x4a0
  u8 *material_used;                       // 0x4a4
  i32 default_sort_flags;                  // 0x4a8
  u32 material_buffer;                     // 0x4ac
  u32 material_buffer_end;                 // 0x4b0
  u8 *material_buffers_used;               // 0x4b4
  PartList_s particles;                    // 0x4b8
  char particle_state[20];                 // 0x4fc
  i32 sort_count;                          // 0x510
  struct NUDISPLAYSORTNODE *sort_list;     // 0x514
};
