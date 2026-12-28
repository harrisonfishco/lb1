// gameapi/unk_005a63c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nusound/nusound_api.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gizmo_unk.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct TECHNOTYPE;
extern TECHNOTYPE *g_unk0095fa04;

// GLOBAL: LEGOBATMAN 0x0095fb48
TECHNOTYPE **g_unk0095fb48 = &g_unk0095fa04;

// FUNCTION: LEGOBATMAN 0x005a63c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005a63e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a6480
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005a6490
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk5a6520Inner {
  char pad0[0x12];
  u16 f12;
};
struct Unk5a6520Obj {
  char pad0[0x78];
  Unk5a6520Inner *inner;
};

struct Unk5a64b0Entry {
  i32 f0;
  char pad4[0x94 - 4];
  i32 name1;
  i32 name2;
  i16 sfx1;
  i16 sfx2;
};
struct Unk5a64b0Block {
  Unk5a64b0Entry *entries;
};

// FUNCTION: LEGOBATMAN 0x005a64b0
void FUN_005a64b0(Unk5a64b0Block *b) {
  if (b != 0 && b->entries != 0 && b->entries->f0 != 0) {
    (*(i32 *)&g_unk0095fb48) = (i32)b;
    Unk5a64b0Entry *e = b->entries;
    while (e != 0 && e->f0 != 0) {
      e->sfx1 = e->name1 ? GetSfxId((char *)e->name1) : -1;
      e->sfx2 = e->name2 ? GetSfxId((char *)e->name2) : -1;
      e++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a6520
u8 Unk5a6520_TestBits(Unk5a6520Obj *obj, u8 mask) {
  if ((*(i32 *)&g_unk0095fb48) != 0 && obj != 0)
    return obj->inner->f12 & mask;
  return 0;
}
struct nuvec_s;

struct LEVELSFXENTRY_s {
  nuvec_s position; // 0x00
  i16 id;           // 0x0c
  u8 references;    // 0x0e
  u8 pad0f;
};

struct GruntCharacterData_s;
struct WORLDINFO_s;

extern WORLDINFO_s *WORLD;
extern f32 FRAMETIME;

struct GruntGameCharacter_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
  u8 pad150[0x1a0 - 0x150];
  i16 sfx_die;    // 0x1a0
  i16 sfx_hurt;   // 0x1a2
  i16 sfx_doomed; // 0x1a4
  i16 sfx_grunt;  // 0x1a6
  u8 pad1a8[0x1ba - 0x1a8];
  i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
  i16 s1bc; // 0x1bc
  i16 s1be; // 0x1be
  i16 s1c0; // 0x1c0
};

struct GruntCharacterData_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  GruntGameCharacter_s *game_character; // 0x24
};
struct Unk5a7210Obj;
typedef struct TECHNO_s {
  u8 pad0[0x40];
  char name[0x10];  // 0x40
  nuvec_s position; // 0x50
  nuvec_s v5c;      // 0x5c
  f32 f68;
  f32 f6c;                 // 0x6c
  void *p70;               // 0x70
  f32 f74;                 // 0x74
  struct TECHNOTYPE *type; // 0x78
  i16 s7c;                 // 0x7c
  u16 s7e;
  u16 s80;
  u8 b82;  // 0x82
  u8 b83;  // 0x83
  i32 i84; // 0x84
  u16 s88;
  u8 pad8a;
  u8 active : 1;  // 0x8b
  u8 visible : 1; // 0x8b bit 1
  u8 b2 : 1;
  u8 b3 : 1;
  u8 done : 1; // 0x8b bit 4
  u8 b5 : 1;
  char name8c[0x10];        // 0x8c
  char name9c[0x1c];        // 0x9c
  struct Unk5a7210Obj *pb8; // 0xb8
  f32 fbc;
  f32 fc0;
  f32 fc4;  // 0xc4
  i16 inst; // 0xc8, pickup platform instance, -1 when hidden
  u8 padca[0xcc - 0xca];
} TECHNO;

struct AISYS_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct nugscn_s;
// Views of TECHNO_s and the world as used by Technos_FindTgt.
struct TechnoTarget_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0x8c - 0x84];
  char target_name[0x20]; // 0x8c
  u8 special[0xc];        // 0xac
  void *controlled;       // 0xb8
};
struct TechnoWorld_s {
  u8 pad0[0x140];
  nugscn_s *scene; // 0x140
  u8 pad144[0x2b0c - 0x144];
  GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x2bf8 - 0x2b10];
  AISYS_s *ai_sys; // 0x2bf8
};
struct GameObject_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
void Unk_005a63b0(char *name);

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 current, i32 a);
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x00960e00
extern i32 g_unk00960e00;
// GLOBAL: LEGOBATMAN 0x00a97dbc
extern f32 g_unk00a97dbc[];
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;

