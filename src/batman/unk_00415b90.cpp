// batman/unk_00415b90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_00415b90.h"
#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <math.h>
#include <stddef.h>

// FUNCTION: LEGOBATMAN 0x00415b90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk415bc0Info {
  char pad0[0xfb];
  signed char value;
};
struct Unk415bc0Mid {
  char pad0[8];
  Unk415bc0Info *info;
};
struct Unk415bc0Inner {
  char pad0[0x1c4];
  u16 value;
};
struct Unk415bc0Sub {
  char pad0[0x24];
  Unk415bc0Inner *inner;
};
struct Unk415bc0Obj {
  char pad0[0x54];
  Unk415bc0Sub *sub;
};
struct Unk5f1330Mid *PlayerItems_CurrentItem(struct Unk5f1330Obj *p);

struct GameObject_s;
// FUNCTION: LEGOBATMAN 0x00415bc0
i32 PlayerItems_GetSlotValue(GameObject_s *obj_, i32 fallback) {
  Unk415bc0Obj *obj = (Unk415bc0Obj *)obj_;
  if (obj != 0) {
    Unk415bc0Mid *mid =
        (Unk415bc0Mid *)PlayerItems_CurrentItem((struct Unk5f1330Obj *)obj);
    if (mid != 0) {
      signed char v = mid->info->value;
      if (v != -1) {
        return v;
      }
    }
    i16 s = obj->sub->inner->value;
    if (s != -1) {
      return s;
    }
  }
  return fallback;
}

struct nuvec_s;
struct GAMECAMERA_s;
struct GameObject_s;
struct EXPLOSION;
struct Unk415d00World {
  char pad0[0x138];
  void *debris;      // 0x138
  void *part_debris; // 0x13c
};

struct GameObject_s;
struct MoveBolt;
struct GameObject_s;
struct TorpBolt;
struct Unk004fdce0Bolt;
void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos, int flag);
u16 FUN_004cb3a0(GameObject_s *object, nuvec_s *direction, MoveBolt *bolt);
static i32 FUN_00415c60(char *object, i32 kind);
static void FUN_00415c20(char *part);
static void FUN_00415ef0(u8 *part);
void FUN_004fdc00(TorpBolt *bolt);
void FUN_00502c60(Unk004fdce0Bolt *bolt);
void Torpedo_InitRicochet(TorpBolt *bolt, NUVEC *position);
f32 Torpedo_Scale(TorpBolt *bolt);
void Torpedo_UpdateBolt(TorpBolt *bolt);
void Unk_004fd9b0(TorpBolt *bolt);
extern i32 g_unk00961c04;
extern i32 g_unk00961c08;
extern i32 g_unk00961c0c;
extern i32 g_unk00961c10;
extern i32 g_unk00961c14;
extern i32 g_unk00961c1c;
extern i32 g_unk00961c28;
extern i32 g_unk00961c30;
extern i32 g_unk00961c34;
extern i32 g_unk00961c38;
extern i32 g_unk00961c3c;
extern i32 g_unk00961c40;
extern i32 g_unk00961c44;
extern i32 g_unk00961c48;
extern i32 g_unk00961c4c;
extern i32 g_unk00961c50;
extern i16 g_unk00961c54;
extern i16 g_unk00961c58;
extern BTFixUp_s g_unk00935c28[23];
extern i32 FireBoltCreatureMinikit;
extern i32 FireBoltCreatureDefault;
extern i32 FireBoltCreatureLarge;
extern i32 FireBoltCreatureSmall;
// GLOBAL: LEGOBATMAN 0x00935c04
GizForceBoltSys g_unk00935c04 = {0,
                                 g_unk00935c28,
                                 0,
                                 {(void *)AlertSurroundingCreatures, 0, 0,
                                  (void *)FUN_004cb3a0, 0,
                                  (void *)FUN_00415c60}};
// GLOBAL: LEGOBATMAN 0x00935c28
BTFixUp_s g_unk00935c28[23] = {
    {"red", &g_unk00961c04, {0, 0, 0, 0, 0}},
    {"bazooka",
     &g_unk00961c08,
     {0, 0, (void (*)(struct bolt_s *))FUN_00415ef0, 0, 0}},
    {"photontorpedo_s",
     &g_unk00961c0c,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"photontorpedo",
     &g_unk00961c10,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"boulder", &g_unk00961c14, {0, 0, 0, 0, 0}},
    {"minikitred", &FireBoltCreatureMinikit, {0, 0, 0, 0, 0}},
    {"spaceship", &g_unk00961c1c, {0, 0, 0, 0, 0}},
    {"bullet", &FireBoltCreatureDefault, {0, 0, 0, 0, 0}},
    {"villaintracer", &FireBoltCreatureLarge, {0, 0, 0, 0, 0}},
    {"rocket",
     &g_unk00961c28,
     {0, 0, (void (*)(struct bolt_s *))FUN_00415c20, 0, 0}},
    {"herotracer", &FireBoltCreatureSmall, {0, 0, 0, 0, 0}},
    {"freeze", &g_unk00961c30, {0, 0, 0, 0, 0}},
    {"torpedo_turret",
     &g_unk00961c34,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"batmantorpedo",
     &g_unk00961c38,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"robintorpedo",
     &g_unk00961c3c,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"penguintorpedo",
     &g_unk00961c40,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"scarecrowtorp",
     &g_unk00961c44,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"flight_turret", &g_unk00961c48, {0, 0, 0, 0, 0}},
    {"evil_turret", &g_unk00961c4c, {0, 0, 0, 0, 0}},
    {"policeboss_torp",
     (i32 *)&g_unk00961c54,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"policeboss_fast",
     (i32 *)&g_unk00961c58,
     {(void (*)(struct bolt_s *))Unk_004fd9b0,
      (void (*)(struct bolt_s *))Torpedo_UpdateBolt,
      (void (*)(struct bolt_s *))FUN_004fdc00,
      (void (*)(struct bolt_s *))Torpedo_InitRicochet,
      (void (*)(struct bolt_s *))Torpedo_Scale}},
    {"FBLaserbolt",
     &g_unk00961c50,
     {0, 0, (void (*)(struct bolt_s *))FUN_00502c60, 0, 0}},
    {0, 0, {0, 0, 0, 0, 0}},
};
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

