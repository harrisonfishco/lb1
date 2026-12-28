// batman/unk_00506e80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gizmoblowup_unk.h"
#include "../gameapi/gizobstacle_unk.h"
#include "../gameapi/splinepos_unk.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "levels_unk.h"
#include "worldinfo_unk.h"
#include <string.h>
// GLOBAL: LEGOBATMAN 0x009ceaf0
Unk507d70Turret g_unk507d70_turrets[3] = {0};
struct Unk507d70Anim;
// GLOBAL: LEGOBATMAN 0x009ceb68
Unk507d70Anim *g_unk507d70_anims[3] = {0};
// GLOBAL: LEGOBATMAN 0x009ceb88
extern Searchlight g_unk009ceb88;
// GLOBAL: LEGOBATMAN 0x009cebb0
extern Searchlight g_unk009cebb0;
// GLOBAL: LEGOBATMAN 0x009cebd8
extern Searchlight g_unk009cebd8;

// FUNCTION: LEGOBATMAN 0x00506e80
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00506ea0
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00506ee0
static i16 NuASin(f32 sin);

// FUNCTION: LEGOBATMAN 0x00507070
static i16 NuACos(f32 cos);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005070a0
static void NuVecZeroInline(f32 *v);
// FUNCTION: LEGOBATMAN 0x005070b0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005070d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00506e80(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[5] = NuFsign(a);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_00506e80(f32 *v, f32 a, i32 i) {
  NuVecZeroInline(v + 80);
}

// Keeps NuACos alive and static until its caller is known.
i32 Unk_InlineUser_00507070(f32 a, f32 b) { return NuACos(a) + NuACos(b); }

void FreeTorpedoPacket(struct TORPEDOPACKET **packet);

struct nuvec_s;
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
                     u32 flags, float duration);
extern f32 AreaPickupScale;
void FUN_005d4220(struct FancyView_005d4480 *v, nuvec_s *pos, f32 scale);

struct Obj00507460A {
  char pad0[0x130];
  char *p130;
};
struct Obj00507460B {
  char pad0[0x20];
  char *p20;
};

struct Unk507100Cfg {
  char pad0[0x13c];
  u32 f13c;
};
struct Unk507100Inner {
  char pad0[0x24];
  Unk507100Cfg *c;
};
struct Unk507100Obj {
  char pad0[0x54];
  Unk507100Inner *a;
  char pad1[0x1fc - 0x58];
  u8 f1fc;
  char pad2[0x251 - 0x1fd];
  u8 f251;
  char pad3[0x257 - 0x252];
  u8 f257;
  char pad4[0x1648 - 0x258];
};
extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
extern GameObject_s *Obj;
extern "C" i32 Player_HasInvincibility(void *object);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage,
              i32 flags, i32 probe, i32 ignored);

