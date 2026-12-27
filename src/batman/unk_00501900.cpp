// batman/unk_00501900.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gamefog_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
// Action_JokerCopter_CathC: per-frame state machine of a scripted character
// move (seven states in a view at +0x68): it steers the character towards one
// of four anchor points, with camera shake and a laser beam in between.
#include "../gameapi/gamecamera_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"

// GLOBAL: LEGOBATMAN 0x00945394
nuvec_s g_unk00945394[4] = {{-1.3f, 1.6f, 6.4f},
                            {-1.3f, 1.6f, 10.0f},
                            {3.4f, 1.6f, 6.4f},
                            {-6.0f, 1.6f, 6.4f}};
// GLOBAL: LEGOBATMAN 0x009453c4
static f32 g_unk009453c4 = 10.0f;
// GLOBAL: LEGOBATMAN 0x009453c8
static f32 g_unk009453c8 = 1.5f;
// GLOBAL: LEGOBATMAN 0x009453cc
static f32 g_unk009453cc = 10.0f;
// GLOBAL: LEGOBATMAN 0x009453d0
static f32 g_unk009453d0 = 3.0f;
// GLOBAL: LEGOBATMAN 0x009453d4
static f32 g_unk009453d4 = 0.1f;
// GLOBAL: LEGOBATMAN 0x009453d8
static f32 g_unk009453d8 = 3.0f;
// GLOBAL: LEGOBATMAN 0x009453dc
static f32 g_unk009453dc = 1.0f;
// GLOBAL: LEGOBATMAN 0x009453e0
static f32 g_unk009453e0 = 3.0f;
// GLOBAL: LEGOBATMAN 0x009453e4
static f32 g_unk009453e4 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009453e8
i32 g_unk009453e8 = 4;
// GLOBAL: LEGOBATMAN 0x009454c4
static f32 g_unk009454c4 = 0.03f;
// GLOBAL: LEGOBATMAN 0x009454c8
static f32 g_unk009454c8 = 0.2f;
// GLOBAL: LEGOBATMAN 0x009454cc
static f32 g_unk009454cc = 0.1f;
// GLOBAL: LEGOBATMAN 0x009454d0
static f32 g_unk009454d0 = 0.1f;
// GLOBAL: LEGOBATMAN 0x009454d4
static i32 g_unk009454d4 = 9;
// GLOBAL: LEGOBATMAN 0x009454d8
static i32 g_unk009454d8 = 10;
// GLOBAL: LEGOBATMAN 0x009ce78c
i32 g_unk009ce78c = 0;
// GLOBAL: LEGOBATMAN 0x009ce790
static nuvec_s g_unk009ce790 = {0};

// FUNCTION: LEGOBATMAN 0x00501900
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00501900(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Node00501bd0 {
  Node00501bd0 *next;
  char pad[0x20];
  struct {
    char pad[2];
    u16 id;
  } *info;
};
struct Mid00501bd0 {
  char pad[0x24];
  Node00501bd0 *head;
};
struct Top00501bd0 {
  char pad[0x34];
  Mid00501bd0 *mid;
};
struct Obj00501bd0 {
  char pad[0x15b0];
  u16 key;
};
// GLOBAL: LEGOBATMAN 0x009363e4
extern u16 dat_009363e4;
extern i16 g_unk00936498;
struct GIZOBSTACLE_s;
extern GIZOBSTACLE_s *g_fa0[8];

struct Unk00501a40Obj {
  char pad[0xd8];
  void *f_d8;
};
struct Unk00501a40Gizmo {
  void *first;
};
struct Unk00501a40World {
  char pad[0x2b0c];
  void *gizmoSys;
};
struct GameObject_s;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
struct GIZMO_s;
extern GIZMO_s *g_unk009ca180[12];
extern GameObject_s *g_unk009c9fd0[8];
struct GIZMOSYS_s;
struct GIZMO_s;
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
struct GIZMOBLOWUP_s;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a,
                      GameObject_s *b, i32 c);
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
struct WORLDINFO_s;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x009ca300
extern nuhspecial_s LevHSpecial[88];
extern i32 blowup_gizmotype_id;
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name);
struct AISYS_s;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
void FUN_00409140(void);

