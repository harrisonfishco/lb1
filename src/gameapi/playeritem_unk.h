// gameapi/playeritem_unk.h: PLAYERITEMTYPE_s, PLAYERITEM_s.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/numath/nuvec.h"

// Where an item sits on the character: in the hand or put away.
struct PLAYERITEMPLACE_s {
  i16 id;
  u16 mask;
  f32 off0, off1, off2;
  i32 rot0, rot1, rot2;
  f32 scale;
  u8 flags;
  u8 pad21, pad22, pad23;
};

// One "item_type" of the items file (PlayerItemTypeSys_Load).
struct PLAYERITEMTYPE_s {
  char name[0x20];              // 0x00
  char bolt_type[0x10];         // 0x20
  u64 flags;                    // 0x30
  f32 hold_time;                // 0x38
  f32 respawn_time;             // 0x3c
  f32 lifetime;                 // 0x40
  nuvec_s special_offset;       // 0x44
  nuvec_s shoot_offset;         // 0x50
  PLAYERITEMPLACE_s hold;       // 0x5c
  PLAYERITEMPLACE_s putaway[2]; // 0x80
  i16 level_object;             // 0xc8
  i16 throw_action;
  i16 bash_action;
  i16 idle_action;
  i16 in_action;
  i16 out_action;
  i16 shoot_action;
  i16 shootback_action;
  i16 shootleft_action;
  i16 shootright_action;
  i16 run_action;
  i16 walk_action;
  i16 tiptoe_action;
  i16 jump_action;
  i16 land_action; // 0xe4
  i16 sfx_pickup;
  i16 sfx_putdown;
  i16 sfx_shoot;
  i16 sfx_smash;
  i16 sfx_update;
  i16 sfx_putaway;
  i16 sfx_takeout;
  i16 sfx_bash;     // 0xf4
  u16 plug_mask;    // 0xf6
  i16 terrain_id;   // 0xf8
  u8 max_ammo;      // 0xfa
  u8 bolt_id;       // 0xfb
  i8 rating;        // 0xfc
  i8 putaway_count; // 0xfd
  u8 index;         // 0xfe
  u8 padff;
  nuhspecial_s special; // 0x100
  i16 gdeb_kill[3];     // 0x10c
  i16 pdeb_kill[3];     // 0x112
};

// The blow-up an item was picked up from (FUN_005edb60, FUN_005edbf0).
struct BLOWUPREF_s { // size 0x8
  u32 flags;         // 0x0, level 10 bits, index 10 bits, 0x100000 = set
  u32 plug_flags;    // 0x4
};

// An item a character carries (GameObject_s::items).
struct PLAYERITEM_s {       // size 0x28
  NULISTLNK link;           // 0x00
  PLAYERITEMTYPE_s *type;   // 0x08
  BLOWUPREF_s id;           // 0x0c
  PLAYERITEMPLACE_s *place; // 0x14, NULL: gone
  f32 hold_timer;           // 0x18
  f32 scale;                // 0x1c
  f32 lifetime;             // 0x20
  u8 ammo;                  // 0x24
  u8 b25;                   // 0x25
  u8 state;                 // 0x26, 2 = in the hand
  u8 flags;                 // 0x27, 1 = in use
};