// FUNCTION: LEGOBATMAN 0x005a6550
TECHNO *Technos_FindControllingTechno(GameObject_s *object) {
  if (object != 0) {
    for (i32 index = 0; index < WORLD->techno_count; ++index) {
      TECHNO *techno = &WORLD->technos[index];
      if (techno->b83 == 1 && techno->pb8 == (Unk5a7210Obj *)object)
        return techno;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a65a0
void *Technos_FindTgt(TechnoTarget_s *techno) {
  void *target;
  if (techno == 0)
    return 0;
  if (techno->controlled != 0)
    return techno->controlled;
  switch (techno->target_mode) {
  case 1:
    techno->controlled = GetNamedGameObject(((TechnoWorld_s *)WORLD)->ai_sys,
                                            techno->target_name);
    if (techno->controlled == 0) {
      techno->target_mode = 0;
      Unk_005a63b0(techno->target_name);
      break;
    }
    return techno->controlled;
  case 2:
    techno->controlled = techno->special;
    if (NuSpecialFind(((TechnoWorld_s *)WORLD)->scene,
                      (nuhspecial_s *)techno->special, techno->target_name,
                      0) == 0) {
      techno->controlled = 0;
      techno->target_mode = 0;
      Unk_005a63b0(techno->target_name);
      break;
    }
    return techno->controlled;
  case 3:
    techno->controlled = GizmoFindByName(((TechnoWorld_s *)WORLD)->gizmo_sys,
                                         -1, techno->target_name);
    if (techno->controlled == 0) {
      techno->target_mode = 0;
      Unk_005a63b0(techno->target_name);
      break;
    }
    return techno->controlled;
  case 0:
    target = GetNamedGameObject(((TechnoWorld_s *)WORLD)->ai_sys,
                                techno->target_name);
    if (target == 0) {
      target = GizmoFindByName(((TechnoWorld_s *)WORLD)->gizmo_sys, -1,
                               techno->target_name);
      if (target == 0) {
        if (NuSpecialFind(((TechnoWorld_s *)WORLD)->scene,
                          (nuhspecial_s *)techno->special, techno->target_name,
                          0) == 0) {
          techno->target_mode = 0;
          techno->controlled = 0;
          return 0;
        }
        techno->controlled = techno->special;
        techno->target_mode = 2;
        return techno->special;
      }
      techno->controlled = target;
      techno->target_mode = 3;
      return target;
    }
    techno->controlled = target;
    techno->target_mode = 1;
    return target;
  default:
    techno->target_mode = 0;
    Unk_005a63b0(0);
    break;
  }
  return 0;
}
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;
struct GIZOBSTACLE_s;
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 control);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void Hint_SetComplete(i32 id);

// FUNCTION: LEGOBATMAN 0x005a6750
// Per-frame update of a techno's analogue control value (t+0x74) from the
// controlling object's pad.
void FUN_005a6750(char *t, char *o) {
  *(f32 *)(t + 0x74) = 0.0f;
  i32 linked = 0;
  i32 hold = 0;
  if (o != 0) {
    if ((o[0x1fc] & 0x80) == 0 && o[0x1420] == 2) {
      *(f32 *)(t + 0x74) = 1.0f;
    } else {
      i32 **gizmo = *(i32 ***)(t + 0xb8);
      if (gizmo != 0 && t[0x83] == 3 &&
          ((u8 *)gizmo)[6] == obstacle_gizmotype_id) {
        char *g = *(char **)gizmo;
        linked = *(i32 *)(*(char **)(g + 0x34) + 0x18);
        if ((t[0x84] & 1) == 0 && g[0xc4] == 4) {
          hold = 1;
        }
      }
      switch (*(u8 *)(t + 0x82)) {
      case 0: {
        u32 b = g_unk0095f730;
        u32 m = *(u32 *)(*(char **)(o + 0x112c) + 4) & (g_unk0095f72c | b);
        if (m == b) {
          *(f32 *)(t + 0x74) = 1.0f;
        } else if (m == g_unk0095f72c) {
          *(f32 *)(t + 0x74) = -1.0f;
          if ((t[0x84] & 1) == 0) {
            Hint_SetComplete(g_unk00960e00);
          }
        } else if (hold && linked != 0) {
          *(f32 *)(t + 0x74) = -1.0f;
          t[0x8b] |= 0x20;
        }
        break;
      }
      case 1:
        *(f32 *)(t + 0x74) = (*(char **)(o + 0x112c))[0x5a] & 8 ? 1.0f : 0.0f;
        break;
      case 2:
        if ((*(u8 *)(*(char **)(t + 0x78) + 0x12) & 0x10) != 0) {
          u32 m = *(u32 *)(*(char **)(o + 0x112c) + 4) &
                  (g_unk0095f72c | g_unk0095f730);
          if (m == g_unk0095f730) {
            *(f32 *)(t + 0x74) = 1.0f;
          } else if (m == g_unk0095f72c) {
            *(f32 *)(t + 0x74) = -1.0f;
            if ((t[0x84] & 1) == 0) {
              Hint_SetComplete(g_unk00960e00);
            }
          }
        }
        if (*(f32 *)(t + 0x74) == 0.0f) {
          f32 a = *(f32 *)(*(char **)(o + 0x112c) + 0x3c);
          *(f32 *)(t + 0x74) = a;
          if (a == 0.0f && hold && linked != 0) {
            t[0x8b] |= 0x20;
            *(f32 *)(t + 0x74) = -1.0f;
          }
          if ((*(u32 *)(o + 0x9e4) & 0x200000) != 0) {
            *(f32 *)(t + 0x74) = -*(f32 *)(t + 0x74);
          }
        }
        break;
      case 3:
        *(f32 *)(t + 0x74) = *(f32 *)(*(char **)(o + 0x112c) + 0x30);
        break;
      case 4:
        *(f32 *)(t + 0x74) = *(f32 *)(*(char **)(o + 0x112c) + 0x2c);
        break;
      }
    }
  }
  if ((t[0x84] & 1) != 0 && *(f32 *)(t + 0x74) < 0.0f) {
    *(f32 *)(t + 0x74) = 0.0f;
  }
  if (*(char **)(t + 0xb8) == 0) {
    Technos_FindTgt((TechnoTarget_s *)t);
  }
  if (t[0x83] == 3 &&
      (*(u8 *)(*(char **)(t + 0xb8) + 6)) == obstacle_gizmotype_id) {
    char *g = **(char ***)(t + 0xb8);
    if (t[0x82] == 2 && o != 0 && (o[0x24c] == 0 || o[0x24c] == 1)) {
      f32 step;
      if (((*(u8 *)(*(char **)(t + 0x78) + 0x12) & 0x10) != 0 &&
           (*(u32 *)(*(char **)(o + 0x112c) + 4) &
            (g_unk0095f72c | g_unk0095f730)) != 0) ||
          *(f32 *)(*(char **)(o + 0x112c) + 0x3c) != 0.0f) {
        step = FRAMETIME * 3.0;
      } else {
        step = FRAMETIME + FRAMETIME;
      }
      g_unk00a97dbc[o[0x24c]] =
          SeekLinearF(g_unk00a97dbc[o[0x24c]], *(f32 *)(t + 0x74), step);
      GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)g,
                                      g_unk00a97dbc[o[0x24c]]);
    } else {
      GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)g, *(f32 *)(t + 0x74));
    }
    if (g[0xc4] != 4 && o != 0 && *(i32 *)(*(char **)(g + 0x34) + 0x18) == 2) {
      o[0x9db] = -1;
      if (*(f32 *)(t + 0x6c) > 0.0f) {
        GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
      }
      if ((t[0x84] & 8) != 0) {
        t[0x8b] &= 0xfe;
      }
    }
  }
}

typedef struct TECHNOTYPE {
  char *name; // 0x00
  i32 i04;
  i32 i08;
  i32 i0c;
  i16 s10;
  i16 s12;
  u8 b14;   // 0x14
  char b15; // 0x15, pickup platform type, -1 for none
  i16 s16;
  i16 s18;
  i16 s1a;
  struct {
    i16 id;
    i16 s02;
    i32 pad[4];
  } slots[6]; // 0x1c
  i32 i94;
  i32 i98;
  i32 i9c;
} TECHNOTYPE;
extern TECHNOTYPE g_unk0095fa08[2];

// GLOBAL: LEGOBATMAN 0x0095fa04
TECHNOTYPE *g_unk0095fa04 = g_unk0095fa08;
// GLOBAL: LEGOBATMAN 0x0095fa08
TECHNOTYPE g_unk0095fa08[2] = {{"Default",
                                0,
                                0,
                                0,
                                -1,
                                0,
                                0xff,
                                -1,
                                -1,
                                -1,
                                0,
                                {{-1}, {-1}, {-1}, {-1}, {-1}, {-1, 9}},
                                0,
                                0,
                                -1}};
// GLOBAL: LEGOBATMAN 0x0095fb50
static char *Techno_OutputNames[3] = {"Active", "Special Button Down",
                                      "Got Handle"};
// GLOBAL: LEGOBATMAN 0x0095fb5c
i32 techno_gizmotype_id = -1;
// GLOBAL: LEGOBATMAN 0x00a97dbc
f32 g_unk00a97dbc[2] = {0};

typedef struct TECHNOPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
  u32 done[1];    // 0x08
} TECHNOPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x0095fb48
extern TECHNOTYPE **g_unk0095fb48;

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
i32 GizmoFileReadName(char *name);

extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 index, i32 rotate);

struct PickupTypeView {
  char pad0[0x15];
  char b15;
};
struct PickupTechno {
  char pad0[0x78];
  PickupTypeView *type;
  char pad7c[0xc8 - 0x7c];
  short inst;
  char padca[0xcc - 0xca];
};
struct PickupWorld {
  char pad0[0x51ec];
  PickupTechno *technos;
  i32 count;
};

extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
int qrand(void);
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm;
extern "C" i32 DeletePlatinst(i32 index);

struct TechnoViewFlags {
  char pad0[0x12];
  u16 flags;
};
struct TechnoViewTech {
  char pad0[0x78];
  TechnoViewFlags *type;
};
struct TechnoViewInfo {
  char pad0[0x13c];
  u8 f13c;
  char pad13d[0x148 - 0x13d];
  u32 f148;
};
struct TechnoViewOwner {
  char pad0[0x24];
  TechnoViewInfo *info;
};
struct TechnoViewExtra {
  char pad0[0x14];
  u8 f14;
};
struct TechnoViewWorld {
  char pad0[0x54];
  TechnoViewOwner *owner;
  char pad58[0x1144 - 0x58];
  TechnoViewExtra *extra;
};

struct Unk5a7010World {
  char pad0[0x51ec];
  TECHNO *ents;
  i32 count;
};

struct Unk5a7140Ent {
  char pad0[0x50];
  f32 p50[3];
  f32 p5c[3];
  f32 f68;
  char pad6c[0x8b - 0x6c];
  u8 flags8b;
  char pad8c[0xcc - 0x8c];
};
struct Unk5a7140World {
  char pad0[0x51ec];
  Unk5a7140Ent *ents;
  i32 count;
};