// FUNCTION: LEGOBATMAN 0x00501930
void Cathedral_A_Reset(WORLDINFO_s *world) {
  NuSpecialFind((nugscn_s *)(*(void **)((char *)world + 0x140)), LevHSpecial,
                "parallax", 0);
  NuSpecialSetVisibility(LevHSpecial, 0);
  ((Unk00501a40Gizmo **)&g_unk009ca180[0])[0] =
      (Unk00501a40Gizmo *)GizmoFindByName(
          (GIZMOSYS_s *)((Unk00501a40World *)WORLD)->gizmoSys,
          blowup_gizmotype_id, "Police_van31");
  ((Unk00501a40Gizmo **)&g_unk009ca180[0])[1] =
      (Unk00501a40Gizmo *)GizmoFindByName(
          (GIZMOSYS_s *)((Unk00501a40World *)WORLD)->gizmoSys,
          blowup_gizmotype_id, "Police_van32");
  for (i32 i = 0; i < 2; i++) {
    if (((Unk00501a40Gizmo **)&g_unk009ca180[0])[i] != 0) {
      GizmoActivate((GIZMOSYS_s *)((Unk00501a40World *)WORLD)->gizmoSys,
                    (GIZMO_s *)((Unk00501a40Gizmo **)&g_unk009ca180[0])[i], 0,
                    1);
    }
  }
  g_unk009c9fd0[0] = GetNamedGameObject(*(AISYS_s **)((char *)world + 0x2bf8),
                                        "water_cannon_1");
  g_unk009c9fd0[1] = GetNamedGameObject(*(AISYS_s **)((char *)world + 0x2bf8),
                                        "water_cannon_2");
}

// FUNCTION: LEGOBATMAN 0x00501a40
void Unk00501a40(Unk00501a40Obj *obj, i32 unused) {
  void *v = obj->f_d8;
  if (v == 0)
    return;
  for (i32 i = 0; i < 2; i++) {
    if (((Unk00501a40Gizmo **)&g_unk009ca180[0])[i] != 0 &&
        ((Unk00501a40Gizmo **)&g_unk009ca180[0])[i]->first == v) {
      GizmoActivate((GIZMOSYS_s *)((Unk00501a40World *)WORLD)->gizmoSys,
                    (GIZMO_s *)((Unk00501a40Gizmo **)&g_unk009ca180[0])[i], 1,
                    1);
      GizmoBlowupBlowup(
          (GIZMOBLOWUP_s *)((Unk00501a40Gizmo **)&g_unk009ca180[0])[i]->first,
          1, -1, 1, 0, 1);
      if (g_unk009c9fd0[i] != 0) {
        KillParts((GameObject_s *)g_unk009c9fd0[i], -1, -1, 1, 0.0f, 0, 0,
                  0.0f);
        KillGameObject(g_unk009c9fd0[i], 2, 0);
      }
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00501b10
void Cathedral_A_Draw(WORLDINFO_s *world) {
  numtx_s *mtx = NuSpecialGetDrawMtx(LevHSpecial);
  f32 saved = GameFog.density;
  GameFog.density = 0.0f;
  FUN_00409140();
  NuSpecialDrawAt(LevHSpecial, mtx);
  GameFog.density = saved;
  FUN_00409140();
}

// FUNCTION: LEGOBATMAN 0x00501b70
void Unk_00501b70(void) {}

struct WORLDINFO_s {
  char pad0[0x47b4];
  struct GIZOBSTACLESYS_s *giz_obstacle_sys; // 0x47b4
};
struct GIZOBSTACLE_s *GizObstacle_FindByName(struct GIZOBSTACLESYS_s *sys,
                                             char *name);

// FUNCTION: LEGOBATMAN 0x00501b80
void Cathedral_C_Reset(WORLDINFO_s *world) {
  g_fa0[0] = (GIZOBSTACLE_s *)GizObstacle_FindByName(world->giz_obstacle_sys,
                                                     "BELL_L_RING");
  g_fa0[1] = (GIZOBSTACLE_s *)GizObstacle_FindByName(world->giz_obstacle_sys,
                                                     "BELL_R_RING");
}

// FUNCTION: LEGOBATMAN 0x00501bd0
void FUN_00501bd0(Obj00501bd0 *obj, i32 *out, i32 *count) {
  Top00501bd0 *t;
  if (obj->key == dat_009363e4) {
    t = ((Top00501bd0 *)g_fa0[0]);
  } else if (obj->key == (u16)g_unk00936498) {
    t = ((Top00501bd0 *)g_fa0[1]);
  } else {
    return;
  }
  if (t == 0) {
    return;
  }
  Mid00501bd0 *m = t->mid;
  if (m == 0) {
    return;
  }
  for (Node00501bd0 *n = m->head; n != 0; n = n->next) {
    if (*count >= 0x20) {
      break;
    }
    u16 id = n->info->id;
    if (id != 0xffff) {
      out[*count] = (i16)id;
      (*count)++;
    }
  }
}
struct Unk00501c60State {
  char pad0[0x68];
  u8 state;
  u8 flip;
  char pad6a[6];
  f32 t70;
  f32 t74;
  nuvec_s pos78;
};
struct Unk00501c60Link {
  char pad0[8];
  u32 flags8;
};
struct Unk00501c60Chr {
  char pad0[0x50];
  void *anim50;
  u32 pad54;
  u32 pad58;
  nuvec_s pos5c;
  char pad68[0x1b4 - 0x68];
};
struct Unk00501c60ObjData {
  Unk00501c60Chr *chr;
};
struct Unk00501c60Obj {
  char pad0[0xd0];
  Unk00501c60ObjData *data;
};
struct Unk00501c60Player {
  char pad0[0x19c];
  nuvec_s v19c;
};
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x009cb0b4
extern i32 lightning_type;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x00851018 (0.5f as double)
// GLOBAL: LEGOBATMAN 0x00851038 (0.05f as double)
// GLOBAL: LEGOBATMAN 0x008510a4 (0.5f)
// GLOBAL: LEGOBATMAN 0x008513f0 (3.0 as double)
// GLOBAL: LEGOBATMAN 0x0085cca4 (-3.0f)
// GLOBAL: LEGOBATMAN 0x0085debc (0.67f)
// GLOBAL: LEGOBATMAN 0x0085e13c (1.84f)
// GLOBAL: LEGOBATMAN 0x0085e140 (-1.3f)
// GLOBAL: LEGOBATMAN 0x008514d0 (-1.0f)
// GLOBAL: LEGOBATMAN 0x0085e130 (-8192.0 as double)
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 step);
u16 SeekRot(u16 current, u16 target, f32 rate);
void GameCam_NewShake(struct GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);
struct AIANTINODE;
struct nuvec_s;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);
void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos,
                nuvec_s *dir, i32 col, f32 endw, f32 len);

