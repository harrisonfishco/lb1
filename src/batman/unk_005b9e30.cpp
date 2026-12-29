// batman/unk_005b9e30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/anim_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gamepads_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
// The rest of this TU is the Mac's Lever file (.. Levers_RegisterGizmo
// 0x5bb4f0, Lever_MoveCode); callbacks named by their RegisterGizmo slot.

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nulist.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00960044
f32 g_unk00960044 = 0.1441f;
// GLOBAL: LEGOBATMAN 0x00960048
i32 lever_gizmotype_id = -1;
// GLOBAL: LEGOBATMAN 0x0096004c
i32 g_unk0096004c = -1; // lever platform type
// GLOBAL: LEGOBATMAN 0x00960050
char *Lever_OutputName = "Down";
// GLOBAL: LEGOBATMAN 0x00ab07f4
GIZMOTYPES *gizmotypes = 0;
// GLOBAL: LEGOBATMAN 0x00ab07f8
u32 LEGO_AIPATHCNX_VARIANT_FLAG0 = 0;
// GLOBAL: LEGOBATMAN 0x00ab07fc
u32 LEGO_AIPATHCNX_VARIANT_FLAG1 = 0; // climb
// GLOBAL: LEGOBATMAN 0x00ab0800
u32 LEGO_AIPATHCNX_BLOCKAGE = 0;
// GLOBAL: LEGOBATMAN 0x00ab0804
u32 LEGO_AIPATHCNX_UNK1000000 = 0;
// GLOBAL: LEGOBATMAN 0x00ab0808
u32 g_unk00ab0808 = 0;
// GLOBAL: LEGOBATMAN 0x00ab080c
u32 LEGO_AIPATHCNX_WALLSHUFFLE = 0; // wall shuffle
// blockage
// GLOBAL: LEGOBATMAN 0x00ab0810
u32 LEGO_AIPATHCNX_JUMP = 0; // jump
// GLOBAL: LEGOBATMAN 0x00ab0814
u32 g_unk00ab0814 = 0; // glide
// GLOBAL: LEGOBATMAN 0x00ab0818
u32 LEGO_AIPATHCNX_FORGOODIES = 0;
// GLOBAL: LEGOBATMAN 0x00ab081c
u32 LEGO_AIPATHCNX_FORBADDIES = 0;
// GLOBAL: LEGOBATMAN 0x00ab0820
u32 LEGO_AIPATHCNX_BIGJUMP = 0;
// GLOBAL: LEGOBATMAN 0x00ab0824
u32 LEGO_AIPATHCNX_REQUIRESPERMISSION = 0;
// GLOBAL: LEGOBATMAN 0x00ab0828
u32 LEGO_AIPATHCNX_NO_DESTINATION_CHECK = 0;
// GLOBAL: LEGOBATMAN 0x00ab082c
u32 LEGO_AIPATHCNX_JUMP_NOW = 0;
// GLOBAL: LEGOBATMAN 0x00ab0830
u32 LEGO_AIPATHCNX_DONT_JUMP_NOW = 0;
// GLOBAL: LEGOBATMAN 0x00ab0834
u32 LEGO_AIPATHCNX_UNK2000000 = 0;
// GLOBAL: LEGOBATMAN 0x00ab0838
u32 g_unk00ab0838 = 0;
// GLOBAL: LEGOBATMAN 0x00ab083c
u32 LEGO_AIPATHCNX_UNK8 = 0;
// GLOBAL: LEGOBATMAN 0x00ab0840
i32 g_unk00ab0840 = 0;
// GLOBAL: LEGOBATMAN 0x00ab0844
i32 g_unk00ab0844 = 0;
// GLOBAL: LEGOBATMAN 0x00ab0848
f32 DrawBuildUpTime = 0.0f;

