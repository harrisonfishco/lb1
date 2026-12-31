// batman/worldinfo_type_unk.h: WORLDINFO_s on its own, for files that have
// their own GameObject_s. Only fields with evidence.

#pragma once

#include "../gameapi/levelsfxentry_unk.h"
#include "../gameapi/levelsplines_unk.h"
#include "../gameapi/minikit_unk.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nuhspecial.h"

struct nugscn_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
struct AISYS_s;
struct AILOCATOR_s;
struct GAMECAMERA_s;
struct GIZTORPMACHINESYS_s;

// 0x2c-byte entries of the list at WORLDINFO_s+0x5220.
struct GIZMOPICKUP_s { // GIZMOPICKUP_s
  char name[8];        // 0x00
  nuvec_s position;    // 0x08
  char type_code;      // 0x14
  u8 b15;              // 0x15, bit 1: add as a gizmo
  u8 model_variant;    // 0x16
  u8 b17;              // 0x17
  union {
    struct {
      u16 state_bit0 : 1;  // 0x18
      u16 enabled : 1;     // bit 1
      u16 visible : 1;     // bit 2
      u16 collected : 1;   // bit 3
      u16 state_bits4 : 3; //
      u16 activated : 1;   // bit 7
      u16 state_hi : 8;    //
    };
    u16 state; // 0x18
  };
  u8 pad1[0x1c - 0x1a];
  f32 shadow_y;  // 0x1c
  u16 rot_x;     // 0x20
  u16 rot_z;     // 0x22
  u8 b24;        // 0x24, room
  u8 type_index; // 0x25
  u16 rotation;  // 0x26
  f32 timer;     // 0x28
};

struct Unk_WorldInfo5220 {
  GIZMOPICKUP_s *list;      // 0x00
  GIZMOPICKUP_s *temp_list; // 0x04
  i32 count;                // 0x08
  i32 cursor;               // 0x0c, into temp_list
  i32 f10;                  // 0x10
  f32 draw_distance;        // 0x14
  f32 pickup_scale;         // 0x18
  f32 gravity;              // 0x1c
};

// One per level object (0x10 bytes), after saga's LEVEL_OBJECT_RUNTIME: a
// special handle, then what the loader adds. Indexed by level-object id.
struct LEVEL_OBJECT_RUNTIME_s {
  nuhspecial_s special; // 0x00
  i16 platform_id;      // 0x0c, saga name
  u8 active;            // 0x0e, nonzero: the level has this object
  u8 pad0f;
};

