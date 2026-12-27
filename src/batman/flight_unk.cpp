// batman/flight_unk.cpp: the Flight level scripts (Mac: Flight_Init,
// Flight_Reset, Flight_Update, Flight_A/B/C_*), 0x510ff0..; file name
// unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include <stddef.h>
#include <string.h>

typedef struct FLIGHTWORLD_s WORLDINFO;

typedef struct GIZAIMESSAGE_s GIZAIMESSAGE;
struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value; // 0x28
};
typedef struct GIZAIMESSAGESYS_s GIZAIMESSAGESYS;

typedef struct FLIGHTOBJ_s {
  u8 pad0[0x80];
  f32 v80[3]; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x24d - 0x200];
  i8 b24d; // 0x24d
  u8 pad24e[0x15b0 - 0x24e];
  i16 character_id; // 0x15b0
  u8 pad15b2[0x15c7 - 0x15b2];
  i8 current_hp; // 0x15c7
  u8 pad15c8[0x1600 - 0x15c8];
  i16 s1600; // 0x1600
} FLIGHTOBJ;

typedef struct FLIGHTEFFECTS_s {
  u8 pad0[0xa78];
  i32 smoke; // 0xa78
  u8 pada7c[0xa8c - 0xa7c];
  i32 fire; // 0xa8c
} FLIGHTEFFECTS;

typedef struct FLIGHTP138_s {
  u8 pad0[8];
  FLIGHTEFFECTS *effects; // 0x08
} FLIGHTP138;

#include "../nu2api/numath/nuvec.h"
struct FLIGHTTURRET {
  u8 pad0[0xe4];
  nuvec_s *pe4; // 0xe4
  u8 pade8[0xf8 - 0xe8];
  f32 ff8; // 0xf8
  u8 padfc[0x12c - 0xfc];
  u8 b12c; // 0x12c
  u8 b12d; // 0x12d
  u8 pad12e[0x13a - 0x12e];
  u16 flags; // 0x13a
};
struct FLIGHTBLOWUP {
  u8 pad0[0xa0];
  u32 flags; // 0xa0
};
struct FLIGHTTURRETENT {
  FLIGHTTURRET *turret; // 0x00
  FLIGHTBLOWUP *blowup; // 0x04
  u16 count;            // 0x08
  u16 index;            // 0x0a
  nuvec_s *vecs;        // 0x0c
  u16 state;            // 0x10
  f32 timer;            // 0x14
};

typedef struct FLIGHTDATA_s {
  i32 count;                   // 0x00
  FLIGHTTURRETENT ent[3];      // 0x04
  i32 vcount;                  // 0x4c
  nuvec_s vecs[10];            // 0x50
  GIZAIMESSAGE *mad_turret[2]; // 0xc8
  FLIGHTOBJ *boss_chopper;     // 0xd0
} FLIGHTDATA;

typedef struct FLIGHTWORLD_s {
  u8 pad0[0x12c];
  void *area; // 0x12c
  u8 pad130[0x138 - 0x130];
  FLIGHTP138 *p138; // 0x138
  u8 pad13c[0x2bf8 - 0x13c];
  void *ai_sys; // 0x2bf8
} FLIGHTWORLD;

// GLOBAL: LEGOBATMAN 0x009cee28
static FLIGHTDATA FlightData;

void Flight_Reset(WORLDINFO *world);
void Flight_Update(WORLDINFO *world);

// FUNCTION: LEGOBATMAN 0x00510ff0
void Flight_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

#include "../nu2api/nu3d/nuhspecial.h"
// GLOBAL: LEGOBATMAN 0x009ca8b8
extern i32 g_unk009ca8b8;
extern i32 g_unk00961c48;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
int NuSpecialExistsFn(nuhspecial_s *sp);
struct nuvec_s *NuSpecialGetPos(struct nuhspecial_s *sp);
struct GIZTURRET_s *GizTurret_FindByName(struct GIZTURRETSYS_s *system,
                                         char *name);
struct GIZMOBLOWUP_s;
struct WORLDINFO_s;
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);