struct Unk5a73d0Special {
  char pad0[0xe];
  u8 active;
  char padf;
};
struct Unk5a73d0SlotA {
  i16 id;
  i8 axis;
  u8 scale;
  u16 angle;
  u16 pad6;
  nuvec_s v;
};
struct Unk5a73d0SlotB {
  i16 id;
  char pad2[6];
  nuvec_s v;
};
struct Unk5a73d0Type {
  char pad0[0x12];
  u16 f12;
  char pad14[0x16 - 0x14];
  i16 id16;
  char pad18[0x1c - 0x18];
  Unk5a73d0SlotA a[4];
  Unk5a73d0SlotB b[2];
};
struct Unk5a73d0PlayerRec {
  char pad0[0x13c];
  u32 f13c;
  char pad140[0x148 - 0x140];
  u32 f148;
};
struct Unk5a73d0PlayerMid {
  char pad0[0x24];
  Unk5a73d0PlayerRec *rec;
};
struct Unk5a73d0Link {
  char pad0[0x14];
  u8 b14;
};
struct Unk5a73d0Player {
  char pad0[0x54];
  Unk5a73d0PlayerMid *mid;
  char pad58[0x1144 - 0x58];
  Unk5a73d0Link *link;
};
struct Unk5a73d0Ent {
  char pad0[0x50];
  nuvec_s p50;
  nuvec_s p5c;
  f32 f68;
  char pad6c[0x78 - 0x6c];
  Unk5a73d0Type *type;
  i16 s7c;
  i16 s7e;
  i16 s80;
  char pad82[0x88 - 0x82];
  i16 s88;
  char pad8a;
  u8 flags8b;
  char pad8c[0xc0 - 0x8c];
  f32 fc0;
  char padc4[0xcc - 0xc4];
};
struct Unk5a73d0World {
  char pad0[0x2b04];
  Unk5a73d0Special *specials;
  char pad2b08[0x51ec - 0x2b08];
  Unk5a73d0Ent *ents;
  i32 count;
};

// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];

f32 NuFmod(f32 a, f32 b);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);

struct Unk5a7210Obj {
  char pad0[0x1fc];
  u32 flags1fc; // 0x1fc
  char pad200[0x257 - 0x200];
  u8 b257; // 0x257
  char pad258[0x9bc - 0x258];
  TECHNO *techno; // 0x9bc
  char pad9c0[0x9db - 0x9c0];
  i8 context; // 0x9db
  char pad9dc[0x1418 - 0x9dc];
  u32 flags1418; // 0x1418
  char pad141c[0x1648 - 0x141c];
};
// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

static i32 Unk5a73d0_Wants(Unk5a73d0Player *p, Unk5a73d0Ent *ent) {
  if (p == 0)
    return 0;
  u16 flags = ent->type->f12;
  if (flags & 2) {
    if (p->link != 0 && (p->link->b14 & 0x20))
      return 1;
    if (p->mid->rec->f13c & 1)
      return 1;
    return 0;
  }
  if (!(flags & 0x80))
    return 1;
  if (p->mid->rec->f148 & 0x4000000)
    return 1;
  return 0;
}

void Technos_EarlyUpdate(Unk5a7010World *world);
struct TechnoType_005a7e40 {
  u8 pad0[0x12];
  u16 flags12; // 0x12
  u8 pad14[0x1a - 0x14];
  i16 angle1a; // 0x1a
  u8 pad1c[0x58 - 0x1c];
  i16 s58; // 0x58
};
struct TechnoView_005a7bd0 {
  u8 pad0[0x68];
  f32 f68; // 0x68
  u8 pad6c[0x74 - 0x6c];
  f32 f74;                   // 0x74
  TechnoType_005a7e40 *type; // 0x78
  u8 pad7c[0x83 - 0x7c];
  u8 target_mode; // 0x83
  u8 flags84;     // 0x84
  u8 pad85[0x88 - 0x85];
  u16 angle88; // 0x88
  u8 pad8a;
  u8 flags8b; // 0x8b
  u8 pad8c[0xb8 - 0x8c];
  void *controlled_object; // 0xb8
  f32 fbc;                 // 0xbc
  f32 fc0;                 // 0xc0
  u8 padc4[0xcc - 0xc4];
};
struct TechnoArrayWorld_005a7e40 {
  u8 pad0[0x51ec];
  TechnoView_005a7bd0 *technos; // 0x51ec
  i32 count;                    // 0x51f0
};
void Technos_LateUpdate(struct TechnoArrayWorld_005a7e40 *world, void *unused,
                        f32 dt);
void Technos_Draw(Unk5a73d0World *world);
i32 Techno_GetOutput(GIZMO *gizmo, i32 output, i32 b);
void Techno_SetVisibility(GIZMO *gizmo, i32 visible);
void Technos_Reset(Unk5a7010World *world, i32 unused, u32 *mask);
void *Technos_ReserveBufferSpace(WORLDINFO_s *world);
i32 Technos_Load(void *world, void *unused);

struct TechnoFlagView {
  char pad0[0x1418];
  u32 flags;
};
i32 StartBigJump(GameObject_s *obj, nuvec_s *dest, i32 mode, f32 height_scale,
                 f32 b, i32 c, i32 d);
void FUN_005a6750(char *t, char *o);
struct Unk5a78f0Inner {
  char pad0[0x12];
  u8 flags;
};
struct Unk5a78f0Target {
  char pad0[0x5c];
  char pos[12];
  char pad68[0x78 - 0x68];
  Unk5a78f0Inner *inner;
};
struct Unk5a78f0Obj {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x9bc - 0x5c];
  Unk5a78f0Target *target;
  char pad9c0[0x9db - 0x9c0];
  i8 b9db;
  char pad9dc[0x9ed - 0x9dc];
  u8 b9ed;
};

struct Unk5a7b30Obj {
  char pad0[0x83];
  u8 kind;
  char pad84[0xb8 - 0x84];
  void *target;
};
struct Unk5a7b30Target {
  char pad0[0x1fc];
  u32 flags;
};
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

struct Unk5a7970Vt {
  char pad0[0x34];
  char *f34;
};
struct Unk5a7970Gz {
  Unk5a7970Vt *vt;
  char pad4[2];
  u8 type;
};
struct Unk5a7970Anim {
  char pad0[0x12];
  u8 flags12;
  char pad13[0x9e - 0x13];
  i16 sfx;
};
struct Unk5a7970Ent {
  char pad0[0x50];
  nuvec_s pos;
  char pad5c[0x74 - 0x5c];
  f32 f74;
  Unk5a7970Anim *anim;
  char pad7c[0x83 - 0x7c];
  u8 f83;
  u8 f84;
  char pad85[0x8b - 0x85];
  u8 f8b;
  char pad8c[0xb8 - 0x8c];
  Unk5a7970Gz *gz;
};
struct Unk5a7970Obj {
  char pad0[8];
  char packet[0x9bc - 8];
  Unk5a7970Ent *ent;
  char pad9c0[0x9d0 - 0x9c0];
  i16 f9d0;
  char pad9d2[0x9db - 0x9d2];
  i8 f9db;
  char pad9dc[0x112c - 0x9dc];
  void **pad;
};
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x00960550
extern i32 g_unk00960550;
// GLOBAL: LEGOBATMAN 0x00960dfc
extern i32 g_unk00960dfc;
// GLOBAL: LEGOBATMAN 0x00961acc
extern i16 g_unk00961acc;
// GLOBAL: LEGOBATMAN 0x00966624
extern i32 g_unk00966624;

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void *FUN_005a7dd0(char *obj);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
nuvec_s *FUN_00447740(char *ctx, char *obj);
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void FUN_0062c880(char *obj, i32 item, i32 flag);
struct Unk0062c4c0Target *FUN_0062c4c0(struct Unk0062c4c0Obj *o);
i32 ObjLandReady(GameObject_s *obj);
bool IsUnk0062bf50Clear(struct Unk0062bf50 *p, i32 item);