// FUNCTION: LEGOBATMAN 0x00501c60
i32 Action_JokerCopter_CathC(void *sys, Unk00501c60State *s,
                             Unk00501c60Obj *obj, char **params, i32 count,
                             i32 init) {
  f32 t;
  i32 flagC = 0;
  i32 flagB = 1;
  i32 flagD = 0;
  nuvec_s *tgt = 0;
  u16 yaw1 = 0;
  u16 yaw2 = 0;
  nuvec_s dv;
  if (obj == 0 || obj->data == 0) {
    return 1;
  }
  Unk00501c60Chr *c = obj->data->chr;
  u8 *cb = (u8 *)c;
  if (init != 0) {
    g_unk009ce790 = g_unk00945394[0];
    g_unk009ce790.y = g_unk009ce790.y - g_unk009453c4;
    *(u32 *)(cb + 0x1414) |= 0x100;
    *(u32 *)(cb + 0x1fc) |= 0x20;
  }
  s->t70 = s->t70 + FRAMETIME;
  t = s->t74 + FRAMETIME;
  s->t74 = t;
  switch (s->state) {
  case 0:
  case 1:
    tgt = &g_unk00945394[0];
    t = NuVecDistSqr(&g_unk009ce790, tgt, 0);
    s->pos78.x = -1.3f;
    s->pos78.y = 0.67f;
    s->pos78.z = 1.84f;
    if (t < (f64)0.05f) {
      if (s->state == 0) {
        s->state = 1;
        s->t74 = -3.0f;
      } else if (s->t74 > 0.0f) {
        s->t70 = 0.0f;
        s->t74 = 0.0f;
        s->state = 2;
        s->flip = (s->flip == 0);
      }
      if (g_unk009453e8 != 0) {
        i8 *p = (i8 *)(cb + 0x15c7);
        i32 v = *p;
        if (v % g_unk009453e8 != 0) {
          *p = (i8)((v / g_unk009453e8 + 1) * g_unk009453e8);
        }
      }
      g_unk009ce78c = *(i8 *)(cb + 0x15c7);
    }
    break;
  case 2:
    tgt = &g_unk00945394[0];
    if (t > g_unk009453d8) {
      s->state = 3;
      s->t70 = 0.0f;
      s->t74 = 0.0f;
    } else if (s->t70 > g_unk009453d4) {
      s->t70 = 0.0f;
      flagC = 1;
    }
    flagB = 0;
    if (g_unk009453e8 != 0) {
      if (*(i8 *)(cb + 0x15c7) <= g_unk009ce78c - g_unk009453e8) {
        s->t70 = 0.0f;
        s->t74 = 0.0f;
        s->state = 5;
        GameCam_NewShake(GameCam, 1.0f, 0.0f, 1.0f);
      }
    } else if (*(i8 *)(cb + 0x15c7) < g_unk009ce78c) {
      s->t70 = 0.0f;
      s->t74 = 0.0f;
      s->state = 5;
      GameCam_NewShake(GameCam, 1.0f, 0.0f, 1.0f);
    }
    break;
  case 6:
    flagD = 1;
  case 3:
    tgt = s->flip ? &g_unk00945394[2] : &g_unk00945394[3];
    if (NuVecDistSqr(&g_unk009ce790, tgt, 0) < (f64)0.05f) {
      s->state = 4;
      s->t70 = 0.0f;
      s->t74 = 0.0f;
    }
    break;
  case 4:
    tgt = s->flip ? &g_unk00945394[2] : &g_unk00945394[3];
    if (t > g_unk009453e0) {
      s->state = 1;
      s->t70 = 0.0f;
      s->t74 = 0.0f;
    }
    break;
  case 5:
    flagD = 1;
    tgt = &g_unk00945394[1];
    if (t > g_unk009453e4) {
      s->state = 6;
      s->t70 = 0.0f;
      s->t74 = 0.0f;
    }
    break;
  }
  if (tgt != 0) {
    t = tgt->y - g_unk009ce790.y;
    if (t > 1.0f) {
      t = 1.0f;
    } else if (t < -1.0f) {
      t = -1.0f;
    }
    yaw1 = (u16)(t * -8192.0);
    t = tgt->x - g_unk009ce790.x;
    if (t > 1.0f) {
      t = 1.0f;
    } else if (t < -1.0f) {
      t = -1.0f;
    }
    yaw2 = (u16)(t * -8192.0);
  }
  *(u16 *)(cb + 0x244) = SeekRot(*(u16 *)(cb + 0x244), yaw1, g_unk009453cc);
  *(u16 *)(cb + 0x248) = SeekRot(*(u16 *)(cb + 0x248), yaw2, g_unk009453d0);
  if (tgt != 0) {
    if (s->state == 3) {
      t = s->t74 * 0.5;
      if (t > 1.0f) {
        t = 1.0f;
      }
      t = g_unk009453c8 * t;
    } else if (s->state == 6) {
      t = s->t74 / 3.0;
      if (t > 1.0f) {
        t = 1.0f;
      }
      t = g_unk009453c8 * t;
    } else {
      t = g_unk009453c8;
    }
    g_unk009ce790.x = SeekValF(g_unk009ce790.x, tgt->x, t);
    g_unk009ce790.y = SeekValF(g_unk009ce790.y, tgt->y, t);
    g_unk009ce790.z = SeekValF(g_unk009ce790.z, tgt->z, t);
  }
  c->pos5c = g_unk009ce790;
  if (flagB != 0) {
    *(u32 *)(cb + 0x1410) |= 0x4000000;
    *(u32 *)(cb + 0x1414) &= 0xfdffffff;
    *(u32 *)(cb + 0x142c) = 0;
  } else {
    *(u32 *)(cb + 0x1410) &= 0xfbffffff;
    *(u32 *)(cb + 0x1414) |= 0x2000000;
  }
  if (flagD != 0) {
    *(u32 *)(cb + 0x1588) |= 0x10;
  } else {
    *(u32 *)(cb + 0x1588) &= 0xffffffef;
  }
  if (*(u8 *)(cb + 0x1310) & 0x20) {
    if (flagD != 0 || *(f32 *)(cb + 0x154c) > 0.0f ||
        (*(u8 *)(cb + 0x140c) & 1) != 0) {
      u8 *an = *(u8 **)(cb + 0x50);
      i32 i1 = g_unk009454d4;
      if (*(i32 *)(an + i1 * 4 + 0x14) != 0 &&
          *(i32 *)(an + g_unk009454d8 * 4 + 0x14) != 0) {
        t = NuVecDist((nuvec_s *)(cb + 0xbc8 + (g_unk009454d8 << 6)),
                      (nuvec_s *)(cb + 0xbc8 + (i1 << 6)), &dv) *
            0.5;
        NuLgtLaser(lightning_type, g_unk009454c4, g_unk009454c8, g_unk009454cc,
                   (nuvec_s *)(cb + 0xbc8 + (i1 << 6)), &dv, (u32)-1,
                   g_unk009454d0, t);
      }
    }
  }
  nuvec_s *pv = ((Unk00501c60Player *)player2 != 0 && s->flip != 0)
                    ? &((Unk00501c60Player *)player2)->v19c
                    : &((Unk00501c60Player *)player)->v19c;
  t = g_unk009453dc * FRAMETIME;
  s->pos78.x = SeekLinearF(s->pos78.x, pv->x, t);
  s->pos78.y = pv->y;
  t = g_unk009453dc * FRAMETIME;
  s->pos78.z = SeekLinearF(s->pos78.z, pv->z, t);
  AIAntinodeCreateSingleFrame(&s->pos78, 0.5f);
  *(nuvec_s *)(cb + 0x1b4) = c->pos5c;
  *(nuvec_s *)(cb + 0x1608) = c->pos5c;
  if (flagC != 0) {
    Unk00501c60Link *lk = *(Unk00501c60Link **)(cb + 0x112c);
    lk->flags8 |= g_unk0095f72c;
    *(nuvec_s *)(cb + 0x1108) = s->pos78;
    *(u32 *)(cb + 0x130c) |= 0x1000;
  }
  return 0;
}
