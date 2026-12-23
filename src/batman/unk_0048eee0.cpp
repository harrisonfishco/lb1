// batman/unk_0048eee0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gizmo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"

// FUNCTION: LEGOBATMAN 0x0048eee0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0048efa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0048eee0(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

// The rest of this TU is the Mac's GizPanel file (GizPanel_Load ..
// GizPanel_MoveCode); callbacks named by their GizPanel_RegisterGizmo slot.

#include "../gameapi/area_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct GIZPANEL_s {
  u8 pad0[0x40];
  char name[0x10];  // 0x40
  nuvec_s position; // 0x50
  u16 y_rotation;   // 0x5c
  u8 pad5e[0x61 - 0x5e];
  u8 model_variant;       // 0x61
  u8 b62_0 : 1;           // 0x62
  u8 output : 1;          // 0x62 bit 1
  u8 b62_2 : 1;           // 0x62 bit 2
  u8 b62_3 : 1;           // 0x62 bit 3
  u8 b62_4 : 1;           // 0x62 bit 4
  u8 hide_base : 1;       // 0x62 bit 5
  u8 hide_target : 1;     // 0x62 bit 6
  u8 baddie : 1;          // 0x62 bit 7
  u8 alt_model : 1;       // 0x63
  u8 no_shadow_reset : 1; // 0x63 bit 1
  u8 legacy : 1;          // 0x63 bit 2
  u8 pad64[0x70 - 0x64];
  nuvec_s target_offset; // 0x70
  u16 arm_pitch;         // 0x7c
  u16 arm_roll;          // 0x7e
  u16 arm_x_rotation;    // 0x80
  u16 target_pitch;      // 0x82
  u16 target_roll;       // 0x84
  i16 platform_id;       // 0x86
  f32 activation_time;   // 0x88
  f32 target_scale;      // 0x8c
  f32 anim_time;         // 0x90
} GIZPANEL;

typedef struct GIZPANELSYS_s {
  i32 count;        // 0x00
  GIZPANEL *panels; // 0x04
} GIZPANELSYS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

extern "C" i32 DeletePlatinst(i32 index);
extern "C" i32 NewPlatPickupInst(void *object, i32 type);
extern "C" void PlatInstRotate(i32 id, i32 rotate);

// FUNCTION: LEGOBATMAN 0x0048efd0
static void GizPanel_CreateTerrain(GIZPANEL *panel) {
  if (panel == NULL)
    return;
  if (panel->platform_id != -1)
    DeletePlatinst(panel->platform_id);
  if (panel->model_variant == 0)
    panel->platform_id = NewPlatPickupInst(panel, 7);
  PlatInstRotate(panel->platform_id, 1);
}

extern "C" i32 EdFileReadInt(void);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" char EdFileReadChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

struct Unk0048f030World {
  char pad0[0x51e4];
  GIZPANELSYS *panels;
};

// FUNCTION: LEGOBATMAN 0x0048f030
void FUN_0048f030(Unk0048f030World *w) {
  if (w->panels != 0) {
    for (i32 i = 0; i < w->panels->count; i++) {
      w->panels->panels[i].platform_id = -1;
      GIZPANEL *p = &w->panels->panels[i];
      if (p != 0) {
        if (p->platform_id != -1)
          DeletePlatinst(p->platform_id);
        if (p->model_variant == 0)
          p->platform_id = NewPlatPickupInst(p, 7);
        PlatInstRotate(p->platform_id, 1);
      }
    }
  }
}

struct Unk0048f100Obj {
  char pad0[0x50];
  nuvec_s pos; // 0x50
};

// FUNCTION: LEGOBATMAN 0x0048f100
static __declspec(noinline) void Unk_0048f100(Unk0048f100Obj *obj,
                                              nuvec_s *out) {
  *out = obj->pos;
}

// Keeps Unk_0048f100 alive and static: it has no direct caller in the exe.
void Unk_InlineUser_0048f100(nuvec_s *out, Unk0048f100Obj *obj) {
  Unk_0048f100(obj, out);
}

// FUNCTION: LEGOBATMAN 0x0048f120
i32 GizPanels_Load(void *world_pointer, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
  GIZPANELSYS *system;
  i32 version;
  i32 index;
  i32 length;
  u8 value;
  if (world == NULL || world->gizpanel_sys == NULL) {
    return 0;
  }
  system = world->gizpanel_sys;
  if (world->gizpanel_sys->count == 0) {
    version = EdFileReadInt();
    system->count = EdFileReadInt();
    for (index = 0; index < system->count; ++index) {
      length = EdFileReadInt();
      EdFileRead(system->panels[index].name, length);
      EdFileReadNuVec(&system->panels[index].position);
      system->panels[index].y_rotation = EdFileReadUnsignedShort();
      value = (u8)EdFileReadChar();
      system->panels[index].model_variant = value;
      if (version >= 3) {
        value = (u8)EdFileReadChar();
        system->panels[index].hide_base = value & 1;
      }
      if (version >= 4) {
        EdFileReadNuVec(&system->panels[index].target_offset);
        system->panels[index].target_scale = EdFileReadFloat();
      } else {
        system->panels[index].target_offset.y = 0.0f;
        system->panels[index].target_offset.x = 0.0f;
        system->panels[index].target_offset.z = -0.4f;
        system->panels[index].target_scale = 1.0f;
      }
      if (version >= 5) {
        value = (u8)EdFileReadChar();
        system->panels[index].hide_target = value & 1;
      }
      if (version >= 6) {
        value = (u8)EdFileReadChar();
        system->panels[index].baddie = value & 1;
        value = (u8)EdFileReadChar();
        system->panels[index].alt_model = value & 1;
      }
      if (version >= 7) {
        value = (u8)EdFileReadChar();
        system->panels[index].no_shadow_reset = value & 1;
      }
      if (version >= 8) {
        value = (u8)EdFileReadChar();
        system->panels[index].legacy = value != 0;
      } else {
        system->panels[index].legacy = 0;
      }
    }
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0048f340
void *GizPanels_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->gizpanel_sys = NULL;
  if (world->current_level->max_gizpanels > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->gizpanel_sys = (GIZPANELSYS *)world->buf104.void_ptr;
    world->buf104.addr += sizeof(GIZPANELSYS);
    memset(world->gizpanel_sys, 0, sizeof(GIZPANELSYS));
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->gizpanel_sys->panels = (GIZPANEL *)world->buf104.void_ptr;
    world->buf104.addr +=
        world->current_level->max_gizpanels * sizeof(GIZPANEL);
    memset(world->gizpanel_sys->panels, 0,
           world->current_level->max_gizpanels * sizeof(GIZPANEL));
  }
  return world->gizpanel_sys;
}

// FUNCTION: LEGOBATMAN 0x0048f410
void GizPanel_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo == NULL || gizmo->object == NULL)
    return;
  GIZPANEL *panel = (GIZPANEL *)gizmo->object;
  i32 was_visible = panel->b62_2;
  panel->b62_2 = visible != 0;
  if (panel->b62_2 && !was_visible)
    GizPanel_CreateTerrain(panel);
  else if (!panel->b62_2 && was_visible)
    DeletePlatinst(panel->platform_id);
}