struct WORLDINFO_s {
  char dir[0x80];         // 0x00, levels/...
  char config_file[0x80]; // 0x80
  variptr_u buffer_start; // 0x100
  variptr_u buffer_ptr;   // 0x104
  variptr_u buffer_end;   // 0x108
  i32 config_count;       // 0x10c
  i32 f110;        // 0x110, nonzero: loaded once, WorldInfo_Dump has work
  i32 loaded;      // 0x114, nonzero: Game_Exit dumps this world
  i32 initialized; // 0x118
  union {
    u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
    i32 reset_flags_all;
  };
  i32 level_idx;                          // 0x120
  i32 area_index;                         // 0x124, SuperCounter_AreaCheck area
  i32 episode_index;                      // 0x128
  struct LEVELDATA_s *current_level;      // 0x12c
  struct AREADATA_s *area;                // 0x130
  struct LEVELPROGRESS_s *level_progress; // 0x134
  struct APIDEBRISSYS_s *debris_sys;      // 0x138
  void *part_debris_sys;                  // 0x13c
  nugscn_s *current_gscn;                 // 0x140
  nugscn_s *scn144;                       // 0x144
  nugscn_s *scn148;                       // 0x148
  nuvec_s level_min;                      // 0x14c, saga name
  nuvec_s level_max;                      // 0x158, saga name
  u8 scene_progress[0x2800];              // 0x164
  void *terrain;                          // 0x2964
  struct GAMEANIMSYS_s *game_anim_sys;    // 0x2968
  u32 terrain_buffer_used;                // 0x296c, WorldInfo_Load
  u32 u2970;                              // 0x2970
  i32 i2974;                              // 0x2974
  void *icons_scene;                      // 0x2978
  MINIKIT minikit;                        // 0x297c, of this area
  MINIKIT status_minikits[2];             // 0x2994, of the status screen
  struct CHARSCENE_s *character_scenes;   // 0x29c4
  struct MINIKIT **minikits;              // 0x29c8, one per area, for the hub
  struct SOCKSYS_s *sock_sys;             // 0x29cc
  struct APIOBJECTSYS_s *api_object_sys;  // 0x29d0
  u8 room_visibility_flag;                // 0x29d4
  u8 rooms_visible[0x100];                // 0x29d5
  u8 pad5x[3];
  u8 *rooms_visible_ptr; // 0x2ad8, one byte per portal room (GizObstacles_Draw)
  i32 page_pp;           // 0x2adc
  i32 page_part;         // 0x2ae0
  i32 page_anim;         // 0x2ae4
  i32 page_grass;        // 0x2ae8
  void *burnset;         // 0x2aec
  struct cutsys_s *cutscene_sys;         // 0x2af0
  struct RTL_SET *rtl_set;               // 0x2af4
  i32 rtl_direction_id;                  // 0x2af8
  nuvec_s *rtl_direction;                // 0x2afc
  struct LIGHTINGSET_s *lighting_set;    // 0x2b00
  LEVEL_OBJECT_RUNTIME_s *lev_objs;      // 0x2b04, saga name
  union {                                // 0x2b08
    struct nugspline_s **camera_splines; // LEVELSPLINECOUNT
    struct LEVELSPLINES_s *level_splines;
  };
  GIZMOSYS_s *gizmo_sys;    // 0x2b0c
  struct GIZFLOW *giz_flow; // 0x2b10
  u8 pad7[0x2b20 - 0x2b14];
  u16 sfx_bits[100]; // 0x2b20
  u8 pad2be8[0x2bec - 0x2be8];
  struct CHARPLATFORMSYS_s *char_platform_sys; // 0x2bec
  struct HubMiniKit *hub_minikits;             // 0x2bf0, one per area
  i32 i2bf4;                                   // 0x2bf4
  AISYS_s *aisys;                              // 0x2bf8
  i32 processor_count;                         // 0x2bfc
  u8 processors[0x4780 - 0x2c00]; // 0x2c00, 0xdc-byte LEVELSCRIPTPROCESS
  struct ai_control_system_s *ai_path_cnx_control_sys; // 0x4780
  void *ai_path_cnx_helper_sys;                        // 0x4784
  struct AITRIGGERSETSYS_s *ai_trigger_set_sys;        // 0x4788
  struct climb_system_s *climb_sys;                    // 0x478c
  struct TELEPORT_s *teleports;                        // 0x4790
  i32 teleport_count;                                  // 0x4794
  struct ZIPUP_s *zipups;                              // 0x4798
  i32 zipup_count;                                     // 0x479c
  struct TUBE_s *tubes;                                // 0x47a0
  i32 tube_count;                                      // 0x47a4
  struct DOOR_s *doors;                                // 0x47a8
  i32 door_count;                                      // 0x47ac
  struct DOOR_s *start_door;                           // 0x47b0
  struct GIZOBSTACLESYS_s *giz_obstacle_sys;           // 0x47b4
  struct GIZBUILDITSYS_s *giz_buildit_sys;             // 0x47b8
  struct GIZFORCESYS_s *giz_force_sys;                 // 0x47bc
  struct GIZDIGSYS_s *giz_dig_sys;                     // 0x47c0
  struct EQUIVALENTOBJECTGROUP_s *equivalent_groups;   // 0x47c4
  i32 equivalent_group_count;                          // 0x47c8
  struct GIZTURRETSYS_s *giz_turret_sys;               // 0x47cc
  struct PUSHBLOCK_s *pushblocks;                      // 0x47d0
  i32 pushblock_count;                                 // 0x47d4
  nuvec_s *pushblock_positions;                        // 0x47d8
  i32 pushblock_position_count;                        // 0x47dc
  i32 special_sfx_count;                               // 0x47e0
  struct SpecialSfxEntry *special_sfx;                 // 0x47e4
  i32 special_sfx_event_count;                         // 0x47e8
  struct SpecialSfxEvent *special_sfx_events;          // 0x47ec
  u8 pad47f0[0x47f4 - 0x47f0];
  struct SPINNER_s *spinners;       // 0x47f4
  i32 spinner_count;                // 0x47f8
  void *spinner_pool;               // 0x47fc
  struct GRABBERSYS_s *grabber_sys; // 0x4800
  u8 pad4804[0x4808 - 0x4804];
  struct RIPPLEEFFECT_s *ripple_effects; // 0x4808
  i32 ripple_effect_count;               // 0x480c
  union {                                // 0x4810
    i32 ripple_effect_indices[2];
    struct {
      i32 water_ripple_effect;
      i32 sabre_ripple_effect;
    };
  };
  struct sGizFlockSys *gizflock_sys; // 0x4818
  struct EDSPLINE_s *splines;        // 0x481c
  i32 spline_count;                  // 0x4820
  LEVELSFXENTRY_s level_sfx[64];     // 0x4824
  i32 level_sfx_count;               // 0x4c24
  u8 pad8b1[0x51a8 - 0x4c28];
  struct FADER_s *faders; // 0x51a8
  i32 fader_count;        // 0x51ac
  u8 pad8b2[0x51bc - 0x51b0];
  struct PORTALDOOR_s *portal_doors;           // 0x51bc
  i32 portal_door_count;                       // 0x51c0
  struct level_sfx_pulse_prefix_s *pulses_sys; // 0x51c4
  struct MiniKitSys *minikit_piece_sys;        // 0x51c8
  struct TIGHTROPE_s *tightropes;              // 0x51cc
  i32 tightrope_count;                         // 0x51d0
  struct SIGNAL_s *signals;                    // 0x51d4
  i32 signal_count;                            // 0x51d8
  struct LEVER_s *levers;                      // 0x51dc
  i32 lever_count;                             // 0x51e0
  struct GIZPANELSYS_s *gizpanel_sys;          // 0x51e4
  u8 pad51e8[0x51ec - 0x51e8];
  struct TECHNO_s *technos;                     // 0x51ec
  i32 techno_count;                             // 0x51f0
  struct GRAPPLE_s *grapples;                   // 0x51f4
  i32 grapple_count;                            // 0x51f8
  struct SHARD_s *shards;                       // 0x51fc
  i32 shard_count;                              // 0x5200
  struct WHIPPER_s *whippers;                   // 0x5204
  i32 whipper_count;                            // 0x5208
  struct ATTRACTO_s *attractos;                 // 0x520c
  i32 attracto_count;                           // 0x5210
  struct LEDGE_s *ledges;                       // 0x5214
  i32 ledge_count;                              // 0x5218
  struct SECURITYDOORSYS_s *securitydoor_sys;   // 0x521c
  Unk_WorldInfo5220 *p5220;                     // 0x5220
  i32 gizmo_blowup_type_count;                  // 0x5224
  i32 gizmo_blowup_count;                       // 0x5228
  struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x522c
  GIZMOBLOWUP_s *gizmo_blowups;                 // 0x5230
  i32 blowup_targets;                           // 0x5234
  struct GIZMOBLOWUP_s **blowup_target_list;    // 0x5238
  u8 pad523c[0x5250 - 0x523c];
  struct numtx_s *gizmo_blowup_mtx_buffer;           // 0x5250
  struct GIZMOBLOWUPTYPE_s *predefined_blowup_types; // 0x5254
  i32 gizmo_blowup_extra_types;                      // 0x5258
  f32 f525c;                                         // 0x525c
  struct MINICUT_s *minicuts;                        // 0x5260
  struct MINICUTPART_s *minicut_parts;               // 0x5264
  i32 minicut_count;                                 // 0x5268
  struct GIZTIMER_s *giz_timers;                     // 0x526c
  i32 giz_timer_count;                               // 0x5270
  struct GIZTORPMACHINESYS_s *giz_torp_machine_sys;  // 0x5274, saga name
  struct GIZRANDOMSYS_s *giz_randoms;                // 0x5278
  struct GIZSPECIALSYS_s *giz_special_sys;           // 0x527c
  struct GAMEANTINODESYS_s *game_antinode_sys;       // 0x5280
  struct EDGIZSHADOW_s *shadow_editor;               // 0x5284
  struct GIZBOMBGENSYS_s *giz_bombgen_sys;           // 0x5288
  struct RAILSYS_s *rail_sys;                        // 0x528c
  struct Unk636f10Aux *bug_pit_sys;                  // 0x5290
  struct Res00611170 *customiser_resources[11];      // 0x5294, by category
  nugscn_s *customiser_shared[11];                   // 0x52c0
  nugscn_s *customiser_scene;                        // 0x52ec
  struct TRAFFICANIMSYS_s *trafficanim_sys;          // 0x52f0
  struct BDSYS_s *bd_sys;                            // 0x52f4
  struct PLUGSYS_s *plug_sys;                        // 0x52f8
  struct PUZZLESYS_s *puzzle_sys;                    // 0x52fc
  struct List00430f60 *f5300;                        // 0x5300
  i32 belt_active;                                   // 0x5304
  u32 ripple_mtls;                                   // 0x5308
  u8 pad530c[0x5380 - 0x530c];
  nuvec_s light_ambient; // 0x5380, of what the lights scene reaches
  f32 light_scale;       // 0x538c
  struct TERRSURFACE_s *surface_types; // 0x5390, this level's own SurfaceTypes
  struct TERRSURFACE_s *layer_types;   // 0x5394, and LayerTypes
  struct CutsceneEntry_s *cutscene_characters; // 0x5398
  i32 cutscene_character_count;                // 0x539c
  struct Unk5f3600Set *f53a0;                  // 0x53a0
  struct Unk5e33f0Ent *u53a4;                  // 0x53a4
  i32 u53a4_count;                             // 0x53a8
  struct vufnt_s *font;                        // 0x53ac
  struct SHOP_s *shop;                         // 0x53b0
  struct LightningManager *lightning;          // 0x53b4
  i32 fogless_special_count;                   // 0x53b8, drawn without fog
  nuhspecial_s *fogless_specials;              // 0x53bc
  nuhspecial_s *u53c0;                         // 0x53c0, FUN_004785a0
  struct GAMESAVE_s *saved_game; // 0x53c4, WorldInfo[] stride is 0x53c8
};
