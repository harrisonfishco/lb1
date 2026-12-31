// gameapi/supercounter_unk.cpp: SuperCounter config helpers (Mac
// SuperCounterConfig_*); file name unproven.

#include "supercounter_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "area_unk.h"
#include "characterdata_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "gizaimessage_unk.h"
#include "gizmo_unk.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void SuperCounterConfig_Reset(SUPERCOUNTER *counter) {
  memset(counter, 0, sizeof(SUPERCOUNTER));
  counter->field_518 = 0xff;
  counter->field_519 = 0xff;
  counter->field_51a = 0xff;
}

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
struct LEVELDATA_s;
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
i32 CharIDFromName(char *name);

i32 SuperCounterConfig_ParseLine(SUPERCOUNTER *counter, NUFPAR *parser) {
  i32 index;
  if (NuStrICmp(parser->word_buf, "supercounter_end") == 0) {
    return (counter->count > 0) + 1;
  }
  if (NuStrICmp(parser->word_buf, "pickup") == 0) {
    if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 8) {
      NuStrCpy(counter->pickups[counter->count].name, parser->word_buf);
      counter->pickups[counter->count].area = -1;
      counter->pickups[counter->count].level = -1;
      counter->pickups[counter->count].character = -1;
      counter->pickups[counter->count].gizmo[0] = 0;
      counter->pickups[counter->count].at_object = 1;
      while (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "in_level") == 0) {
          if (NuFParGetWord(parser) != 0 &&
              Level_FindByName(parser->word_buf, &index) != 0) {
            counter->pickups[counter->count].level = index;
          }
        } else if (NuStrICmp(parser->word_buf, "in_area") == 0) {
          if (NuFParGetWord(parser) != 0 &&
              Area_FindByName(parser->word_buf, &index) != 0) {
            counter->pickups[counter->count].area = index;
          }
        } else if (NuStrICmp(parser->word_buf, "draw_at_gizmo") == 0) {
          if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 16) {
            NuStrCpy(counter->pickups[counter->count].gizmo, parser->word_buf);
            counter->pickups[counter->count].at_object = 0;
          }
        } else if (NuStrICmp(parser->word_buf, "draw_at_obj") == 0) {
          if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 16) {
            NuStrCpy(counter->pickups[counter->count].gizmo, parser->word_buf);
            counter->pickups[counter->count].at_object = 1;
          }
        } else if (NuStrICmp(parser->word_buf, "character") == 0) {
          if (NuFParGetWord(parser) != 0) {
            counter->pickups[counter->count].character =
                CharIDFromName(parser->word_buf);
          }
        }
      }
      if (counter->pickups[counter->count].level == -1 &&
          counter->pickups[counter->count].area == -1) {
        return 0;
      }
      counter->count++;
    }
  } else if (NuStrICmp(parser->word_buf, "colour") == 0) {
    counter->field_518 = NuFParGetInt(parser);
    counter->field_519 = NuFParGetInt(parser);
    counter->field_51a = NuFParGetInt(parser);
  } else if (NuStrICmp(parser->word_buf, "all_together") == 0) {
    counter->processed_flags |= 1;
  }
  return 0;
}

struct WORLDINFO_s;
struct SC_MINI {
  char name[8];
  i16 level;
  i16 pad;
};
struct SC_LEVELSAVE {
  char minikit_names[10][8];
  u8 minikit_count;
  u8 pad51[3];
};
SC_MINI g_unk00ad10e0[10];
extern SC_LEVELSAVE *g_unk00aca8fc;

struct SCElem51c {
  char pad0[0x516];
  u16 f516;
  char pad518[0x51c - 0x518];
};
struct SCArea {
  char pad0[0x87];
  u8 count;
  SCElem51c *elems;
  char pad8c[0xbc - 0x8c];
};
extern AREADATA_s *ADataList;

void SuperCounters_Reset(i32 area) {
  i32 i;
  if (area != -1 && (*(SCArea *)ADataList[area].dir).elems != 0) {
    for (i = 0; i < ADataList[area].super_counter_count; i++) {
      (*(SCArea *)ADataList[area].dir).elems[i].f516 = 0;
    }
  }
}

struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flag);