#include "../nu2api/numath/numtx.h"

// TCS layout, from saga-pc legoapi/gizmos/object/hatmachine.h
struct HATMACHINE {       // size 0xa0
  NUMTX matrix;           // 0x00
  char name[16];          // 0x40
  NUVEC position;         // 0x50
  u16 yaw;                // 0x5c
  u8 configured_hat;      // 0x5e
  u8 displayed_hat;       // 0x5f
  i8 animation_state;     // 0x60
  u8 model_letter;        // 0x61
  i8 model_special_index; // 0x62

  union { // size 0x1
    u8 flags;

    struct {                      // size 0x1
      u8 state_bit0 : 1;          // 0x63:0
      u8 state_bit1 : 1;          // 0x63:1
      u8 visible : 1;             // 0x63:2
      u8 enabled : 1;             // 0x63:3
      u8 reserved_state_bits : 4; // 0x63:4
    };
  }; // 0x63

  NUVEC player_position; // 0x64
  NUVEC target_offset;   // 0x70
  u16 terrain_pitch;     // 0x7c
  u16 terrain_roll;      // 0x7e
  i16 platform_id;       // 0x80
  u16 reserved_82;       // 0x82
  f32 hat_delay;         // 0x84
  f32 state_duration;    // 0x88
  f32 state_elapsed;     // 0x8c
  f32 scale;             // 0x90
  f32 animation_time;    // 0x94
  f32 idle_bounce_timer; // 0x98
  u8 reserved_9c[4];     // 0x9c
};

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

// from saga-pc legogame/hatmachine.cpp
// FUNCTION: LEGOBATMAN 0x0048f490
extern "C" void Hat_GetAbsTargetPos(HATMACHINE *machine, NUVEC *position) {
  if (machine != NULL && position != NULL) {
    NUVEC offset = machine->target_offset;
    NuVecRotateY(&offset, &offset, machine->yaw);
    offset.x += machine->position.x;
    offset.z += machine->position.z;
    *position = offset;
  }
}

struct SwObjFlags {
  char pad0[0x150];
  u8 flags;
};
struct SwObjInner {
  char pad0[0x24];
  SwObjFlags *f;
};
struct SwObj {
  char pad0[0x54];
  SwObjInner *inner;
};
struct SwOther {
  char pad0[0x61];
  u8 f61;
};
extern "C++" i32 SuperWeirdo(void *object);

// FUNCTION: LEGOBATMAN 0x0048f520
i32 Unk_ObjectWeirdTest(SwObj *obj, SwOther *other) {
  if (other != 0 && obj != 0) {
    if (SuperWeirdo(obj) != 0) {
      return 1;
    }
    if (other->f61 == 0 && (obj->inner->f->flags & 1)) {
      return 1;
    }
  }
  return 0;
}

struct GizPanelModelInfo {
  i32 special_idx; // 0x00
  u8 pad4[0x2c - 4];
  char *use_sfx; // 0x2c
  char *sfx;     // 0x30
  u8 pad34[0x3c - 0x34];
};
struct GizPanelPlayerData {
  u8 pad0[0x22b];
  u8 b22b; // 0x22b
};
struct GizPanelPlayerChar {
  u8 pad0[0x24];
  GizPanelPlayerData *data; // 0x24
};
struct GizPanelPlayer {
  u8 pad0[0x54];
  GizPanelPlayerChar *character; // 0x54
  u8 pad58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  u8 pad68[0x80 - 0x68];
  nuvec_s coll_pos; // 0x80
  u8 pad8c[0x1dc - 0x8c];
  f32 f1dc; // 0x1dc
  u8 pad1e0[0x1fc - 0x1e0];
  u32 flags; // 0x1fc
  u8 pad200[0x257 - 0x200];
  u8 dead; // 0x257
};
struct nuinstanim_s;
struct nuhspecial_s;
// GLOBAL: LEGOBATMAN 0x0093e71c
extern GizPanelModelInfo g_unk0093e71c[];
// GLOBAL: LEGOBATMAN 0x0093e74c
extern char *g_unk0093e74c;
extern GizPanelPlayer *Player[8];
struct nugscn_s;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00960e90
extern i32 g_unk00960e90;
extern f32 FRAMETIME;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene, nuinstanim_s *anim);
void Hint_SetComplete(i32 id);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
void FindAnglesXY(nuvec_s *direction, u16 *x_rotation, u16 *y_rotation);
u16 SeekRot(u16 current, u16 target, f32 rate);
void PlaySfx(char *name, nuvec_s *position);

struct HatFindPanel {
  char pad0[0x40];
  char name[0x21]; // 0x40
  u8 f61;          // 0x61
  u8 flags;        // 0x62
  char pad63[5];
  f32 f68;
  char pad6c[0x8c - 0x6c];
  f32 f8c; // 0x8c
  char pad90[0x94 - 0x90];
};
struct HatFindSys {
  i32 count;
  HatFindPanel *panels;
};
struct HatFindWorld {
  char pad0[0x51e4];
  HatFindSys *sys;
};
extern f32 g_unk00851344;
extern const f64 g_unk00851338;
extern "C" i32 Unk_ObjectWeirdTest(void *obj, void *other);