// FUNCTION: LEGOBATMAN 0x005b9e30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005b9e50
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b9ef0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005b9f00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct LEVER_s {
  u8 pad0[0x40];
  nuvec_s v40;     // 0x40
  nuvec_s v4c;     // 0x4c
  char name[0x10]; // 0x58
  nuvec_s pos68;   // 0x68
  f32 f74;         // 0x74
  f32 pull;        // 0x78
  f32 f7c;         // 0x7c
  f32 f80;         // 0x80
  f32 f84;         // 0x84
  u16 rot_y;       // 0x88
  u16 colour;      // 0x8a
  i16 plat;        // 0x8c, -1 = none
  u16 s8e;         // 0x8e
  u16 s90;         // 0x90
  u16 s92;         // 0x92
  union {
    struct {
      u16 b0 : 1;
      u16 being_pulled : 1; // 0x94 bit 1
      u16 goodie : 1;       // 0x94 bit 2
      u16 baddie : 1;       // 0x94 bit 3
      u16 visible : 1;      // 0x94 bit 4
      u16 b5 : 1;
      u16 b6 : 1;
      u16 active : 1; // 0x94 bit 7
      u16 b8 : 1;
      u16 b9 : 1;
      u16 b10 : 1;
      u16 b11 : 1;
      u16 b12 : 1;
      u16 b13 : 1;
    };
    u16 state; // 0x94
  };
  i16 s96;          // 0x96
  char colour_code; // 0x98
  u8 pad99[0xa0 - 0x99];
  nuhspecial_s special; // 0xa0
  f32 fac;              // 0xac
} LEVER;

typedef struct LEVERPROGRESS_s {
  u32 down[1];    // 0x00
  u32 active[1];  // 0x04
  u32 visible[1]; // 0x08
} LEVERPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
extern "C" void PlatOnOff(i32 index, i32 enabled);

// GLOBAL: LEGOBATMAN 0x00963200
extern i32 g_unk00963200[9]; // lever colour ids: y o r b g p w u l

// FUNCTION: LEGOBATMAN 0x005b9f20
static void Lever_SetColour(LEVER *lever) {
  if (lever->colour_code == 'r')
    lever->colour = g_unk00963200[2];
  else if (lever->colour_code == 'o')
    lever->colour = g_unk00963200[1];
  else if (lever->colour_code == 'y')
    lever->colour = g_unk00963200[0];
  else if (lever->colour_code == 'b')
    lever->colour = g_unk00963200[3];
  else if (lever->colour_code == 'g')
    lever->colour = g_unk00963200[4];
  else if (lever->colour_code == 'p')
    lever->colour = g_unk00963200[5];
  else if (lever->colour_code == 'w')
    lever->colour = g_unk00963200[6];
  else if (lever->colour_code == 'u')
    lever->colour = g_unk00963200[7];
  else if (lever->colour_code == 'l')
    lever->colour = g_unk00963200[8];
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005b9fd0
i32 Levers_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  char name[0x100];
  if (world->lever_count == 0) {
    i32 version = EdFileReadInt();
    world->lever_count = EdFileReadInt();
    for (i32 i = 0; i < world->lever_count; i++) {
      EdFileRead(world->levers[i].name, 0x10);
      EdFileReadNuVec(&world->levers[i].pos68);
      world->levers[i].rot_y = EdFileReadShort();
      world->levers[i].colour_code = EdFileReadChar();
      if (version >= 2)
        world->levers[i].b5 = EdFileReadChar() & 1;
      if (version >= 3)
        world->levers[i].f80 = EdFileReadFloat();
      else
        world->levers[i].f80 = 2.0f;
      if (version >= 4)
        world->levers[i].b8 = EdFileReadChar() & 1;
      else
        world->levers[i].b8 = 0;
      if (version >= 5) {
        EdFileReadNuVec(&world->levers[i].v4c);
        world->levers[i].f84 = EdFileReadFloat();
      } else {
        world->levers[i].v4c.x = world->levers[i].v4c.y = 0.0f;
        world->levers[i].v4c.z = -g_unk00960044;
        world->levers[i].f84 = 1.0f;
      }
      if (version >= 6)
        world->levers[i].b9 = EdFileReadChar() & 1;
      else
        world->levers[i].b9 = 0;
      if (version >= 7) {
        i32 len = EdFileReadChar();
        if (len != 0) {
          memset(name, 0, sizeof(name));
          EdFileRead(name, len);
          NuSpecialFind(world->current_gscn, &world->levers[i].special, name,
                        0);
          if (!NuSpecialExistsFn(&world->levers[i].special))
            memset(&world->levers[i].special, 0, sizeof(nuhspecial_s));
        }
      }
      if (version >= 8)
        world->levers[i].b13 = EdFileReadChar() & 1;
      else
        world->levers[i].b13 = 0;
      if (version >= 9) {
        world->levers[i].s96 = EdFileReadChar();
        if (EdFileReadChar())
          world->levers[i].s96 |= 0x40;
      } else {
        world->levers[i].s96 = 0;
      }
      world->levers[i].plat = -1;
    }
    return 1;
  }
  return 0;
}

extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