void SuperCounters_FixUpGizmos(WORLDINFO_s *wp) {
  WORLDINFO_s *world = wp;
  if (world->area == NULL || world->area->super_counters == NULL) {
    return;
  }
  for (i32 counter_index = 0; counter_index < world->area->super_counter_count;
       ++counter_index) {
    SUPERCOUNTER_PICKUP *pickup =
        world->area->super_counters[counter_index].pickups;
    for (i32 index = 0;
         index < world->area->super_counters[counter_index].count;
         ++index, ++pickup) {
      pickup->pickup_gizmo =
          GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys, -1, pickup->name);
      pickup->position_gizmo = NULL;
      memset(&pickup->position_special, 0, sizeof(pickup->position_special));
      if (pickup->gizmo[0] != '\0') {
        if (pickup->at_object == 0) {
          pickup->position_gizmo = GizmoFindByName(
              (GIZMOSYS_s *)world->gizmo_sys, -1, pickup->gizmo);
        } else {
          NuSpecialFind(world->current_gscn, &pickup->position_special,
                        pickup->gizmo, 1);
        }
      }
    }
  }
}

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "gamecamera_unk.h"
struct SCPickupView {
  u8 pad0[4];
  void *position_gizmo;
  u8 position_special[1];
};
struct SCCounterView {
  u8 pad0[0x514];
  u16 pickup_count;
  u16 collected_count;
  u8 red, green, blue;
};
extern WORLDINFO_s *WORLD;
struct nuvec_s;
struct SOCKPOSITION_s;
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);
u8 *SuperCounters_FindPickup(WORLDINFO_s *world, void *gizmo, nuvec_s *position,
                             u8 **out);
struct GIZMOSYS_s;
struct GIZMO_s;
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, u8 red, u8 green,
                     u8 blue, f32 scale);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct SCFArea {
  u8 pad0[0x87];
  u8 count;
  u8 *counters;
};

u8 *SuperCounters_FindPickup(WORLDINFO_s *world, void *gizmo, nuvec_s *position,
                             u8 **out) {
  SCFArea *area = (SCFArea *)world->area;
  u8 *counter;
  if (area == 0 || (counter = area->counters) == 0) {
    if (out) {
      *out = 0;
    }
    return 0;
  }
  f32 best = 1e9f;
  u8 *best_counter = 0;
  u8 *best_pickup = 0;
  for (i32 i = 0; i < (i32)world->area->super_counter_count; i++) {
    u8 *p = counter;
    for (i32 j = 0; j < *(u16 *)(counter + 0x514); j++) {
      if (*(i16 *)(p + 0x2c) == world->level_idx && *(void **)p == gizmo) {
        GIZMO_s *target = (GIZMO_s *)(*(void **)(p + 4));
        if (target == 0) {
          if (out) {
            *out = p;
          }
          return counter;
        }
        void *pos = GizmoGetPos(world->gizmo_sys, target);
        if (pos) {
          f32 d = NuVecDistSqr(position, (nuvec_s *)pos, 0);
          if (d < best) {
            best = d;
            best_counter = counter;
            best_pickup = p;
          }
        }
      }
      p += 0x34;
    }
    counter += 0x51c;
  }
  if (out) {
    *out = best_pickup;
  }
  return best_counter;
}

extern "C" void SuperCounter_ActivateGizmoPickup(void *gizmo,
                                                 GIZMOPICKUP_s *gizmo_pickup) {
  nuvec_s position;
  if (Players_AveragePos(&position, NULL) == 0) {
    position = GameCam->position;
  }
  SCPickupView *pickup;
  SCCounterView *counter = (SCCounterView *)SuperCounters_FindPickup(
      WORLD, gizmo, &position, (u8 **)&pickup);
  if (counter != NULL) {
    gizmo_pickup->state &= (u16)~6;
    if (counter->collected_count < counter->pickup_count) {
      ++counter->collected_count;
      if (counter->collected_count == counter->pickup_count) {
        gizmo_pickup->state |= 6;
      }
      nuvec_s *message_position;
      void *special;
      if (pickup->position_gizmo != NULL) {
        message_position = (nuvec_s *)GizmoGetPos(
            WORLD->gizmo_sys, (GIZMO_s *)pickup->position_gizmo);
      } else if (special = &pickup->position_special,
                 NuSpecialExistsFn((nuhspecial_s *)special) != 0) {
        message_position = NuSpecialGetDrawPos((nuhspecial_s *)special);
      } else {
        message_position = &gizmo_pickup->position;
      }
      AddGameMsgCount(message_position, counter->collected_count,
                      counter->pickup_count, counter->red, counter->green,
                      counter->blue, 0.75f);
      GameAudio_PlaySfx(0x76, NULL, 0, 0);
    }
  }
}