// FUNCTION: LEGOBATMAN 0x0048f580
HatFindPanel *FUN_0048f580(HatFindWorld *world, const char *name) {
  if (world == NULL || world->sys == NULL) {
    return NULL;
  }
  HatFindPanel *panel = world->sys->panels;
  for (i32 i = 0; i < world->sys->count; i++, panel++) {
    if (NuStrICmp(panel->name, name) == 0) {
      return panel;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0048f5f0
HatFindPanel *FUN_0048f5f0(HatFindWorld *world, nuvec_s *pos, void *obj,
                           f32 *out_dist, i32 check) {
  f32 best = g_unk00851344;
  HatFindPanel *result = NULL;
  if (world != NULL && world->sys != NULL) {
    for (i32 i = 0; i < world->sys->count; i++) {
      HatFindPanel *p = &world->sys->panels[i];
      f32 d;
      if (obj != NULL) {
        if ((p->flags & 8) && (p->flags & 4) && !(p->flags & 3) &&
            p->f68 != g_unk00851338 &&
            (!check || Unk_ObjectWeirdTest(obj, p) != 0)) {
          nuvec_s target;
          ((void (*)(HATMACHINE *, nuvec_s *, i32))Hat_GetAbsTargetPos)(
              (HATMACHINE *)p, &target, 0);
          d = NuVecDistSqr(pos, &target, 0);
        } else {
          continue;
        }
      } else {
        d = NuVecDistSqr(pos, (nuvec_s *)((char *)p + 0x50), 0);
      }
      if (d < best) {
        best = d;
        result = p;
      }
    }
    if (out_dist != NULL) {
      *out_dist = best;
    }
    return result;
  }
  return NULL;
}

static inline nuvec_s *PanelGetTrackingPosition(GIZPANEL *panel,
                                                nuvec_s *position) {
  *position = panel->position;
  return position;
}

// FUNCTION: LEGOBATMAN 0x0048f750
void GizPanel_Update(void *world_pointer, void *unused, f32 delta_time) {
  nuvec_s position;
  nuvec_s direction;
  u16 target_x;
  u16 target_y;
  WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
  GIZPANELSYS *system = world->gizpanel_sys;
  GizPanelPlayer *nearest_player = NULL;
  nuvec_s nearest_direction;
  i32 index;
  if (system == NULL) {
    return;
  }
  for (index = 0; index < system->count; ++index) {
    GIZPANEL *panel = &system->panels[index];
    if (panel->b62_0 || panel->output) {
      i32 idx = g_unk0093e71c[panel->model_variant].special_idx;
      if (idx != -1) {
        if (world->lev_objs[idx].active != 0) {
          nuhspecial_s *sp = &world->lev_objs[idx].special;
          nuinstanim_s *anim = NuSpecialGetInstAnim(sp);
          if (anim != NULL) {
            f32 end = NuGScnInstanceAnimEndFrame(things_scene, anim);
            f32 t = *(f32 *)((u8 *)anim + 0x40) * delta_time * 30.0 +
                    panel->anim_time;
            panel->anim_time = t;
            if (end < t) {
              panel->anim_time = 1.0f;
            }
            Hint_SetComplete(g_unk00960e90);
          }
        }
      }
    }
    if (panel->b62_3) {
      f32 nearest_distance = 1000000000.0f;
      f32 maximum_distance;
      i32 player_index;
      nearest_player = NULL;
      maximum_distance = panel->b62_4 ? 1.21f : 0.80999994f;
      for (player_index = 0; player_index < 8; ++player_index) {
        GizPanelPlayer *player = Player[player_index];
        if (player != NULL && (player->flags & 0x1000) != 0 &&
            player->dead == 0) {
          f32 distance;
          PanelGetTrackingPosition(panel, &position);
          distance = NuVecDistSqr(&position, &player->coll_pos, &direction);
          if (distance < nearest_distance && distance < maximum_distance) {
            nearest_distance = distance;
            nearest_direction = direction;
            nearest_player = Player[player_index];
          }
        }
      }
    }
    if (panel->output) {
      PlaySfx((&g_unk0093e74c)[panel->model_variant * 15], &panel->position);
    }
    if (nearest_player != NULL) {
      u16 previous_x = panel->arm_pitch;
      u16 previous_y = panel->arm_roll;
      FindAnglesXY(&nearest_direction, &target_x, &target_y);
      target_y -= panel->y_rotation;
      if (previous_y <= 0x4000 && target_y > 0x4000 && target_y < 0xc000) {
        target_y = 0x4000;
      } else if (previous_y >= 0xc000 && target_y > 0x4000 &&
                 target_y < 0xc000) {
        target_y = 0xc000;
      }
      if (previous_x <= 0x4000 && target_x > 0x4000 && target_x < 0xc000) {
        target_x = (u16)(panel->y_rotation + 0x4000);
      } else if (previous_x >= 0xc000 && target_x > 0x4000 &&
                 target_x < 0xc000) {
        target_x = 0xc000;
      }
      panel->arm_pitch = SeekRot(panel->arm_pitch, target_x, 5.0f);
      panel->arm_roll = SeekRot(panel->arm_roll, target_y, 5.0f);
      if (!panel->b62_4) {
        panel->activation_time = 0.0f;
        panel->b62_4 = 1;
        PlaySfx("DPanelAct", &panel->position);
      } else {
        f32 time = panel->activation_time + FRAMETIME;
        panel->activation_time = time;
        if ((f64)time > (f64)0.8f) {
          panel->activation_time = 0.8f;
        }
      }
    } else {
      panel->arm_pitch = SeekRot(panel->arm_pitch, 0xe000, 10.0f);
      panel->arm_roll = SeekRot(panel->arm_roll, 0, 10.0f);
      if (panel->b62_4) {
        PlaySfx("DPanelDis", &panel->position);
      }
      panel->b62_4 = 0;
      if (panel->activation_time > 0.0f) {
        f32 time = panel->activation_time - delta_time;
        panel->activation_time = time;
        if (time < 0.0f) {
          panel->activation_time = 0.0f;
        }
      }
    }
  }
}

struct GizPanelDrawInfo {
  i32 base;       // 0x00
  i32 i4;         // 0x04
  i32 lid;        // 0x08
  i32 handle;     // 0x0c
  i32 animated;   // 0x10
  i32 i14;        // 0x14
  i32 transition; // 0x18
  i32 state_on;   // 0x1c
  i32 state_off;  // 0x20
  i32 target;     // 0x24
  i32 arm;        // 0x28
  f32 arm_y;      // 0x2c
  f32 arm_z;      // 0x30
  u8 pad34[0x3c - 0x34];
};
// GLOBAL: LEGOBATMAN 0x0093e714
extern GizPanelDrawInfo g_unk0093e714[];
// GLOBAL: LEGOBATMAN 0x0093e704
extern f32 g_unk0093e704;
// GLOBAL: LEGOBATMAN 0x0093e708
extern f32 g_unk0093e708;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 g_unk00a96020;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
// GLOBAL: LEGOBATMAN 0x009cabf4
extern i32 g_unk009cabf4;

void EnableShadowMapRendering(i32 mode);
void ResetShadowMapRendering(void);
void NuMtxSetRotationY(void *m, i32 a);
void NuMtxTranslate(void *m, nuvec_s *v);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxRotateZ(numtx_s *m, i32 a);
void NuMtxPreRotateX(numtx_s *m, i32 a);
void NuMtxPreRotateZ(numtx_s *m, i32 a);
void NuMtxPreScaleU(numtx_s *m, f32 s);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecNeg(nuvec_s *out, nuvec_s *v);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
void EvalAnim(nuhspecial_s *special, float frame, numtx_s *matrix,
              i32 include_instance_translation);

// FUNCTION: LEGOBATMAN 0x0048fc30
void GizPanels_Draw(void *world_pointer, void *unused, f32 unused_time) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_pointer;
  if (world == NULL) {
    return;
  }
  GIZPANELSYS *system = world->gizpanel_sys;
  if (system == NULL || system->count == 0) {
    return;
  }
  u16 target_spin = (u16)((f64)NuFmod(g_unk00a96020, 5.0f) / 5.0 * 65536.0);
  f32 target_alpha = (f64)NuSinApprox((i32)((f64)NuFmod(g_unk00a96028, 0.5f) *
                                            2.0 * 65536.0)) *
                         (f64)0.2f +
                     (f64)0.8f;
  numtx_s base_matrix;
  for (i32 i = 0; i < system->count; i++) {
    GIZPANEL *panel = &system->panels[i];
    GizPanelDrawInfo *info = &g_unk0093e714[panel->model_variant];
    if (!panel->b62_2 && g_unk009cabf4 == 0) {
      continue;
    }
    if (!panel->no_shadow_reset) {
      EnableShadowMapRendering(0);
    } else {
      ResetShadowMapRendering();
    }
    NuMtxSetRotationY(&base_matrix, panel->y_rotation);
    NuMtxTranslate(&base_matrix, &panel->position);
    if (!panel->hide_base && info->base != -1 &&
        world->lev_objs[info->base].active) {
      NuSpecialDrawAt(&world->lev_objs[info->base].special, &base_matrix);
    }
    if (!panel->hide_base) {
      i32 state = panel->output ? info->state_on : info->state_off;
      if (state != -1 && world->lev_objs[state].active) {
        NuSpecialDrawAt(&world->lev_objs[state].special, &base_matrix);
      }
    }
    if (!panel->hide_base &&
        (panel->activation_time > 0.0f || g_unk009cabf4 != 0) &&
        info->animated != -1 && world->lev_objs[info->animated].active) {
      nuvec_s picture_offset;
      nuvec_s transition_offset;
      numtx_s transition_base;
      numtx_s animated_matrix;
      f32 frame;
      picture_offset.x = 0.0f;
      picture_offset.y = g_unk0093e708;
      picture_offset.z = g_unk0093e704;
      transition_offset.x = 0.0f;
      transition_offset.y = g_unk0093e708;
      transition_offset.z = (f64)g_unk0093e704 - (f64)0.0005f;
      NuVecRotateY(&picture_offset, &picture_offset, panel->y_rotation);
      NuVecRotateY(&transition_offset, &transition_offset, panel->y_rotation);
      transition_base = base_matrix;
      NuMtxTranslate(&base_matrix, &picture_offset);
      NuMtxTranslate(&transition_base, &transition_offset);
      if (panel->activation_time < 1.2f && g_unk009cabf4 == 0 &&
          info->transition != -1 && world->lev_objs[info->transition].active) {
        f32 progress = panel->activation_time / 1.2f;
        frame = panel->activation_time / 1.2f * 23.0 + 1.0;
        EvalAnim(&world->lev_objs[info->transition].special, frame,
                 &animated_matrix, 0);
        animated_matrix.m32 = 0.0f;
        animated_matrix.m31 = 0.0f;
        animated_matrix.m30 = 0.0f;
        NuMtxMulVU0(&animated_matrix, &animated_matrix, &transition_base);
        f32 alpha = 1.0f - progress;
        NuSpecialDrawAtAlpha(&world->lev_objs[info->transition].special,
                             &animated_matrix, alpha);
        frame = (f64)panel->activation_time / (f64)0.8f * 24.0 + 1.0;
        EvalAnim(&world->lev_objs[info->animated].special, frame,
                 &animated_matrix, 0);
        animated_matrix.m32 = 0.0f;
        animated_matrix.m31 = 0.0f;
        animated_matrix.m30 = 0.0f;
        NuMtxMulVU0(&animated_matrix, &animated_matrix, &base_matrix);
        NuSpecialDrawAtAlpha(&world->lev_objs[info->animated].special,
                             &animated_matrix, 1.0f);
      } else {
        frame = (f64)panel->activation_time / (f64)0.8f * 24.0 + 1.0;
        EvalAnim(&world->lev_objs[info->animated].special, frame,
                 &animated_matrix, 0);
        animated_matrix.m32 = 0.0f;
        animated_matrix.m31 = 0.0f;
        animated_matrix.m30 = 0.0f;
        NuMtxMulVU0(&animated_matrix, &animated_matrix, &base_matrix);
        NuSpecialDrawAtAlpha(&world->lev_objs[info->animated].special,
                             &animated_matrix, 1.0f);
      }
    }
    if (!panel->hide_target && panel->b62_3 &&
        panel->target_offset.y != (f64)2000000.0f && info->target != -1 &&
        world->lev_objs[info->target].active) {
      nuvec_s target_position;
      ((void (*)(HATMACHINE *, nuvec_s *, i32))Hat_GetAbsTargetPos)(
          (HATMACHINE *)panel, &target_position, 0);
      NuMtxSetRotationY(&base_matrix, target_spin);
      if (panel->target_roll != 0) {
        NuMtxRotateZ(&base_matrix, panel->target_roll);
      }
      if (panel->target_pitch != 0) {
        NuMtxRotateX(&base_matrix, panel->target_pitch);
      }
      NuMtxTranslate(&base_matrix, &target_position);
      NuMtxPreScaleU(&base_matrix, panel->target_scale);
      NuSpecialDrawAtAlpha(&world->lev_objs[info->target].special, &base_matrix,
                           panel->b62_0 ? 0.0f : target_alpha);
    }
    if (!panel->hide_base && info->arm != -1 &&
        world->lev_objs[info->arm].active) {
      nuvec_s arm_offset;
      arm_offset.x = 0.0f;
      arm_offset.y = info->arm_y;
      arm_offset.z = info->arm_z;
      NuVecRotateX(&arm_offset, &arm_offset, panel->arm_x_rotation);
      NuVecRotateY(&arm_offset, &arm_offset, panel->y_rotation);
      NuMtxSetRotationX(&base_matrix, panel->arm_x_rotation);
      NuMtxRotateY(&base_matrix, panel->y_rotation);
      NuMtxPreRotateX(&base_matrix, panel->arm_pitch);
      NuMtxRotateY(&base_matrix, panel->arm_roll);
      NuMtxTranslate(&base_matrix, &panel->position);
      NuMtxTranslate(&base_matrix, &arm_offset);
      NuSpecialDrawAt(&world->lev_objs[info->arm].special, &base_matrix);
    }
    if (!panel->hide_base && info->lid != -1 &&
        world->lev_objs[info->lid].active) {
      nuvec_s offset;
      offset.x = 0.0f;
      offset.y = 0.1448f;
      offset.z = -0.2819f;
      if (NuSpecialGetInstAnim(&world->lev_objs[info->lid].special) != NULL) {
        EvalAnim(&world->lev_objs[info->lid].special, panel->anim_time,
                 &base_matrix, 0);
        NuMtxTranslate(&base_matrix, &offset);
        NuMtxRotateY(&base_matrix, panel->y_rotation);
        NuMtxTranslate(&base_matrix, &panel->position);
        NuSpecialDrawAt(&world->lev_objs[info->lid].special, &base_matrix);
        NuMtxPreRotateZ(&base_matrix, 0x1555);
        NuVecNeg(&offset, &offset);
        NuMtxPreTranslate(&base_matrix, &offset);
      }
    }
    if (!panel->hide_base && info->handle != -1 &&
        world->lev_objs[info->handle].active) {
      nuvec_s offset;
      offset.x = -0.0381f;
      offset.y = 0.2438f;
      offset.z = 0.0f;
      NuSpecialGetInstAnim(&world->lev_objs[info->handle].special);
      EvalAnim(&world->lev_objs[info->handle].special, panel->anim_time,
               &base_matrix, 0);
      NuMtxTranslate(&base_matrix, &offset);
      NuMtxRotateY(&base_matrix, panel->y_rotation);
      NuMtxTranslate(&base_matrix, &panel->position);
      NuSpecialDrawAt(&world->lev_objs[info->handle].special, &base_matrix);
    }
  }
  ResetShadowMapRendering();
}

// FUNCTION: LEGOBATMAN 0x004906d0
i32 GizPanels_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_gizpanels;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004906f0
void GizPanels_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                         void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL || world->gizpanel_sys == NULL)
    return;
  for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
    if (NuStrLen(world->gizpanel_sys->panels[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->gizpanel_sys->panels[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x00490780
char *GizPanel_GetGizmoName(GIZMO *gizmo) {
  GIZPANEL *panel;
  if (gizmo != NULL && (panel = (GIZPANEL *)gizmo->object) != NULL)
    return panel->name;
  return NULL;
}

#define PANEL_IN_USE 0x1 /* a character works the panel */

// TCS layout, from saga-pc legoapi/gizmos/object/gizpanel.h
typedef struct panel_movement_s { // size 0x90
  NUMTX matrix;                   // 0x00
  char name[16];                  // 0x40
  NUVEC position;                 // 0x50
  u16 y_rotation;                 // 0x5c
  u8 unknown_5e[3];               // 0x5e
  u8 model_variant;               // 0x61

  union { // size 0x1
    u8 flags;

    struct {               // size 0x1
      u8 in_use : 1;       // 0x62:0
      u8 used : 1;         // 0x62:1
      u8 visible : 1;      // 0x62:2
      u8 active : 1;       // 0x62:3
      u8 arm_out : 1;      // 0x62:4
      u8 no_models : 1;    // 0x62:5
      u8 no_target : 1;    // 0x62:6
      u8 alt_animated : 1; // 0x62:7
    };
  }; // 0x62

  union { // size 0x1
    u8 draw_flags;

    struct {                    // size 0x1
      u8 alt_base : 1;          // 0x63:0
      u8 casts_shadow : 1;      // 0x63:1
      u8 no_voice_in_story : 1; // 0x63:2
      u8 : 5;                   // 0x63:3
    };
  }; // 0x63

  NUVEC floor_position; // 0x64
  NUVEC target_offset;  // 0x70
  u16 arm_pitch;        // 0x7c
  u16 arm_roll;         // 0x7e
  u16 arm_x_rotation;   // 0x80
  u16 target_pitch;     // 0x82
  u16 target_roll;      // 0x84
  i16 platform_id;      // 0x86
  f32 activation_time;  // 0x88
  f32 target_scale;     // 0x8c
} PANEL_MOVEMENT;

// from saga-pc legogame/gizpanel.cpp
// FUNCTION: LEGOBATMAN 0x004907a0
extern "C" i32 GizPanel_BeingUsed(PANEL_MOVEMENT *panel) {
  return panel->flags & PANEL_IN_USE;
}

// FUNCTION: LEGOBATMAN 0x004907b0
i32 GizPanel_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  GIZPANEL *panel = (GIZPANEL *)gizmo->object;
  if (panel->b62_3 && panel->b62_2)
    return panel->output;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004907e0
char *GizPanel_GetOutputName(GIZMO *gizmo, i32 output_index) {
  return output_index == 0 ? "Finished" : NULL;
}

// FUNCTION: LEGOBATMAN 0x00490800
i32 GizPanel_GetNumOutputs(GIZMO *gizmo) { return 1; }

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// FUNCTION: LEGOBATMAN 0x00490810
void *GizPanels_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, 0xc);
}

// FUNCTION: LEGOBATMAN 0x00490830
void GizPanels_ClearProgress(void *world, void *progress_ptr) {
  i32 *progress = (i32 *)progress_ptr;
  if (progress != NULL) {
    progress[0] = 0;
    progress[1] = -1;
    progress[2] = -1;
  }
}

void GizPanel_Update(void *world, void *unused, f32 dt);
void GizPanels_Draw(void *world, void *unused, f32 dt);
void *GizPanels_ReserveBufferSpace(void *world);

// GLOBAL: LEGOBATMAN 0x0093e710
i32 panel_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x00490850
void GizPanels_StoreProgress(void *world_ptr, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  u32 *progress = (u32 *)data;
  if (progress == NULL)
    return;
  progress[0] = 0;
  memset(&progress[1], 0xff, 8);
  if (world == NULL || world->gizpanel_sys == NULL ||
      world->gizpanel_sys->panels == NULL)
    return;
  for (i32 i = 0; i < world->gizpanel_sys->count; i++) {
    if (i >= 32)
      break;
    GIZPANEL *panel = &world->gizpanel_sys->panels[i];
    i32 word = i / 32;
    u32 bit = 1 << (i % 32);
    if (panel->output)
      progress[word] |= bit;
    if (!panel->b62_2)
      progress[word + 2] &= ~bit;
    if (!panel->b62_3)
      progress[word + 1] &= ~bit;
  }
}

// GLOBAL: LEGOBATMAN 0x0093e748
extern char *g_unk0093e748;

void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx_count);

// FUNCTION: LEGOBATMAN 0x00490940
void GizPanels_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids,
                           i32 *sfx_count, i32 max_sfx) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->gizpanel_sys == NULL || world->gizpanel_sys->count == 0)
    return;
  if (g_unk0093e748 != NULL)
    AddLevelSfxFromName(g_unk0093e748, sfx_ids, sfx_count, max_sfx);
  if (g_unk0093e74c != NULL)
    AddLevelSfxFromName(g_unk0093e74c, sfx_ids, sfx_count, max_sfx);
}

