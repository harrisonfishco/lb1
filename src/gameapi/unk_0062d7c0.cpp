// gameapi/unk_0062d7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"

// FUNCTION: LEGOBATMAN 0x0062d7c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include "../nu2api/numath/nuvec.h"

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

#include "timer_unk.h"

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
typedef struct MISSIONSYS_s MISSIONSYS;

void ResetTimer(TIMER_s *, float);

void Cheats_TurnOff(i32 cheat);

#include "../nu2api/nufile/nufpar.h"
#include <string.h>
i32 NuFParGetWord(NUFPAR *parser);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 CharIDFromName(char *name);
struct LEVELDATA_s;
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
void Unk_0062d7b0(char *file);
// FUNCTION: LEGOBATMAN 0x0062d7e0
MISSIONSYS *Missions_Configure(char *file, VARIPTR *buffer_start,
                               VARIPTR *buffer_end, MISSIONSAVE *save) {
  NUFPAR *parser;
  MISSIONSYS temporary;
  MISSIONSYS *destination;
  MISSIONDATA *mission;
  i32 character;
  parser = NuFParCreate(file);
  if (parser == 0) {
    Unk_0062d7b0(file);
    return 0;
  }
  memset(&temporary, 0, sizeof(temporary));
  temporary.flags |= 1;
  buffer_start->addr = (buffer_start->addr + 3) & ~3u;
  temporary.missions = (MISSIONDATA *)buffer_start->void_ptr;
  mission = temporary.missions;
  temporary.mission_save = save;
  while (temporary.count < 20 && NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (NuStrICmp(parser->word_buf, "party") == 0) {
      while (temporary.character_count < 8 && NuFParGetWord(parser) != 0) {
        character = CharIDFromName(parser->word_buf);
        if (character != -1) {
          temporary.character_ids[temporary.character_count] = (i16)character;
          ++temporary.character_count;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "pickups") == 0) {
      if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "on") == 0) {
          temporary.flags |= 1;
        } else if (NuStrICmp(parser->word_buf, "off") == 0) {
          temporary.flags &= 0xfe;
        }
      }
    } else if (NuStrICmp(parser->word_buf, "mission") == 0) {
      mission->find_character = -1;
      mission->level = -1;
      mission->name_id = -1;
      mission->bounty = 100000;
      mission->alternate_bounty = 100000;
      mission->text_id = -1;
      mission->time = 180;
      mission->index = temporary.count;
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "find") == 0) {
          if (NuFParGetWord(parser) != 0) {
            mission->find_character = (i16)CharIDFromName(parser->word_buf);
          }
        } else if (NuStrICmp(parser->word_buf, "in_level") == 0) {
          if (NuFParGetWord(parser) != 0 &&
              Level_FindByName(parser->word_buf, &character) != 0) {
            mission->level = (i16)character;
          }
        } else if (NuStrICmp(parser->word_buf, "time") == 0) {
          mission->time = (u16)NuFParGetInt(parser);
          if (mission->time < 3) {
            mission->time = 3;
          }
        } else if (NuStrICmp(parser->word_buf, "bounty") == 0) {
          mission->bounty = NuFParGetInt(parser);
          mission->alternate_bounty = NuFParGetInt(parser);
        } else if (NuStrICmp(parser->word_buf, "name_id") == 0) {
          mission->name_id = (i16)NuFParGetInt(parser);
        } else if (NuStrICmp(parser->word_buf, "text_id") == 0) {
          mission->text_id = (i16)NuFParGetInt(parser);
        }
      }
      if (mission->find_character != -1 && mission->level != -1) {
        ++temporary.count;
        ++mission;
        buffer_start->addr += sizeof(MISSIONDATA);
      }
    }
  }
  NuFParDestroy(parser);
  if (temporary.count <= 0) {
    return 0;
  }
  buffer_start->addr = (buffer_start->addr + 3) & ~3u;
  destination = (MISSIONSYS *)buffer_start->void_ptr;
  NuMemCpy(destination, &temporary, sizeof(temporary));
  buffer_start->addr = (buffer_start->addr + sizeof(temporary) + 3) & ~3u;
  return destination;
}
// GLOBAL: LEGOBATMAN 0x00acd7f8
MISSIONSYS *MissionSys = 0;
// GLOBAL: LEGOBATMAN 0x00acd7fc
u8 *g_unk00acd7fc = 0;
// FUNCTION: LEGOBATMAN 0x0062db70
void Mission_Clear(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return;
    }
  }
  ms->active_mission = 0;
  ms->state = 0;
  ResetTimer(&ms->timer, 0.0f);
}