struct TechnoHoldPlayer;
struct TechnoHoldType {
  u8 pad0[0x10];
  i16 action; // 0x10
  u8 flags;   // 0x12
};
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
struct TechnoHoldTarget {
  u8 pad0[0x50];
  nuvec_s pos;       // 0x50
  nuvec_s stand_pos; // 0x5c
  u8 pad68[0x6c - 0x68];
  f32 camera_time;          // 0x6c
  TechnoHoldPlayer *player; // 0x70
  u8 pad74[0x78 - 0x74];
  TechnoHoldType *type; // 0x78
  u16 angle;            // 0x7c
  u8 pad7e[0x82 - 0x7e];
  u8 kind; // 0x82
  u8 pad83;
  u8 flags84; // 0x84
  u8 pad85[0x8b - 0x85];
  u8 in_use : 1; // 0x8b
  u8 unk1 : 1;
  u8 near_player : 1;
  u8 unk3 : 1;
  u8 built : 1;
  u8 pad8c[0xb8 - 0x8c];
  TechnoHoldPlayer *partner; // 0xb8
  u8 padbc[0xc4 - 0xbc];
  f32 range; // 0xc4
};
struct TechnoHoldAnims {
  u8 pad0[0xc];
  i32 *anims; // 0x0c
};
struct TechnoHoldPad {
  u32 pad0[2];
  u32 pressed; // 0x08
};
struct TechnoHoldPlayer {
  u8 pad0[8];
  u8 anim_packet[0x50 - 8]; // 0x08
  TechnoHoldAnims *model;   // 0x50
  u8 pad54[0x5a - 0x54];
  u16 angle;    // 0x5a
  nuvec_s feet; // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s pos; // 0x80
  u8 pad8c[0x19c - 0x8c];
  nuvec_s reach_pos; // 0x19c
  u8 pad1a8[0x1b4 - 0x1a8];
  nuvec_s kill_pos; // 0x1b4
  u8 pad1c0[0x1dc - 0x1c0];
  f32 radius; // 0x1dc
  u8 pad1e0[0x1fc - 0x1e0];
  u8 flags1fc; // 0x1fc
  u8 pad1fd[0x24c - 0x1fd];
  i8 player; // 0x24c
  u8 b24d;   // 0x24d
  u8 pad24e[0x257 - 0x24e];
  u8 dead; // 0x257
  u8 pad258[0x290 - 0x258];
  char name[0x94c - 0x290]; // 0x290
  nuvec_s start_pos;        // 0x94c
  u8 pad958[0x98c - 0x958];
  f32 timer; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 duration; // 0x998
  u8 pad99c[0x9b8 - 0x99c];
  TechnoHoldTarget *build;  // 0x9b8
  TechnoHoldTarget *techno; // 0x9bc
  u8 pad9c0[0x9ca - 0x9c0];
  u16 start_angle; // 0x9ca
  u8 pad9cc[0x9d0 - 0x9cc];
  i16 action; // 0x9d0
  u8 pad9d2[0x9d9 - 0x9d2];
  u8 step; // 0x9d9
  u8 pad9da;
  i8 context; // 0x9db
  u8 pad9dc[0x9e4 - 0x9dc];
  u32 flags9e4; // 0x9e4
  u8 pad9e8[0xb64 - 0x9e8];
  void *fb64; // 0xb64
  u8 padb68[0xb82 - 0xb68];
  u8 b82; // 0xb82
  u8 padb83[0x112c - 0xb83];
  TechnoHoldPad *pad; // 0x112c
  u8 pad1130[0x140c - 0x1130];
  u32 flags140c; // 0x140c
  u8 pad1410[0x1414 - 0x1410];
  u32 flags1414;     // 0x1414
  u32 bits1418 : 21; // 0x1418
  u32 near_techno : 1;
  u32 bits1418b : 10;
  u8 pad141c[0x1420 - 0x141c];
  u8 b1420; // 0x1420
  u8 pad1421[0x1544 - 0x1421];
  f32 f1544; // 0x1544
  u8 pad1548[0x15b0 - 0x1548];
  i16 character; // 0x15b0
  u8 pad15b2[0x1640 - 0x15b2];
  i16 hold_action; // 0x1640
};
struct TechnoHoldEffect {
  i32 id;
  i32 unk[4];
};
struct TechnoHoldEffects {
  u32 pad0[2];
  TechnoHoldEffect *list; // 0x08
};
struct TechnoHoldWorld {
  u8 pad0[0x138];
  TechnoHoldEffects *effects; // 0x138
};
// GLOBAL: LEGOBATMAN 0x0095fb48
extern TECHNOTYPE **g_unk0095fb48;