void GizPanel_Reset(GIZPANEL *panel);

void PlaySfxById(i32 sfx_id, nuvec_s *position);

extern NUVEC nusound_special_positions[5];

// from saga-pc legogame/gizpanel.cpp
// FUNCTION: LEGOBATMAN 0x004909b0
extern "C" void GizPanel_PlaySfx(char *name, NUVEC *position, i32 player_bits) {
  i16 sfx_id;
  if (name == NULL || position == NULL) {
    return;
  }
  sfx_id = (i16)GetSfxId(name);
  if (sfx_id == -1) {
    return;
  }
  if (player_bits != 0) {
    if ((player_bits & 1) != 0) {
      nusound_special_positions[1] = *position;
      PlaySfxById(sfx_id, &nusound_special_positions[1]);
      nusound_special_positions[1] = nusound_special_positions[0];
    }
    if ((player_bits & 2) != 0) {
      nusound_special_positions[2] = *position;
      PlaySfxById(sfx_id, &nusound_special_positions[2]);
      nusound_special_positions[2] = nusound_special_positions[0];
    }
  } else {
    PlaySfxById(sfx_id, position);
  }
}

struct Obj00490af0Inner {
  u8 pad0[0x62];
  u8 f62;
};

struct Obj00490af0 {
  u8 pad0[0x9bc];
  Obj00490af0Inner *f9bc;
  u8 pad9c0[0x9db - 0x9c0];
  u8 f9db;
};