// FUNCTION: LEGOBATMAN 0x005ba330
void Levers_InitTerrain(WORLDINFO_s *world) {
  if (world->levers == NULL || g_unk0096004c == -1)
    return;
  for (i32 i = 0; i < world->lever_count; i++) {
    world->levers[i].plat = NewPlatPickupInst(&world->levers[i], g_unk0096004c);
    PlatInstRotate(world->levers[i].plat, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x005ba3b0
void *Levers_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->levers = NULL;
  world->lever_count = 0;
  if (world->current_level->max_levers > 0) {
    world->buffer_ptr.addr = (world->buffer_ptr.addr + 0xf) & ~0xf;
    world->levers = (LEVER *)world->buffer_ptr.void_ptr;
    world->buffer_ptr.addr += world->current_level->max_levers * sizeof(LEVER);
  }
  return world->levers;
}

// GLOBAL: LEGOBATMAN 0x00960540
extern i32 g_unk00960540;

// FUNCTION: LEGOBATMAN 0x005ba400
void Lever_Release(GameObject_s *obj) {
  if (obj->character_context == g_unk00960540 && obj->techno != NULL &&
      !((LEVER *)obj->techno)->being_pulled)
    ((LEVER *)obj->techno)->b0 = 0;
}

// FUNCTION: LEGOBATMAN 0x005ba430
void Lever_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL && gizmo->object != NULL) {
    LEVER *lever = (LEVER *)gizmo->object;
    lever->visible = visible != 0;
    if (lever->plat != -1)
      PlatOnOff(lever->plat, lever->visible);
  }
}

// FUNCTION: LEGOBATMAN 0x005ba490
i32 Lever_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
  if (gizmo != NULL && gizmo->object != NULL) {
    LEVER *lever = (LEVER *)gizmo->object;
    if (query & 1) {
      if (lever->active)
        return value;
      return value == 0;
    }
    lever->active = value == 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005ba4f0
void Lever_GetAbsTargetPos(LEVER *lever, nuvec_s *out) {
  if (lever != NULL && out != NULL) {
    nuvec_s t = lever->v40;
    t.y += 0.005f;
    *out = t;
  }
}

// FUNCTION: LEGOBATMAN 0x005ba530
LEVER *Lever_FindNearest(WORLDINFO_s *world, nuvec_s *pos, GameObject_s *obj,
                         f32 *out) {
  LEVER *nearest = NULL;
  f32 d;
  LEVER *lever = world->levers;
  f32 best = 1000000000.0f;
  for (i32 i = 0; i < world->lever_count; i++, lever++) {
    if (obj != NULL) {
      if (!lever->active || !lever->visible || (lever->state & 3) ||
          lever->pull != 0.0f || lever->v40.y == 2000000.0)
        continue;
      nuvec_s t;
      Lever_GetAbsTargetPos(lever, &t);
      d = NuVecDistSqr(pos, &t, NULL);
    } else {
      d = NuVecDistSqr(pos, &lever->pos68, NULL);
    }
    if (d < best) {
      best = d;
      nearest = lever;
    }
  }
  if (out != NULL)
    *out = best;
  return nearest;
}

// GLOBAL: LEGOBATMAN 0x009631f4
extern i32 g_unk009631f4; // lever animated special ids
// GLOBAL: LEGOBATMAN 0x009631f8
extern i32 g_unk009631f8;
// GLOBAL: LEGOBATMAN 0x009631fc
extern i32 g_unk009631fc; // base
// GLOBAL: LEGOBATMAN 0x00963224
extern i32 g_unk00963224; // ready
// GLOBAL: LEGOBATMAN 0x00963228
extern i32 g_unk00963228; // complete
// GLOBAL: LEGOBATMAN 0x0096322c
extern i32 g_unk0096322c; // incomplete
// GLOBAL: LEGOBATMAN 0x0096661c
extern i32 g_unk0096661c; // debris type
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 editor_active;

void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
extern "C" f32 NuAnimEndFrameOld(void *anim);
void EvalAnim(nuhspecial_s *sp, f32 frame, numtx_s *m, i32 a);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *sp, numtx_s *mtx, f32 alpha);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
struct APIDEBRISSYS_s;
struct nuvec_s;
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *pos, u16 rx, u16 rz,
                      f32 scale, f32 alpha, i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x005ba620
