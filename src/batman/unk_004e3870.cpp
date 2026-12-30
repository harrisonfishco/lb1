// batman/unk_004e3870.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"

#include "../gameapi/apichar_unk.h"
#include "../gameapi/detonator_unk.h"
#include "../gameapi/gamecharacterdata_unk.h"
#include "../nu2api/nucore/common.h"

#include "../gameapi/grabbersys_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// The structs below name only the fields this file uses.
struct MISSIONDATA;
typedef struct MISSIONSYS_s MISSIONSYS;
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;

#include "../gameapi/anim_unk.h"
#include "leveldata_unk.h"

struct LevelCutSfx {
  i16 id; // 0x00
  u8 pad02[0x14 - 2];
};

struct LevelCutInfo {
  u8 pad00[0x74];
  LevelCutSfx sfx[6]; // 0x74
};

struct LevelCutSys {
  LevelCutInfo **records;
  i32 count;
};

struct LevelCountedSys {
  void *items;
  i32 count;
};

struct LevelTerrainObj {
  u8 pad00[0x74];
  char name[0x3d8 - 0x74]; // 0x74
};

struct LevelSplines {
  u8 pad00[0x4c];
  void *double_score[5]; // 0x4c
};

struct CHARACTEREFFECT {
  i16 character_id; // 0x00
  u8 pad02[0x22 - 2];
  i16 sound_id; // 0x22
  u8 pad24[0x2c - 0x24];
};

struct GameObject_s;

i32 GameAudio_GetSfxId(i32 sfx);
void AddSfxIdUnique0059f2d0(i32 sfx, i32 *list, i32 *count, i32 max);
void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx);
void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
void AddLevelSfxGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, i32 *sfx_ids,
                         i32 *sfx_count, i32 max_sfx);
void FUN_005f0290(i32 unused, i32 *ids, i32 *count, i32 maximum);
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
i32 GCData_GetSfxId(i32 index);
void Pulses_AddSfx(LEVEL_SFX_PULSE *system, i32 *ids, i32 *count, i32 capacity);
void Unk_CollectEntryIds(int *out, int *out_count, struct IdListOwner *owner);
void Move_BEAST(GameObject_s *object);
extern "C" void SetSfxBitOnByIndex(i32 index);
extern "C" void SfxBitsCopyFromGlobal(u16 *bits);
extern "C" void TerrainForEachSoundId(i32 *list, void (*cb)(i32));

extern DETONATORSYS_s *Detonator;
extern LEVELDATA_s *STATUS_LDATA; // the status level
extern LEVELDATA_s *CREDITS_LDATA;
extern AREADATA_s *g_unk009ca8d8;
extern LEVELDATA_s *g_unk009ca7c4;
extern LEVELDATA_s *g_unk009ca7cc;
extern LEVELDATA_s *g_unk009ca838;
extern i32 Arcade;
extern i32 VehicleArea;
extern i16 id_RIDDLER;
extern i16 id_PENGUIN_BOMB;
extern i16 id_PENGUIN;
extern i16 id_MRFREEZE;
extern u16 CurrentSFXTAB[];