// FUNCTION: LEGOBATMAN 0x00490af0
void Obj00490af0ClearFlag(Obj00490af0 *o) {
  if (o && o->f9db == 0xb && o->f9bc) {
    o->f9bc->f62 &= 0xfe;
  }
}

struct ANIMPACKET_s;
extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target,
                            i32 source);
extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                            f32 end_frame, i32 subtract_blend_out);
extern "C" i32 qrand(void);
extern "C" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C" void NuLgtLaser(i32 type, f32 width, f32 segment_length,
                           f32 width_wobble, NUVEC *start, NUVEC *delta,
                           u32 colour, f32 end_width, f32 length);
struct nupad_s;
void NewRumble(nupad_s *pad, float strength, i32);
void NewBuzz(nupad_s *pad, float duration, i32);
struct GameObject_s;
void FastWeaponIn(GameObject_s *object, i32 force_sound);
struct NetCharView;
i32 NetCharMatches(NetCharView *p, i32 v);
struct Unk42fe30;
char *FUN_0042fe30(Unk42fe30 *o);

struct GizPanelMoveModel {
  u8 pad0[0xc];
  void **animations; // 0x0c
};
struct GizPanelMoveFlags {
  u8 pad0[4];
  u8 flags; // 0x04
};
struct GizPanelMovePad {
  nupad_s *nupad;
};
struct GizPanelMoveObject {
  u8 pad0[0x50];
  GizPanelMoveModel *model; // 0x50
  GizPanelMoveFlags *f54;   // 0x54
  u8 pad58[0x5a - 0x58];
  u16 h5a; // 0x5a
  nuvec_s position;
  u8 pad68[0x80 - 0x68];
  nuvec_s coll_pos; // 0x80
  u8 pad8c[0x1dc - 0x8c];
  f32 radius; // 0x1dc
  u8 pad1e0[0x1fc - 0x1e0];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x24c - 0x200];
  u8 player_index; // 0x24c
  u8 pad24d[0x988 - 0x24d];
  f32 use_time;  // 0x988
  f32 anim_time; // 0x98c
  u8 pad990[0x9bc - 0x990];
  GIZPANEL *panel; // 0x9bc
  i32 f9c0;        // 0x9c0
  i32 f9c4;        // 0x9c4
  u8 pad9c8[0x9d0 - 0x9c8];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9d9 - 0x9d2];
  u8 f9d9; // 0x9d9
  u8 pad9da;
  signed char context; // 0x9db
  u8 pad9dc[0x112c - 0x9dc];
  GizPanelMovePad *pad; // 0x112c
  u8 pad1130[0x11e4 - 0x1130];
  f32 f11e4; // 0x11e4
  u8 pad11e8[0x1240 - 0x11e8];
  f32 panel_delay; // 0x1240
  u8 pad1244[0x130c - 0x1244];
  u32 flags130c; // 0x130c
  u32 flags1310; // 0x1310
  u8 pad1314[0x15b0 - 0x1314];
  i16 character_id; // 0x15b0
};