// FUNCTION: LEGOBATMAN 0x00507100
void FUN_00507100(void) {
  Unk507100Obj *o = (Unk507100Obj *)Obj;
  for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if (o && (o->f1fc & 1) && o->f257 == 0 && o->f251 == 10 &&
        !(o->a->c->f13c & 0x4000000) && Player_HasInvincibility(o) == 0) {
      ObjHitObj(0, (GameObject_s *)o, 4, 1, 0, 1);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009ca180
struct GIZMO_s;
extern GIZMO_s *g_unk009ca180[12];
// GLOBAL: LEGOBATMAN 0x009ca23c
extern GIZMOBLOWUP_s *g_unk009ca23c[9];
// GLOBAL: LEGOBATMAN 0x009455e4
extern i32 g_unk009455e4;
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern GameObject_s *g_unk009c9fd0[8];
extern i32 door_gizmotype_id;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x005071a0
void TheHarbourC_Reset(WORLDINFO_s *world) {
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(world, "PS_Drag_BU_B1");
  g_unk009ca23c[1] = GizmoBlowUp_FindByName(world, "PS_Drag_BU_B2");
  g_unk009ca23c[2] = GizmoBlowUp_FindByName(world, "PS_Torp_BU3");
  g_unk009ca23c[3] = GizmoBlowUp_FindByName(world, "PS_Torp_BU4");
  g_unk009ca23c[4] = GizmoBlowUp_FindByName(world, "PS_Shoot_BU1");
  g_unk009ca23c[5] = GizmoBlowUp_FindByName(world, "PS_Shoot_BU2");
  g_unk009ca180[0] = (GIZMO_s *)GizmoFindByName(
      world->gizmoSys2b0c, door_gizmotype_id, "Harbour_C_to_B1");
  g_unk009455e4 = 6;
  g_unk009c9fd0[0] = GetNamedGameObject(world->aiSys2bf8, "boss");
  if (g_unk009ca23c[0] != 0 && (*((u8 *)g_unk009ca23c[0] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk009ca23c[1] != 0 && (*((u8 *)g_unk009ca23c[1] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk009ca23c[2] != 0 && (*((u8 *)g_unk009ca23c[2] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk009ca23c[3] != 0 && (*((u8 *)g_unk009ca23c[3] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk009ca23c[4] != 0 && (*((u8 *)g_unk009ca23c[4] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
  if (g_unk009ca23c[5] != 0 && (*((u8 *)g_unk009ca23c[5] + 0xa0) & 1)) {
    g_unk009455e4--;
  }
}

// The object a level's message points at.
struct Unk5073f0Sfx {
  char pad0[0x62];
  i16 id62;
};
// GLOBAL: LEGOBATMAN 0x009608a0
extern i32 g_unk009608a0;
extern Unk5073f0Sfx *g_unk009ca804;
extern Unk5073f0Sfx *g_unk009ca808;
extern Unk5073f0Sfx *g_unk009ca830;
extern Unk5073f0Sfx *g_unk009ca834;
i32 InStory();

// FUNCTION: LEGOBATMAN 0x00507330
void FUN_00507330(void) {
  if (g_unk009ca180[0] != 0 && *(u8 **)g_unk009ca180[0] != 0 &&
      g_unk009ca804 != 0 && g_unk009ca808 != 0 && g_unk009c9fd0[0] != 0 &&
      *((u8 *)g_unk009c9fd0[0] + 0x15c7) == 0) {
    if (InStory()) {
      g_unk009608a0 = g_unk009ca804->id62;
    } else {
      g_unk009608a0 = g_unk009ca808->id62;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005073b0
void Unk_005073b0(void) { FUN_00507100(); }

// FUNCTION: LEGOBATMAN 0x005073c0
void EvilDocks_C_Reset(WORLDINFO_s *world) {
  g_unk009ca180[0] = (GIZMO_s *)GizmoFindByName(
      world->gizmoSys2b0c, door_gizmotype_id, "door_c_to_b1");
}

// FUNCTION: LEGOBATMAN 0x005073f0
void EvilDocks_C_AlwaysUpdate(WORLDINFO_s *world) {
  u8 *o;
  if (g_unk009ca180[0] != 0 && (o = *(u8 **)g_unk009ca180[0]) != 0 &&
      o[0xfb] != 0 && g_unk009ca830 != 0 && g_unk009ca834 != 0) {
    if (InStory()) {
      g_unk009608a0 = g_unk009ca830->id62;
    } else {
      g_unk009608a0 = g_unk009ca834->id62;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00507460
static void SearchLight_Reticule(Obj00507460B *self, Obj00507460A *o) {
  f32 s;
  if (o->p130 != 0) {
    s = *(f32 *)(o->p130 + 0xb8);
  } else {
    s = AreaPickupScale;
  }
  char *m = (char *)AddGameMessage("X", (nuvec_s *)(self->p20 + 0x5c), s * 2.5,
                                   0, 0.0f, 0xff, 0, 0xff, 0x10c7, 0.0f);
  if (m != 0) {
    m[0x102] = 4;
    *(void **)(m + 0x110) = (void *)FUN_005d4220;
    m[0xf4] = 0xff;
    m[0xf5] = 0x3f;
    m[0xf6] = 0;
  }
}

struct Obj00507520X {
  char pad0[0xe4];
  char *pe4;
  char pad_e8[0x12d - 0xe8];
  i8 b12d;
  char pad_12e[0x13a - 0x12e];
  u16 flags;
};
struct Obj00507520Z {
  char pad0[0x60];
  f32 f60;
};
struct Obj00507520Y {
  char pad0[4];
  u8 b4;
  char pad5[3];
  f32 f8;
  char pad_c[0x40 - 0xc];
  f32 f40;
  char pad_44[0x84 - 0x44];
  char *p84;
};
struct Obj00507520 {
  Obj00507520X *x;
  char pad4[0x1c - 4];
  Obj00507520Y *y;
  char *z;
  void *w;
};
struct BoltSlotFind *Bolt_Find(i32 type, struct nuvec_s *pos, void *owner);

// FUNCTION: LEGOBATMAN 0x00507520
static void SearchLight_UpdateTarget(Obj00507520 *self, Obj00507460A *o) {
  if (self->z == 0 || self->z[0x257] != 0)
    return;
  Obj00507520X *x = self->x;
  if ((x->pe4 != 0 && !(x->flags & 0x80)) ||
      (self->w != 0 && *(i16 *)((char *)self->w + 0x100) == 0)) {
    x->flags |= 2;
    self->x->flags &= 0xffef;
    self->y->f8 = 0.0f;
    self->x->flags |= 0x80;
  } else if (self->x->flags & 0x80) {
    self->x->flags |= 0x10;
    self->w = Bolt_Find(self->x->b12d, 0, 0);
  }
  self->x->pe4 = self->z;
  if (self->w != 0)
    self->y->p84 = self->x->pe4;
  if (self->z != 0 && self->y->p84 != 0) {
    self->y->f40 = *(f32 *)(self->z + 0x60);
    self->y->b4 = 4;
  }
  SearchLight_Reticule((Obj00507460B *)self, o);
}

struct TORPEDOPACKET;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
struct GIZTURRETSYS_s;
struct GIZTURRET_s;
struct TORPEDOPACKET_s;
struct AIAREA_s;
struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;

GIZTURRET_s *GizTurret_FindByName(GIZTURRETSYS_s *system, char *name);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
TORPEDOPACKET *GetTorpedoPacket(void);
struct GIZOBSTACLE_s *GizObstacle_FindByName(struct GIZOBSTACLESYS_s *sys,
                                             char *name);

// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;

// FUNCTION: LEGOBATMAN 0x00507640
void EvilHarbourA_Reset(WORLDINFO_s *world) {
  g_unk009cebd8.turret = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret2");
  g_unk009cebd8.obstacle =
      GizObstacle_FindByName(WORLD->giz_obstacle_sys, "PENG_SILO_1");
  g_unk009cebd8.message = CheckGizAIMessage(gizaimessagesys, "Onspotlight", 0);
  g_unk009cebd8.area = AISysFindArea(world->aiSys2bf8, "Spot1");
  NuSpecialFind(world->scn140, &g_unk009cebd8.detect, "detect1", 1);
  if (g_unk009cebd8.packet == 0) {
    g_unk009cebd8.packet = (Obj00507520Y *)GetTorpedoPacket();
  }
}

struct GIZTURRET_s {
  char pad0[0xe4];
  u32 fe4; // 0xe4, cleared when the turret is shut down
  char pade8[0x13a - 0xe8];
  union {
    u16 flags; // 0x13a
    struct {
      u16 f13a_0 : 1;
      u16 shooting : 1;
      u16 f13a_2 : 3;
      u16 f13a_5 : 1;
    };
  };
};
i32 NuSpecialExistsFn(nuhspecial_s *special);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
// FUNCTION: LEGOBATMAN 0x00507700
void EvilHarbourA_Update(WORLDINFO_s *world) {
  if (g_unk009cebd8.area != 0 && NuSpecialExistsFn(&g_unk009cebd8.detect)) {
    nuvec_s *pos = NuSpecialGetDrawPos(&g_unk009cebd8.detect);
    *(f32 *)((u8 *)g_unk009cebd8.area + 0x10) = pos->x;
    *(f32 *)((u8 *)g_unk009cebd8.area + 0x18) = pos->z;
  }
  FUN_00507100();
  if (*(f32 *)((u8 *)g_unk009cebd8.message + 0x28) == 1.0f) {
    g_unk009cebd8.target = *(u8 **)((u8 *)world->aiSys2bf8 + 0x1698);
  } else if (*(f32 *)((u8 *)g_unk009cebd8.message + 0x28) == 2.0f) {
    g_unk009cebd8.target = *(u8 **)((u8 *)world->aiSys2bf8 + 0x169c);
  }
  if (*(f32 *)((u8 *)g_unk009cebd8.message + 0x28) != 0.0f &&
      !g_unk009cebd8.turret->f13a_5) {
    SearchLight_UpdateTarget((Obj00507520 *)&g_unk009cebd8,
                             (Obj00507460A *)world);
  } else if (g_unk009cebd8.target != 0 && g_unk009cebd8.target[0x257] == 0 &&
             !(g_unk009cebd8.packet->f8 > 5.5f) &&
             (g_unk009cebd8.rider == 0 ||
              *(i16 *)(g_unk009cebd8.rider + 0x100) == 0)) {
    g_unk009cebd8.packet->f8 += FRAMETIME;
    SearchLight_Reticule((Obj00507460B *)&g_unk009cebd8, (Obj00507460A *)world);
  } else {
    g_unk009cebd8.turret->shooting = 0;
    g_unk009cebd8.rider = 0;
    g_unk009cebd8.target = 0;
    g_unk009cebd8.turret->fe4 = 0;
    g_unk009cebd8.packet->p84 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005078a0
void EvilHarbourA_End(WORLDINFO_s *world) {
  FreeTorpedoPacket((TORPEDOPACKET **)&g_unk009cebd8.packet);
}

// FUNCTION: LEGOBATMAN 0x005078b0
void EvilHarbourB_Reset(WORLDINFO_s *world) {
  g_unk009ceb88.turret = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "BEAM_TURR1");
  g_unk009ceb88.obstacle =
      GizObstacle_FindByName(WORLD->giz_obstacle_sys, "PUSHSWITCH_3");
  g_unk009ceb88.message = CheckGizAIMessage(gizaimessagesys, "Onspotlight1", 0);
  g_unk009ceb88.area = AISysFindArea(world->aiSys2bf8, "Spot1");
  NuSpecialFind(world->scn140, &g_unk009ceb88.detect, "detect1", 1);
  if (g_unk009ceb88.packet == 0) {
    g_unk009ceb88.packet = (Obj00507520Y *)GetTorpedoPacket();
  }
  g_unk009cebb0.turret = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "BEAM_TERR2");
  g_unk009cebb0.obstacle =
      GizObstacle_FindByName(WORLD->giz_obstacle_sys, "PUSHSWITCH_4");
  g_unk009cebb0.message = CheckGizAIMessage(gizaimessagesys, "Onspotlight2", 0);
  g_unk009cebb0.area = AISysFindArea(world->aiSys2bf8, "Spot2");
  NuSpecialFind(world->scn140, &g_unk009cebb0.detect, "detect2", 1);
  if (g_unk009cebb0.packet == 0) {
    g_unk009cebb0.packet = (Obj00507520Y *)GetTorpedoPacket();
  }
}

// FUNCTION: LEGOBATMAN 0x00507a20
void EvilHarbourB_Update(WORLDINFO_s *world) {
  if (g_unk009ceb88.area != 0 && NuSpecialExistsFn(&g_unk009ceb88.detect)) {
    nuvec_s *pos = NuSpecialGetDrawPos(&g_unk009ceb88.detect);
    *(f32 *)((u8 *)g_unk009ceb88.area + 0x10) = pos->x;
    *(f32 *)((u8 *)g_unk009ceb88.area + 0x18) = pos->z;
  }
  if (g_unk009cebb0.area != 0 && NuSpecialExistsFn(&g_unk009cebb0.detect)) {
    nuvec_s *pos = NuSpecialGetDrawPos(&g_unk009cebb0.detect);
    *(f32 *)((u8 *)g_unk009cebb0.area + 0x10) = pos->x;
    *(f32 *)((u8 *)g_unk009cebb0.area + 0x18) = pos->z;
  }
  FUN_00507100();
  if (*(f32 *)((u8 *)g_unk009ceb88.message + 0x28) == 1.0f) {
    g_unk009ceb88.target = *(u8 **)((u8 *)world->aiSys2bf8 + 0x1698);
  } else if (*(f32 *)((u8 *)g_unk009ceb88.message + 0x28) == 2.0f) {
    g_unk009ceb88.target = *(u8 **)((u8 *)world->aiSys2bf8 + 0x169c);
  }
  if (*(f32 *)((u8 *)g_unk009cebb0.message + 0x28) == 1.0f) {
    g_unk009cebb0.target = *(u8 **)((u8 *)world->aiSys2bf8 + 0x1698);
  } else if (*(f32 *)((u8 *)g_unk009cebb0.message + 0x28) == 2.0f) {
    g_unk009cebb0.target = *(u8 **)((u8 *)world->aiSys2bf8 + 0x169c);
  }

  if (*(f32 *)((u8 *)g_unk009ceb88.message + 0x28) != 0.0f &&
      !(g_unk009ceb88.turret->flags & 0x20)) {
    SearchLight_UpdateTarget((Obj00507520 *)&g_unk009ceb88,
                             (Obj00507460A *)world);
    *(u32 *)((u8 *)g_unk009ceb88.obstacle + 0xc8) &= ~1;
  } else if (g_unk009ceb88.target != 0 && g_unk009ceb88.target[0x257] == 0 &&
             (g_unk009ceb88.packet == 0 ||
              !(g_unk009ceb88.packet->f8 > 5.5f)) &&
             (g_unk009ceb88.rider == 0 ||
              *(i16 *)(g_unk009ceb88.rider + 0x100) != 0)) {
    g_unk009ceb88.packet->f8 += FRAMETIME;
    SearchLight_Reticule((Obj00507460B *)&g_unk009ceb88, (Obj00507460A *)world);
  } else {
    g_unk009ceb88.packet->p84 = 0;
    g_unk009ceb88.turret->flags &= ~2;
    *(u32 *)((u8 *)g_unk009ceb88.obstacle + 0xc8) |= 1;
    g_unk009ceb88.target = 0;
    g_unk009ceb88.rider = 0;
  }

  if (*(f32 *)((u8 *)g_unk009cebb0.message + 0x28) != 0.0f &&
      !(g_unk009cebb0.turret->flags & 0x20)) {
    SearchLight_UpdateTarget((Obj00507520 *)&g_unk009cebb0,
                             (Obj00507460A *)world);
    *(u32 *)((u8 *)g_unk009cebb0.obstacle + 0xc8) &= ~1;
  } else if (g_unk009cebb0.target != 0 && g_unk009cebb0.target[0x257] == 0 &&
             !(g_unk009cebb0.packet->f8 > 5.5f) &&
             (g_unk009cebb0.rider == 0 ||
              *(i16 *)(g_unk009cebb0.rider + 0x100) != 0)) {
    g_unk009cebb0.packet->f8 += FRAMETIME;
    SearchLight_Reticule((Obj00507460B *)&g_unk009cebb0, (Obj00507460A *)world);
  } else {
    g_unk009cebb0.packet->p84 = 0;
    g_unk009cebb0.turret->flags &= ~2;
    *(u32 *)((u8 *)g_unk009cebb0.obstacle + 0xc8) |= 1;
    g_unk009cebb0.target = 0;
    g_unk009cebb0.rider = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00507d50
void EvilHarbourB_End(void *) {
  FreeTorpedoPacket((TORPEDOPACKET **)&g_unk009ceb88.packet);
  FreeTorpedoPacket((TORPEDOPACKET **)&g_unk009cebb0.packet);
}

struct Unk507d70Anim {
  char pad0[0x50];
  u32 f50;
};

i32 NuSpecialExistsFn(nuhspecial_s *special);
struct nuinstanim_s;
struct nuhspecial_s;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s LevHSpecial[88];

// GLOBAL: LEGOBATMAN 0x009ceb7c
i32 g_unk507d70_boss_state = 0;
// GLOBAL: LEGOBATMAN 0x009ceb80
AIAREA_s *g_unk507d70_boss_area = 0;
// GLOBAL: LEGOBATMAN 0x009ceb84
GIZAIMESSAGE_s *g_unk507d70_attack_message = 0;
// GLOBAL: LEGOBATMAN 0x009ceb88
Searchlight g_unk009ceb88 = {0};
// GLOBAL: LEGOBATMAN 0x009cebb0
Searchlight g_unk009cebb0 = {0};
// GLOBAL: LEGOBATMAN 0x009cebd8
Searchlight g_unk009cebd8 = {0};

// FUNCTION: LEGOBATMAN 0x00507d70
void EvilHarbourC_Reset(WORLDINFO_s *world) {
  g_unk507d70_turrets[0].turret = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret1");
  g_unk507d70_turrets[0].spotlight =
      CheckGizAIMessage(gizaimessagesys, "Onspotlight1", 0);
  g_unk507d70_turrets[0].area = AISysFindArea(world->aiSys2bf8, "Spot1");
  NuSpecialFind(world->scn140, &g_unk507d70_turrets[0].detect, "detect1", 1);
  if (g_unk507d70_turrets[0].packet == 0) {
    g_unk507d70_turrets[0].packet = (TORPEDOPACKET_s *)GetTorpedoPacket();
  }
  g_unk507d70_turrets[1].turret = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret4");
  g_unk507d70_turrets[1].spotlight =
      CheckGizAIMessage(gizaimessagesys, "Onspotlight2", 0);
  g_unk507d70_turrets[1].area = AISysFindArea(world->aiSys2bf8, "Spot2");
  NuSpecialFind(world->scn140, &g_unk507d70_turrets[1].detect, "detect2", 1);
  if (g_unk507d70_turrets[1].packet == 0) {
    g_unk507d70_turrets[1].packet = (TORPEDOPACKET_s *)GetTorpedoPacket();
  }
  g_unk507d70_turrets[2].turret = GizTurret_FindByName(
      *(GIZTURRETSYS_s **)((u8 *)world + 0x47cc), "turret3");
  g_unk507d70_turrets[2].spotlight =
      CheckGizAIMessage(gizaimessagesys, "Onspotlight3", 0);
  g_unk507d70_turrets[2].area = AISysFindArea(world->aiSys2bf8, "Spot3");
  NuSpecialFind(world->scn140, &g_unk507d70_turrets[2].detect, "detect3", 1);
  if (g_unk507d70_turrets[2].packet == 0) {
    g_unk507d70_turrets[2].packet = (TORPEDOPACKET_s *)GetTorpedoPacket();
  }
  g_unk009c9fd0[0] = GetNamedGameObject(world->aiSys2bf8, "boss");
  NuSpecialFind(world->scn140, &LevHSpecial[0], "beam1", 0);
  NuSpecialFind(world->scn140, &LevHSpecial[1], "beam2", 0);
  NuSpecialFind(world->scn140, &LevHSpecial[2], "beam3", 0);
  NuSpecialFind(world->scn140, &LevHSpecial[3], "searchlight1", 0);
  NuSpecialFind(world->scn140, &LevHSpecial[4], "searchlight2", 0);
  NuSpecialFind(world->scn140, &LevHSpecial[5], "searchlight3", 0);
  if (NuSpecialExistsFn(&LevHSpecial[3])) {
    g_unk507d70_anims[0] =
        (Unk507d70Anim *)NuSpecialGetInstAnim(&LevHSpecial[3]);
  }
  if (NuSpecialExistsFn(&LevHSpecial[4])) {
    g_unk507d70_anims[1] =
        (Unk507d70Anim *)NuSpecialGetInstAnim(&LevHSpecial[4]);
  }
  if (NuSpecialExistsFn(&LevHSpecial[5])) {
    g_unk507d70_anims[2] =
        (Unk507d70Anim *)NuSpecialGetInstAnim(&LevHSpecial[5]);
  }
  if (g_unk009c9fd0[0] != 0) {
    g_unk507d70_boss_state = *(i8 *)((u8 *)g_unk009c9fd0[0] + 0x15c7);
  } else {
    g_unk507d70_boss_state = 1;
  }
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(world, "panel_blowup4");
  g_unk009ca23c[1] = GizmoBlowUp_FindByName(world, "panel_blowup5");
  g_unk009ca23c[2] = GizmoBlowUp_FindByName(world, "panel_blowup6");
  g_unk009ca23c[3] = GizmoBlowUp_FindByName(world, "boss_blowup1");
  Unk507d70Anim **anim = g_unk507d70_anims;
  Unk507d70Turret *turret = g_unk507d70_turrets;
  for (nuhspecial_s *beam = LevHSpecial; (i32)beam < (i32)(LevHSpecial + 3);
       beam++, turret++, anim++) {
    if (turret->turret != 0 && NuSpecialExistsFn(&turret->detect) &&
        NuSpecialExistsFn(beam) && *anim != 0) {
      NuSpecialSetVisibility(&turret->detect, 0);
      NuSpecialSetVisibility(beam, 0);
      turret->turret->flags &= 0xfffd;
      turret->turret->fe4 = 0;
      (*anim)->f50 &= 0xfffffffe;
    }
  }
  g_unk507d70_boss_area = AISysFindArea(world->aiSys2bf8, "BossArea");
  g_unk507d70_attack_message =
      CheckGizAIMessage(gizaimessagesys, "AttackBoss", 0);
}

i32 Cheat_IsOn(CHEAT_s *cheat);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);

struct Unk5081e0Player {
  char pad0[0x114c];
  char *f114c; // 0x114c
  char pad1150[0x15b0 - 0x1150];
  u16 f15b0; // 0x15b0
};
struct Unk5081e0Message {
  char pad0[0x28];
  f32 state; // 0x28
};
struct Unk5081e0Blowup {
  char pad0[0xa0];
  u32 flags; // 0xa0
};
struct Unk5081e0Area {
  char pad0[0x10];
  f32 x; // 0x10
  f32 unknown_14;
  f32 z; // 0x18
};
struct Unk5081e0Ai {
  char pad0[0x1698];
  i32 f1698;
  i32 f169c;
};
struct Unk5081e0World {
  char pad0[0x130];
  char *f130; // 0x130, +0xb8 is a scale
  char pad134[0x2bf8 - 0x134];
  Unk5081e0Ai *ai; // 0x2bf8
};
struct Unk5081e0Entry {      // 0x28 bytes at 0x9ceaf0
  GIZTURRET_s *turret;       // 0x00
  u32 unknown_04;            // 0x04
  Unk5081e0Message *message; // 0x08
  nuhspecial_s detect;       // 0x0c
  Unk5081e0Area *area;       // 0x18
  Obj00507520Y *packet;      // 0x1c
  char *target;              // 0x20
  void *spotlight_light;     // 0x24
};
struct Unk5081e0Anim {
  char pad0[0x50];
  u32 flags;
};

// beams, then searchlights
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00936474
extern u16 id_ROBINJETSKI;
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];

// FUNCTION: LEGOBATMAN 0x005081e0
void EvilHarbourC_Update(Unk5081e0World *world) {
  FUN_00507100();
  void *message = 0;
  if (g_unk009c9fd0[0] != 0) {
    g_unk507d70_boss_state = *(i8 *)((u8 *)g_unk009c9fd0[0] + 0x15c7);
  } else {
    g_unk507d70_boss_state = 1;
  }
  i32 n = 0;
  Unk5081e0Entry *entry = ((Unk5081e0Entry *)g_unk507d70_turrets);
  nuvec_s *positions[3]; // a leftover: filled, never read
  for (i32 index = 0; index < 3; index++, entry++) {
    if (g_unk507d70_boss_state <= 1) {
      Unk5081e0Player *p = (Unk5081e0Player *)Player[n];
      if (p != 0 && p->f114c != 0 && *p->f114c != 0 &&
          p->f15b0 != id_ROBINJETSKI &&
          !Cheat_IsOn(&g_unk00936f10[CHEAT_INFINITETORPEDOS])) {
        *((Unk5081e0Player *)Player[n])->f114c = 0;
      }
      if (!(((Unk5081e0Anim **)g_unk507d70_anims)[index]->flags & 1)) {
        ((Unk5081e0Anim **)g_unk507d70_anims)[index]->flags |= 1;
      }
      nuhspecial_s *beam = &LevHSpecial[index];
      nuhspecial_s *searchlight = &LevHSpecial[index + 3];
      if (!NuSpecialGetVisibilityFn(beam)) {
        NuSpecialSetVisibility(beam, 1);
      }
      if (!NuSpecialGetVisibilityFn(searchlight)) {
        NuSpecialSetVisibility(searchlight, 1);
      }
      if (!NuSpecialGetVisibilityFn(&entry->detect)) {
        NuSpecialSetVisibility(&entry->detect, 1);
      }
      Unk5081e0Blowup *blowup = (Unk5081e0Blowup *)g_unk009ca23c[3];
      if (blowup != 0 && (blowup->flags & 0x800000)) {
        f32 scale;
        if (world->f130 != 0) {
          scale = *(f32 *)(world->f130 + 0xb8);
        } else {
          scale = AreaPickupScale;
        }
        message =
            AddGameMessage("X", (nuvec_s *)((u8 *)blowup + 0x40), scale * 2.5,
                           0, 0.0f, 0xff, 0, 0xff, 0x10c7, 0.0f);
      }
      if (message != 0) {
        ((char *)message)[0x102] = 4;
        *(void **)((char *)message + 0x110) = (void *)FUN_005d4220;
        ((char *)message)[0xf4] = 0xff;
        ((char *)message)[0xf5] = 0x3f;
        ((char *)message)[0xf6] = 0;
      }
      if (entry->area != 0 && NuSpecialExistsFn(&entry->detect)) {
        nuvec_s *position = NuSpecialGetDrawPos(&entry->detect);
        positions[index] = position;
        entry->area->x = position->x;
        entry->area->z = position->z;
      }
      Unk5081e0Message *spotlight = entry->message;
      if (spotlight->state == 1.0f) {
        entry->target = (char *)world->ai->f1698;
      } else if (spotlight->state == 2.0f) {
        entry->target = (char *)world->ai->f169c;
      }
      if (spotlight->state != 0.0f) {
        if (entry->turret != 0 && !(entry->turret->flags & 0x20)) {
          SearchLight_UpdateTarget((Obj00507520 *)entry, (Obj00507460A *)world);
          goto after;
        }
      }
      if (entry->target != 0 && entry->target[0x257] == 0 &&
          (entry->packet == 0 || !(entry->packet->f8 > 5.5f)) &&
          (entry->spotlight_light == 0 ||
           *(i16 *)((char *)entry->spotlight_light + 0x100) != 0)) {
        Obj00507520Y *packet = entry->packet;
        packet->f8 += FRAMETIME;
        Unk5081e0Message *attack =
            (Unk5081e0Message *)g_unk507d70_attack_message;
        if ((attack->state == 1.0f && (i32)entry->target == world->ai->f1698) ||
            (attack->state == 2.0f && (i32)entry->target == world->ai->f169c)) {
          *(void **)((char *)entry->packet + 0x84) = g_unk009ca23c[3];
          entry->packet->b4 = 1;
        } else {
          SearchLight_Reticule((Obj00507460B *)entry, (Obj00507460A *)world);
        }
      } else {
        *(void **)((char *)entry->packet + 0x84) = 0;
        entry->turret->flags &= 0xfffd;
        *(void **)((char *)entry->packet + 0x84) = 0;
        entry->target = 0;
        entry->spotlight_light = 0;
      }
    after:
      Unk5081e0Blowup *boss_blowup = (Unk5081e0Blowup *)g_unk009ca23c[3];
      if (boss_blowup != 0 && (boss_blowup->flags & 0x800)) {
        if (g_unk009c9fd0[0] != 0) {
          ObjHitObj(0, (GameObject_s *)g_unk009c9fd0[0], 1, 1, 1, 1);
          ((Unk5081e0Blowup *)g_unk009ca23c[3])->flags &= 0xfffff7ff;
          entry->turret->fe4 = 0;
          entry->turret->flags &= 0xfffd;
          *(void **)((char *)entry->packet + 0x84) = 0;
        }
      }
      n++;
    } else {
      Unk5081e0Blowup *blowup = ((Unk5081e0Blowup **)g_unk009ca23c)[index];
      if (blowup != 0 && (blowup->flags & 0x800) && g_unk009c9fd0[0] != 0) {
        ObjHitObj(0, (GameObject_s *)g_unk009c9fd0[0], 1, 1, 1, 1);
        ((Unk5081e0Blowup **)g_unk009ca23c)[index]->flags &= 0xfffff7ff;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005086f0
void EvilHarbourC_End(void *) {
  FreeTorpedoPacket((TORPEDOPACKET **)&g_unk507d70_turrets[0].packet);
  FreeTorpedoPacket((TORPEDOPACKET **)&g_unk507d70_turrets[1].packet);
  FreeTorpedoPacket((TORPEDOPACKET **)&g_unk507d70_turrets[2].packet);
}

// FUNCTION: LEGOBATMAN 0x00508720
void *GetTurretTorpedoPacket() {
  if (g_unk009cebd8.turret != 0 && (g_unk009cebd8.turret->flags & 2) &&
      g_unk009cebd8.packet != 0) {
    return g_unk009cebd8.packet;
  }
  if (g_unk009ceb88.turret != 0 && (g_unk009ceb88.turret->flags & 2) &&
      g_unk009ceb88.packet != 0) {
    return g_unk009ceb88.packet;
  }
  if (g_unk009cebb0.turret != 0 && (g_unk009cebb0.turret->flags & 2) &&
      g_unk009cebb0.packet != 0) {
    return g_unk009cebb0.packet;
  }
  if (g_unk507d70_turrets[0].turret != 0 &&
      (g_unk507d70_turrets[0].turret->flags & 2) &&
      g_unk507d70_turrets[0].packet != 0) {
    return g_unk507d70_turrets[0].packet;
  }
  if (g_unk507d70_turrets[1].turret != 0 &&
      (g_unk507d70_turrets[1].turret->flags & 2) &&
      g_unk507d70_turrets[1].packet != 0) {
    return g_unk507d70_turrets[1].packet;
  }
  if (g_unk507d70_turrets[2].turret != 0 &&
      (g_unk507d70_turrets[2].turret->flags & 2) &&
      g_unk507d70_turrets[2].packet != 0) {
    return g_unk507d70_turrets[2].packet;
  }
  return 0;
}

struct Unk508840Table {
  char pad0[0x244];
  char *base244;
};
struct Unk508840Entry {
  char pad0[0x38];
  Unk508840Table *f38;
};
struct Unk508840Cfg {
  char pad0[0xc8];
  u32 fc8;
};
struct Unk508840Player {
  char pad0[0x1fc];
  u32 f1fc;
  char pad200[0x278 - 0x200];
  u64 f278;
};
// GLOBAL: LEGOBATMAN 0x009ca128
extern GIZOBSTACLE_s *g_fa0[8];
struct Unk0050d450Area;
extern Unk0050d450Area *g_unk009ca160[3];

// FUNCTION: LEGOBATMAN 0x005087f0
void NastySewersA_Reset(WORLDINFO_s *world) {
  (*(Unk508840Cfg **)&g_fa0[0]) =
      (Unk508840Cfg *)GizObstacle_FindByName(world->giz_obstacle_sys, "WD1");
  (*(Unk508840Entry **)g_unk009ca160) =
      (Unk508840Entry *)AISysFindArea(world->aiSys2bf8, "Jammin");
}

// FUNCTION: LEGOBATMAN 0x00508840
i32 NastySewersA_DiscoOn() {
  if ((*(Unk508840Cfg **)&g_fa0[0]) != 0 &&
      (*(Unk508840Entry **)g_unk009ca160) != 0 &&
      ((*(Unk508840Cfg **)&g_fa0[0])->fc8 & 1)) {
    Unk508840Entry *e = (*(Unk508840Entry **)g_unk009ca160);
    for (Unk508840Player **pp = (Unk508840Player **)Player;
         (i32)pp < (i32)(((Unk508840Player **)Player) + 8); pp++) {
      Unk508840Player *p = *pp;
      if (p != 0 && (p->f1fc & 0x1000)) {
        if ((1ULL << (((char *)e - e->f38->base244) >> 6)) & p->f278) {
          return 1;
        }
      }
    }
  }
  return 0;
}

struct GameObject_s;
struct TRENCHRUN_s { // size 0x20
  GameObject_s *objects[3];
  GameObject_s *copter;   // 0x0c
  GIZMOBLOWUP_s *safe;    // 0x10
  nuhspecial_s heli_bomb; // 0x14
};
// GLOBAL: LEGOBATMAN 0x009ceacc
TRENCHRUN_s trenchrun = {0};

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value;
};

extern GIZAIMESSAGESYS_s *gizaimessagesys;
void NuMtxSetIdentity(numtx_s *m);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

struct EvilArcticCState {
  void *f00;                  // 0x00
  f32 f04;                    // 0x04
  f32 f08;                    // 0x08
  SPLINEPOS_s f0c;            // 0x0c
  nuhspecial_s f2c;           // 0x2c
  nuhspecial_s f38;           // 0x38
  f32 f44;                    // 0x44
  f32 f48;                    // 0x48
  struct View50b7f0Cam *f4c;  // 0x4c
  f32 f50;                    // 0x50
  nuhspecial_s f54;           // 0x54
  void **f60;                 // 0x60
  u8 *f64;                    // 0x64
  struct Unk0050b6a0Obj *f68; // 0x68
  struct Unk0050b6a0Obj *f6c; // 0x6c
  char *f70;                  // 0x70
  char *f74;                  // 0x74
};
// GLOBAL: LEGOBATMAN 0x009cec00
EvilArcticCState g_unk009cec00 = {0};
// GLOBAL: LEGOBATMAN 0x00ad210c
extern GIZAIMESSAGESYS_s *gizaimessagesys;
// GLOBAL: LEGOBATMAN 0x009ca180
extern GIZMO_s *g_unk009ca180[12];
struct nuvec_s;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type,
                      i32 damage, GameObject_s *object, i32 hit_context);
struct AILOCATORSET_s;
struct Unk509160State {       // size 0x70
  nuvec_s pos;                // 0x00
  f32 descent;                // 0x0c
  i32 drop;                   // 0x10
  GameObject_s *chopper;      // 0x14
  nuhspecial_s flare;         // 0x18
  nuhspecial_s bomb;          // 0x24
  AILOCATORSET_s *chop_locs;  // 0x30
  AILOCATORSET_s *flare_locs; // 0x34
  GIZAIMESSAGE_s *goto_msg;   // 0x38
  GIZAIMESSAGE_s *flare_msg;  // 0x3c
  GIZAIMESSAGE_s *bomb_msg;   // 0x40
  nuvec_s target;             // 0x44
  f32 f50;                    // 0x50
  f32 f54;                    // 0x54
  f32 f58;                    // 0x58
  u16 h60;                    // 0x5c
  u16 h62;                    // 0x5e
  GIZMOBLOWUP_s *blowups[3];  // 0x60
  NuDynamicLight *light;      // 0x6c
};
// GLOBAL: LEGOBATMAN 0x009cec88
extern Unk509160State g_unk009cec88;

struct AILOCATORSET_s;

struct AILOCATORSET_s {
  char name[0x10];
  i8 locator_count;
  u8 pad11[3];
  u8 *locator_entries;
};

struct ZooDState {
  nuvec_s f00;         // 0x00
  GameObject_s *f0c;   // 0x0c
  AILOCATORSET_s *f10; // 0x10
  GIZMOBLOWUP_s *f14;  // 0x14
  nuhspecial_s f18;    // 0x18
  nuhspecial_s f24;    // 0x24
  GIZAIMESSAGE_s *f30; // 0x30
  GIZAIMESSAGE_s *f34; // 0x34
  f32 f38;             // 0x38
  u16 f3c;             // 0x3c
  u8 candidates[10];   // 0x3e
  u8 used[4];          // 0x48
};
// GLOBAL: LEGOBATMAN 0x009cea80
extern ZooDState g_unk009cea80;

struct AILOCATORSET_s;
// GLOBAL: LEGOBATMAN 0x009cea80
extern ZooDState g_unk009cea80;
// GLOBAL: LEGOBATMAN 0x009cea80
extern ZooDState g_unk009cea80;

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern GameObject_s *g_unk009c9fd0[8];
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecScale(nuvec_s *out, nuvec_s *v, float s);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
extern GameObject_s *Player[8];
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);

struct GameObject_s;

struct Unk509160Light {
  i32 mode;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x29];
  f32 f30;
  f32 f34;
  char pad38[0x10];
  NUVEC pos;
};
struct Unk5103a0Obj;
struct Cam00705500 *NuDynamicLightAlloc(void);

struct Fun509410Part {
  char pad0[0x30];
  f32 x, y, z;
  char pad1[0x44];
  f32 f80, f84, f88;
  char pad2[0x74];
  f32 f100, f104;
  char pad3[0x40];
  u32 flags148;
  char pad4[0xca];
  u8 b216;
};
struct __declspec(align(16)) V4_509410 {
  f32 x, y, z, w;
  V4_509410(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {}
};

struct Fun509410Entry {
  char pad0[0x44];
  u8 flags;
  char pad1[0xb];
};
struct Fun509410World {
  char pad0[0x47a0];
  Fun509410Entry *entries;
  u32 count;
};
i32 FUN_005e54c0(struct Unk005e54c0A *a, struct Unk005e54c0B *b, f32 *out,
                 i32 force);
void KillPart(PART_s *part, i32 reason);
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x009456d4
extern f32 g_unk009456d4;

struct GameObject_s;
struct AIAREA_s;
void FUN_005f8b20(int *p);
void SurfaceMaskOn(u32 *surface_mask);
extern u32 g_unk009623b4;
extern Unk0050d450Area *g_unk009ca160[3];
extern AILOCATOR_s *g_unk009ca2dc[];
// GLOBAL: LEGOBATMAN 0x00aca1f4
extern u32 g_unk00aca1f4;

struct Unk00509fe0PathInfo {
  i32 d[7];
};

struct AILOCATOR_s {
  char name[0x10];          // 0x00
  nuvec_s pos;              // 0x10
  u16 angle;                // 0x1c
  u8 pad1e[2];              // 0x1e
  Unk00509fe0PathInfo path; // 0x20
  u8 pad3c[0x44 - 0x3c];
};

struct Unk00509fe0AiSys {
  u8 pad0[0x244];
  struct AIAREA_s *areas; // 0x244
};

struct AIAREA_s {
  u8 pad0[0x38];
  Unk00509fe0AiSys *sys; // 0x38
  u8 pad3c[0x40 - 0x3c];
};

i32 KillGameObject(GameObject_s *obj, i32 reason, i32 unused);
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
void InitSurfaceInfo(GameObject_s *game_object);
extern nuvec_s v000;

struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00acb71c;
// GLOBAL: LEGOBATMAN 0x009f7808
extern char g_credits_flags[0x80];

struct Unk50b530Part {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *);
  u32 pad48[2];
  u32 pad50;
  u32 pad54;
  u32 f58;
  u32 f5c;
  u32 pad60[(0x9c - 0x60) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8;
  u32 fbc;
  u32 padc0[2];
  u32 fc8;
  u32 padcc[(0xd4 - 0xcc) / 4];
  u8 flicker;
  u8 padd5;
  u16 padd6;
};
struct Unk50a3e0Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  i32 f228;
  f32 f22c;
};
struct Unk50a3e0Dims {
  u8 pad0[0x219];
  i8 locator;
};
void PartImpact_ThermalDetonator(PART_s *part);
void PartKill_ThermalDetonator(PART_s *obj_, i32 arg);
struct AddPartParams;
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;

extern void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
struct PART_s;
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *obj);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 arg);
void PartCollide_2D(PART_s *part);
void PartCollide_3D(PART_s *part);
void PartImpact_Brick(PART_s *part);
struct Unk00492cb0 {
  void SetPos(const f32 *v);
};
extern i32 PartDraw_Flickerer(PART_s *part);

void PartKill_ThermalDetonator(PART_s *obj, i32 arg);
void PlayerTakeHit(GameObject_s *obj, GameObject_s *att);
void SetFlicker(GameObject_s *object, float duration);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
// GLOBAL: LEGOBATMAN 0x009456d8
extern f32 g_unk009456d8;

extern u32 g_unk0095f730;
extern i32 spinner_gizmotype_id;
extern GIZMO_s *g_unk009ca180[12];
void GameAnimSet_JumpToAnimPos(GAMEANIMSET *set, f32 position);
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET *set);

struct Unk0050a8c0Obj {
  u8 pad00[0x68];
  GAMEANIMSET *anim; // 0x68
  u8 pad6c[4];
  f32 ratio; // 0x70
  u8 pad74[8];
  u16 i7c; // 0x7c
};

struct GravityLevel;
// GLOBAL: LEGOBATMAN 0x009ca80c
extern GravityLevel *g_unk009ca80c;

struct Unk0050a950Char {
  u8 pad00[0x24c];
  i8 c24c; // 0x24c
};
struct Unk0050a950Obj {
  u8 pad00[0x24];
  Unk0050a950Char *p24; // 0x24
};

struct DETONATOR_s;
extern nuvec_s v000;

struct Unk0050b6a0V3 {
  f32 x, y, z;
};
struct Unk0050b6a0Obj {
  i32 mode;
  u8 f4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  f32 v[4];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  Unk0050b6a0V3 c48;
};
// GLOBAL: LEGOBATMAN 0x00945624
extern f32 g_unk00945624;

static inline void Unk0050b6a0Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  __declspec(align(16)) f32 t[4];
  NuVec4Set(t, x, y, z, w);
  NuVec4Copy(v, t);
}

void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
void *GizmoGetPos(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
f32 NuVecXZDist(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);

struct Unk5103a0Obj {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  char pad20[0x10];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};
// GLOBAL: LEGOBATMAN 0x0093653c
extern i16 id_BULLDOZER;
// GLOBAL: LEGOBATMAN 0x009cec78
Unk0050b6a0Obj *g_unk009cec78 = 0;
// GLOBAL: LEGOBATMAN 0x009ceaec
extern Unk0050b6a0Obj *g_unk009ceaec;
extern f32 g_unk0094562c;

struct __declspec(align(16)) View50b7f0Vec {
  f32 x, y, z, w;
};
Cam00705500 *NuDynamicLightAlloc(void);
extern i32 obstacle_gizmotype_id;
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

struct Unk508b40Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  f32 f228;
  f32 f22c;
  f32 f230;
};
extern nuvec_s v000;
void PartStop_Flickerer(PART_s *part);
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel,
                     f32 spd, f32 grav);
AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);

struct Unk00508a10Part {
  u8 pad0[0x228];
  f32 f228;
  f32 f22c;
  f32 f230;
};
struct Unk00508a10Blowup {
  u8 pad0[0x54];
  nuvec_s pos; // 0x54
};

// GLOBAL: LEGOBATMAN 0x00967aec
extern i32 gizspecial_gizmotype_id;

i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a3, i32 a4);
// GLOBAL: LEGOBATMAN 0x009455fc
extern nuvec_s g_unk009455fc;
extern f32 g_unk009455ec;
extern i32 MiniCutCam;
extern i32 NuAtan2D(f32 dx, f32 dy);
extern void NuMtxPreRotateX(numtx_s *m, i32 a);
extern void NuMtxPreRotateZ(numtx_s *m, i32 a);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
void MoveSplinePosition(SPLINEPOS_s *position, f32 distance);
struct View50b7f0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0xac - 0x8c];
  f32 fac;
  char pad_b0[0x1fc - 0xb0];
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
};
struct View50b7f0Cam {
  char pad0[0x28];
  f32 f28;
};

// GLOBAL: LEGOBATMAN 0x009cec80
extern f32 g_unk009cec80;
extern f32 g_unk009455e8;
extern f32 g_unk009455f0;
extern f32 g_unk009455f4;
extern nuvec_s g_unk00945614;
void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void InitSplinePosition(SPLINEPOS_s *position, nugspline_s *spline,
                        f32 distance, i32 looping);

struct Unk50af50Vec3 {
  f32 x, y, z;
};

struct Unk0050bc50Obj {
  u8 pad00[0x24];
  GameObject_s *obj; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 f30; // 0x30
};
// GLOBAL: LEGOBATMAN 0x00936438
extern i16 id_PENGUIN;
// GLOBAL: LEGOBATMAN 0x00945714
extern f32 g_unk00945714;
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 output, i32 a);
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730;

// GLOBAL: LEGOBATMAN 0x009cec7c
static u8 g_unk009cec7c = 0;
// GLOBAL: LEGOBATMAN 0x009cec80
f32 g_unk009cec80 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cec88
Unk509160State g_unk009cec88 = {0};
// GLOBAL: LEGOBATMAN 0x00945620
static f32 g_unk00945620 = 16.0f;
// GLOBAL: LEGOBATMAN 0x00945628
static f32 g_unk00945628 = 0.8f;
// GLOBAL: LEGOBATMAN 0x009455f8
static f32 g_unk009455f8 = 0.9925f;

// FUNCTION: LEGOBATMAN 0x005088e0
void NastySewersC_Init(WORLDINFO_s *wi) {
  g_unk009ca23c[0] = GizmoBlowUp_FindByName(wi, "sonar_mirror1");
}

// FUNCTION: LEGOBATMAN 0x00508900
void Zoo_D_Init(WORLDINFO_s *wi) {
  memset(&g_unk009cea80, 0, sizeof(g_unk009cea80));
}

// FUNCTION: LEGOBATMAN 0x00508920
void Zoo_D_Reset(WORLDINFO_s *world) {
  g_unk009cea80.f0c = GetNamedGameObject(world->aiSys2bf8, "manbat_1");
  g_unk009cea80.f10 = AIPathFindLocatorSet(world->aiSys2bf8, "BOMB");
  g_unk009cea80.f14 = GizmoBlowUp_FindByName(world, "BoomBomb1");
  NuSpecialFind(world->scn140, &g_unk009cea80.f18, "Bomb11", 0);
  NuSpecialFind(world->scn140, &g_unk009cea80.f24, "Bomb11Lit", 0);
  g_unk009cea80.f30 = CheckGizAIMessage(gizaimessagesys, "Flying", 0);
  g_unk009cea80.f34 = CheckGizAIMessage(gizaimessagesys, "Sabotage", 0);
  g_unk009cea80.f38 = 0.0f;
  g_unk009cea80.f3c = 0;
}

// FUNCTION: LEGOBATMAN 0x00508a10
static void FUN_00508a10(PART_s *part) {
  Unk00508a10Part *view = (Unk00508a10Part *)part;
  f32 t = part->reflection_height - FRAMETIME;
  part->reflection_height = t;
  if (t <= 0.0f) {
    part->reflection_height = part->f100 * (f64)0.1f;
    if (view->f228 == 0.0f) {
      view->f228 = 1.0f;
      *(nuhspecial_s *)&part->special = g_unk009cea80.f24;
    } else {
      view->f228 = 0.0f;
      *(nuhspecial_s *)&part->special = g_unk009cea80.f18;
    }
  }
  if (view->f230 == 1.0f && g_unk009cea80.f14 != 0 &&
      part->pos.x < ((Unk00508a10Blowup *)g_unk009cea80.f14)->pos.y) {
    KillPart((PART_s *)part, 0);
    GizmoBlowupBlowup(g_unk009cea80.f14, 1, 0, 1, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00508b40
static void FUN_00508b40(i32 mode, GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0 && NuSpecialExistsFn(&g_unk009cea80.f18) != 0) {
    Unk50b530Part part = (*(Unk50b530Part *)&Default_ADDPART);
    numtx_s mtx;
    nuvec_s vec;
    nuvec_s centre;
    i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
    if (loc != -1 && obj->p50->locator_present[loc] != 0) {
      mtx = *(numtx_s *)&obj->locator_mtx[loc];
      NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
      NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
      NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
    } else {
      NuMtxSetTranslation(&mtx, &obj->v80);
    }
    MakeThrowVector((nuvec_s *)&vec, (nuvec_s *)&mtx.m30, (nuvec_s *)pos,
                    (nuvec_s *)&v000, 2.0f, -2.0f);
    if (vec.y < -2.0f)
      vec.y = -2.0f;
    part.matrix = &mtx;
    part.velocity = &vec;
    NuSpecialGetRadius(&g_unk009cea80.f18, &centre, &part.start_radius);
    part.end_radius = part.start_radius;
    part.gravity = -2.0f;
    part.special = &g_unk009cea80.f18;
    part.padc[0] = (u32)obj;
    part.padc[1] = 0;
    part.start_radius = part.start_radius * 0.75;
    part.flicker = 1;
    part.pad48[1] = (u32)FUN_00508a10;
    part.pad50 = (u32)PartStop_Flickerer;
    part.flags = 0x10000390;
    if (mode != 1)
      part.flags = 0x18800392;
    part.impact_fn = 0;
    part.time_step = FRAMETIME;
    part.fade_time = 4.5f;
    part.kill_fn = ((void (*)(PART_s *))PartKill_ThermalDetonator);
    part.collide = PartCollide_2D;
    Unk508b40Part *p = (Unk508b40Part *)AddPart((AddPartParams *)&part);
    if (p != 0) {
      ObjHitObj_Flags(obj);
      p->flags148 &= 0xfffc7fff;
      p->f228 = 0.0f;
      p->f22c = 0.0f;
      p->b216 = 0;
      p->f210 = -1;
      p->f230 = (mode == 1) ? 1.0f : 0.0f;
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                      GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(obj->p112c->pad0, 2, 0);
  }
}

i32 qrand(void);
// GLOBAL: LEGOBATMAN 0x009456d0
extern f32 g_unk009456d0;
struct Unk00508e60Locator {
  u8 pad00[0x10];
  nuvec_s pos; // 0x10
  u8 pad1c[0x44 - 0x1c];
};
struct Unk00508e60Sys {
  u8 pad00[0x234];
  Unk00508e60Locator *locators; // 0x234
};
struct Unk00508e60Set {
  u8 pad00[0x10];
  i8 count; // 0x10
  u8 pad11[0x14 - 0x11];
  u8 *indices; // 0x14
};
struct Unk00508e60Msg {
  u8 pad00[0x28];
  f32 value; // 0x28
};
struct Unk00508e60Blowup {
  u8 pad00[0x58];
  nuvec_s pos; // 0x58
};

// FUNCTION: LEGOBATMAN 0x00508e60
void FUN_00508e60(WORLDINFO_s *world) {
  if (g_unk009cea80.f0c == 0 || g_unk009cea80.f10 == 0 ||
      g_unk009cea80.f30 == 0)
    return;

  if (((Unk00508e60Msg *)g_unk009cea80.f30)->value == 1.0f) {
    if (g_unk009cea80.f3c < 3) {
      f32 dt = FRAMETIME;
      g_unk009cea80.f38 += dt;
      // The first bomb and the later ones have their own arms, identical here.
      if (g_unk009cea80.f3c == 0) {
        if (!(g_unk009cea80.f38 > 1.0f))
          return;
      } else {
        if (!(g_unk009cea80.f38 > 1.0f))
          return;
      }
      nuvec_s pos = ((GameObject_s *)Player[qrand() % 2])->position;
      i32 n = 0;
      for (i32 i = 0; i < ((Unk00508e60Set *)g_unk009cea80.f10)->count; i++) {
        if (NuVecDistSqr(&pos,
                         &((Unk00508e60Sys *)world->aiSys2bf8)
                              ->locators[((Unk00508e60Set *)g_unk009cea80.f10)
                                             ->indices[i]]
                              .pos,
                         0) < g_unk009456d0) {
          i32 j;
          for (j = 0; j < g_unk009cea80.f3c; j++) {
            if (g_unk009cea80.used[j] == i)
              break;
          }
          if (j == g_unk009cea80.f3c)
            g_unk009cea80.candidates[n++] = i;
        }
      }
      if (n != 0) {
        i32 r = qrand() % n;
        g_unk009cea80.used[g_unk009cea80.f3c] = g_unk009cea80.candidates[r];
        g_unk009cea80.f00 =
            ((Unk00508e60Sys *)world->aiSys2bf8)
                ->locators[((Unk00508e60Set *)g_unk009cea80.f10)
                               ->indices[g_unk009cea80.candidates[r]]]
                .pos;
        FUN_00508b40(0, g_unk009cea80.f0c, &g_unk009cea80.f00);
        g_unk009cea80.f3c++;
        g_unk009cea80.f38 = 0.0f;
      }
    }
  } else {
    g_unk009cea80.f38 = 0.0f;
    g_unk009cea80.f3c = 0;
    if (g_unk009cea80.f34 != 0 &&
        ((Unk00508e60Msg *)g_unk009cea80.f34)->value == 1.0f &&
        g_unk009cea80.f14 != 0) {
      g_unk009cea80.f00 = ((Unk00508e60Blowup *)g_unk009cea80.f14)->pos;
      FUN_00508b40(1, g_unk009cea80.f0c, &g_unk009cea80.f00);
      ((Unk00508e60Msg *)g_unk009cea80.f34)->value = 0.0f;
    }
  }
}

struct Unk_00509130 {
  char pad[0x6c];
  int field_6c;
  Unk_00509130 *Clear6c(void);
};
// FUNCTION: LEGOBATMAN 0x00509130
Unk_00509130 *Unk_00509130::Clear6c(void) {
  field_6c = 0;
  return this;
}

// FUNCTION: LEGOBATMAN 0x00509140
void Unk_DestroyLight_00509140(void *) {
  if (g_unk009cec88.light != NULL) {
    NuDynamicLight::destroy(g_unk009cec88.light);
  }
}

// FUNCTION: LEGOBATMAN 0x00509160
void FUN_00509160(void) {
  NUVEC v;
  memset(&g_unk009cec88, 0, 0x70);
  g_unk009cec88.f50 = 10.0f;
  g_unk009cec88.h62 |= 3;
  g_unk009cec88.h60 = 0xc000;
  if (g_unk009cec88.light != NULL) {
    NuDynamicLight::destroy(g_unk009cec88.light);
  }
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 2.0f;
  g_unk009cec88.light = (NuDynamicLight *)((
      Unk509160Light *)(Unk5103a0Obj *)NuDynamicLightAlloc());
  ((Unk509160Light *)g_unk009cec88.light)->b5 = 1;
  ((Unk509160Light *)g_unk009cec88.light)->b6 = 0;
  ((Unk509160Light *)g_unk009cec88.light)->mode = 1;
  NUVEC *p = &((Unk509160Light *)g_unk009cec88.light)->pos;
  *p = v;
  Unk509160Light *l = (Unk509160Light *)g_unk009cec88.light;
  l->f30 = 1.0f;
  l->f34 = 1.5f;
}

// FUNCTION: LEGOBATMAN 0x00509240
void RoofBottoms_A_Reset(WORLDINFO_s *world) {
  g_unk009cec88.chopper = GetNamedGameObject(world->aiSys2bf8, "policeChopper");
  if (g_unk009cec88.chopper != NULL) {
    g_unk009cec88.target = g_unk009cec88.chopper->position;
    g_unk009cec88.chopper->hover_height_override = g_unk009456d4;
    g_unk009cec88.chopper->flags1418 |= 0x8000000;
  }
  NuSpecialFind(world->scn140, &g_unk009cec88.flare, "flare", 0);
  NuSpecialFind(world->scn140, &g_unk009cec88.bomb, "policeBomb", 0);
  g_unk009cec88.chop_locs = AIPathFindLocatorSet(world->aiSys2bf8, "Chopper");
  g_unk009cec88.flare_locs = AIPathFindLocatorSet(world->aiSys2bf8, "Flare");
  g_unk009cec88.blowups[0] = GizmoBlowUp_FindByName(world, "HelicopterBLOW1");
  g_unk009cec88.blowups[1] = GizmoBlowUp_FindByName(world, "HelicopterBLOW2");
  g_unk009cec88.blowups[2] = GizmoBlowUp_FindByName(world, "HelicopterBLOW3");
  g_unk009cec88.goto_msg = CheckGizAIMessage(gizaimessagesys, "GoToLocator", 0);
  g_unk009cec88.flare_msg = CheckGizAIMessage(gizaimessagesys, "DropFlare", 0);
  g_unk009cec88.bomb_msg = CheckGizAIMessage(gizaimessagesys, "DropBomb", 0);
  g_unk009cec88.descent = 0.0f;
  g_unk009cec88.drop = 0;
}

// FUNCTION: LEGOBATMAN 0x005093e0
extern "C" void FUN_005093e0(PART_s *part) {
  part->flags148 &= ~0x10;
  if ((part->flags148 & 2) != 0) {
    part->pos.y = part->radius + part->impact_position.y;
  }
}

// FUNCTION: LEGOBATMAN 0x00509410
static void FUN_00509410(Fun509410Part *p) {
  if (p == NULL) {
    return;
  }
  if (p->b216 != 0) {
    NUVEC v = *(NUVEC *)&p->x;
    v.y = v.y + 1.0;
    V4_509410 t(v.x, v.y, v.z, 1.0f);
    f32 *d = (f32 *)((char *)g_unk009cec88.light + 0x10);
    d[0] = t.x;
    d[1] = t.y;
    d[2] = t.z;
    d[3] = t.w;
  }
  if (g_unk009cec88.drop == 0) {
    return;
  }
  Fun509410World *w = (Fun509410World *)WorldInfo_CurrentlyActive();
  if (w == NULL) {
    return;
  }
  Fun509410Entry *e = w->entries;
  if (e == NULL) {
    return;
  }
  for (u32 i = 0; i < w->count; i++, e++) {
    if (e->flags & 2) {
      if (FUN_005e54c0((struct Unk005e54c0A *)p, (struct Unk005e54c0B *)e, 0,
                       1)) {
        if (e->flags & 1) {
          if (p->f100 < p->f104 - 0.4f) {
            p->f80 = 0.0f;
            p->f88 = 0.0f;
            if (p->y < g_unk009cec88.chopper->position.y + 0.2f) {
              p->flags148 &= ~2u;
              p->f84 = 1.0f;
              if (p->b216 == 0) {
                g_unk009cec88.drop = 2;
              }
            } else {
              p->flags148 &= ~2u;
              p->f84 = 0.1f;
              if (p->b216 == 0) {
                if (p->y > g_unk009cec88.chopper->position.y + 0.2f) {
                  KillPart((PART_s *)p, 0);
                }
              }
            }
          }
        } else {
          p->f84 = -1.5f;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00509620
static void FUN_00509620(PART_s *part) {
  if (part->force_player_mask == 0) {
    PartKill_ThermalDetonator((PART_s *)part, 0);
    if (g_unk009cec88.drop == 2) {
      PlayerTakeHit(g_unk009cec88.chopper, 0);
      SetFlicker(g_unk009cec88.chopper, 0.4f);
      if (g_unk009cec88.chopper->current_hp != 0) {
        g_unk009cec88.chopper->current_hp--;
      }
    }
  } else if (g_unk009cec88.light != NULL) {
    *((u8 *)g_unk009cec88.light + 4) = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005096b0
static void FUN_005096b0(i32 a, GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0) {
    nuhspecial_s *sp = &g_unk009cec88.flare;
    if (a != 0) {
      sp = &g_unk009cec88.bomb;
    }
    if (NuSpecialExistsFn(sp) != 0) {
      Unk50b530Part part = (*(Unk50b530Part *)&Default_ADDPART);
      numtx_s mtx;
      nuvec_s vec;
      nuvec_s centre;
      i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
      if (loc != -1 && obj->p50->locator_present[loc] != 0) {
        mtx = *(numtx_s *)&obj->locator_mtx[loc];
        NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
        NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
        NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
      } else {
        NuMtxSetTranslation(&mtx, &obj->v80);
      }
      NuVecSub(&vec, pos, (nuvec_s *)&mtx.m30);
      NuVecScale(&vec, &vec, a == 0 ? 1.0f : 1.5f);
      part.matrix = &mtx;
      part.velocity = &vec;
      NuSpecialGetRadius(sp, &centre, &part.start_radius);
      part.end_radius = part.start_radius;
      part.gravity = 0.0f;
      part.special = sp;
      part.padc[0] = (u32)obj;
      part.padc[1] = 0;
      part.flicker = 1;
      part.pad48[1] = (u32)FUN_00509410;
      part.pad50 = (u32)FUN_005093e0;
      part.kill_fn = FUN_00509620;
      if (a == 0) {
        part.start_radius = part.start_radius * (f64)0.15f;
        part.flags = 0x10120310;
        part.f5c =
            *(u32 *)(*(char **)(*(char **)((char *)WORLD + 0x138) + 8) + 0x910);
        part.f58 = (u32)PartDraw_Flickerer;
        part.fc8 = 0xaab;
        part.fbc = 0x8000;
      } else {
        part.start_radius = part.start_radius * 0.75;
        part.flags = 0x18800393;
        part.impact_fn = PartImpact_ThermalDetonator;
      }
      part.fade_time = a == 0 ? 4.0f : 3.0f;
      part.time_step = FRAMETIME;
      part.collide = PartCollide_2D;
      Unk50a3e0Part *p = (Unk50a3e0Part *)AddPart((AddPartParams *)&part);
      if (p != 0) {
        i32 hit = ObjHitObj_Flags(obj);
        p->f22c = 2000000.0f;
        p->flags148 &= 0xfffdffff;
        p->f228 = hit;
        u32 *fl = &p->flags148;
        u32 f = *fl;
        *(i8 *)&p->b216 = (a != 1) ? -1 : 0;
        *fl = f & ~0x18000;
        p->f210 = -1;
      }
      GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                        GameAudio_GetPlrSfxBits(obj), 0);
      NewBuzzFrames(obj->p112c->pad0, 2, 0);
      if (a == 0) {
        if (g_unk009cec88.light != NULL) {
          ((Unk00492cb0 *)g_unk009cec88.light)->SetPos((const f32 *)pos);
          *((u8 *)g_unk009cec88.light + 4) = 1;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00509a70
void RoofBottoms_A_Update(WORLDINFO_s *world) {
  if (g_unk009cec88.chopper != NULL && g_unk009cec88.flare_locs != NULL) {
    i32 i;
    for (i = 0; i < 3; i++) {
      if (g_unk009cec88.blowups[i] != NULL) {
        g_unk009cec88.blowups[i]->flags &= ~0x800000;
      }
    }
    if (g_unk009cec88.goto_msg != NULL &&
        g_unk009cec88.goto_msg->value > 0.0f) {
      if (g_unk009cec88.goto_msg->value == 1.0f) {
        g_unk009cec88.descent += FRAMETIME * 0.25;
        if (g_unk009cec88.descent > 1.0f) {
          g_unk009cec88.descent = 1.0f;
        }
        g_unk009cec88.chopper->hover_height_override =
            g_unk009456d4 - (g_unk009456d4 - 0.1f) * g_unk009cec88.descent;
      } else if (g_unk009cec88.goto_msg->value == 2.0f) {
        *(nuvec_s **)((u8 *)g_unk009cec88.chopper + 0x15fc) =
            &g_unk009cec88.target;
        AILOCATOR_s *loc =
            *(AILOCATOR_s **)((u8 *)g_unk009cec88.chopper->p4 + 0xa8);
        if (loc != NULL) {
          g_unk009cec88.target = loc->pos;
        }
        g_unk009cec88.f54 = 3.0f;
        g_unk009cec88.f58 = 3.0f;
        g_unk009cec88.chopper->hover_height_override = 0.1f;
      } else {
        *(nuvec_s **)((u8 *)g_unk009cec88.chopper + 0x15fc) =
            &g_unk009cec88.target;
        AILOCATOR_s *loc =
            *(AILOCATOR_s **)((u8 *)g_unk009cec88.chopper->p4 + 0xa8);
        if (loc != NULL) {
          g_unk009cec88.target = loc->pos;
        }
        g_unk009cec88.f54 = 1.0f;
        g_unk009cec88.f58 = 3.0f;
        g_unk009cec88.chopper->hover_height_override = 0.0f;
        if ((g_unk009cec88.chopper->flags1fc & 0x1000) == 0) {
          g_unk009cec88.goto_msg->value = 0.0f;
          for (i = 0; i < 3; i++) {
            if (g_unk009cec88.blowups[i] != NULL) {
              g_unk009cec88.blowups[i]->flags |= 0x800000;
              GizmoBlowupBlowup(g_unk009cec88.blowups[i], 1, -1, -1, 0, 1);
            }
          }
        }
      }
    }
    if (g_unk009cec88.flare_msg != NULL &&
        g_unk009cec88.flare_msg->value == 1.0f) {
      AILOCATOR_s *cur =
          *(AILOCATOR_s **)((u8 *)g_unk009cec88.chopper->p4 + 0xa8);
      u32 j;
      for (j = 0; j < g_unk009cec88.chop_locs->locator_count; j++) {
        if (&(*(AILOCATOR_s *
                    *)((u8 *)world->aiSys2bf8 +
                       0x234))[g_unk009cec88.chop_locs->locator_entries[j]] ==
            cur) {
          break;
        }
      }
      if (j < 4) {
        g_unk009cec88.drop = 1;
        g_unk009cec88.pos =
            (*(AILOCATOR_s *
                   *)((u8 *)world->aiSys2bf8 +
                      0x234))[g_unk009cec88.flare_locs->locator_entries[j]]
                .pos;
      } else {
        g_unk009cec88.drop = 0;
        i32 n = qrand() % 2;
        if ((((GameObject_s *)Player[n])->b1fc & 0x80) == 0) {
          n ^= 1;
        }
        g_unk009cec88.pos = ((GameObject_s *)Player[n])->position;
        for (j = 0; j < 4; j++) {
          if (NuVecDistSqr(&g_unk009cec88.pos,
                           &(*(AILOCATOR_s **)((u8 *)world->aiSys2bf8 +
                                               0x234))[g_unk009cec88.flare_locs
                                                           ->locator_entries[j]]
                                .pos,
                           NULL) < g_unk009456d8) {
            g_unk009cec88.pos = g_unk009cec88.chopper->position;
            g_unk009cec88.pos.y -= 1.0;
            break;
          }
        }
      }
      FUN_005096b0(0, g_unk009cec88.chopper, &g_unk009cec88.pos);
      g_unk009cec88.flare_msg->value = 0.0f;
    }
    if (g_unk009cec88.bomb_msg != NULL &&
        g_unk009cec88.bomb_msg->value == 1.0f) {
      FUN_005096b0(1, g_unk009cec88.chopper, &g_unk009cec88.pos);
      g_unk009cec88.bomb_msg->value = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00509f60
void RoofTops_B_Reset(WORLDINFO_s *world) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
  (*(char **)g_unk009c9fd0) =
      (char *)GetNamedGameObject(world->aiSys2bf8, "GyroCopter_1");
  ((i32 *)g_unk009ca160)[0] = (i32)AISysFindArea(world->aiSys2bf8, "NoFlyZone");
  ((i32 *)&g_unk009ca2dc)[0] =
      (i32)AIPathFindLocator(world->aiSys2bf8, "hele_pickup");
}

// FUNCTION: LEGOBATMAN 0x00509fe0
void RoofTops_B_Update(WORLDINFO_s *) {
  GameObject_s *boss = (GameObject_s *)(*(char **)g_unk009c9fd0);
  if (boss != NULL && ((i32 *)g_unk009ca160)[0] != 0 &&
      ((i32 *)&g_unk009ca2dc)[0] != 0 && (boss->flags1fc & 0x1000) &&
      boss->b257 == 0 &&
      ((1i64 << ((AIAREA_s *)((i32 *)g_unk009ca160)[0] -
                 ((AIAREA_s *)((i32 *)g_unk009ca160)[0])->sys->areas)) &
       boss->area_mask)) {
    KillParts(boss, -1, -1, 1, 0.0f, 0, NULL, 0.0f);
    KillGameObject((GameObject_s *)(*(char **)g_unk009c9fd0), 2, 0);
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->position =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->pos;
    *(nuvec_s *)((u8 *)(*(char **)g_unk009c9fd0) + 0x3dc) =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->u246 =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->angle;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->yaw58 =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->angle;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->facing_angle =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->angle;
    *(Unk00509fe0PathInfo *)((u8 *)(*(char **)g_unk009c9fd0) + 0x3e8) =
        ((AILOCATOR_s *)((i32 *)&g_unk009ca2dc)[0])->path;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->v98 =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->v80 =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->v98;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->v8c =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->v80;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->respawn_position =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->last_safe_position =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->respawn_position;
    *(nuvec_s *)((u8 *)(*(char **)g_unk009c9fd0) + 0x1608) =
        ((GameObject_s *)(*(char **)g_unk009c9fd0))->last_safe_position;
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->velocity = v000;
    InitSurfaceInfo((GameObject_s *)(*(char **)g_unk009c9fd0));
    SetObjOnSurface((GameObject_s *)(*(char **)g_unk009c9fd0), 0);
    ((GameObject_s *)(*(char **)g_unk009c9fd0))->area_mask = 0;
  }
}

// from saga legoapi/world/levels/episodeIV.cpp
// FUNCTION: LEGOBATMAN 0x0050a340
void DeathStarBattleDReset(WORLDINFO_s *) {
  memset(&trenchrun, 0, sizeof(trenchrun));
}
// The rooftop level's copter and the safe it lifts.

// FUNCTION: LEGOBATMAN 0x0050a380
void RoofBottoms_B_Reset(WORLDINFO_s *world) {
  trenchrun.copter = GetNamedGameObject(world->aiSys2bf8, "rcCopter_gre_1");
  trenchrun.safe = GizmoBlowUp_FindByName(world, "SilverSAFE11");
  NuSpecialFind(world->scn140, &trenchrun.heli_bomb, "heli_bomb", 0);
}

// FUNCTION: LEGOBATMAN 0x0050a3e0
static void FUN_0050a3e0(GameObject_s *obj, nuvec_s *pos) {
  if (obj != 0 && pos != 0 && NuSpecialExistsFn(&trenchrun.heli_bomb) != 0) {
    Unk50b530Part part = (*(Unk50b530Part *)&Default_ADDPART);
    numtx_s mtx;
    nuvec_s vec;
    nuvec_s centre;
    i32 loc = ((Unk50a3e0Dims *)obj->p54->p24)->locator;
    if (loc != -1 && obj->p50->locator_present[loc] != 0) {
      mtx = *(numtx_s *)&obj->locator_mtx[loc];
      NuVecNorm((nuvec_s *)&mtx.m00, (nuvec_s *)&mtx.m00);
      NuVecNorm((nuvec_s *)&mtx.m10, (nuvec_s *)&mtx.m10);
      NuVecNorm((nuvec_s *)&mtx.m20, (nuvec_s *)&mtx.m20);
    } else {
      NuMtxSetTranslation(&mtx, &obj->v80);
    }
    NuVecSub(&vec, pos, (nuvec_s *)&mtx.m30);
    NuVecScale(&vec, &vec, 2.0f);
    part.matrix = &mtx;
    part.velocity = &vec;
    NuSpecialGetRadius(&trenchrun.heli_bomb, &centre, &part.start_radius);
    part.end_radius = part.start_radius;
    part.gravity = 0.0f;
    part.special = &trenchrun.heli_bomb;
    part.padc[0] = (u32)obj;
    part.start_radius = part.start_radius * 0.75;
    part.padc[1] = 0;
    part.flicker = 1;
    part.flags = 0x18800393;
    part.pad48[1] = 0;
    part.pad50 = 0;
    part.time_step = FRAMETIME;
    part.impact_fn = PartImpact_ThermalDetonator;
    part.kill_fn = ((void (*)(PART_s *))PartKill_ThermalDetonator);
    part.fade_time = 4.5f;
    part.collide = PartCollide_3D;
    Unk50a3e0Part *p = (Unk50a3e0Part *)AddPart((AddPartParams *)&part);
    if (p != 0) {
      i32 hit = ObjHitObj_Flags(obj);
      p->f22c = 2000000.0f;
      p->flags148 &= 0xfffc7fff;
      p->f228 = hit;
      p->b216 = 0;
      p->f210 = -1;
    }
    GameAudio_PlaySfx(0x91, (nuvec_s *)((u8 *)obj->techno + 0x10),
                      GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(obj->p112c->pad0, 2, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0050a6a0
void FUN_0050a6a0(void) {
  if (trenchrun.copter != NULL) {
    i32 fell = 0;
    if (trenchrun.copter->position.x < -4.2f) {
      trenchrun.copter->position.x = -4.2f;
      *(nuvec_s *)((u8 *)trenchrun.copter + 0x1608) =
          trenchrun.copter->position;
      trenchrun.copter->v8c = *(nuvec_s *)((u8 *)trenchrun.copter + 0x1608);
      trenchrun.copter->facing_angle = 0x4000;
      NuVecZeroInline(&trenchrun.copter->velocity.x);
      fell = 1;
    }
    for (i32 i = 0; i < 2; i++) {
      GameObject_s *p = (GameObject_s *)Player[i];
      if (p != NULL && p->b9db == 0x51 && p->techno != NULL &&
          *(GameObject_s **)((u8 *)p->techno + 0xb8) == trenchrun.copter) {
        if (fell) {
          *(i32 *)((u8 *)((GameObject_s *)Player[i])->techno + 0x70) = 0;
          ((GameObject_s *)Player[i])->b9db = -1;
          return;
        }
        if (*(u32 *)((u8 *)p->p112c + 8) & g_unk0095f730) {
          nuvec_s vec;
          vec.y = GameShadow(trenchrun.copter, &trenchrun.copter->position,
                             1.0f, -1);
          if (trenchrun.copter->position.y > vec.y + (f64)0.2f) {
            vec.x = trenchrun.copter->position.x;
            vec.z = trenchrun.copter->position.z;
            FUN_0050a3e0(trenchrun.copter, &vec);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050a880
void Spinner2_Init(WORLDINFO_s *wi) {
  g_unk009ca180[0] =
      GizmoFindByName(wi->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
  g_unk009cec7c = 1;
}

// FUNCTION: LEGOBATMAN 0x0050a8c0
void FUN_0050a8c0(void) {
  if (g_unk009cec7c != 0 && g_unk009ca180[0] != NULL) {
    Unk0050a8c0Obj *obj = *(Unk0050a8c0Obj **)g_unk009ca180[0];
    if (obj != NULL) {
      {
        GameAnimSet_JumpToAnimPos(obj->anim, 0.5f);
        obj->ratio = GameAnimSet_GetCompletionRatio(obj->anim);
      }
      obj->i7c = 0x1750;
      g_unk009cec7c = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050a920
void FUN_0050a920(void) {
  if (g_unk00acb71c != NULL) {
    g_credits_flags[0] = 0;
    g_credits_flags[1] = 0;
    g_credits_flags[2] = 0;
    g_credits_flags[3] = 0;
  }
}
// FUNCTION: LEGOBATMAN 0x0050a950
void FUN_0050a950(DETONATOR_s *obj_, f32 *out) {
  Unk0050a950Obj *obj = (Unk0050a950Obj *)obj_;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if ((i32)g_unk009ca80c != 0 && world != NULL &&
      *(i32 *)((u8 *)world + 0x12c) == (i32)g_unk009ca80c && obj->p24 != NULL &&
      obj->p24->c24c == -1) {
    *out = 0.25f;
  }
}

// FUNCTION: LEGOBATMAN 0x0050a9a0
void FUN_0050a9a0(void) {
  if (g_unk009cec78 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec78);
    g_unk009cec78 = NULL;
  }
  if (g_unk009ceaec != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009ceaec);
    g_unk009ceaec = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x0050a9f0
void EvilArctic_A_Init(WORLDINFO_s *world) {
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)LevHSpecial),
                "spotlight1null", 0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)&LevHSpecial[1]),
                "spotlight2null", 0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)&LevHSpecial[2]),
                "spotlight1_HL", 0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)&LevHSpecial[3], "spotlight2_HL",
                0);
  NuSpecialFind(world->scn140, (nuhspecial_s *)((char *)&LevHSpecial[4]),
                "arrow_lightson", 0);
  g_unk009cec78 = NULL;
  g_unk009cec78 = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  if (g_unk009cec78 != NULL) {
    g_unk009cec78->b5 = 1;
    g_unk009cec78->b6 = 0;
    g_unk009cec78->mode = 2;
    g_unk009cec78->f30 = g_unk00945620;
    g_unk009cec78->f34 = g_unk00945624;
  }
  g_unk009ceaec = NULL;
  g_unk009ceaec = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  if (g_unk009ceaec != NULL) {
    g_unk009ceaec->b5 = 1;
    g_unk009ceaec->b6 = 0;
    g_unk009ceaec->mode = 2;
    g_unk009ceaec->f30 = g_unk00945620;
    g_unk009ceaec->f34 = g_unk00945624;
  }
}

// FUNCTION: LEGOBATMAN 0x0050ab50
void FUN_0050ab50(void) {
  nuvec_s A;
  Unk0050b6a0V3 c;
  nuvec_s d;
  c.x = 0.9f;
  c.y = 0.9f;
  c.z = 0.9f;
  GameObject_s *go = FindGameObject(id_BULLDOZER, 0, 0, 0, 0);
  if (go != NULL)
    *(u32 *)((char *)go + 0x1418) |= 0x8000000;
  if (g_unk009cec78 != NULL &&
      NuSpecialGetVisibilityFn(
          (nuhspecial_s *)(((char *)LevHSpecial) + 0x30))) {
    nuvec_s *from =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial)));
    nuvec_s *to =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0x18));
    NuVecSub(&d, to, from);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(g_unk009cec78->v, d.x, e.y, e.z, 1.0f);
    Unk0050b6a0Obj *o = g_unk009cec78;
    o->f38 = (f32)NuACos(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
    g_unk009cec78->f30 = g_unk00945620;
    g_unk009cec78->f34 = g_unk00945624;
    g_unk009cec78->f4 = 1;
    g_unk009cec78->c48 = c;
    *(nuvec_s *)&A =
        *NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial)));
    A.y = A.y + g_unk0094562c;
    Unk0050b6a0Set(g_unk009cec78->v10, A.x, A.y, A.z, 1.0f);
  }
  if (g_unk009ceaec != NULL &&
      NuSpecialGetVisibilityFn(
          (nuhspecial_s *)(((char *)LevHSpecial) + 0x30))) {
    nuvec_s *from =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0xc));
    nuvec_s *to =
        NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0x24));
    NuVecSub(&d, to, from);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(g_unk009ceaec->v, d.x, e.y, e.z, 1.0f);
    Unk0050b6a0Obj *o = g_unk009ceaec;
    o->f38 = (f32)NuACos(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
    g_unk009ceaec->f30 = g_unk00945620;
    g_unk009ceaec->f34 = g_unk00945624;
    g_unk009ceaec->f4 = 1;
    g_unk009ceaec->c48 = c;
    *(nuvec_s *)&A =
        *NuSpecialGetDrawPos((nuhspecial_s *)(((char *)LevHSpecial) + 0xc));
    A.y = A.y + g_unk0094562c;
    Unk0050b6a0Set(g_unk009ceaec->v10, A.x, A.y, A.z, 1.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x0050aef0
void FUN_0050aef0(void) {
  if (g_unk009cec00.f64 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec00.f64);
  }
  g_unk009cec00.f64 = NULL;
  if (g_unk009cec00.f68 != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec00.f68);
  }
  g_unk009cec00.f68 = NULL;
  if (g_unk009cec00.f6c != NULL) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cec00.f6c);
  }
  g_unk009cec00.f6c = NULL;
}

// FUNCTION: LEGOBATMAN 0x0050af50
void EvilArctic_C_Init(WORLDINFO_s *world) {
  memset(&g_unk009cec00, 0, sizeof(g_unk009cec00));
  void *path = edSpline_SplineFind(world, "lightpath");
  g_unk009cec00.f04 = 0.0f;
  g_unk009cec00.f00 = path;
  i32 count = *(i16 *)path;
  g_unk009cec00.f0c.spline = (nugspline_s *)path;
  g_unk009cec00.f08 = (f32)count;
  g_unk009cec00.f44 = 0.0f;
  g_unk009cec00.f48 = 0.0f;
  g_unk009cec00.f50 = g_unk009455e8;
  InitSplinePosition(&g_unk009cec00.f0c, (nugspline_s *)path, 0.0f, 1);
  NuSpecialFind(world->scn140, &g_unk009cec00.f2c, "helispot", 0);
  NuSpecialFind(world->scn140, &g_unk009cec00.f54, "dabomb", 0);
  NuSpecialFind(world->scn140, &g_unk009cec00.f38, "helibeam", 0);
  g_unk009cec00.f4c = (View50b7f0Cam *)CheckGizAIMessage(gizaimessagesys,
                                                         "SpawnRappelGoons", 0);
  g_unk009cec00.f60 = (void **)GizmoFindByName(
      world->gizmoSys2b0c, obstacle_gizmotype_id, "ICEBREAK1");
  g_unk009cec80 = 0.0f;
  GIZMO_s *g =
      GizmoFindByName(world->gizmoSys2b0c, spinner_gizmotype_id, "spinner3");
  if (g != 0)
    g_unk009cec00.f70 = *(char **)g;
  g = GizmoFindByName(world->gizmoSys2b0c, spinner_gizmotype_id, "spinner2");
  if (g != 0)
    g_unk009cec00.f74 = *(char **)g;

  g_unk009cec00.f64 = 0;
  Unk0050b6a0Obj *o = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  g_unk009cec00.f64 = (u8 *)o;
  o->b5 = 1;
  ((Unk0050b6a0Obj *)g_unk009cec00.f64)->b6 = 0;
  ((Unk0050b6a0Obj *)g_unk009cec00.f64)->mode = 2;
  View50b7f0Vec e;
  e.y = g_unk009455fc.y;
  e.z = g_unk009455fc.z;
  Unk0050b6a0Set(((Unk0050b6a0Obj *)g_unk009cec00.f64)->v10, g_unk009455fc.x,
                 e.y, e.z, 1.0f);
  {
    Unk0050b6a0Obj **light = (Unk0050b6a0Obj **)&g_unk009cec00.f64;
    (*light)->c48 = (*(Unk0050b6a0V3 *)&g_unk00945614);
    Unk0050b6a0Obj *o = *light;
    o->f38 = (f32)NuACos(g_unk009455f8) * 0.0054931640625;
    o->f40 = 1.0f;
  }
  o = (Unk0050b6a0Obj *)g_unk009cec00.f64;
  o->f30 = g_unk009455f0;
  o->f34 = g_unk009455f4;

  Unk0050b6a0V3 white;
  white.x = 1.0f;
  white.y = 1.0f;
  white.z = 1.0f;
  g_unk009cec00.f68 = 0;
  g_unk009cec00.f68 = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  g_unk009cec00.f68->b5 = 1;
  g_unk009cec00.f68->b6 = 0;
  g_unk009cec00.f68->mode = 2;
  if (g_unk009cec00.f70 != 0) {
    Unk50af50Vec3 p;
    p.x = *(f32 *)(g_unk009cec00.f70 + 0x30);
    p.y = *(f32 *)(g_unk009cec00.f70 + 0x34);
    p.z = *(f32 *)(g_unk009cec00.f70 + 0x38);
    Unk0050b6a0Set(g_unk009cec00.f68->v10, p.x, p.y, p.z, 1.0f);
  }
  {
    (*(&g_unk009cec00.f68))->c48 = white;
    Unk0050b6a0Obj *o = *(&g_unk009cec00.f68);
    o->f38 = (f32)NuACos(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
  }
  o = g_unk009cec00.f68;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;

  g_unk009cec00.f6c = 0;
  g_unk009cec00.f6c = (Unk0050b6a0Obj *)NuDynamicLightAlloc();
  g_unk009cec00.f6c->b5 = 1;
  g_unk009cec00.f6c->b6 = 0;
  g_unk009cec00.f6c->mode = 2;
  if (g_unk009cec00.f74 != 0) {
    Unk50af50Vec3 p;
    p.x = *(f32 *)(g_unk009cec00.f74 + 0x30);
    p.y = *(f32 *)(g_unk009cec00.f74 + 0x34);
    p.z = *(f32 *)(g_unk009cec00.f74 + 0x38);
    Unk0050b6a0Set(g_unk009cec00.f6c->v10, p.x, p.y, p.z, 1.0f);
  }
  {
    (*(&g_unk009cec00.f6c))->c48 = white;
    Unk0050b6a0Obj *o = *(&g_unk009cec00.f6c);
    o->f38 = (f32)NuACos(g_unk00945628) * 0.0054931640625;
    o->f40 = 1.0f;
  }
  o = g_unk009cec00.f6c;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
}

// FUNCTION: LEGOBATMAN 0x0050b410
void FUN_0050b410(PART_s *obj_) {
  u8 *obj = (u8 *)obj_;
  if (obj != NULL) {
    if (*(u8 **)(obj + 0xd4) != NULL) {
      AlertSurroundingCreatures((GameObject_s *)(*(u8 **)(obj + 0xd4)),
                                (nuvec_s *)(obj + 0x30), 1);
    }
    u8 *p = *(u8 **)(obj + 0xd4);
    i32 id = 0x227;
    if (p != NULL && (p[0x1fc] & 0x80) &&
        Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERTHERMALDETONATOR])) {
      id = 0x1227;
    }
    u8 *r = (u8 *)Detonate((nuvec_s *)(obj + 0x30), id, 0.75f);
    if (r != NULL) {
      u8 *q = *(u8 **)(obj + 0xd4);
      if (q != NULL) {
        u8 c = q[0x24c];
        if (c == 0 || c == 1) {
          r[0x33] = c;
        }
      }
    }
    struct {
      f32 x, y, z;
    } tmp;
    void *pos =
        GizmoGetPos((GIZMOSYS_s *)(*(
                        void **)((char *)WorldInfo_CurrentlyActive() + 0x2b0c)),
                    (GIZMO_s *)g_unk009cec00.f60);
    if (NuVecXZDist((nuvec_s *)pos, (nuvec_s *)(obj + 0x30), (nuvec_s *)&tmp) <
        (f64)0.85f) {
      GizObstacle_PlayForwards((GIZOBSTACLE_s *)(*g_unk009cec00.f60));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050b530
void FUN_0050b530(void) {
  nuvec_s vel;
  Unk50b530Part params = (*(Unk50b530Part *)&Default_ADDPART);
  nuvec_s centre;
  numtx_s matrix;
  NuMtxSetIdentity(&matrix);
  NuMtxSetTranslation(&matrix, &g_unk009cec00.f0c.position);
  matrix.m31 = matrix.m31 + 6.0;
  params.matrix = &matrix;
  memset(&vel, 0, sizeof(vel));
  params.matrix = &matrix;
  vel.y = -1.0f;
  params.velocity = &vel;
  NuSpecialGetRadius(&g_unk009cec00.f54, &centre, &params.start_radius);
  params.end_radius = params.start_radius;
  params.special = &g_unk009cec00.f54;
  params.padc[0] = 0;
  params.start_radius = params.start_radius * 0.75;
  params.padc[1] = 0;
  params.gravity = -1.0f;
  params.flicker = 1;
  params.pad50 = 0;
  params.kill_fn = FUN_0050b410;
  params.time_step = FRAMETIME;
  params.flags = 0x8800393;
  params.fade_time = 6.0f;
  params.flags = 0x8800393;
  params.impact_fn = PartImpact_Brick;
  params.collide = PartCollide_3D;

  AddPart((AddPartParams *)&params);
}

// FUNCTION: LEGOBATMAN 0x0050b6a0
void Unk_0050b6a0() {
  Unk0050b6a0Set(g_unk009cec00.f68->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec00.f68->f4 = 1;
  Unk0050b6a0Obj *o = g_unk009cec00.f68;
  o->f38 = (f32)NuACos(g_unk00945628) * 0.0054931640625;
  o->f40 = 1.0f;
  o = g_unk009cec00.f68;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
  Unk0050b6a0Set(g_unk009cec00.f6c->v, 0.0f, 0.00001f, 0.99999f, 1.0f);
  g_unk009cec00.f6c->f4 = 1;
  o = g_unk009cec00.f6c;
  o->f38 = (f32)NuACos(g_unk00945628) * 0.0054931640625;
  o->f40 = 1.0f;
  o = g_unk009cec00.f6c;
  o->f30 = g_unk00945620;
  o->f34 = g_unk00945624;
}

// FUNCTION: LEGOBATMAN 0x0050b7f0
void Unk0050b7f0(WORLDINFO_s *world) {
  nuvec_s d;
  numtx_s mtx;
  nuvec_s tmp;
  if (g_unk009cec00.f44 <= 0.0f) {
    MoveSplinePosition(&g_unk009cec00.f0c, g_unk009cec00.f50 * FRAMETIME);
    NuVecSub(&d, &g_unk009cec00.f0c.position, &g_unk009455fc);
    NuVecNorm(&d, &d);
    View50b7f0Vec e;
    e.y = d.y;
    e.z = d.z;
    Unk0050b6a0Set(((Unk0050b6a0Obj *)g_unk009cec00.f64)->v, d.x, e.y, e.z,
                   1.0f);
    NuSpecialSetVisibility(&g_unk009cec00.f38, 1);
    NuMtxSetIdentity(&mtx);
    NuMtxSetTranslation(&mtx, &g_unk009455fc);
    NuMtxPreRotateZ(&mtx, NuAtan2D(-d.x, d.y));
    NuMtxPreRotateX(&mtx, NuAtan2D(-d.z, d.y));
    NuSpecialSetDrawMtx(&g_unk009cec00.f38, &mtx);
    if (g_unk009cec00.f48 <= 0.0f) {
      for (i32 i = 0; i < 8; i++) {
        View50b7f0Obj *o = (View50b7f0Obj *)Player[i];
        i32 fl = o ? o->f1fc : 0;
        if (o != 0 && (fl & 0x80) && (fl & 1) && o->b257 == 0) {
          f32 dist = NuVecXZDist(&g_unk009cec00.f0c.position, &o->v80, &tmp);
          if (dist < ((View50b7f0Obj *)Player[i])->fac + g_unk009455ec &&
              MiniCutCam == 0) {
            g_unk009cec00.f44 = 8.0f;
            g_unk009cec00.f48 = 3.0f;
            g_unk009cec00.f4c->f28 = 1.0f;
            g_unk009cec00.f50 = g_unk009cec00.f50 * -1.0;
            FUN_0050b530();
          }
        }
      }
      void *gpos = GizmoGetPos(WorldInfo_CurrentlyActive()->gizmoSys2b0c,
                               (GIZMO_s *)g_unk009cec00.f60);
      f32 dist =
          NuVecXZDist(&g_unk009cec00.f0c.position, (nuvec_s *)gpos, &tmp);
      if (dist < g_unk009455ec && MiniCutCam == 0) {
        g_unk009cec00.f44 = 8.0f;
        g_unk009cec00.f48 = 3.0f;
        g_unk009cec00.f4c->f28 = 1.0f;
        g_unk009cec00.f50 = g_unk009cec00.f50 * -1.0;
        FUN_0050b530();
      }
    } else {
      g_unk009cec00.f48 = g_unk009cec00.f48 - FRAMETIME;
    }
  } else {
    g_unk009cec00.f44 = g_unk009cec00.f44 - FRAMETIME;
  }
}

// FUNCTION: LEGOBATMAN 0x0050bb30
void EvilArctic_C_Update(WORLDINFO_s *world) {
  GIZMO_s *tread1 = GizmoFindByName(
      world->gizmoSys2b0c, gizspecial_gizmotype_id, "qaz_tread1_elecbit");
  GIZMO_s *tread2 = GizmoFindByName(
      world->gizmoSys2b0c, gizspecial_gizmotype_id, "qaz_tread2_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, gizspecial_gizmotype_id,
                  "qaz_tread3_elecbit");
  GizmoFindByName(world->gizmoSys2b0c, gizspecial_gizmotype_id,
                  "qaz_tread4_elecbit");
  Unk_0050b6a0();
  if (GizmoGetOutput(world->gizmoSys2b0c, tread1, 0, 0) &&
      GizmoGetOutput(world->gizmoSys2b0c, tread2, 0, 0)) {
    g_unk009cec00.f64[4] = 1;
    Unk0050b7f0(world);
    return;
  }
  NuSpecialSetVisibility(&g_unk009cec00.f2c, 0);
  NuSpecialSetVisibility(&g_unk009cec00.f38, 0);
  g_unk009cec00.f64[4] = 0;
}

// FUNCTION: LEGOBATMAN 0x0050bc50
void FUN_0050bc50(Unk0050bc50Obj *p) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (p != NULL && (i32)g_unk009ca80c != 0 &&
      *(i32 *)((u8 *)world + 0x12c) == (i32)g_unk009ca80c) {
    GameObject_s *obj = p->obj;
    if (obj->character_id == id_PENGUIN && (obj->flags140c & 0x80000000) &&
        obj->b24c == -1) {
      p->f30 = g_unk00945714;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0050bcc0
void FUN_0050bcc0(void) {
  FUN_00507100();
  if (g_unk009455e4 < *(i8 *)((*(char **)g_unk009c9fd0) + 0x15c7)) {
    *(i8 *)((*(char **)g_unk009c9fd0) + 0x15c7) = (i8)g_unk009455e4;
  }
  for (i32 i = 0; i < *(u8 *)((*(char **)g_unk009c9fd0) + 0x15c6); i++) {
    if (g_unk009ca23c[i] != NULL &&
        ((*(u32 *)((char *)g_unk009ca23c[i] + 0xa0) & 0x800) ||
         (*(u32 *)((char *)g_unk009ca23c[i] + 0xa0) & 0x200) ||
         *(u8 *)((char *)g_unk009ca23c[i] + 0x11c) == 0)) {
      ObjHitObj(0, (GameObject_s *)((*(char **)g_unk009c9fd0)), 1, 1, 1, 1);
      *(u32 *)((char *)g_unk009ca23c[i] + 0xa0) &= ~0x800;
      *(u32 *)((char *)g_unk009ca23c[i] + 0xa0) &= ~0x200;
      *(u8 *)((char *)g_unk009ca23c[i] + 0x11c) = 1;
    }
  }
}