struct APIDEBRISSYS_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
struct partdebrissys_s;
void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 flags);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void PlaySfx(char *name, nuvec_s *position);
i32 qrand(void);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);

void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count,
                                 i16 z_rotation, i16 y_rotation);
i32 Cheat_IsOn(CHEAT_s *cheat);
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
struct Unk415c20Set {
  char pad0[0x17c];
  i32 effect; // 0x17c
};
struct Unk415c20Debris {
  char pad0[8];
  Unk415c20Set *set; // 0x8
};

// FUNCTION: LEGOBATMAN 0x00415c20
static void FUN_00415c20(char *part) {
  AddVariableShotDebrisEffect(
      ((Unk415c20Debris *)((Unk415d00World *)WORLD)->debris)->set->effect,
      (nuvec_s *)((NUVEC *)(part + 0x88)), 2, 0, 0);
}

// GLOBAL: LEGOBATMAN 0x009364c4
extern u16 id_SCARECROWPLANE;
// GLOBAL: LEGOBATMAN 0x009364c8
extern u16 id_BATTANK;
// GLOBAL: LEGOBATMAN 0x009364fc
extern u16 id_POLICECHOPPERBOSS;

// FUNCTION: LEGOBATMAN 0x00415c60
static i32 FUN_00415c60(char *object, i32 kind) {
  u16 id = *(u16 *)(object + 0x15b0);
  if (id == id_SCARECROWPLANE) {
    if ((*(u8 *)(object + 0x1323) == 0 && (kind == 0 || kind == 2)) ||
        (*(u8 *)(object + 0x1323) == 1 && (kind == 1 || kind == 3)))
      return 0;
  } else if (id == id_BATTANK) {
    if ((*(u8 *)(object + 0x1323) == 0 && (kind == 0 || kind == 1)) ||
        (*(u8 *)(object + 0x1323) == 1 && (kind == 2 || kind == 3)))
      return 0;
  } else if (id == id_POLICECHOPPERBOSS) {
    if ((*(u8 *)(object + 0x1323) == 0 && (kind == 0 || kind == 1)) ||
        (*(u8 *)(object + 0x1323) == 1 && (kind == 2 || kind == 3)))
      return 0;
  }
  return 1;
}

// Keeps FUN_00415c60 alive and static until its address-taking user is in this
// file.

// FUNCTION: LEGOBATMAN 0x00415d00
EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius) {
  AddGameDebris((APIDEBRISSYS_s *)((Unk415d00World *)WORLD)->debris, 0x26,
                position);
  AddGameDebris((APIDEBRISSYS_s *)((Unk415d00World *)WORLD)->debris, 0x27,
                position);
  AddGameDebris((APIDEBRISSYS_s *)((Unk415d00World *)WORLD)->debris, 0x28,
                position);
  AddPartDebris((partdebrissys_s *)((Unk415d00World *)WORLD)->part_debris, 0,
                position);
  NewRumbleAllPlayers(0.5f, 0.0f, 2, 0);
  GameAudio_PlaySfx(0x86, position, 0, 0);
  f32 strength = 0.5f;
  if (flags & 0x1000) {
    radius *= 1.75;
    strength = 0.875f;
    f32 side = qrand() < 0x8000 ? -1.0f : 1.0f;
    GameCam_Judder(GameCam, side + side, 2, position);
    GameCam_NewShake(GameCam, 2.0f, 1.0f, 1.0f);
    PlaySfx("exp_thermalDet", position);
  } else {
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
  }
  if (radius > 0.0f)
    return AddExplosion(position, radius, strength, 0, -1, (u16)flags | 0x40,
                        -1);
  return 0;
}

static f32 Unk_00415f80(f32 x);
static f32 Unk_00415fb0(f32 x);

// FUNCTION: LEGOBATMAN 0x00415ef0
static void FUN_00415ef0(u8 *part) {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    Unk_00415f80(0);
    Unk_00415fb0(0);
  }
  u8 *owner = *(u8 **)(part + 4);
  i32 flags = 0x227;
  if (owner != NULL && (owner[0x1fc] & 0x80) &&
      Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERTHERMALDETONATOR])) {
    flags = 0x1227;
  }
  u8 *explosion = (u8 *)Detonate((nuvec_s *)(part + 0x88), flags, 0.75f);
  if (explosion != NULL) {
    u8 *who = *(u8 **)(part + 4);
    if (who != NULL) {
      u8 slot = who[0x24c];
      if (slot == 0 || slot == 1) {
        explosion[0x33] = slot;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00415f80
static f32 Unk_00415f80(f32 x) { return (f32)ceil((f64)x); }

// FUNCTION: LEGOBATMAN 0x00415fb0
static f32 Unk_00415fb0(f32 x) { return (f32)ceil((f64)x); }