// GLOBAL: LEGOBATMAN 0x00936c64
extern f32 g_unk00936c64;
// GLOBAL: LEGOBATMAN 0x00936c68
extern f32 g_unk00936c68;
// GLOBAL: LEGOBATMAN 0x00936c6c
extern f32 g_unk00936c6c;
// GLOBAL: LEGOBATMAN 0x00936c70
extern f32 g_unk00936c70;
// GLOBAL: LEGOBATMAN 0x009c59c8
extern i32 g_unk009c59c8;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

// FUNCTION: LEGOBATMAN 0x00490b20
void GizPanel_MoveCode(WORLDINFO_s *world, GameObject_s *game_object, i32 use) {
  GizPanelMoveObject *object = (GizPanelMoveObject *)game_object;
  f32 delay = object->panel_delay;
  if (delay > 0.0f) {
    object->panel_delay -= FRAMETIME;
  }
  if (object->context == 0xb && object->panel != 0) {
    if (object->model->animations[object->context_animation] != 0 &&
        AnimPlaying((ANIMPACKET_s *)((char *)object + 8),
                    object->context_animation, 1, 0) == 0) {
      f32 time = object->anim_time - FRAMETIME;
      object->anim_time = time;
      if (!(time <= 0.0f)) {
        return;
      }
      if (object->panel != 0) {
        NewBuzz(object->pad->nupad, 0.1f, 0);
        if (g_unk0093e71c[object->panel->model_variant].use_sfx != 0) {
          PlaySfx(g_unk0093e71c[object->panel->model_variant].use_sfx,
                  &object->panel->position);
        }
      } else {
        NewRumble(object->pad->nupad, 0.5f, 0);
      }
    } else {
      i32 first = 0;
      if ((object->flags130c & 0x2000) == 0) {
        first = 1;
      }
      f32 use_time = object->use_time + FRAMETIME;
      object->use_time = use_time;
      if (use_time > 1.0f) {
        object->use_time = 1.0f;
      }
      if (first) {
        object->flags130c |= 0x2000;
        if (g_unk0093e71c[object->panel->model_variant].use_sfx != 0) {
          PlaySfx(g_unk0093e71c[object->panel->model_variant].use_sfx,
                  &object->panel->position);
        }
      }
      if (object->panel->model_variant == 0) {
        qrand();
        static nuvec_s offset = v000;
        nuvec_s target = object->panel->position;
        nuvec_s origin = *(nuvec_s *)FUN_0042fe30((Unk42fe30 *)object);
        nuvec_s delta;
        f32 length = NuVecDist(&target, &origin, &delta);
        NuLgtLaser(g_unk009c59c8, g_unk00936c64, g_unk00936c68, g_unk00936c6c,
                   &origin, &delta, 0xfff0f0f0, g_unk00936c70, length);
      }
      object->anim_time -= FRAMETIME;
      if (!(object->anim_time <= 0.0f)) {
        return;
      }
    }
    object->context = -1;
    object->panel->b62_0 = 0;
    object->panel->output = 1;
    object->panel = 0;
    return;
  }
  if (object->context != -1 && object->context != 1 && object->context != 2 &&
      !NetCharMatches((NetCharView *)object, 0xb)) {
    return;
  }
  f32 distance;
  GIZPANEL *panel = (GIZPANEL *)FUN_0048f5f0(
      (HatFindWorld *)g_unk00960894, &object->position, object, &distance, 1);
  if (panel != 0) {
    f32 range = (object->radius + 0.25) * panel->target_scale;
    f32 range_sqr = range * range;
    if (distance < range_sqr) {
      if (use == 0) {
        if (object->f9c0 != 1) {
          return;
        }
        if (object->f9c4 == 0) {
          return;
        }
      }
      panel->b62_0 = 1;
      object->h5a = panel->y_rotation;
      object->use_time = 0.0f;
      object->flags130c &= ~0x2000;
      object->f11e4 = 0.0f;
      object->context = 0xb;
      object->panel = panel;
      object->f9d9 = 0;
      FastWeaponIn(game_object, 0);
      object->flags1310 |= 0x1000;
      if (object->panel->model_variant == 0) {
        if (object->model->animations[0x11a] != 0) {
          object->context_animation = 0x11a;
        }
      } else {
        object->context_animation = 0x18;
      }
      object->anim_time = AnimDuration(
          object->character_id, object->context_animation, 0.0f, 0.0f, 1);
      if (object->anim_time <= 0.0f) {
        object->anim_time = 2.0f;
      }
      object->panel_delay = 0.0f;
    }
  } else if (use != 0 && (object->flags1fc & 0x80) != 0 &&
             (object->f54->flags & 0x20) != 0 && object->panel_delay <= 0.0f) {
    GizPanel_PlaySfx("TC14_VLN", &object->coll_pos, 1 << object->player_index);
    object->panel_delay = 0.5f;
  }
}