// FUNCTION: LEGOBATMAN 0x005a6ae0
static TECHNOTYPE *Techno_FindTypeUnk005a6ae0(char *name) {
  if (name != NULL && *g_unk0095fb48 != NULL) {
    for (TECHNOTYPE *type = *g_unk0095fb48; type != NULL && type->name != NULL;
         type++) {
      if (!NuStrICmp(name, type->name))
        return type;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005a6b20
i32 Technos_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x40];
  if (world->techno_count == 0) {
    i32 version = EdFileReadInt();
    world->techno_count = EdFileReadInt();
    for (i32 i = 0; i < world->techno_count; i++) {
      EdFileRead(world->technos[i].name, 0x10);
      EdFileReadNuVec(&world->technos[i].position);
      world->technos[i].s7c = EdFileReadShort();
      if (version >= 8 && GizmoFileReadName(name))
        world->technos[i].type = Techno_FindTypeUnk005a6ae0(name);
      if (world->technos[i].type == NULL)
        world->technos[i].type = *g_unk0095fb48;
      if (version >= 2) {
        world->technos[i].b83 = EdFileReadChar();
        EdFileRead(world->technos[i].name9c, EdFileReadInt());
        NuStrCpy(world->technos[i].name8c, world->technos[i].name9c);
        if (version >= 3) {
          world->technos[i].b82 = EdFileReadChar();
          if (version < 6) {
            u8 *p = &world->technos[i].b82;
            if (*p & 1)
              *p = 1;
            else if (*p & 2)
              *p = 2;
            else if (*p & 4)
              *p = 3;
            else if (*p & 8)
              *p = 4;
          }
        } else {
          world->technos[i].b82 = 1;
        }
      }
      if (version >= 4)
        world->technos[i].f6c = EdFileReadFloat();
      else
        world->technos[i].f6c = 1.0f;
      if (version >= 5)
        world->technos[i].i84 = EdFileReadInt();
      else
        world->technos[i].i84 = 0;
      if (version >= 7)
        world->technos[i].fc4 = EdFileReadFloat();
      else
        world->technos[i].fc4 = 100.0f;
      if (world->technos[i].type->b14 != 0xff)
        world->technos[i].b82 = world->technos[i].type->b14;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a6d70
void Techno_InitPickups(PickupWorld *world) {
  if (world->technos != NULL) {
    for (i32 i = 0; i < world->count; i++) {
      if (world->technos[i].type->b15 != -1) {
        world->technos[i].inst =
            NewPlatPickupInst(&world->technos[i], world->technos[i].type->b15);
        PlatInstRotate(world->technos[i].inst, 1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a6df0
void *Technos_ReserveBufferSpace(WORLDINFO_s *world) {
  world->technos = NULL;
  world->techno_count = 0;
  if (world->current_level->max_technos > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xfu;
    world->technos = (TECHNO_s *)world->buf104.addr;
    world->buf104.addr += world->current_level->max_technos * sizeof(TECHNO);
  }
  return world->technos;
}

// FUNCTION: LEGOBATMAN 0x005a6e40
static void FUN_005a6e40(TECHNO *t) {
  t->v5c = *(nuvec_s *)((char *)t->type + 4);
  NuVecRotateY(&t->v5c, &t->v5c, (u16)t->s7c);
  NuVecAdd(&t->v5c, &t->v5c, &t->position);
  NewTerrPlatformsOff();
  f32 h = GameShadow(NULL, &t->v5c, g_unk009ca98c, -1);
  t->v5c.y = h;
  if (h != 2000000.0f) {
    t->v5c.y = h + 0.005f;
    FindAnglesZX(&ShadNorm, &t->s7e, &t->s80);
  }
  t->f68 = 0.0f;
  t->active = 1;
  t->visible = 1;
  t->b2 = 0;
  t->done = (t->i84 & 2) == 0;
  t->s88 = qrand();
  NuStrCpy(t->name8c, t->name9c);
  t->fbc = 0.0f;
  t->fc0 = 0.0f;
  NuMtxSetRotationY((numtx_s *)t, (u16)t->s7c);
  NuMtxTranslate((numtx_s *)t, &t->position);
}

// FUNCTION: LEGOBATMAN 0x005a6f40
void Techno_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo == NULL || gizmo->object == NULL) {
    return;
  }
  TECHNO *t = (TECHNO *)gizmo->object;
  i32 was_visible = t->visible;
  t->visible = visible != 0;
  if (t->type->b15 != -1) {
    if (t->visible && !was_visible) {
      t->inst = NewPlatPickupInst(t, t->type->b15);
      PlatInstRotate(t->inst, 1);
    } else if (!t->visible && was_visible) {
      DeletePlatinst(t->inst);
      t->inst = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a6fe0
void Techno_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL)
    ((TECHNO *)gizmo->object)->active = active != 0;
}

// FUNCTION: LEGOBATMAN 0x005a7010
void Technos_Reset(Unk5a7010World *world, i32 unused, u32 *mask) {
  if (world) {
    TECHNO *t = world->ents;
    if (t) {
      for (i32 i = 0; i < world->count; i++, t++) {
        FUN_005a6e40(t);
        if (mask && i < 0x20) {
          u32 bit = 1 << (i & 0x1f);
          i32 w = i / 32;
          t->visible = (mask[w + 1] & bit) != 0;
          t->active = (mask[w] & bit) != 0;
          i32 d = ((t->i84 & 2) && !(mask[w + 2] & bit)) ? 0 : 1;
          t->done = d;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a70e0
i32 GizTechno_CanUseTechno(GameObject_s *obj, TECHNO_s *techno_) {
  TechnoViewWorld *world = (TechnoViewWorld *)obj;
  TechnoViewTech *techno = (TechnoViewTech *)techno_;
  if (world && techno) {
    u16 flags = techno->type->flags;
    if (flags & 2) {
      if (world->extra && (world->extra->f14 & 0x20))
        return 1;
      return world->owner->info->f13c & 1;
    }
    if (!(flags & 0x80))
      return 1;
    return (world->owner->info->f148 >> 26) & 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7140
Unk5a7140Ent *FindNearestTechno(Unk5a7140World *world, f32 *pos,
                                TechnoViewWorld *tw, f32 *out) {
  Unk5a7140Ent *res = 0;
  Unk5a7140Ent *e = world->ents;
  f32 d;
  f32 best = 1e9f;
  for (i32 i = 0; i < world->count; i++, e++) {
    if (tw != 0) {
      if ((e->flags8b & 2) && (e->flags8b & 1) &&
          *(f32 *)((char *)e + 0x60) != 2000000.0 &&
          GizTechno_CanUseTechno((GameObject_s *)tw, (TECHNO_s *)e))
        d = NuVecDistSqr((nuvec_s *)pos, (nuvec_s *)e->p5c, 0);
      else
        continue;
    } else {
      d = NuVecDistSqr((nuvec_s *)pos, (nuvec_s *)e->p50, 0);
    }
    if (d < best) {
      best = d;
      res = e;
    }
  }
  if (out != 0)
    *out = best;
  return res;
}
extern i32 LEGOCONTEXT_TECHNO;

// FUNCTION: LEGOBATMAN 0x005a7210
void Technos_EarlyUpdate(Unk5a7010World *world) {
  if (world && world->ents) {
    i32 i;
    TECHNO *t = world->ents;
    for (i = 0; i < world->count; i++, t++) {
      t->b2 = 0;
      t->b5 = 0;
      t->f74 = 0.0f;
      t->p70 = 0;
    }
    Unk5a7210Obj *o = (Unk5a7210Obj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, o++)
      o->flags1418 &= ~0x2000000;
    o = (Unk5a7210Obj *)Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && !o->b257 &&
          o->context == LEGOCONTEXT_TECHNO) {
        TECHNO *tech = o->techno;
        if (tech) {
          tech->p70 = o;
          if (tech->b83 == 1 && tech->pb8)
            tech->pb8->flags1418 |= 0x2000000;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a7310
// ent in ecx and index in eax: custom convention, reproduces only as a static
// function with a caller in this file.
static void FUN_005a7310(Unk5a73d0Ent *ent, i32 index, void *mtx) {
  i32 off = index * sizeof(Unk5a73d0SlotA);
  i8 axis = ent->type->a[index].axis;
  char *slot = (char *)ent->type + off;
  if (axis != 0) {
    u16 turn;
    if (axis < 0) {
      turn = -(*(u8 *)(slot + 0x1f) * ent->s88);
    } else {
      turn = *(u8 *)(slot + 0x1f) * ent->s88;
    }
    turn += ent->type->a[index].angle;
    if (ent->type->a[index].axis == 1) {
      NuMtxSetRotationX((numtx_s *)mtx, turn);
    } else if (axis == 2) {
      NuMtxSetRotationY((numtx_s *)mtx, turn);
    } else {
      NuMtxSetRotationZ((numtx_s *)mtx, turn);
    }
    NuMtxTranslate((numtx_s *)mtx, &ent->type->a[index].v);
  } else {
    NuMtxSetTranslation((numtx_s *)mtx, (nuvec_s *)(slot + 0x24));
  }
  NuMtxRotateY((numtx_s *)mtx, (u16)ent->s7c);
  NuMtxTranslate((numtx_s *)mtx, &ent->p50);
}

// FUNCTION: LEGOBATMAN 0x005a73d0
void Technos_Draw(Unk5a73d0World *world) {
  Unk5a73d0Ent *ent = world->ents;
  f32 mtx[16];
  f32 pulse;
  i32 n, i, a;
  if (ent == 0)
    return;
  NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  pulse = NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                            2.0f * 65536.0)) *
              0.15f +
          0.85f;
  for (n = 0; n < world->count; n++, ent++) {
    if (!(ent->flags8b & 2))
      continue;
    for (i = 0; i < 4; i++) {
      if (i != 3 || (ent->flags8b & 0x10)) {
        i32 off = i * sizeof(Unk5a73d0SlotA);
        i16 id = *(i16 *)((char *)ent->type + off + 0x1c);
        if (id != -1 && world->specials[id].active) {
          FUN_005a7310(ent, i, mtx);
          NuSpecialDrawAt((nuhspecial_s *)(&world->specials[*(
                              i16 *)((char *)ent->type + off + 0x1c)]),
                          (numtx_s *)mtx);
          if (i == 3 && (ent->flags8b & 1)) {
            i32 id16 = ent->type->id16;
            if (id16 != -1 && world->specials[id16].active)
              NuSpecialDrawAtAlpha((nuhspecial_s *)&world->specials[id16],
                                   (numtx_s *)mtx, pulse);
          }
        }
      }
    }
    for (i = 0; i < 2; i++) {
      i16 id = ent->type->b[i].id;
      if (id != -1 && world->specials[id].active) {
        a = (i32)((1.0 -
                   (NuCosApprox(-(i32)(ent->f68 * -32768.0)) + 1.0f) * 0.5) *
                  29127.0);
        NuMtxSetRotationY((numtx_s *)mtx, i != 0 ? -a : a);
        NuMtxTranslate((numtx_s *)mtx, &ent->type->b[i].v);
        NuMtxRotateY((numtx_s *)mtx, (u16)ent->s7c);
        NuVecAdd((nuvec_s *)&mtx[12], (nuvec_s *)&mtx[12], &ent->p50);
        NuSpecialDrawAt((nuhspecial_s *)&world->specials[ent->type->b[i].id],
                        (numtx_s *)mtx);
      }
    }
    if (ent->fc0 > 0.0f) {
      if (Unk5a73d0_Wants((Unk5a73d0Player *)Player[0], ent) ||
          Unk5a73d0_Wants((Unk5a73d0Player *)Player[1], ent)) {
        FloorTarget_Draw((WORLDINFO_s *)world, &ent->p5c, ent->s7e, ent->s80,
                         ent->fc0, 1.0f, -1, -1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a7710
i32 Technos_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_technos;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7730
void Technos_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_info,
                       void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_info;
  for (i32 i = 0; i < world->techno_count; i++) {
    if (NuStrLen(world->technos[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->technos[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005a77a0
char *Techno_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TECHNO *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005a77c0
i32 Techno_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x005a77d0
char *Techno_GetOutputName(GIZMO *gizmo, i32 output_index) {
  if ((u32)output_index <= 2)
    return Techno_OutputNames[output_index];
  return "Unknown";
}

// FUNCTION: LEGOBATMAN 0x005a77f0
void *Technos_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TECHNOPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005a7810
void Technos_ClearProgress(void *world, void *progress_ptr) {
  TECHNOPROGRESS *progress = (TECHNOPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
    progress->done[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005a7830
void Technos_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TECHNOPROGRESS *progress = (TECHNOPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Technos_ClearProgress(NULL, progress);
  if (world != NULL && world->technos != NULL) {
    TECHNO *techno = world->technos;
    for (i32 i = 0; i < world->techno_count; i++, techno++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!techno->visible)
        progress->visible[word] &= ~bit;
      if (!techno->active)
        progress->active[word] &= ~bit;
      if (techno->done)
        progress->done[word] |= bit;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a78d0
nuvec_s *Techno_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((TECHNO *)gizmo->object)->position;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005a78f0
static void Unk5a78f0(Unk5a78f0Obj *obj) {
  if (obj && obj->b9db == LEGOCONTEXT_TECHNO) {
    Unk5a78f0Target *t = obj->target;
    if (t->inner->flags & 0x80) {
      StartBigJump((GameObject_s *)obj, (nuvec_s *)t->pos, 0, 0.5f, 1.0f, 0, 0);
      return;
    }
    obj->b9ed |= 1;
    obj->b9db = -1;
    if (t->inner->flags & 1) {
      obj->f5a += 0x8000;
    }
    char *none = 0;
    FUN_005a6750((char *)t, none);
  }
}
struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
void PlaySfxById(i32 sfx_id, nuvec_s *position);

// FUNCTION: LEGOBATMAN 0x005a7970
i32 FUN_005a7970(Unk5a7970Obj *obj, i32 anim, f32 *out) {
  if (LEGOCONTEXT_TECHNO != -1 && obj->f9db == LEGOCONTEXT_TECHNO &&
      obj->ent != 0 && anim != -1 && obj->f9d0 == anim &&
      AnimPlaying((ANIMPACKET_s *)obj->packet, anim, 0, 0) != 0) {
    i32 kind = -1;
    Unk5a7970Gz *gz = obj->ent->gz;
    if (gz != 0 && obj->ent->f83 == 3 && gz->type == obstacle_gizmotype_id) {
      kind = *(i32 *)(gz->vt->f34 + 0x18);
    }
    f32 val = obj->ent->f74;
    *out = val;
    if (!(obj->ent->f8b & 0x20)) {
      if (val < 0.0f ? (kind == 0 || (obj->ent->f84 & 1))
                     : (val > 0.0f && kind == 2)) {
        PlaySfxById(obj->ent->anim->sfx, &obj->ent->pos);
        if (ParticlesPerSecond(NuFabs(*out) * 2.5, FRAMETIME) > 0) {
          NewBuzzFrames((nupad_s *)(*obj->pad), 1, 0);
        } else {
          *out = 0.0f;
        }
      }
    }
    if (obj->ent->anim->flags12 & 4) {
      *out = -*out;
    }
    if (*out < -1.0f) {
      *out = -1.0f;
    } else if (*out > 1.0f) {
      *out = 1.0f;
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7b30
i32 Unk5a7b30(Unk5a7b30Obj *obj) {
  if (obj) {
    if (obj->target == 0) {
      Technos_FindTgt((struct TechnoTarget_s *)obj);
    }
    switch (obj->kind) {
    case 1: {
      Unk5a7b30Target *t = (Unk5a7b30Target *)obj->target;
      if (t && (t->flags & 1) && (t->flags & 0x1000)) {
        return 1;
      }
      break;
    }
    case 2:
      if (NuSpecialGetVisibilityFn((nuhspecial_s *)obj->target)) {
        return 1;
      }
      break;
    case 3:
      if (obj->target != 0) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7bb0
u32 Techno_GetFlag25(TechnoFlagView *t) { return (t->flags >> 25) & 1; }

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// GLOBAL: LEGOBATMAN 0x00960558
extern i32 LEGOCONTEXT_TECHNO;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
// GLOBAL: LEGOBATMAN 0x00960df8
extern i32 g_unk00960df8;

struct ViewA_005a7d20 {
  char pad0[0x78];
  char *p78;
  char pad1[0x8b - 0x7c];
  u8 f8b;
};

struct ViewB_005a7d20 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad1[0x112c - 0x200];
  nupad_s **pad112c;
};

struct TechnoSteerView {
  char pad0[0x5c];
  f32 x5c;
  char pad60[4];
  f32 x64;
  f32 x68, x6c, x70;
  char pad74[0x9bc - 0x74];
  TechnoSteerView *target; // 0x9bc
  char pad9c0[0x1440 - 0x9c0];
  f32 out0, out1, out2; // 0x1440
};

struct Unk5a7d80Techno { // size 0xcc
  u8 pad0[0x8b];
  u8 f8b;
  u8 pad8c[0xb8 - 0x8c];
  void *fb8;
  u8 padbc[0xcc - 0xbc];
};
struct Unk5a7d80Obj {
  u8 pad0[0x16];
  u8 f16;
};
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO *gizmo);

void *Technos_FindTgt(struct TechnoTarget_s *techno);
struct TechnoWorldView {
  char pad0[0x2b0c];
  GIZMOSYS_s *gizmo_sys;
};
struct TechnoObstacleState_005a7e40 {
  u8 pad0[0x18];
  i32 i18; // 0x18
};
struct TechnoObstacle_005a7e40 {
  u8 pad0[0x34];
  TechnoObstacleState_005a7e40 *state; // 0x34
  u8 pad38[0xc4 - 0x38];
  u8 bc4; // 0xc4
};
struct TechnoModel_005a7e40 {
  u8 pad0[0xc];
  void **anims; // 0x0c
};
struct CHARACTERMODEL_s;
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation);
u16 TurnRot(u16 current, u16 target, i32 rate, i32 *difference);
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
void *AddPulseGameMsg(void *position, f32 intensity);
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;

// GLOBAL: LEGOBATMAN 0x00ab07f4
extern GIZMOTYPES_s *gizmotypes;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;
struct GAMEPAD_s;

// FUNCTION: LEGOBATMAN 0x005a7bd0
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_,
                        GameObject_s **operator_object) {
  Unk_GameObject112c **pad = (Unk_GameObject112c **)pad_;
  if (LEGOCONTEXT_TECHNO == -1)
    return 0;
  for (i32 index = 0; index < 8; ++index) {
    if (Player[index] != 0 && Player[index]->b9db == LEGOCONTEXT_TECHNO &&
        Player[index]->techno != 0) {
      TechnoView_005a7bd0 *techno =
          (TechnoView_005a7bd0 *)Player[index]->techno;
      if ((techno->target_mode == 2 &&
           NuSpecialCompare((nuhspecial_s *)target,
                            (nuhspecial_s *)techno->controlled_object) != 0) ||
          Player[index]->techno->pb8 == target) {
        if (pad != 0) {
          *pad = Player[index]->p112c;
        }
        if (operator_object != 0) {
          *operator_object = Player[index];
        }
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7c80
char *Unk_005a7c80(char *obj) {
  if (LEGOCONTEXT_TECHNO != -1 && obj) {
    char *o = *(char **)(obj + 0x70);
    if (o && *(signed char *)(o + 0x9db) == LEGOCONTEXT_TECHNO &&
        *(char **)(o + 0x9bc) == obj)
      return o;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7cc0
i32 FUN_005a7cc0(TechnoSteerView *obj) {
  TechnoSteerView *t = obj->target;
  if (t != 0 && (*(u8 *)(*(char **)((char *)t + 0x78) + 0x12) & 0x80)) {
    obj->x70 = 0.0f;
    obj->x6c = 0.0f;
    obj->x68 = 0.0f;
    obj->out2 = 0.0f;
    obj->out1 = 0.0f;
    obj->out0 = 0.0f;
    return 0;
  }
  obj->out0 = (t->x5c - obj->x5c) * 5.0;
  obj->out2 = (t->x64 - obj->x64) * 5.0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7d20
void FUN_005a7d20(ViewA_005a7d20 *a, ViewB_005a7d20 *b) {
  a->f8b |= 0x10;
  NewBuzzFrames(*b->pad112c, 2, 0);
  PlaySfxById(*(short *)(a->p78 + 0x9c), (nuvec_s *)((char *)b + 0x80));
  if (b->flags1fc & 0x80) {
    Hint_SetComplete(g_unk00960df8);
  }
}

// FUNCTION: LEGOBATMAN 0x005a7d80
i32 FUN_005a7d80(Unk5a7d80Obj *object) {
  if (object->f16 != 0) {
    return 0;
  }
  char *world = (char *)WorldInfo_CurrentlyActive();
  Unk5a7d80Techno *techno = *(Unk5a7d80Techno **)(world + 0x51ec);
  if (techno == 0) {
    return 0;
  }
  i32 count = *(i32 *)(world + 0x51f0);
  for (i32 i = 0; i < count; ++i, ++techno) {
    if ((techno->f8b & 1) && techno->fb8 != 0) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7dd0
void *FUN_005a7dd0(char *obj) {
  if (obj == 0) {
    return 0;
  }
  if (*(void **)(obj + 0xb8) == 0) {
    Technos_FindTgt((struct TechnoTarget_s *)obj);
  }
  switch (*(u8 *)(obj + 0x83)) {
  case 1:
    return *(char **)(obj + 0xb8) + 0x80;
  case 2:
    return NuSpecialGetPos(*(nuhspecial_s **)(obj + 0xb8));
  case 3:
    return GizmoGetPos(((TechnoWorldView *)WORLD)->gizmo_sys,
                       *(GIZMO **)(obj + 0xb8));
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a7e40
void Technos_LateUpdate(TechnoArrayWorld_005a7e40 *world, void *unused,
                        f32 dt) {
  if (world == 0) {
    return;
  }
  TechnoView_005a7bd0 *techno = world->technos;
  if (techno == 0) {
    return;
  }
  for (i32 i = 0; i < world->count; i++, techno++) {
    if ((techno->flags8b & 1) && !(techno->flags84 & 1) &&
        techno->controlled_object && techno->target_mode == 3 &&
        ((GIZMO *)techno->controlled_object)->type_id ==
            obstacle_gizmotype_id) {
      TechnoObstacle_005a7e40 *obstacle =
          (TechnoObstacle_005a7e40 *)((GIZMO *)techno->controlled_object)
              ->object;
      if (obstacle->bc4 == 4 && *(void **)((char *)techno + 0x70) == 0 &&
          obstacle->state->i18 != 0) {
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obstacle, -1.0f);
        techno->flags8b |= 0x20;
      }
    }

    f32 target = (techno->flags8b & 4) ? 1.0f : 0.0f;
    techno->f68 = SeekLinearF(techno->f68, target, FRAMETIME * 2.5);

    if (techno->type->s58 != -1) {
      GameObject_s *o = (GameObject_s *)Unk_005a7c80((char *)techno);
      f32 *time;
      if (o && ((TechnoModel_005a7e40 *)o->p50)->anims[o->s9d0] &&
          (time = AnimPlaying((ANIMPACKET_s *)((char *)o + 8), o->s9d0, 0,
                              0)) != 0) {
        f32 ratio =
            (f32)((*time - 1.0) /
                  (AnimEndFrame((CHARACTERMODEL_s *)o->p50, o->s9d0) - 1.0));
        i32 turn = (i32)(ratio * 65536.0);
        TechnoType_005a7e40 *type = techno->type;
        if (type->flags12 & 0x20) {
          turn /= 2;
        }
        if (type->flags12 & 4) {
          turn = -turn;
        }
        techno->angle88 = (u16)(type->angle1a + (u16)turn);
      } else if (techno->angle88 != techno->type->angle1a) {
        techno->angle88 =
            TurnRot(techno->angle88, techno->type->angle1a, 0x20000, 0);
      }
    }

    if (techno->flags8b & 0x10) {
      target = 0.0f;
    } else if (player && (PlayerItems_GetAllCarriedItemFlags(player) & 0x200)) {
      target = 1.0f;
    } else if (player2 &&
               (PlayerItems_GetAllCarriedItemFlags(player2) & 0x200)) {
      target = 1.0f;
    } else {
      target = 0.0f;
    }
    if (techno->fbc != target) {
      techno->fbc = SeekLinearF(techno->fbc, target, FRAMETIME * 3.0);
    }
    if (techno->fbc > 0.0f) {
      numtx_s mtx;
      FUN_005a7310((Unk5a73d0Ent *)techno, 3, &mtx);
      AddPulseGameMsg((f32 *)&mtx + 12, techno->fbc);
    }

    target = 0.0f;
    if (techno->flags8b & 1) {
      if (techno->flags8b & 0x10) {
        target = 1.0f;
      } else if (techno->fbc > 0.0f) {
        target = 0.5f;
      }
    }
    if (techno->fc0 != target) {
      techno->fc0 = SeekLinearF(techno->fc0, target, FRAMETIME * 3.0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a81a0
i32 Techno_GetOutput(GIZMO_s *gizmo, i32 output, i32 unused) {
  if (gizmo && gizmo->object) {
    TechnoView_005a7bd0 *techno = (TechnoView_005a7bd0 *)gizmo->object;
    if (!(techno->flags8b & 2) || !(techno->flags8b & 1) ||
        !techno->controlled_object) {
      return 0;
    }
    switch (output) {
    case 0:
      switch (techno->target_mode) {
      case 0:
      case 2:
        return 0;
      case 1:
        if (techno->flags8b & 8) {
          return 1;
        }
        return 0;
      case 3:
        if (NuStrICmp(
                gizmotypes->types[((GIZMO *)techno->controlled_object)->type_id]
                    .name,
                "GIZOBSTACLE") == 0) {
          return *(i32 *)(*(char **)((char *)((GIZMO *)
                                                  techno->controlled_object)
                                         ->object +
                                     0x34) +
                          0x18) == 2;
        }
        break;
      }
      break;
    case 1: {
      GameObject_s *o = (GameObject_s *)Unk_005a7c80((char *)techno);
      if (o) {
        if (!(o->b1fc & 0x80)) {
          if (o->use_action == 2)
            return 1;
        } else {
          if (((u32 *)o->p112c)[1] & g_unk0095f730)
            return 1;
          if (o->techno->f74 > 0.0f)
            return 1;
        }
      }
      break;
    }
    case 2:
      if (techno->flags8b & 0x10) {
        return 1;
      }
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005a82d0
ADDGIZMOTYPE *Technos_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x0095fc00
  static char *name = "Techno";
  // GLOBAL: LEGOBATMAN 0x00a97dc8
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TECHNOPROGRESS);
  addtype.fns.get_max_gizmos_fn = Technos_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Technos_AddGizmos;
  addtype.fns.early_update_fn =
      ((void (*)(void *, void *, f32))Technos_EarlyUpdate);
  addtype.fns.late_update_fn =
      ((void (*)(void *, void *, f32))Technos_LateUpdate);
  addtype.fns.draw_fn = ((void (*)(void *, void *, f32))Technos_Draw);
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Techno_GetGizmoName;
  addtype.fns.get_output_fn = Techno_GetOutput;
  addtype.fns.get_output_name_fn = Techno_GetOutputName;
  addtype.fns.get_num_outputs_fn = Techno_GetNumOutputs;
  addtype.fns.activate_fn = Techno_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = Techno_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = Techno_GetPos;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Technos_AllocateProgressData;
  addtype.fns.clear_progress_fn = Technos_ClearProgress;
  addtype.fns.store_progress_fn = Technos_StoreProgress;
  addtype.fns.reset_fn = ((void (*)(void *, void *, void *))Technos_Reset);
  addtype.fns.reserve_buffer_space_fn =
      ((void *(*)(void *))Technos_ReserveBufferSpace);
  addtype.fns.load_fn = Technos_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  techno_gizmotype_id = type_id;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x005a8400
void FUN_005a8400(TechnoHoldWorld *world, TechnoHoldPlayer *player) {
  TechnoHoldTarget *techno;
  nuvec_s delta;
  f32 dist;
  f32 radius;
  f32 near_radius;
  if (LEGOCONTEXT_TECHNO == -1) {
    return;
  }
  u32 was_near = player->near_techno;
  player->near_techno = 0;
  if (player->context == LEGOCONTEXT_TECHNO) {
    if (!(player->flags1fc & 0x80)) {
      Unk5a78f0((Unk5a78f0Obj *)player);
      return;
    }
    if (player->techno != NULL) {
      player->timer += FRAMETIME;
      dist = NuVecDistSqr((nuvec_s *)(char *)&player->reach_pos,
                          (nuvec_s *)(char *)&player->techno->stand_pos, 0);
      radius = (f32)(player->radius + 0.25);
      if ((player->techno != NULL && (player->techno->type->flags & 0x80)) ||
          !(dist > radius * radius)) {
        if (player->techno->type->flags & 0x80) {
          nuvec_s v;
          v.x = 0.0f;
          v.y = -0.15f;
          v.z = 0.0f;
          NuVecRotateY(&v, &v, player->techno->angle);
          NuVecAdd(&v, &v, &player->techno->pos);
          player->angle = player->techno->angle;
          switch (player->step) {
          case 0:
            if (player->timer < player->duration) {
              f32 ratio = player->timer / player->duration;
              player->feet.x =
                  (v.x - player->start_pos.x) * ratio + player->start_pos.x;
              player->feet.z =
                  (v.z - player->start_pos.z) * ratio + player->start_pos.z;
              player->feet.y = (f32)(NuSinApprox((i32)(ratio * 32768.0)) * 0.5 +
                                     (f32)((v.y - player->start_pos.y) * ratio +
                                           player->start_pos.y));
              break;
            }
            player->feet = v;
            player->action = player->techno->type->action;
            if (!(player->timer > player->duration + 0.5)) {
              break;
            }
            player->step = 1;
          case 1:
            player->feet = v;
            break;
          }
        }
        if (player->techno->partner != NULL &&
            player->techno->partner->dead == 0) {
          if (NuVecDist(&player->techno->pos,
                        (nuvec_s *)FUN_005a7dd0((char *)player->techno),
                        &delta) > player->techno->range) {
            techno = player->techno;
            nuvec_s *pos = FUN_00447740(
                *(char **)((char *)WorldInfo_CurrentlyActive() + 0x2bf8),
                techno->partner->name);
            techno->partner->flags140c |= 0x1000000;
            AddVariableShotDebrisEffect(world->effects->list[g_unk00966624].id,
                                        (nuvec_s *)&techno->partner->pos.x, 1,
                                        0, 0);
            Detonate((nuvec_s *)&techno->partner->pos.x, 7, 1.0f);
            KillGameObject((GameObject_s *)techno->partner, 4, 0);
            techno->partner->kill_pos = *pos;
            techno->partner->f1544 = 1.0f;
            techno->partner->flags1414 |= 0x4000000;
            return;
          }
        }
        player->techno->player = player;
        player->techno->near_player = 1;
        if (player->model->anims[player->action] != 0 &&
            AnimPlaying((ANIMPACKET_s *)player->anim_packet, player->action, 1,
                        0) == 0) {
          return;
        }
        GameAudio_PlaySfx(0xb3, &player->pos, 0, 0);
        if (!(player->pad->pressed & g_unk0095f734)) {
          techno = player->techno;
          if (GizTechno_CanUseTechno((GameObject_s *)player,
                                     (TECHNO_s *)techno) &&
              techno->in_use) {
            FUN_005a6750((char *)techno, (char *)((i32)player));
            return;
          }
        }
        if (player->techno->camera_time > 0.0f) {
          GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
        }
        Unk5a78f0((Unk5a78f0Obj *)player);
        return;
      }
    }
    player->context = -1;
    return;
  }
  radius = (f32)(player->radius + 0.25);
  near_radius = (f32)(radius * 2.5);
  if (((i32 (*)(void *, i32))IsUnk0062bf50Clear)(player, 0x20)) {
    techno = (TechnoHoldTarget *)FindNearestTechno(
        (Unk5a7140World *)world, &player->reach_pos.x,
        (TechnoViewWorld *)player, &dist);
    if (techno != NULL && dist < near_radius * near_radius) {
      techno->near_player = 1;
      player->near_techno = 1;
      if (!techno->built && techno->near_player &&
          (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)player) &
           0x200) &&
          !was_near) {
        Unk_005f40d0((u8 *)player, 0x200, 0, 1, 0);
      }
      if (dist < radius * radius) {
        if (techno->built) {
          if (Unk5a7b30((Unk5a7b30Obj *)techno)) {
            FUN_0062c880((char *)player, (i32)techno, 0x20);
          }
        } else if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)player) &
                   0x200) {
          FUN_0062c880((char *)player, (i32)techno, 0x20);
        }
      }
    }
  }
  if (player->fb64 != NULL && player->b82 == 0x20) {
    techno = (TechnoHoldTarget *)FUN_0062c4c0((struct Unk0062c4c0Obj *)player);
    if (techno != NULL && player->b24d != 0 &&
        ObjLandReady((GameObject_s *)player)) {
      dist = NuVecDistSqr((nuvec_s *)(char *)&player->reach_pos,
                          (nuvec_s *)(char *)&techno->stand_pos, 0);
      if (techno->built && dist < radius * radius &&
          ((player->pad->pressed & g_unk0095f730) || player->b1420 == 2)) {
        if (Unk5a7b30((Unk5a7b30Obj *)techno)) {
          player->context = (i8)LEGOCONTEXT_TECHNO;
          player->techno = techno;
          player->action = techno->type->action;
          if (techno->type->flags & 0x80) {
            player->action = player->hold_action;
            player->step = 0;
            player->duration =
                AnimDuration(player->character, player->action, 0.0f, 0.0f, 1);
            player->start_pos = player->feet;
            player->start_angle = player->techno->angle;
          } else {
            player->step = 1;
          }
          player->timer = 0.0f;
          player->techno->player = player;
          player->angle = player->techno->angle;
          if (player->techno->camera_time > 0.0f) {
            GameCam_Blend(GameCam, 0.75f, 0.0f, 1);
          }
          if (player->player == 0 || player->player == 1) {
            g_unk00a97dbc[player->player] = 0.0f;
          }
          player->timer = 0.0f;
          player->flags9e4 &= ~0x200000;
          if (player->techno->kind == 2) {
            if (player->flags1fc & 0x80) {
              Hint_SetComplete(g_unk00960dfc);
            }
            if (!(techno->type->flags & 0x40) &&
                (player->techno->flags84 & 4)) {
              player->flags9e4 |= 0x200000;
            }
          }
        } else {
          GameAudio_PlaySfx(0x45, &techno->pos, 0, 0);
        }
      } else if ((player->pad->pressed & g_unk0095f730) && !techno->built &&
                 techno->near_player &&
                 (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)player) &
                  0x200)) {
        u8 *item = Unk_005f40d0((u8 *)player, 0x200, 0, 1, 1);
        if (item != NULL) {
          player->context = (i8)g_unk00960550;
          player->step = 7;
          player->techno = (TechnoHoldTarget *)item;
          player->build = techno;
          player->action = g_unk00961acc;
          player->start_pos = techno->stand_pos;
          player->angle = techno->angle;
          f32 duration =
              AnimDuration(player->character, player->action, 0.0f, 0.0f, 1);
          player->timer = duration;
          if (duration <= 0.0f) {
            player->timer = 0.5f;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005a8c80
void Unk_005a8c80(void) {}
