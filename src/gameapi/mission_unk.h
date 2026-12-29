// gameapi/mission_unk.h: MISSIONSYS_s.

#pragma once

#include "../nu2api/nu2api_types.h"
#include "timer_unk.h"

struct MISSIONDATA_s { // size 0x18 (saga-pc legoapi/world/mission.h)
  i16 find_character;
  i16 level;
  i16 name_id;
  i16 text_id;
  i32 bounty;
  i32 alternate_bounty;
  u16 time;
  i8 index;
  u8 unknown_13[5];
};

struct MISSIONSAVE_s;
typedef struct MISSIONDATA_s MISSIONDATA;
typedef struct MISSIONSAVE_s MISSIONSAVE;

struct MISSIONSYS_s {
  MISSIONDATA *missions;       // mission table
  MISSIONDATA *active_mission; // 0x04 (pointer to the active mission entry)
  TIMER timer;                 // 0x08
  MISSIONSAVE *mission_save;   // 0x18
  u8 count;                    // 0x1c
  u8 state;                    // 0x1d (mission state)
  u8 flags;                    // 0x1e
  u8 character_count;          // 0x1f
  i16 character_ids[8];        // 0x20
};