extern const f32 g_unk008510bc;
extern const f32 g_unk00851af4;
extern const f32 g_unk0093e70c;
extern nuvec_s ShadNorm;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuMtxSetRotationY(void *m, i32 a);
void NuMtxTranslate(void *m, nuvec_s *v);

// FUNCTION: LEGOBATMAN 0x004910e0
i32 FUN_004910e0(i16 *arg) {
  if (g_unk00960894->area && (g_unk00960894->area->flags & 0x40)) {
    return 0;
  }
  for (i32 i = 0; i < 8; i++) {
    GizPanelPlayer *p = Player[i];
    if (p && (p->flags & 0x80) && p->character->data->b22b == 0xb) {
      f32 dist;
      HatFindPanel *panel = FUN_0048f5f0((HatFindWorld *)g_unk00960894,
                                         &p->position, p, &dist, 0);
      if (panel && (panel->flags & 8) && !(panel->flags & 3)) {
        f32 range = (Player[i]->f1dc + 1.0) * panel->f8c;
        f32 temp3;
        temp3 = range * range;
        if (dist < temp3 && panel->f61 == 0) {
          return *arg == 0x1b3;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00491200
void FUN_00491200(char *o) {
  nuvec_s *v64 = (nuvec_s *)(o + 0x64);
  nuvec_s t;
  nuvec_s p;
  f32 h;
  *(f32 *)(o + 0x68) = 0.0f;
  *(f32 *)(o + 0x64) = 0.0f;
  *(f32 *)(o + 0x6c) = g_unk008510bc;
  NuVecRotateY(v64, v64, *(u16 *)(o + 0x5c) + 0x8000);
  NuVecAdd(v64, v64, (nuvec_s *)(o + 0x50));
  t = *(nuvec_s *)(o + 0x70);
  NuVecRotateY(&t, &t, *(u16 *)(o + 0x5c));
  t.x = ((nuvec_s *)(o + 0x50))->x + t.x;
  t.z = ((nuvec_s *)(o + 0x50))->z + t.z;
  p = t;
  p.y = ((nuvec_s *)(o + 0x50))->y;
  *(f32 *)(o + 0x68) = GameShadow(0, v64, g_unk00851af4, -1);
  h = GameShadow(0, &p, g_unk00851af4, -1);
  *(f32 *)(o + 0x74) = h;
  if (h != g_unk00851338) {
    *(f32 *)(o + 0x74) = h + g_unk0093e70c;
    FindAnglesZX(&ShadNorm, (u16 *)(o + 0x82), (u16 *)(o + 0x84));
  }
  *(u8 *)(o + 0x62) = (*(u8 *)(o + 0x62) & 0xfc) | 0xc;
  *(u16 *)(o + 0x80) = 0;
  *(f32 *)(o + 0x88) = 0.0f;
  *(f32 *)(o + 0x90) = 1.0f;
  NuMtxSetRotationY(o, *(u16 *)(o + 0x5c));
  NuMtxTranslate(o, (nuvec_s *)(o + 0x50));
}

// FUNCTION: LEGOBATMAN 0x004913b0
void GizPanels_Reset(void *world_ptr, void *unused, void *data) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  u32 *progress = (u32 *)data;
  if (world == NULL)
    return;
  GIZPANELSYS *sys = world->gizpanel_sys;
  if (sys == NULL || sys->panels == NULL)
    return;
  for (i32 i = 0; i < sys->count; i++) {
    GIZPANEL *panel = &sys->panels[i];
    GizPanel_Reset(panel);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i % 32);
      if (progress[word] & bit)
        panel->output = 1;
      panel->b62_2 = (progress[word + 2] & bit) != 0;
      panel->b62_3 = (progress[word + 1] & bit) != 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004914b0
void FUN_004914b0(PANEL_MOVEMENT *panel, NUVEC *position) {
  if (position != NULL && panel != NULL) {
    if (panel->model_variant == 0) {
      ((void (*)(PANEL_MOVEMENT *, NUVEC *, i32))Hat_GetAbsTargetPos)(
          panel, position, 0);
      return;
    }
    *position = panel->floor_position;
  }
}

// FUNCTION: LEGOBATMAN 0x00491500
void GizPanel_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZPANEL *panel = (GIZPANEL *)gizmo->object;
    panel->b62_3 = active != 0;
    if (active)
      GizPanel_Reset(panel);
  }
}

// FUNCTION: LEGOBATMAN 0x00491540
ADDGIZMOTYPE *GizPanel_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x009c8f50
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  panel_gizmotype_id = type_id;
  addtype.name = "Panel";
  addtype.prefix = "";
  addtype.progress_size = 0xc;
  addtype.fns.get_max_gizmos_fn = GizPanels_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizPanels_AddGizmos;
  addtype.fns.late_update_fn = GizPanel_Update;
  addtype.fns.draw_fn = GizPanels_Draw;
  addtype.fns.get_gizmo_name_fn = GizPanel_GetGizmoName;
  addtype.fns.get_output_fn = GizPanel_GetOutput;
  addtype.fns.get_output_name_fn = GizPanel_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizPanel_GetNumOutputs;
  addtype.fns.activate_fn = GizPanel_Activate;
  addtype.fns.set_visibility_fn = GizPanel_SetVisibility;
  addtype.fns.allocate_progress_data_fn = GizPanels_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizPanels_ClearProgress;
  addtype.fns.store_progress_fn = GizPanels_StoreProgress;
  addtype.fns.reset_fn = GizPanels_Reset;
  addtype.fns.reserve_buffer_space_fn = GizPanels_ReserveBufferSpace;
  addtype.fns.load_fn = GizPanels_Load;
  addtype.fns.add_level_sfx_fn = GizPanels_AddLevelSfx;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x004916b0
void Unk_004916b0(void) {}