// FUNCTION: LEGOBATMAN 0x00511010
void Flight_Reset(WORLDINFO *world) {
  char name[20];
  nuhspecial_s sp;
  if (world == 0 || *(i32 *)((char *)world + 0x2b0c) == 0)
    return;
  memset(&FlightData, 0, sizeof(FlightData));
  if (*(i32 *)((char *)world + 0x12c) == g_unk009ca8b8) {
    nuvec_s *v = FlightData.vecs;
    i32 i = 0;
    i32 n = 10;
    do {
      i++;
      NuSPrintf(name, "MAD_turret%02d", i);
      NuSpecialFind((nugscn_s *)(*(void **)((char *)world + 0x140)), &sp, name,
                    0);
      if (NuSpecialExistsFn(&sp)) {
        *v = *(nuvec_s *)NuSpecialGetPos(&sp);
        FlightData.vcount++;
      }
      v++;
    } while (--n);
  }
  i32 i = 1;
  FLIGHTTURRETENT *e = FlightData.ent;
  for (i32 n = 0; n < 3; n++, i++, e++) {
    NuSPrintf(name, "turret%d", i);
    void *sys = *(void **)((char *)world + 0x47cc);
    if (sys != 0) {
      e->turret = (FLIGHTTURRET *)GizTurret_FindByName(
          (struct GIZTURRETSYS_s *)sys, name);
      if (e->turret != 0) {
        NuSPrintf(name, "scare_bup%d", i);
        e->blowup =
            (FLIGHTBLOWUP *)GizmoBlowUp_FindByName((WORLDINFO_s *)world, name);
        if (e->blowup != 0) {
          e->count = (u16)FlightData.vcount;
          e->vecs = FlightData.vecs;
          e->state = 0;
          FlightData.count++;
          e->turret->b12d = *(u8 *)&g_unk00961c48;
        }
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009ca8c0
extern u32 g_unk009ca8c0;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00961c4c
extern i32 g_unk00961c4c;
// GLOBAL: LEGOBATMAN 0x00961c54
extern i16 g_unk00961c54;
// GLOBAL: LEGOBATMAN 0x00961c58
extern i16 g_unk00961c58;

// FUNCTION: LEGOBATMAN 0x005111f0
void Flight_Update(WORLDINFO *world) {
  // GLOBAL: LEGOBATMAN 0x0085eb30
  static f32 wait = 0.3f;
  FLIGHTTURRETENT *e = FlightData.ent;
  for (u32 i = 0; i < FlightData.count; i++, e++) {
    if (e->turret == NULL)
      break;
    if (e->state == 0) {
      if (e->blowup != NULL && (e->blowup->flags & 1) &&
          (e->turret->flags & 2)) {
        e->state = 1;
        e->timer = 0.0f;
        e->turret->flags |= 4;
        e->turret->flags &= ~0x20;
        e->turret->flags &= ~8;
        e->turret->flags |= 0x1000;
        e->turret->flags |= 0x2000;
        e->turret->b12d = g_unk00961c4c;
        e->index = 0;
        if (world->area == (void *)g_unk009ca8b8) {
          e->turret->flags |= 1;
        } else if (world->area == (void *)g_unk009ca8c0 && !MiniCutCam &&
                   i < 2 && FlightData.mad_turret[i] != NULL) {
          FlightData.mad_turret[i]->value = 1.0f;
          if (FlightData.ent[i ^ 1].blowup != NULL) {
            FlightData.ent[i ^ 1].blowup->flags &= ~0x800000;
            if (FlightData.ent[i ^ 1].turret != NULL)
              FlightData.ent[i ^ 1].turret->flags &= ~2;
          }
        }
      }
    } else if (e->state == 1) {
      if (e->blowup != NULL) {
        if (world->area == (void *)g_unk009ca8c0) {
          if (!(e->turret->flags & 0x20)) {
            if (i < 2 && FlightData.mad_turret[i] != NULL &&
                FlightData.mad_turret[i]->value == 2.0f) {
              FlightData.mad_turret[i]->value = 3.0f;
              e->turret->flags &= ~0x1000;
              if (FlightData.boss_chopper != NULL)
                FlightData.boss_chopper->s1600 = g_unk00961c58;
            }
          } else {
            e->state = 2;
            if (FlightData.boss_chopper != NULL)
              FlightData.boss_chopper->s1600 = g_unk00961c54;
            if (FlightData.ent[i ^ 1].blowup != NULL) {
              FlightData.ent[i ^ 1].blowup->flags |= 0x800000;
              if (FlightData.ent[i ^ 1].turret != NULL)
                FlightData.ent[i ^ 1].turret->flags |= 2;
            }
          }
        } else if (!(e->blowup->flags & 1)) {
          e->state = 0;
          e->turret->flags &= ~1;
          e->turret->flags &= ~0x2000;
          FlightData.ent[i].turret->b12d = *(u8 *)&g_unk00961c48;
        } else if (world->area == (void *)g_unk009ca8b8) {
          e->timer -= FRAMETIME;
          if (e->timer <= 0.0f) {
            e->timer = wait;
            e->turret->pe4 = &e->vecs[e->index];
            e->turret->b12c = 2;
            e->turret->flags |= 0x40;
            e->turret->ff8 = 0.0f;
            e->index++;
            if (e->index >= e->count)
              e->index = 0;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005115b0
void Flight_A_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

// FUNCTION: LEGOBATMAN 0x005115d0
void Flight_A_Reset(WORLDINFO *world) { Flight_Reset(world); }

// FUNCTION: LEGOBATMAN 0x005115e0
void Flight_A_Update(WORLDINFO *world) { Flight_Update(world); }

// FUNCTION: LEGOBATMAN 0x005115f0
void Flight_B_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

// FUNCTION: LEGOBATMAN 0x00511610
void Flight_B_Reset(WORLDINFO *world) { Flight_Reset(world); }

// FUNCTION: LEGOBATMAN 0x00511620
void Flight_B_Update(WORLDINFO *world) { Flight_Update(world); }

// FUNCTION: LEGOBATMAN 0x00511630
void Flight_C_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS *gizaimessagesys;
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message);
struct GameObject_s;
struct AISYS_s;
GameObject_s *GetNamedGameObject(AISYS_s *ai_sys, char *name);

// FUNCTION: LEGOBATMAN 0x00511650
void Flight_C_Reset(WORLDINFO *world) {
  Flight_Reset(world);
  FlightData.mad_turret[0] =
      CheckGizAIMessage(gizaimessagesys, "MadTurret1", 0);
  FlightData.mad_turret[1] =
      CheckGizAIMessage(gizaimessagesys, "MadTurret2", 0);
  FlightData.boss_chopper = (FLIGHTOBJ *)GetNamedGameObject(
      (AISYS_s *)world->ai_sys, "policeBossChopper");
  if (FlightData.boss_chopper != NULL)
    FlightData.boss_chopper->s1600 = g_unk00961c54;
}

// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);

// FUNCTION: LEGOBATMAN 0x005116d0
void Flight_C_Update(WORLDINFO *world) {
  Flight_Update(world);
  if (FlightData.boss_chopper != NULL &&
      (FlightData.boss_chopper->flags1fc & 0x1000) &&
      FlightData.boss_chopper->current_hp <= 4) {
    AddVariableShotDebrisEffectTimed1(
        ((FLIGHTWORLD *)WORLD)->p138->effects->smoke,
        (nuvec_s *)FlightData.boss_chopper->v80, 0x1e, FRAMETIME, 0, 0, 0);
    if (FlightData.boss_chopper->current_hp <= 2)
      AddVariableShotDebrisEffectTimed1(
          ((FLIGHTWORLD *)WORLD)->p138->effects->fire,
          (nuvec_s *)FlightData.boss_chopper->v80, 0x1e, FRAMETIME, 0, 0, 0);
  }
}

// GLOBAL: LEGOBATMAN 0x009ca8a8
extern i32 g_unk009ca8a8; // the crane level's area

// FUNCTION: LEGOBATMAN 0x005117b0
i32 TurnOnCraneDirtyHack() {
  return ((FLIGHTWORLD *)WORLD)->area == (void *)g_unk009ca8a8;
}

// GLOBAL: LEGOBATMAN 0x00936538
extern i16 id_FAIRCRANE;

// FUNCTION: LEGOBATMAN 0x005117d0
i32 CraneDirtyHackCheck(FLIGHTOBJ *obj, FLIGHTOBJ *other) {
  if (obj != NULL && other != NULL && other->character_id == id_FAIRCRANE)
    return 1;
  return obj->b24d;
}