void Levers_Draw(void *world_ptr, void *unused, f32 dt) {
  static i32 anim_ids[2] = {g_unk009631f4, g_unk009631f8};
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  nuhspecial_s *special[2];
  nuinstanim_s *ia[2];
  f32 frames[2];
  numtx_s mtx_a;
  numtx_s mtx_b;
  numtx_s mtx_c;
  numtx_s mtx_d;
  nuvec_s pos;
  i32 i;

  if (!world->lev_objs[anim_ids[0]].active)
    return;
  LEVER *lever = world->levers;
  if (lever == NULL)
    return;

  NuFmod(GameTimer.time_elapsed, 5.0f);
  NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
  f32 ready_alpha =
      NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f) *
                        2.0f * 65536.0f)) *
          0.15f +
      0.85f;

  EnableShadowMapRendering(0);

  for (i = 0; i < 2; i++) {
    frames[i] = 0.0f;
    if (world->lev_objs[anim_ids[i]].active) {
      special[i] = &world->lev_objs[anim_ids[i]].special;
      ia[i] = NuSpecialGetInstAnim(special[i]);
      if (special[i] != NULL && ia[i] != NULL)
        frames[i] = NuAnimEndFrameOld(
            special[i]->scene->instance_animation_data[ia[i]->anim_ix]);
    } else {
      special[i] = NULL;
      ia[i] = NULL;
    }
  }

  for (i = 0; i < world->lever_count; i++, lever++) {
    if (editor_active == 0) {
      if (NuSpecialExistsFn(&lever->special)) {
        if (!NuSpecialGetVisibilityFn(&lever->special))
          continue;
      } else if (!(lever->state & 0x10)) {
        continue;
      }
    }

    if (special[0] != NULL) {
      if (ia[0] != NULL) {
        f32 frame;
        if (lever->pull > 0.0f) {
          if (lever->f7c > 0.0f)
            frame = 17.0f;
          else
            frame = lever->pull;
        } else {
          frame = 0.0f;
          if (lever->active && !(lever->state & 3)) {
            if (lever->f74 > 0.0f) {
              lever->f74 -= FRAMETIME;
              if (lever->f74 < 0.0f) {
                lever->f74 = 0.0f;
              } else {
                f32 wave = NuFabs(
                    NuCosApprox(-(i32)(-32768.0f * (lever->f74 / 0.15f))));
                frame = (1.0f - wave) * 1.5f + 1.0f;
              }
            } else if (qrand() < 0x800) {
              lever->f74 = 0.15f;
            }
          }
        }
        EvalAnim(special[0], frame, &mtx_a, 0);
        NuMtxMulVU0(&mtx_a, &mtx_a, (numtx_s *)lever);
        NuSpecialDrawAt(special[0], &mtx_a);
        if (special[1] != NULL && ia[1] != NULL) {
          nuvec_s v;
          v.x = v.y = 0.0f;
          v.z = 0.1143f;
          EvalAnim(special[1], frame, &mtx_b, 0);
          NuMtxTranslate(&mtx_b, &v);
          NuMtxMulVU0(&mtx_b, &mtx_b, (numtx_s *)lever);
          NuSpecialDrawAt(special[1], &mtx_b);
        }
      } else {
        NuMtxSetRotationX(&mtx_a, lever->s8e);
        NuMtxRotateY(&mtx_a, lever->rot_y);
        NuMtxTranslate(&mtx_a, &lever->pos68);
        NuSpecialDrawAt(special[0], &mtx_a);
      }
    }

    mtx_c = mtx_a;
    NuMtxSetRotationY(&mtx_d, lever->rot_y);
    NuMtxTranslate(&mtx_d, &lever->pos68);

    if (world->lev_objs[(i16)lever->colour].active)
      NuSpecialDrawAt(&world->lev_objs[(i16)lever->colour].special, &mtx_a);

    if (world->lev_objs[g_unk009631fc].active && !lever->b8)
      NuSpecialDrawAt(&world->lev_objs[g_unk009631fc].special,
                      (numtx_s *)lever);

    i32 status;
    if (lever->active) {
      status = g_unk00963228;
      if (!(lever->pull >= 0.6f))
        status = g_unk0096322c;
      if (!(lever->state & 3) && lever->pull == 0.0f) {
        if (world->lev_objs[g_unk00963224].active)
          NuSpecialDrawAtAlpha(&world->lev_objs[g_unk00963224].special, &mtx_c,
                               ready_alpha);
      }
    } else {
      status = g_unk0096322c;
      if (lever->pull == 0.0f && ParticlesPerSecond(0.5f, FRAMETIME) > 0)
        AddGameDebris(WORLD->debris_sys, g_unk0096661c, &lever->pos68);
    }

    if (world->lev_objs[status].active && !lever->b8)
      NuSpecialDrawAt(&world->lev_objs[status].special, &mtx_d);

    if (lever->fac > 0.0f) {
      Lever_GetAbsTargetPos(lever, &pos);
      FloorTarget_Draw(world, &pos, lever->s90, lever->s92, lever->fac, 1.0f,
                       -1, -1);
    }
  }

  ResetShadowMapRendering();
}

