// gameapi/unk_00642380.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include <stdio.h>
// GLOBAL: LEGOBATMAN 0x009665e4
extern i32 g_unk009665e4;
// GLOBAL: LEGOBATMAN 0x009665e8
extern i32 g_unk009665e8;
// GLOBAL: LEGOBATMAN 0x009665ec
extern i32 DEBPAGE_AREA;

// FUNCTION: LEGOBATMAN 0x00642380
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
extern f32 FRAMETIME;

i32 NuFileExists(char *name);

struct NUGSCN_s;
i32 edppLoadPage(char *path, i8 a, NUGSCN_s *scene);
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count,
                               i32 flags, char **names, i32 page);

// FUNCTION: LEGOBATMAN 0x006423a0
void Particles_Load(WORLDINFO_s *world, char **debris_name, i32 count,
                    i32 flags) {
  char path[0x100];

  world->page_pp = -1;
  sprintf(path, "%s.ptl", world->config_file);
  if (NuFileExists(path) != 0) {
    world->page_pp = edppLoadPage(path, 1, (NUGSCN_s *)world->scn140);
  }

  world->p138 =
      ((void *(*)(variptr_u *, variptr_u *, i32, i32, char **,
                  i32))InitGameDebris)(&world->buf104, &world->bufEnd108, count,
                                       flags, debris_name, world->page_pp);
}

extern "C" void PlatOnOff(i32 index, i32 enabled);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void PlayGruntSfx(GameObject_s *object);

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
  u32 pad0[0x58 / 4];
  nuvec_s pos; // 0x58
  u32 pad64[(0xa0 - 0x64) / 4];
  u32 flags; // 0xa0
  u32 pada4[(0x10c - 0xa4) / 4];
  u16 pad10c;
  i16 platform; // 0x10e
  u32 pad110[(0x120 - 0x110) / 4];
  u16 pad120;
  u16 flags122; // 0x122
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

void edppClearPage(i8);

void edppStopPage(i8);

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOBATMAN 0x00642460
void Particles_LoadAreaPage(char *path) {
  DEBPAGE_AREA = -1;
  if (NuFileExists(path) != 0) {
    DEBPAGE_AREA = edppLoadPage(path, 1, 0);
  }
}

// from saga-pc legoapi/particles.cpp
// FUNCTION: LEGOBATMAN 0x00642490
void Particles_DumpAreaPage() {
  if (DEBPAGE_AREA != -1) {
    edppStopPage((i8)(DEBPAGE_AREA));
    edppClearPage((i8)(DEBPAGE_AREA));
    DEBPAGE_AREA = -1;
  }
}

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
extern void DebrisStatusAlwaysOn(i32 *handle);
extern void DebrisStatusAlwaysOff(i32 *handle);
struct WORLDINFO_s *WorldInfo_CurrentlyActive(void);
struct UnkWorldPage {
  char pad0[0x2adc];
  u8 page; // 0x2adc
};

struct UnkWorldPage2 {
  char pad0[0x2adc];
  u8 page;
  char pad1[7];
  i32 startPage;
};
void FUN_005818d0(i32 v);
void SetUnk00a28cd0(i32 v);
extern "C" void edanimStartPage(i32 page);

// FUNCTION: LEGOBATMAN 0x006424c0
void FUN_006424c0(UnkWorldPage2 *w) {
  if (DEBPAGE_AREA != -1) {
    FUN_005818d0(DEBPAGE_AREA);
  }
  if (*(i32 *)&w->page != -1) {
    FUN_005818d0(w->page);
  }
  SetUnk00a28cd0(1);
  if (w->startPage >= 0) {
    edanimStartPage(w->startPage);
  }
}

extern "C" void edanimStopPage(i32 page);
void edppStopPage(i8 page);
void DebFreeAllCreatedEffects(void);

// FUNCTION: LEGOBATMAN 0x00642510
void FUN_00642510(UnkWorldPage2 *w) {
  if (w->startPage != -1) {
    edanimStopPage(w->startPage);
  }
  if (*(i32 *)&w->page != -1) {
    edppStopPage(w->page);
  }
  if (g_unk009665e8 != -1) {
    edppStopPage(g_unk009665e8);
  }
  if (g_unk009665e4 != -1) {
    edppStopPage(g_unk009665e4);
  }
  if (DEBPAGE_AREA != -1) {
    edppStopPage(DEBPAGE_AREA);
  }
  DebFreeAllCreatedEffects();
}

// FUNCTION: LEGOBATMAN 0x00642590
void Particles_SetDebrisAlwaysOn(char *name, i32 on) {
  i32 handle = LookupDebrisEffectPageOnly(
      name, ((UnkWorldPage *)WorldInfo_CurrentlyActive())->page);
  if (handle != -1) {
    if (on != 0)
      DebrisStatusAlwaysOn(&handle);
    else
      DebrisStatusAlwaysOff(&handle);
  }
}

struct Unk6425e0Fx {
  char pad0[8];
  i32 (*effects)[5];
};
struct Unk6425e0P138 {
  char pad0[8];
  i32 *effects;
};
struct Unk6425e0Obj {
  char pad0[0x12c];
  struct {
    char pad0[0x64];
    u32 flags;
  } *p12c;
  char pad1[8];
  Unk6425e0P138 *p138;
};
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);

// FUNCTION: LEGOBATMAN 0x006425e0
void FUN_006425e0(Unk6425e0Obj *o, i32 i) {
  if (o->p12c->flags & 0x4000) {
    f32 t[3];
    ((u32 *)t)[0] = ((u32 *)&GameCam->position)[0];
    ((u32 *)t)[1] = ((u32 *)&GameCam->position)[1];
    ((u32 *)t)[2] = ((u32 *)&GameCam->position)[2];
    t[0] = GameCam->dir.x * 2.0 + t[0];
    t[1] = GameCam->dir.y * 2.0 + t[1];
    t[2] = GameCam->dir.z * 2.0 + t[2];
    AddVariableShotDebrisEffectTimed1(o->p138->effects[i * 5], (nuvec_s *)t,
                                      0x3c, FRAMETIME, 0, 0, 0);
  }
}