// FUNCTION: LEGOBATMAN 0x0062dba0
MISSIONDATA *Mission_Active(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return 0;
    }
  }
  if (ms->state != 0 && ms->active_mission != 0) {
    return ms->active_mission;
  }
  return 0;
}

// from saga legoapi/world/missions.cpp
// FUNCTION: LEGOBATMAN 0x0062dbd0
i32 Mission_CurrentState(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return 0;
    }
  }
  if (ms->state != 0 && ms->active_mission != 0) {
    return (i32)ms->state;
  }
  return 0;
}

i32 Collection_Got(i32 id);

// FUNCTION: LEGOBATMAN 0x0062dc00
i32 Missions_PartyAvailable(MISSIONSYS *ms) {
  i32 i;
  if (ms == 0) {
    ms = MissionSys;
  }
  if (ms != 0) {
    for (i = 0; i < ms->character_count; i++) {
      if (!Collection_Got(ms->character_ids[i])) {
        return 0;
      }
    }
  }
  return 1;
}

GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

struct UnkMissionEntry {
  char pad[0x10];
  u16 time;
  char pad2[6];
};
struct UnkMissionSysView {
  UnkMissionEntry *missions;
  char pad[0x18];
  u8 count;
};
struct UnkMissionSave {
  f32 best_times[20];
  u8 completed[1];
};

// FUNCTION: LEGOBATMAN 0x0062dc50
i32 Missions_NumCompleted(UnkMissionSysView *system, UnkMissionSave *save,
                          i32 complete) {
  i32 total = 0;
  i32 index;
  if (system == 0) {
    system = (UnkMissionSysView *)MissionSys;
  }
  if (system != 0) {
    for (index = 0; index < system->count; ++index) {
      if (complete != 0) {
        save->completed[index] = 1;
        if (save->best_times[index] == 0.0f) {
          save->best_times[index] = (f32)system->missions[index].time - 1.0f;
        }
      }
      if (save->completed[index] != 0) {
        ++total;
      }
    }
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x0062dce0
GameObject_s *Mission_FindTarget(MISSIONSYS *ms, u64 *mask) {
  if (ms == 0) {
    ms = MissionSys;
  }
  if (ms != 0) {
    GameObject_s *target =
        FindGameObject(ms->active_mission->find_character, 0, 0, 1, 0);
    if (mask != 0) {
      u64 value;
      if (target != 0) {
        value = target->collide_mask;
      } else {
        value = 0;
      }
      *mask = value;
    }
    return target;
  }
  if (mask != 0) {
    *mask = 0;
  }
  return 0;
}

// from saga-pc legoapi/missions.cpp
// FUNCTION: LEGOBATMAN 0x0062dd50
i32 Missions_PickupsOff(MISSIONSYS *ms) {
  if (ms == 0) {
    ms = MissionSys;
    if (ms == 0) {
      return 0;
    }
  }
  if (ms->state == 0 || ms->active_mission == 0 || (ms->flags & 1) != 0) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0062dd80
void InitMission(MISSIONSYS *system, i32 index) {
  system->active_mission = &system->missions[index];
  system->state = 1; /* MISSION_STATE_ACTIVE */
  ResetTimer(&system->timer, 0.0f);
  Cheats_TurnOff(0);
}

// FUNCTION: LEGOBATMAN 0x0062ddc0
void Unk_0062ddc0(void) {}