// FUNCTION: LEGOBATMAN 0x005babb0
i32 Levers_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_levers;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005babd0
void Levers_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->lever_count; i++) {
    if (NuStrLen(world->levers[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->levers[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x005bac40
char *Lever_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((LEVER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOBATMAN 0x005bac60
i32 Lever_FullyPulledDown(LEVER *lever) {
  if (lever->visible && lever->being_pulled && lever->pull >= 0.6f)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bac90
i32 Lever_BeingPulled(LEVER *lever) { return lever->being_pulled; }

// FUNCTION: LEGOBATMAN 0x005bacb0
i32 Lever_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  LEVER *lever = (LEVER *)gizmo->object;
  if ((lever->active && lever->visible) || b != 0) {
    switch (output) {
    case 0:
      if (Lever_FullyPulledDown(lever))
        return 1;
      break;
    case 1:
      if (lever->goodie && Lever_FullyPulledDown(lever))
        return 1;
      break;
    case 2:
      if (lever->baddie && Lever_FullyPulledDown(lever))
        return 1;
      break;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005bad20
char *Lever_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return Lever_OutputName;
  case 1:
    return "Down(Goodie)";
  case 2:
    return "Down(Baddie)";
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x005bad50
i32 Lever_GetNumOutputs(GIZMO *gizmo) { return 3; }

// FUNCTION: LEGOBATMAN 0x005bad60
void *Levers_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(LEVERPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x005bad80
void Levers_ClearProgress(void *world, void *progress_ptr) {
  LEVERPROGRESS *progress = (LEVERPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->down[0] = 0;
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005bada0
void Levers_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  LEVERPROGRESS *progress = (LEVERPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  progress->down[0] = 0;
  memset(progress->active, 0xff, 8);
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  LEVER *lever = (LEVER *)world->levers;
  if (lever == NULL)
    return;
  for (i32 i = 0; i < world->lever_count; i++, lever++) {
    if (i >= 32)
      break;
    i32 word = i / 32;
    u32 bit = 1 << (i & 31);
    if (lever->being_pulled && lever->pull >= 0.6f)
      progress->down[word] |= bit;
    if (!lever->visible)
      progress->visible[word] &= ~bit;
    if (!lever->active)
      progress->active[word] &= ~bit;
  }
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 ActivePlayerInRange(nuvec_s *position, f32 range_squared, f32 *out);

// FUNCTION: LEGOBATMAN 0x005bae50
i32 Levers_UpdateHint(void *hint) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  LEVER *lever = (LEVER *)world->levers;
  if (lever == NULL)
    return 0;
  for (i32 i = 0; i < world->lever_count; i++, lever++) {
    if (lever->active && lever->visible && !(lever->state & 3) &&
        lever->pull == 0.0f &&
        ActivePlayerInRange(&lever->v40, 0.4f * 0.4f, NULL))
      return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm; // C data in terrain.c (Mac: _ShadNorm)

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

#define LEVERABSTARGETPOS005BAED0(lever, out)                                  \
  {                                                                            \
    nuvec_s t = (lever)->v40;                                                  \
    t.y += 0.005f;                                                             \
    (out) = t;                                                                 \
  }

// FUNCTION: LEGOBATMAN 0x005baed0
static void Lever_NewPos(LEVER *lever, nuvec_s *pos) {
  nuvec_s p;
  lever->pos68 = *pos;
  lever->v40.x = lever->v40.y = 0.0f;
  lever->v40.z = g_unk00960044;
  NuVecRotateY(&lever->v40, &lever->v40, lever->rot_y + 0x8000);
  NuVecAdd(&lever->v40, &lever->v40, &lever->pos68);
  LEVERABSTARGETPOS005BAED0(lever, p);
  p.y = lever->pos68.y;
  lever->v40.y = GameShadow(NULL, &lever->v40, 0.2f, -1);
  lever->v4c.y = GameShadow(NULL, &p, 0.2f, -1);
  if (lever->v4c.y != 2000000.0) {
    lever->v4c.y += 0.005f;
    FindAnglesZX(&ShadNorm, &lever->s90, &lever->s92);
  }
  NuMtxSetRotationY((numtx_s *)lever, lever->rot_y);
  NuMtxTranslate((numtx_s *)lever, &lever->pos68);
}

// FUNCTION: LEGOBATMAN 0x005bafe0
static void Lever_Reset(LEVER *lever) {
  Lever_SetColour(lever);
  Lever_NewPos(lever, &lever->pos68);
  lever->state |= 0x90;
  lever->fac = 0.0f;
  lever->s8e = 0;
  if (!(lever->state & 2) || !(lever->state & 0x20)) {
    lever->state &= 0xe7b0;
    lever->pull = 0.0f;
    lever->f7c = 0.0f;
  }
  if (lever->plat != -1)
    PlatOnOff(lever->plat, lever->visible);
}

// FUNCTION: LEGOBATMAN 0x005bb060
void Lever_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL) {
    LEVER *lever = (LEVER *)gizmo->object;
    lever->active = active != 0;
    if (active)
      Lever_Reset(lever);
  }
}

// FUNCTION: LEGOBATMAN 0x005bb0a0
void Levers_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  LEVER *lever = (LEVER *)world->levers;
  if (lever == NULL)
    return;
  LEVERPROGRESS *progress = (LEVERPROGRESS *)progress_ptr;
  for (i32 i = 0; i < world->lever_count; i++, lever++) {
    Lever_Reset(lever);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (progress->down[word] & bit) {
        lever->being_pulled = 1;
        lever->pull = 49.0f;
        lever->s8e = 0x8000;
      }
      lever->visible = (progress->visible[word] & bit) != 0;
      lever->active = (progress->active[word] & bit) != 0;
      if (lever->plat != -1)
        PlatOnOff(lever->plat, lever->visible);
    }
  }
}

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
f32 SeekLinearF(f32 current, f32 target, f32 step);

// FUNCTION: LEGOBATMAN 0x005bb1a0
void Levers_Update(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  nuvec_s p;
  LEVER *lever = world->levers;
  if (lever == NULL)
    return;
  for (i32 i = 0; i < world->lever_count; i++, lever++) {
    if (NuSpecialExistsFn(&lever->special))
      Lever_NewPos(lever, NuSpecialGetDrawPos(&lever->special));
    if ((lever->state & 0x2000) && lever->active) {
      LEVERABSTARGETPOS005BAED0(lever, p);
      p.y = lever->pos68.y;
      lever->v4c.y = GameShadow(NULL, &p, 0.25f, -1);
      if (lever->v4c.y != 2000000.0) {
        lever->v4c.y += 0.005f;
        FindAnglesZX(&ShadNorm, &lever->s90, &lever->s92);
      }
    }
    if (lever->being_pulled || (lever->state & 0x1800)) {
      if (!lever->being_pulled)
        lever->being_pulled = 1;
      if (lever->f7c > 0.0f) {
        if ((lever->f7c -= FRAMETIME) <= 0.0f) {
          GameAudio_PlaySfx(0x93, &lever->pos68, 0, 0);
          lever->f7c = 0.0f;
          lever->state = (lever->state & ~0x800) | 0x1040;
        }
      } else if (!lever->b6 && !(lever->state & 0x1000)) {
        if (lever->pull < 17.0f) {
          if (lever->pull == 0.0f)
            GameAudio_PlaySfx(0x94, &lever->pos68, 0, 0);
          if ((lever->pull += FRAMETIME * 30.0f) >= 17.0f) {
            lever->pull = 17.0f;
            if (lever->b5)
              lever->f7c = lever->f80 + 0.001f;
          }
        }
      } else {
        if (!lever->b6)
          lever->b6 = 1;
        if ((lever->pull += FRAMETIME * 30.0f) >= 49.0f) {
          lever->state &= 0xefb0;
          lever->pull = 0.0f;
          lever->f7c = 0.0f;
          lever->f74 = 0.0f;
        }
      }
      lever->s8e = (u16)(lever->pull / 0.6f * -32768.0f);
    } else if (!lever->b0) {
      lever->s8e = 0;
    }
    f32 target;
    if (editor_active != 0 || (lever->active && lever->visible &&
                               !(lever->state & 3) && lever->pull == 0.0f))
      target = 1.0f;
    else
      target = 0.0f;
    if (lever->fac != target)
      lever->fac = SeekLinearF(lever->fac, target, FRAMETIME * 4.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x005bb4f0
ADDGIZMOTYPE *Levers_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00960100
  static char *name = "Lever";
  // GLOBAL: LEGOBATMAN 0x00ab0778
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(LEVERPROGRESS);
  addtype.fns.get_max_gizmos_fn = Levers_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Levers_AddGizmos;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = Levers_Update;
  addtype.fns.draw_fn = Levers_Draw;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = Lever_GetGizmoName;
  addtype.fns.get_output_fn = Lever_GetOutput;
  addtype.fns.get_output_name_fn = Lever_GetOutputName;
  addtype.fns.get_num_outputs_fn = Lever_GetNumOutputs;
  addtype.fns.activate_fn = Lever_Activate;
  addtype.fns.activate_rev_fn = Lever_ActivateRev;
  addtype.fns.set_visibility_fn = Lever_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = Levers_AllocateProgressData;
  addtype.fns.clear_progress_fn = Levers_ClearProgress;
  addtype.fns.store_progress_fn = Levers_StoreProgress;
  addtype.fns.reset_fn = Levers_Reset;
  addtype.fns.reserve_buffer_space_fn = Levers_ReserveBufferSpace;
  addtype.fns.load_fn = Levers_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  lever_gizmotype_id = type_id;
  return &addtype;
}

// The GameObject_s fields Lever_MoveCode uses that gameobject_unk.h lacks.
typedef struct LEVERUSER_s {
  u8 pad0[8];
  u8 anim_packet[1]; // 0x08
  u8 pad9[0x50 - 9];
  Unk_GameObject50 *model;      // 0x50
  Unk_GameObject54 *model_data; // 0x54
  u8 pad58[0x5a - 0x58];
  i16 rot_y; // 0x5a
  u8 pad5c[0x19c - 0x5c];
  nuvec_s lower_pos; // 0x19c
  u8 pad1a8[0x1dc - 0x1a8];
  f32 radius; // 0x1dc
  u8 pad1e0[0x1fc - 0x1e0];
  u8 b1fc; // 0x1fc
  u8 pad1fd[0x24d - 0x1fd];
  i8 b24d; // 0x24d
  u8 pad24e[0x988 - 0x24e];
  f32 f988; // 0x988
  f32 f98c; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 f998; // 0x998
  u8 pad99c[0x9bc - 0x99c];
  LEVER *lever; // 0x9bc
  u8 pad9c0[0x9c4 - 0x9c0];
  void *p9c4; // 0x9c4
  u8 pad9c8[0x9d0 - 0x9c8];
  i16 anim; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  char context; // 0x9db
  u8 pad9dc[0x9e4 - 0x9dc];
  u32 flags9e4; // 0x9e4
  u8 pad9e8[0xb18 - 0x9e8];
  NULISTHDR items; // 0xb18
  u8 padb20[0xb64 - 0xb20];
  void *pb64; // 0xb64
  u8 padb68[0xb82 - 0xb68];
  u8 bb82; // 0xb82
  u8 padb83[0x112c - 0xb83];
  GAMEPAD_s *pad; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  u8 *p1144; // 0x1144
  u8 pad1148[0x1420 - 0x1148];
  u8 b1420; // 0x1420
  u8 pad1421[0x15b0 - 0x1421];
  i16 character_id; // 0x15b0
} LEVERUSER;

// GLOBAL: LEGOBATMAN 0x00961a44
extern i16 g_unk00961a44; // lever pull anim
// GLOBAL: LEGOBATMAN 0x009605c0
extern i32 g_unk009605c0;
// GLOBAL: LEGOBATMAN 0x0095f730
extern u32 g_unk0095f730; // special button
// GLOBAL: LEGOBATMAN 0x00960e08
extern i32 g_unk00960e08;

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
i32 ObjHitObj(GameObject_s *a, GameObject_s *obj, i32 b, i32 c, i32 d, i32 e);
i32 NetCharMatches(struct NetCharView *p, i32 v);
i32 ObjLandReady(GameObject_s *obj);
NULISTLNK *NuListGetHead(NULISTHDR *list);
bool IsUnk0062bf50Clear(struct Unk0062bf50 *p, i32 item);
void FUN_0062c880(char *obj, int a, int b);
struct LEVER_s *Unk0062c340_Func(struct Unk0062c340 *p);
void Hint_SetComplete(i32 hint);

// FUNCTION: LEGOBATMAN 0x005bb620
void Lever_MoveCode(WORLDINFO_s *world, GameObject_s *object) {
  LEVERUSER *obj = (LEVERUSER *)object;
  f32 distance = 1000000000.0f;
  if (obj->context == g_unk00960540) {
    obj->f988 += FRAMETIME;
    if (obj->f988 > 1.0f)
      obj->f988 = 1.0f;
    i32 done = 0;
    obj->f98c += FRAMETIME;
    if (obj->f98c >= obj->f998) {
      obj->context = -1;
      if (obj->flags9e4 & 0x40)
        return;
    } else {
      if (obj->flags9e4 & 0x40)
        return;
      if (((void **)obj->model->p0c)[obj->anim] != NULL) {
        f32 end = AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->anim, 0);
        if (end > 0.0f) {
          f32 *playing =
              AnimPlaying((ANIMPACKET_s *)obj->anim_packet, obj->anim, 1, 0);
          if (playing != NULL && *playing >= end)
            done = 1;
        }
      }
      if (obj->lever != NULL) {
        if (obj->lever->s96 & 1) {
          if (obj->p1144 == NULL || !(obj->p1144[0x14] & 1)) {
            Lever_Reset(obj->lever);
            obj->context = -1;
            ObjHitObj(NULL, (GameObject_s *)obj, 1, 0, 0, 1);
          }
        }
      } else if (obj->f98c >= 0.25f) {
        done = 1;
      }
      if (!done)
        return;
    }
    if (obj->model_data->model_flags & 4)
      obj->lever->baddie = 1;
    else if (!(obj->model_data->model_flags & 0x200))
      obj->lever->goodie = 1;
    obj->lever->state |= 0x800;
    obj->flags9e4 |= 0x40;
    return;
  }
  if (g_unk00961a44 == -1)
    return;
  if (((void **)obj->model->p0c)[g_unk00961a44] == NULL)
    return;
  if (obj->b24d == 0)
    return;
  if (obj->context == g_unk009605c0)
    return;
  if (!ObjLandReady((GameObject_s *)obj) &&
      !NetCharMatches((struct NetCharView *)obj, g_unk00960540))
    return;
  if (!(obj->b1fc & 0x80) && obj->b1420 != 10)
    return;
  if (!(obj->model_data->p24->flags148 & 0x80000000)) {
    NULISTLNK *head = NuListGetHead(&obj->items);
    if (head != NULL && ((u8 *)head)[0x26] == 2)
      return;
  }
  LEVER *lever;
  if (((i32 (*)(void *, i32))IsUnk0062bf50Clear)(obj, 0x1d)) {
    lever = Lever_FindNearest(world, &obj->lower_pos, object, &distance);
    if (lever != NULL) {
      f32 range = (obj->radius + 0.25f) * lever->f84;
      range = range * range;
      if (distance < range)
        FUN_0062c880((char *)obj, (i32)lever, 0x1d);
    }
  }
  if (obj->b1420 != 10) {
    lever = NULL;
    if (obj->pb64 != NULL && obj->bb82 == 0x1d)
      lever = (LEVER *)Unk0062c340_Func((struct Unk0062c340 *)obj);
  }
  if (NetCharMatches((struct NetCharView *)obj, g_unk00960540)) {
    obj->f98c -= FRAMETIME;
    if (obj->f98c <= 0.0f) {
      obj->context = -1;
      obj->p9c4 = NULL;
    }
  }
  if (lever == NULL)
    return;
  if (!(obj->pad->buttons_pressed & g_unk0095f730) &&
      !NetCharMatches((struct NetCharView *)obj, g_unk00960540))
    return;
  obj->context = g_unk00960540;
  obj->lever = lever;
  obj->anim = g_unk00961a44;
  obj->f98c = 0.0f;
  obj->f988 = 0.0f;
  obj->f998 = AnimDuration(obj->character_id, obj->anim, 0.0f, 0.0f, 1);
  if (obj->f998 <= 0.0f)
    obj->f998 = 1.0f;
  obj->flags9e4 &= ~0x40;
  obj->rot_y = obj->lever->rot_y;
  obj->lever->state |= 1;
  obj->lever->pull = 0.0f;
  obj->lever->f7c = 0.0f;
  if (obj->b1fc & 0x80)
    Hint_SetComplete(g_unk00960e08);
}

// FUNCTION: LEGOBATMAN 0x005bba50
void Unk_005bba50(void) {}

// FUNCTION: LEGOBATMAN 0x005bba60
void Unk_005bba60(void) {}
