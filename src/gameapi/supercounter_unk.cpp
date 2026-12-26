// gameapi/supercounter_unk.cpp: SuperCounter config helpers (Mac
// SuperCounterConfig_*); file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "gameapi_types.h"
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00652240
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct SUPERCOUNTER_PICKUP {
  u8 pad0[0x14];
  char name[8];   // 0x14
  char gizmo[16]; // 0x1c
  i16 level;      // 0x2c
  i16 character;  // 0x2e
  u8 at_object;   // 0x30
  i8 area;        // 0x31
  u8 pad32[2];
} SUPERCOUNTER_PICKUP;

typedef struct SUPERCOUNTER {
  SUPERCOUNTER_PICKUP pickups[25];
  u16 count;     // 0x514
  u16 collected; // 0x516
  u8 field_518;  // 0x518
  u8 field_519;  // 0x519
  u8 field_51a;  // 0x51a
  u8 pad51b;
} SUPERCOUNTER;

// FUNCTION: LEGOBATMAN 0x00652260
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

// FUNCTION: LEGOBATMAN 0x00652290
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
    counter->pad51b |= 1;
  }
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_supercounter_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct WORLDINFO_s;
struct SC_PICKUP {
  u8 pad0[0x14];
  char name[0x18];
  i16 level_index;
  u8 pad1a[0x34 - 0x2e];
};
struct SC_COUNTER {
  u8 pad0[0x514];
  u16 pickup_count;
};
struct SC_WORLD {
  u8 pad0[0x124];
  i32 area_index;
};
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
extern SC_MINI g_unk00ad10e0[];
extern SC_LEVELSAVE *g_unk00aca8fc;
struct SC_AREA {
  u8 pad0[0x87];
  u8 super_counter_count;
  SC_COUNTER *super_counters;
};
struct SC_WORLD2 {
  u8 pad0[0x120];
  i32 level_idx;
  u8 pad124[0xc];
  SC_AREA *area;
};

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

// FUNCTION: LEGOBATMAN 0x00652620
void SuperCounters_Reset(i32 area) {
  i32 i;
  if (area != -1 && ((SCArea *)ADataList)[area].elems != 0) {
    for (i = 0; i < ((SCArea *)ADataList)[area].count; i++) {
      ((SCArea *)ADataList)[area].elems[i].f516 = 0;
    }
  }
}

struct Unk652680Gizmo;
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flag);

struct SCInitItem {
  Unk652680Gizmo *gizmo;
  Unk652680Gizmo *other;
  i32 special[3];
  char name[8];
  char other_name[0x14];
  u8 is_special;
  char pad31[3];
};
struct SCInitCounter {
  SCInitItem items[25];
  u16 count;
  char pad516[6];
};
struct SCInitArea {
  char pad0[0x87];
  u8 count;
  SCInitCounter *counters;
};
struct SCInitWorld {
  char pad0[0x130];
  SCInitArea *area;
  char pad134[0x140 - 0x134];
  void *scene;
  char pad144[0x2b0c - 0x144];
  void *gizmo_sys;
};