// from saga-pc legogame/sfx.cpp
void SetLevelSfxBits(WORLDINFO_s *world) {
  i32 i;
  i32 j;
  i32 character_id;
  i32 double_score;
  i32 sfx_ids[1024];
  i32 sfx_count = 0;

  for (i = 0; i < world->level_sfx_count; i++) {
    AddLevelSfxFromId(world->level_sfx[i].id, sfx_ids, &sfx_count, 0x400);
  }
  if (world->spinner_count > 0) {
    AddLevelSfxFromName("fly_paddle_rotate_lp", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("fly_paddle_stuck", sfx_ids, &sfx_count, 0x400);
  }
  if (world->teleport_count > 0) {
    AddLevelSfxFromName("env_door_flap", sfx_ids, &sfx_count, 0x400);
  }
  AddSfxIdUnique0059f2d0(0x73, sfx_ids, &sfx_count, 0x400);
  AddSfxIdUnique0059f2d0(0x74, sfx_ids, &sfx_count, 0x400);
  AddSfxIdUnique0059f2d0(0x75, sfx_ids, &sfx_count, 0x400);
  AddLevelSfxFromName("Grv_GuardWeaponLp", sfx_ids, &sfx_count, 0x400);
  if (world->grabber_sys != NULL) {
    AddLevelSfxFromId(world->grabber_sys->sfx[0], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber_sys->sfx[1], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber_sys->sfx[2], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber_sys->sfx[3], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber_sys->sfx[4], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber_sys->sfx[5], sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(world->grabber_sys->sfx[6], sfx_ids, &sfx_count, 0x400);
  }
  if (world->attracto_count > 0) {
    AddSfxIdUnique0059f2d0(0xb0, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb1, sfx_ids, &sfx_count, 0x400);
  }
  if (world->cutscene_sys != NULL) {
    for (i = 0; i < ((LevelCutSys *)world->cutscene_sys)->count; i++) {
      for (j = 0; j < 6; j++) {
        AddLevelSfxFromId(
            ((LevelCutSys *)world->cutscene_sys)->records[i]->sfx[j].id,
            sfx_ids, &sfx_count, 0x400);
      }
    }
  }
  Pulses_AddSfx(world->pulses_sys, sfx_ids, &sfx_count, 0x400);
  if (world->area != NULL && (world->area->flags & 1) != 0) {
    AddSfxIdUnique0059f2d0(0xbb, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xbc, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xc8, sfx_ids, &sfx_count, 0x400);
    if ((world->area->flags & 0x100000) != 0) {
      AddSfxIdUnique0059f2d0(0x61, sfx_ids, &sfx_count, 0x400);
    }
  } else {
    if (world->pushblock_count > 0) {
      AddLevelSfxFromName("Block_Shove", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("Block_Push_Lp", sfx_ids, &sfx_count, 0x400);
    }
    AddLevelSfxFromName("exp_thermalDet", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("imp_thermalDet_attach", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromId(GameAudio_GetSfxId(0x8f), sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5c, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5d, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5e, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x5f, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x60, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xac, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xad, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xae, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xaf, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb3, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x93, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x94, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x98, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x97, sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("swim_splash_water", sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x1c, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x18, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x19, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xab, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb4, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb5, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xb2, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x9d, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0xc6, sfx_ids, &sfx_count, 0x400);
    if (Detonator != NULL) {
      for (i = 0; i < Detonator->bomb_count; i++) {
        AddSfxIdUnique0059f2d0(Detonator->bombs[i].u1e, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->bombs[i].u20, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->bombs[i].u22, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->bombs[i].u24, sfx_ids, &sfx_count,
                               0x400);
        AddSfxIdUnique0059f2d0(Detonator->bombs[i].u26, sfx_ids, &sfx_count,
                               0x400);
      }
    }
  }
  if (world->teleport_count > 0) {
    AddSfxIdUnique0059f2d0(0x99, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x9a, sfx_ids, &sfx_count, 0x400);
  }
  if (world->tightrope_count > 0) {
    AddSfxIdUnique0059f2d0(0x1d, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x1e, sfx_ids, &sfx_count, 0x400);
  }
  if (world->securitydoor_sys != NULL &&
      ((LevelCountedSys *)world->securitydoor_sys)->count > 0) {
    AddSfxIdUnique0059f2d0(0xa7, sfx_ids, &sfx_count, 0x400);
  }
  AddSfxIdUnique0059f2d0(0x83, sfx_ids, &sfx_count, 0x400);
  AddSfxIdUnique0059f2d0(0x51, sfx_ids, &sfx_count, 0x400);
  if (world->signal_count > 0) {
    AddLevelSfxFromName("SuitChange", sfx_ids, &sfx_count, 0x400);
    for (i = 0; i < world->signal_count; i++) {
      switch (((LevelTerrainObj *)world->signals)[i].name[0]) {
      case 'r':
        if (((LevelTerrainObj *)world->signals)[i].name[1] == 'm' &&
            GetSfxId("FS_Magnetic_Normal") < 0) {
          AddLevelSfxFromName("FS_Magnetic_Normal", sfx_ids, &sfx_count, 0x400);
          AddLevelSfxFromName("FS_Magnetic_Surface", sfx_ids, &sfx_count,
                              0x400);
        }
        break;
      case 'b':
        if (((LevelTerrainObj *)world->signals)[i].name[1] == 'c' &&
            GetSfxId("Demo_BombBeep") < 0) {
          AddLevelSfxFromName("Demo_BombBeep", sfx_ids, &sfx_count, 0x400);
        }
        break;
      }
    }
  }
  if (world->current_level->sfx_ambient != -1) {
    AddLevelSfxFromId(world->current_level->sfx_ambient, sfx_ids, &sfx_count,
                      0x400);
  }
  if (world->current_level == STATUS_LDATA ||
      (world->current_level->flags & 0x400) != 0) {
    AddLevelSfxFromName("Status_GoldBarDec", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("TrueJedi_NOT", sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x39, sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Char_Icon_App", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Char_Icon_Slide", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("LegoClicks", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Shop_BuyCheat", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Jp_Ana_Jump", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("PickupCoin", sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x3e, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x3f, sfx_ids, &sfx_count, 0x400);
  } else if (world->area != NULL && (world->area->flags & 4) != 0) {
    AddLevelSfxFromName("Victory", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("exp_debris", sfx_ids, &sfx_count, 0x400);
  } else if (world->current_level == CREDITS_LDATA) {
    AddSfxIdUnique0059f2d0(0x3e, sfx_ids, &sfx_count, 0x400);
  }
  if (world->area != NULL) {
    if (world->area->super_counter_count != 0) {
      AddSfxIdUnique0059f2d0(0x76, sfx_ids, &sfx_count, 0x400);
    }
    if ((world->area->flags & 0x40) != 0) {
      AddLevelSfxFromName("Shop_BuyCheat", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("Shop_NotEnufMuny", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("ui_ZoomIn", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("ui_ZoomOut", sfx_ids, &sfx_count, 0x400);
      AddLevelSfxFromName("ui_hover_lp", sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc1, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xbf, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc0, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc2, sfx_ids, &sfx_count, 0x400);
      AddSfxIdUnique0059f2d0(0xc3, sfx_ids, &sfx_count, 0x400);
    } else if (world->area == g_unk009ca8d8) {
      AddSfxIdUnique0059f2d0(0xc5, sfx_ids, &sfx_count, 0x400);
    }
  }
  if (Mission_Active(NULL) != NULL) {
    AddLevelSfxFromName("Victory", sfx_ids, &sfx_count, 0x400);
  }
  if (Arcade != 0) {
    AddLevelSfxFromName("env_padLight_on", sfx_ids, &sfx_count, 0x400);
  }
  if (apicharsys->loaded_model_count > 0 &&
      (world->current_level->flags & 2) != 0 && VehicleArea == 0) {
    AddSfxIdUnique0059f2d0(0x20, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x21, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x23, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x24, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x2b, sfx_ids, &sfx_count, 0x400);
    AddSfxIdUnique0059f2d0(0x2c, sfx_ids, &sfx_count, 0x400);
  }
  for (character_id = 0; character_id < apicharsys->character_count;
       character_id++) {
    if (apicharsys->playermodelids[character_id] != -1 &&
        (apicharsys->models[apicharsys->playermodelids[character_id]].flags &
         1) != 0) {
      CHARACTERDATA *character = &CDataList[character_id];
      GAMECHARACTERDATA_s *config =
          (GAMECHARACTERDATA_s *)character->game_character;
      if ((character->model_flags & 0x2000) != 0) {
        AddSfxIdUnique0059f2d0(0xbc, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_die != -1) {
        AddLevelSfxFromId(config->sfx_die, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_hurt != -1) {
        AddLevelSfxFromId(config->sfx_hurt, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_grunt != -1) {
        AddLevelSfxFromId(config->sfx_grunt, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags13c & 0x800000) != 0) {
        AddSfxIdUnique0059f2d0(0xc4, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_doomed != -1) {
        AddLevelSfxFromId(config->sfx_doomed, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_engine != -1) {
        AddLevelSfxFromId(config->sfx_engine, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_siren != -1) {
        AddLevelSfxFromId(config->sfx_siren, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_shoot != -1) {
        AddLevelSfxFromId(config->sfx_shoot, sfx_ids, &sfx_count, 0x400);
      }
      if ((i16)config->sfx_footstep != -1) {
        AddLevelSfxFromId((i16)config->sfx_footstep, sfx_ids, &sfx_count,
                          0x400);
      }
      if (config->sfx_chatter != -1) {
        AddLevelSfxFromId(config->sfx_chatter, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_sabre != -1) {
        AddLevelSfxFromId(config->sfx_sabre, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_punch != -1) {
        AddLevelSfxFromId(config->sfx_punch, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_punch_hit != -1) {
        AddLevelSfxFromId(config->sfx_punch_hit, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_beepbeep != -1) {
        AddLevelSfxFromId(config->sfx_beepbeep, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_phobia != -1) {
        AddLevelSfxFromId(config->sfx_phobia, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_land_normal != -1) {
        AddLevelSfxFromId(config->sfx_land_normal, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_land_lunge != -1) {
        AddLevelSfxFromId(config->sfx_land_lunge, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_land_slam != -1) {
        AddLevelSfxFromId(config->sfx_land_slam, sfx_ids, &sfx_count, 0x400);
      }
      if (config->sfx_land_combatroll != -1) {
        AddLevelSfxFromId(config->sfx_land_combatroll, sfx_ids, &sfx_count,
                          0x400);
      }
      if ((config->flags13c & 0x20000000) != 0) {
        AddSfxIdUnique0059f2d0(0x7a, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7b, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7c, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7d, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x7e, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags148 & 0x4000000) != 0) {
        AddSfxIdUnique0059f2d0(0xba, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags144 & 0x10) != 0) {
        AddSfxIdUnique0059f2d0(0xbd, sfx_ids, &sfx_count, 0x400);
      }
      for (i = 0; i < 6 && config->sfx_misc[i] != -1; i++) {
        AddLevelSfxFromId(config->sfx_misc[i], sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags13c & 0x400) != 0) {
        AddLevelSfxFromName("TowCable_Fire", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("TowCable_Latch", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("TowCable_Detach", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("TowCable_Snap", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Elec_Bars_Loop", sfx_ids, &sfx_count, 0x400);
      }
      if (GCData_GetSfxId(character_id) != 0) {
        AddSfxIdUnique0059f2d0(0x6e, sfx_ids, &sfx_count, 0x400);
      }
      if (character->move_fn == Move_BEAST) {
        AddLevelSfxFromName("Lego_Poo", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("Lego_PLOP", sfx_ids, &sfx_count, 0x400);
        AddLevelSfxFromName("FliesLp", sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags148 & 0x200) != 0) {
        AddSfxIdUnique0059f2d0(0x6f, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x70, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x71, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags148 & 0x800000) != 0) {
        AddSfxIdUnique0059f2d0(0x9d, sfx_ids, &sfx_count, 0x400);
      }
      if ((config->flags14c & 8) != 0) {
        AddSfxIdUnique0059f2d0(0xa1, sfx_ids, &sfx_count, 0x400);
      }
      CHARACTEREFFECT *effect = (CHARACTEREFFECT *)character->effects;
      if (effect != NULL) {
        while (effect->character_id != -1) {
          if (effect->sound_id != -1) {
            AddLevelSfxFromId(effect->sound_id, sfx_ids, &sfx_count, 0x400);
          }
          effect++;
        }
      }
      if (character_id == id_PENGUIN || character_id == id_PENGUIN_BOMB) {
        AddSfxIdUnique0059f2d0(0x87, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0x88, sfx_ids, &sfx_count, 0x400);
      }
      if (character_id == id_MRFREEZE) {
        AddSfxIdUnique0059f2d0(0xb8, sfx_ids, &sfx_count, 0x400);
        AddSfxIdUnique0059f2d0(0xb9, sfx_ids, &sfx_count, 0x400);
      }
      if (character_id == id_RIDDLER) {
        AddLevelSfxFromName("Riddler_MindControl_Zap", sfx_ids, &sfx_count,
                            0x400);
      }
    }
  }
  if (world->puzzle_sys != NULL &&
      ((LevelCountedSys *)world->puzzle_sys)->count > 0) {
    AddLevelSfxFromName("Puzzle_Simon_Light", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Select_Good", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Select_Bad", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Complete", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("Puzzle_Cursor", sfx_ids, &sfx_count, 0x400);
  }
  if (Arcade != 0 || (world->current_level->flags & 0x800) != 0) {
    double_score = 1;
  } else {
    double_score = 0;
    for (i = 0x13; !double_score && i <= 0x17;) {
      if (world->camera_splines[i] != NULL) {
        double_score = 1;
      } else {
        i++;
      }
    }
  }
  if (double_score) {
    AddLevelSfxFromName("ui_DoubleScoreEntry", sfx_ids, &sfx_count, 0x400);
    AddLevelSfxFromName("ui_DoubleScoreText", sfx_ids, &sfx_count, 0x400);
  }
  if (world->current_level == g_unk009ca7c4) {
    AddLevelSfxFromName("Sprinkler_Lp", sfx_ids, &sfx_count, 0x400);
  }
  if (world->current_level == g_unk009ca7cc) {
    AddLevelSfxFromName("GreenManGrow", sfx_ids, &sfx_count, 0x400);
  }
  if (world->current_level == g_unk009ca838) {
    AddLevelSfxFromName("Canon_fire_comedy", sfx_ids, &sfx_count, 0x400);
  }
  AddLevelSfxGizmoSys(world->gizmo_sys, world, sfx_ids, &sfx_count, 0x400);
  FUN_005f0290((i32)world, sfx_ids, &sfx_count, 0x400);
  Unk_CollectEntryIds((i32 *)sfx_ids, (i32 *)&sfx_count,
                      (struct IdListOwner *)world);
  for (i = 0; i < 0x640; i++) {
    u32 bits = 16;
    if ((world->sfx_bits[(u32)i / bits] & (1 << ((u32)i % bits))) != 0) {
      AddLevelSfxFromId(i, sfx_ids, &sfx_count, 0x400);
    }
  }
  sfx_ids[sfx_count] = -1;
  if (sfx_count > 0) {
    TerrainForEachSoundId(sfx_ids, SetSfxBitOnByIndex);
  }
  SfxBitsCopyFromGlobal(CurrentSFXTAB);
}