SUPERCOUNTER *
SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world_,
                                  SUPERCOUNTER_PICKUP **pickup_out) {
  WORLDINFO_s *world = world_;
  if (world->area != NULL && world->area->super_counters != NULL) {
    SUPERCOUNTER *counter = world->area->super_counters;
    for (i32 counter_index = 0;
         counter_index < world->area->super_counter_count;
         ++counter_index, counter = (SUPERCOUNTER *)((u8 *)counter + 0x51c)) {
      SUPERCOUNTER_PICKUP *pickup = (SUPERCOUNTER_PICKUP *)counter;
      for (i32 pickup_index = 0; pickup_index < counter->count;
           ++pickup_index, ++pickup) {
        if (pickup->level == world->level_idx &&
            NuStrICmp(pickup->name, name) == 0) {
          if (pickup_out != NULL) {
            *pickup_out = pickup;
          }
          return counter;
        }
      }
    }
  }

  if (pickup_out != NULL) {
    *pickup_out = NULL;
  }
  return NULL;
}

i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter_, WORLDINFO_s *world_) {
  SUPERCOUNTER *counter = counter_;
  WORLDINFO_s *world = world_;
  SUPERCOUNTER_PICKUP *pickup = (SUPERCOUNTER_PICKUP *)counter;
  i32 index;
  i32 saved;
  SC_LEVELSAVE *save;
  for (index = 0; index < counter->count; ++index, ++pickup) {
    if (world->area_index != -1) {
      for (saved = 0; saved < g_unk00aca428; ++saved) {
        if (g_unk00ad10e0[saved].level == pickup->level &&
            NuStrICmp(g_unk00ad10e0[saved].name, pickup->name) == 0) {
          return 1;
        }
      }
    }
    if (g_unk00aca8fc != NULL) {
      save = &g_unk00aca8fc[pickup->level];
      for (saved = 0; saved < save->minikit_count; ++saved) {
        if (NuStrICmp(save->minikit_names[saved], pickup->name) == 0) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct Item00652b90 {
  char pad0[0x51b];
  u8 flags;
  char pad1[0x51c - 0x51c];
};

void SuperCounters_ResetProcessed(WORLDINFO_s *o) {
  int i;
  if (o->area && *(Item00652b90 **)((char *)o->area + 0x88)) {
    for (i = 0; i < o->area->super_counter_count; i++) {
      (*(Item00652b90 **)((char *)o->area + 0x88))[i].flags &= 0xfd;
    }
  }
}

struct Unk00653000Entry {
  char pad0[0x31];
  signed char id;
  char pad32[0x34 - 0x32];
};

void SuperCounters_SetFromSave(SUPERCOUNTER *obj, u16 *mask, i32 n) {
  if (obj != NULL && mask != NULL && n >= 1 && n > 0) {
    u16 *p = &obj->collected;
    i32 r = n;
    do {
      if (mask[2] & 1) {
        p[0] = p[-1];
      } else {
        p[0] = 0;
        for (u32 k = 0; (i32)k < 25; k += 5) {
          if (mask[k >> 4] & (1 << (k & 15)))
            p[0]++;
          if (mask[(k + 1) >> 4] & (1 << ((k + 1) & 15)))
            p[0]++;
          if (mask[(k + 2) >> 4] & (1 << ((k + 2) & 15)))
            p[0]++;
          if (mask[(k + 3) >> 4] & (1 << ((k + 3) & 15)))
            p[0]++;
          if (mask[(k + 4) >> 4] & (1 << ((k + 4) & 15)))
            p[0]++;
        }
        if (p[0] > p[-1])
          p[0] = p[-1];
      }
      p = (u16 *)((char *)p + 0x51c);
      mask += 3;
    } while (--r != 0);
  }
}

extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
extern GameObject_s *Obj;

void SuperCounters_TurnOffChars(SUPERCOUNTER *base, u16 *mask, i32 count) {
  if (base == NULL || mask == NULL || count < 1) {
    return;
  }
  SUPERCOUNTER *counter = base;
  for (i32 k = 0; k < count; k++, counter++, mask += 3) {
    for (i32 i = 0; i < counter->count; i++) {
      if (mask[i / 16] & (1 << (i % 16))) {
        i32 v = counter->pickups[i].character;
        if (v != -1) {
          for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
            if ((Obj[j].flags1fc & 1) && Obj[j].character_id == v) {
              Obj[j].flags1fc &= ~1u;
              Obj[j].flags1fc &= ~0x1000u;
            }
          }
        }
      }
    }
  }
}

i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, SUPERCOUNTER *base,
                           char *mask, i32 count) {
  if (pos == NULL || id1 == -1 || id3 == -1 || base == NULL || mask == NULL ||
      count < 1) {
    return 0;
  }
  for (i32 k = 0; k < count; k++, base++, mask += 6) {
    if (base->collected < base->count) {
      for (i32 i = 0; i < base->count; i++) {
        if (base->pickups[i].character == id1 &&
            base->pickups[i].level == id3) {
          u16 *m = (u16 *)mask;
          if (m == NULL || !(m[i / 16] & (1 << (i % 16)))) {
            base->collected = base->collected + 1;
            m[i / 16] |= (u16)(1 << (i % 16));
            if (base->collected >= base->count) {
              base->collected = base->count;
              mask[4] |= 1;
            }
            AddGameMsgCount(pos, base->collected, base->count, base->field_518,
                            base->field_519, base->field_51a, 0.75f);
            GameAudio_PlaySfx(0x76, NULL, 0, 0);
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

i32 SuperCounter_AreaStatus(i32 id, SUPERCOUNTER *obj, u16 *mask) {
  if (id != -1 && obj != NULL) {
    Unk00653000Entry *e = (Unk00653000Entry *)obj;
    for (i32 i = 0; i < (i32)obj->count; i++, e++) {
      if (e->id == id) {
        if (mask != NULL && (mask[i / 16] & (1 << (i % 16)))) {
          return 3;
        }
        return 1;
      }
    }
  }
  return 0;
}

i32 SuperCounter_AreaCheck(nuvec_s *pos, i32 id, SUPERCOUNTER *base, char *mask,
                           i32 count) {
  if (pos == NULL || id == -1 || base == NULL || mask == NULL || count < 1) {
    return 0;
  }
  {
    for (i32 k = 0; k < count; k++, base++, mask += 6) {
      for (i32 i = 0; i < base->count; i++) {
        if (base->pickups[i].area == id) {
          u16 *m = (u16 *)mask;
          if (m != NULL && (m[i / 16] & (1 << (i % 16)))) {
            return 1;
          }
          if (base->collected < base->count) {
            base->collected = base->collected + 1;
            m[i / 16] |= (u16)(1 << (i % 16));
            if (base->collected >= base->count) {
              base->collected = base->count;
              mask[4] |= 1;
            }
            AddGameMsgCount(pos, base->collected, base->count, base->field_518,
                            base->field_519, base->field_51a, 0.75f);
            GameAudio_PlaySfx(0x76, NULL, 0, 0);
            return 2;
          }
          return 1;
        }
      }
    }
  }
  return 0;
}

struct SUPERCOUNTERSAVE {
  u16 data[3];
};

void SuperCounters_CompleteAll(SUPERCOUNTER *counters, SUPERCOUNTERSAVE *save,
                               i32 count) {
  if (counters == NULL || save == NULL || count < 1) {
    return;
  }
  for (i32 i = 0; i < count; i++, counters++, save++) {
    counters->collected = counters->count;
    *(u8 *)&save->data[2] |= 1;
    *(i32 *)save->data = -1;
  }
}

struct GIZAIMESSAGE_s *CheckGizAIMessage(struct GIZAIMESSAGESYS_s *sys,
                                         char const *name,
                                         struct GIZAIMESSAGE_s *message);
struct GIZAIMESSAGESYS_s;
extern GIZAIMESSAGESYS_s *gizaimessagesys;

void SuperCounter_CreateAIMessages(i32 area, i32 level, SUPERCOUNTER *counter,
                                   u16 *save, i32 n) {
  char buf[0x40];
  if (level != -1 && counter != 0 && save != 0 && n >= 1) {
    for (i32 k = 0; k < n; k++) {
      SUPERCOUNTER *c = &counter[k];
      i32 found = 0;
      i32 i = 0;
      if (c->count > 0) {
        u8 *p = (u8 *)c + 0x2e;
        do {
          if (area != -1) {
            for (i32 j = 0; j < ADataList[area].level_count && found == 0;
                 j++) {
              if (ADataList[area].levels[j] == *(i16 *)(p - 2)) {
                found = 1;
              }
            }
          }
          i16 id = *(i16 *)p;
          if (id != -1 && (found != 0 || *(i16 *)(p - 2) == level)) {
            f32 f = 0.0f;
            if (save != 0) {
              if ((1 << (i % 16)) & save[i / 16]) {
                f = 1.0f;
              }
            }
            NuSPrintf(buf, "supercount_%s", CDataList[(i16)id].file);
            if (NuStrLen(buf) + 5 >= 0x20) {
              buf[26] = 0;
            }
            GIZAIMESSAGE_s *m =
                CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys, buf, 0);
            if (m != 0) {
              m->flags |= 1;
              m->value = f;
              m->output_values[0] = 0;
              m->output_values[1] = 1;
              m->output_count = 2;
            }
          }
          i++;
          p += 0x34;
        } while (i < c->count);
      }
      save += 3;
    }
  }
}

void Unk_00653430(void) {}

void Unk_00653440(char *unused) {}

void Unk_00653450(void) {}