// FUNCTION: LEGOBATMAN 0x00652680
void SuperCounters_FixUpGizmos(u8 *wp) {
  SCInitWorld *world = (SCInitWorld *)wp;
  if (world->area == NULL || world->area->counters == NULL) {
    return;
  }
  for (i32 counter_index = 0; counter_index < world->area->count;
       ++counter_index) {
    SCInitItem *pickup = world->area->counters[counter_index].items;
    for (i32 index = 0; index < world->area->counters[counter_index].count;
         ++index, ++pickup) {
      pickup->gizmo = (Unk652680Gizmo *)GizmoFindByName(
          (GIZMOSYS_s *)world->gizmo_sys, -1, pickup->name);
      pickup->other = NULL;
      memset(&pickup->special, 0, sizeof(pickup->special));
      if (pickup->other_name[0] != '\0') {
        if (pickup->is_special == 0) {
          pickup->other = (Unk652680Gizmo *)GizmoFindByName(
              (GIZMOSYS_s *)world->gizmo_sys, -1, pickup->other_name);
        } else {
          NuSpecialFind((nugscn_s *)world->scene,
                        (nuhspecial_s *)&pickup->special, pickup->other_name,
                        1);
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
struct SCGizmoPickup {
  u8 pad0[8];
  nuvec_s position;
  u8 pad14[4];
  u16 flags;
};
struct SCCounterView {
  u8 pad0[0x514];
  u16 pickup_count;
  u16 collected_count;
  u8 red, green, blue;
};
struct SCWorldView {
  u8 pad0[0x2b0c];
  void *gizmo_sys;
};
extern WORLDINFO_s *WORLD;
struct nuvec_s;
struct SOCKPOSITION_s;
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);
u8 *SuperCounters_FindPickup(u8 *world, void *gizmo, nuvec_s *position,
                             u8 **out);
struct GIZMOSYS_s;
struct GIZMO_s;
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, u8 red, u8 green,
                     u8 blue, f32 scale);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

struct SCFPickup {
  void *gizmo;
  void *position_gizmo;
  u8 pad8[0x24];
  i16 level_idx_dummy;
};
struct SCFElem {
  u8 pad0[0x2c];
  i16 level;
  u8 pad2e[6];
};
struct SCFCounter {
  SCFElem e[1];
};
struct SCFArea {
  u8 pad0[0x87];
  u8 count;
  u8 *counters;
};
struct SCFWorld {
  u8 pad0[0x120];
  i32 level;
  u8 pad124[0xc];
  SCFArea *area;
};

// FUNCTION: LEGOBATMAN 0x00652780
u8 *SuperCounters_FindPickup(u8 *world, void *gizmo, nuvec_s *position,
                             u8 **out) {
  SCFArea *area = *(SCFArea **)(world + 0x130);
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
  for (i32 i = 0; i < (i32)(*(SCFArea **)(world + 0x130))->count; i++) {
    u8 *p = counter;
    for (i32 j = 0; j < *(u16 *)(counter + 0x514); j++) {
      if (*(i16 *)(p + 0x2c) == *(i32 *)(world + 0x120) &&
          *(void **)p == gizmo) {
        void *target = *(void **)(p + 4);
        if (target == 0) {
          if (out) {
            *out = p;
          }
          return counter;
        }
        void *pos = GizmoGetPos((GIZMOSYS_s *)(*(void **)(world + 0x2b0c)),
                                (GIZMO_s *)target);
        if (pos) {
          f32 d = NuVecDistSqr((nuvec_s *)position, (nuvec_s *)pos, 0);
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

// FUNCTION: LEGOBATMAN 0x006528c0
extern "C" void SuperCounter_ActivateGizmoPickup(void *gizmo,
                                                 SCGizmoPickup *gizmo_pickup) {
  nuvec_s position;
  if (Players_AveragePos(&position, NULL) == 0) {
    position = GameCam->position;
  }
  SCPickupView *pickup;
  SCCounterView *counter = (SCCounterView *)SuperCounters_FindPickup(
      (u8 *)(((SCWorldView *)WORLD)), gizmo, &position, (u8 **)&pickup);
  if (counter != NULL) {
    gizmo_pickup->flags &= (u16)~6;
    if (counter->collected_count < counter->pickup_count) {
      ++counter->collected_count;
      if (counter->collected_count == counter->pickup_count) {
        gizmo_pickup->flags |= 6;
      }
      nuvec_s *message_position;
      void *special;
      if (pickup->position_gizmo != NULL) {
        message_position = (nuvec_s *)GizmoGetPos(
            (GIZMOSYS_s *)((SCWorldView *)WORLD)->gizmo_sys,
            (GIZMO_s *)pickup->position_gizmo);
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

// FUNCTION: LEGOBATMAN 0x006529f0
SC_COUNTER *SuperCounter_FindFromNameAndLevel(char *name, WORLDINFO_s *world_,
                                              SC_PICKUP **pickup_out) {
  SC_WORLD2 *world = (SC_WORLD2 *)world_;
  if (world->area != NULL && world->area->super_counters != NULL) {
    SC_COUNTER *counter = world->area->super_counters;
    for (i32 counter_index = 0;
         counter_index < world->area->super_counter_count;
         ++counter_index, counter = (SC_COUNTER *)((u8 *)counter + 0x51c)) {
      SC_PICKUP *pickup = (SC_PICKUP *)counter;
      for (i32 pickup_index = 0; pickup_index < counter->pickup_count;
           ++pickup_index, ++pickup) {
        if (pickup->level_index == world->level_idx &&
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

// FUNCTION: LEGOBATMAN 0x00652ab0
i32 SuperCounter_AnyCollected(SUPERCOUNTER *counter_, WORLDINFO_s *world_) {
  SC_COUNTER *counter = (SC_COUNTER *)counter_;
  SC_WORLD *world = (SC_WORLD *)world_;
  SC_PICKUP *pickup = (SC_PICKUP *)counter;
  i32 index;
  i32 saved;
  SC_LEVELSAVE *save;
  for (index = 0; index < counter->pickup_count; ++index, ++pickup) {
    if (world->area_index != -1) {
      for (saved = 0; saved < g_unk00aca428; ++saved) {
        if (g_unk00ad10e0[saved].level == pickup->level_index &&
            NuStrICmp(g_unk00ad10e0[saved].name, pickup->name) == 0) {
          return 1;
        }
      }
    }
    if (g_unk00aca8fc != NULL) {
      save = &g_unk00aca8fc[pickup->level_index];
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

struct Counter00652b90 {
  char pad0[0x87];
  u8 count;
  Item00652b90 *items;
};

struct Owner00652b90 {
  char pad0[0x130];
  Counter00652b90 *counter;
};

// FUNCTION: LEGOBATMAN 0x00652b90
void SuperCounters_ResetProcessed(Owner00652b90 *o) {
  int i;
  if (o->counter && o->counter->items) {
    for (i = 0; i < o->counter->count; i++) {
      o->counter->items[i].flags &= 0xfd;
    }
  }
}

struct Unk00653000Entry {
  char pad0[0x31];
  signed char id;
  char pad32[0x34 - 0x32];
};

struct Unk00653000Obj {
  char pad0[0x514 - 0];
  u16 count;
};

// FUNCTION: LEGOBATMAN 0x00652bf0
void SuperCounters_SetFromSave(char *obj, u16 *mask, i32 n) {
  if (obj != NULL && mask != NULL && n >= 1 && n > 0) {
    u16 *p = (u16 *)(obj + 0x516);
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
struct Obj00652d00 {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x15b0 - 0x200];
  i16 type;
  char pad15b2[0x1648 - 0x15b2];
};
struct GameObject_s;
extern GameObject_s *Obj;

// FUNCTION: LEGOBATMAN 0x00652d00
void SuperCounters_TurnOffChars(char *base, u16 *mask, i32 count) {
  if (base == NULL || mask == NULL || count < 1) {
    return;
  }
  SUPERCOUNTER *counter = (SUPERCOUNTER *)base;
  for (i32 k = 0; k < count; k++, counter++, mask += 3) {
    for (i32 i = 0; i < counter->count; i++) {
      if (mask[i / 16] & (1 << (i % 16))) {
        i32 v = counter->pickups[i].character;
        if (v != -1) {
          for (i32 j = 0; j < HIGHGAMEOBJECT; j++) {
            if ((((Obj00652d00 *)Obj)[j].flags & 1) &&
                ((Obj00652d00 *)Obj)[j].type == v) {
              ((Obj00652d00 *)Obj)[j].flags &= ~1u;
              ((Obj00652d00 *)Obj)[j].flags &= ~0x1000u;
            }
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00652e50
i32 SuperCounter_CharCheck(i32 id1, nuvec_s *pos, i32 id3, char *base,
                           char *mask, i32 count) {
  if (pos == NULL || id1 == -1 || id3 == -1 || base == NULL || mask == NULL ||
      count < 1) {
    return 0;
  }
  for (i32 k = 0; k < count; k++, base += 0x51c, mask += 6) {
    if (*(u16 *)(base + 0x516) < *(u16 *)(base + 0x514)) {
      for (i32 i = 0; i < *(u16 *)(base + 0x514); i++) {
        if (*(i16 *)(base + 0x2e + i * 0x34) == id1 &&
            *(i16 *)(base + 0x2c + i * 0x34) == id3) {
          u16 *m = (u16 *)mask;
          if (m == NULL || !(m[i / 16] & (1 << (i % 16)))) {
            *(u16 *)(base + 0x516) = *(u16 *)(base + 0x516) + 1;
            m[i / 16] |= (u16)(1 << (i % 16));
            if (*(u16 *)(base + 0x516) >= *(u16 *)(base + 0x514)) {
              *(u16 *)(base + 0x516) = *(u16 *)(base + 0x514);
              mask[4] |= 1;
            }
            AddGameMsgCount(pos, *(u16 *)(base + 0x516), *(u16 *)(base + 0x514),
                            *(u8 *)(base + 0x518), *(u8 *)(base + 0x519),
                            *(u8 *)(base + 0x51a), 0.75f);
            GameAudio_PlaySfx(0x76, NULL, 0, 0);
            return 1;
          }
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00653000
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

// FUNCTION: LEGOBATMAN 0x00653080
i32 SuperCounter_AreaCheck(nuvec_s *pos, i32 id, char *base, char *mask,
                           i32 count) {
  if (pos == NULL || id == -1 || base == NULL || mask == NULL || count < 1) {
    return 0;
  }
  {
    for (i32 k = 0; k < count; k++, base += 0x51c, mask += 6) {
      for (i32 i = 0; i < *(u16 *)(base + 0x514); i++) {
        if (*(i8 *)(base + 0x31 + i * 0x34) == id) {
          u16 *m = (u16 *)mask;
          if (m != NULL && (m[i / 16] & (1 << (i % 16)))) {
            return 1;
          }
          if (*(u16 *)(base + 0x516) < *(u16 *)(base + 0x514)) {
            *(u16 *)(base + 0x516) = *(u16 *)(base + 0x516) + 1;
            m[i / 16] |= (u16)(1 << (i % 16));
            if (*(u16 *)(base + 0x516) >= *(u16 *)(base + 0x514)) {
              *(u16 *)(base + 0x516) = *(u16 *)(base + 0x514);
              mask[4] |= 1;
            }
            AddGameMsgCount(pos, *(u16 *)(base + 0x516), *(u16 *)(base + 0x514),
                            *(u8 *)(base + 0x518), *(u8 *)(base + 0x519),
                            *(u8 *)(base + 0x51a), 0.75f);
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

// FUNCTION: LEGOBATMAN 0x00653200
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

struct SCMsg {
  u8 pad0[0x28];
  f32 f28;
  u8 b2c;
  u8 b2d;
  u8 pad2e[6];
  u8 b34;
  u8 pad35;
  u16 f36;
};
struct GIZAIMESSAGE_s *CheckGizAIMessage(struct GIZAIMESSAGESYS_s *sys,
                                         char const *name,
                                         struct GIZAIMESSAGE_s *message);
struct GIZAIMESSAGESYS_s;
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;

// FUNCTION: LEGOBATMAN 0x00653250
void SuperCounter_CreateAIMessages(i32 area, i32 level, u8 *counter, u16 *save,
                                   i32 n) {
  char buf[0x40];
  if (level != -1 && counter != 0 && save != 0 && n >= 1) {
    for (i32 k = 0; k < n; k++) {
      u8 *c = counter + k * 0x51c;
      i32 found = 0;
      i32 i = 0;
      if (*(u16 *)(c + 0x514) > 0) {
        u8 *p = c + 0x2e;
        do {
          if (area != -1) {
            for (i32 j = 0;
                 j < *((u8 *)((SCArea *)ADataList) + area * 0xbc + 0x85) &&
                 found == 0;
                 j++) {
              if (((i16 *)((u8 *)((SCArea *)ADataList) +
                           0x60))[area * 0x5e + j] == *(i16 *)(p - 2)) {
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
            NuSPrintf(buf, "supercount_%s",
                      *(char **)((char *)CDataList + (i16)id * 0x48 + 0xc));
            if (NuStrLen(buf) + 5 >= 0x20) {
              buf[26] = 0;
            }
            SCMsg *m = (SCMsg *)CheckGizAIMessage(
                (GIZAIMESSAGESYS_s *)gizaimessagesys, buf, 0);
            if (m != 0) {
              m->f36 |= 1;
              m->f28 = f;
              m->b2c = 0;
              m->b2d = 1;
              m->b34 = 2;
            }
          }
          i++;
          p += 0x34;
        } while (i < *(u16 *)(c + 0x514));
      }
      save += 3;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00653430
void Unk_00653430(void) {}

// FUNCTION: LEGOBATMAN 0x00653440
void Unk_00653440(char *unused) {}

// FUNCTION: LEGOBATMAN 0x00653450
void Unk_00653450(void) {}
