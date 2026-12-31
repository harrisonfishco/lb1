// gameapi/unk_0065c4a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "anim_unk.h"
#include "charactermodel_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "timer_unk.h"

struct GameObject_s;
i32 Unk0065ca80(char *obj, f32 *out);
i32 FUN_0065c880(char *obj);

f32 g_unk009677f4 = 0.7f;
f32 g_unk009677f8 = 2.0f;
f32 g_unk009677fc = 0.625f;
f32 g_unk00967800 = 0.2f;
i32 (*g_unk00967804)(GameObject_s *) = (i32 (*)(GameObject_s *))FUN_0065c880;
i32 (*g_unk00967808)(char *obj,
                     nuvec_s *v) = (i32 (*)(char *, nuvec_s *))Unk0065ca80;
i32 g_unk00ad1db4 = 0;
i32 g_unk00ad1db8 = 0;
f32 g_unk00ad1dbc = 0.0f;
i32 (*g_unk00ad1dc0)(char *obj) = 0;
i16 (*g_unk00ad1dc4)(void *) = 0;

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 g_unk00960574;

i32 Unk_0065c4c0(GameObject_s *obj) {
  char *p = (char *)obj->p1144;
  if (p != 0 && (*(u8 *)(p + 0x14) & 0x10) != 0) {
    return 1;
  }
  GAMECHARACTERDATA_s *a = obj->p54->game_character;
  if ((a->flags148 & 0x40000000) != 0) {
    return 1;
  }
  return (a->b144 >> 4) & 1;
}

i32 Unk_0065c500(GameObject_s *obj) {
  if (g_unk00960574 != -1 && obj->character_context == g_unk00960574 &&
      obj->context_phase == 0) {
    return 1;
  }
  return 0;
}

struct nuvec_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void HitRumble(GameObject_s *object);
struct Obj0065c530 {
  char pad0[0x80];
  char pos[0x908];
  f32 f988;
  char pad98c[0x4d];
  char b9d9;
};

void FUN_0065c530(Obj0065c530 *obj) {
  obj->f988 = 1.0f;
  obj->b9d9 = 2;
  GameAudio_PlaySfx(0xbb, (nuvec_s *)obj->pos, 0, 0);
  HitRumble((GameObject_s *)obj);
}

extern f32 FRAMETIME;
void FUN_00631c70(GameObject_s *obj);
struct Obj0065c570 {
  char pad0[0x988];
  f32 f988;
  char pad98c[0x4d];
  char b9d9;
  void Tick();
};

void Obj0065c570::Tick() {
  f32 t = f988 - FRAMETIME;
  f988 = t;
  if (t <= 0.0f) {
    b9d9 = 0;
    FUN_00631c70((GameObject_s *)this);
  }
}

f32 Unk_0065c5b0(struct GameObject_s *object) {
  GameObject_s *obj = object;
  CHARACTERDATA *a = obj->p54;
  if ((a->model_flags & 0x2000) == 0 &&
      (a->game_character->flags148 & 0x10000000) == 0)
    return g_unk009677fc;
  return g_unk00967800;
}

struct Obj0065c5e0 {
  u8 pad0[0x60];
  f32 f60;
  u8 pad64[0xa8 - 0x64];
  f32 fa8;
  u8 padac[0x220 - 0xac];
  f32 f220;
  u8 pad224[0x1524 - 0x224];
  f32 f1524;
  f32 f1528;
  i32 Check();
};

i32 Obj0065c5e0::Check() {
  f32 x = f1524 * fa8 + f60;
  f32 y = f1528 * fa8 + f60;
  f32 d = f220 - x;
  if (d > 0.0f) {
    f32 s = Unk_0065c5b0((GameObject_s *)this);
    y = (y - x) * s;
    y = y + (f64)0.0125f;
    return y < d;
  }
  return 0;
}

extern f32 FRAMETIME;
extern i16 ClimbDefault;
extern i16 g_unk00961a94;
extern i16 g_anim0065cc10;
extern i16 g_unk00961aa0;
struct Obj65c720Tab {
  char pad0[0xc];
  i32 *tbl;
};
struct Obj65c720Aux {
  char pad0[0x28];
  f32 f28;
};
struct Obj65c720 {
  char pad0[8];
  char pkt[0x48];
  Obj65c720Tab *p50;
  char pad54[0x964 - 0x54];
  f32 f964;
  char pad968[0x998 - 0x968];
  f32 f998;
  char pad99c[0x9d0 - 0x99c];
  i16 f9d0;
  char pad9d2[0x112c - 0x9d2];
  Obj65c720Aux *p112c;
};

static f32 Unk_0065c6a0(GameObject_s *obj) {
  f32 s;
  f32 t;
  CHARACTERDATA *a = obj->p54;
  if ((a->model_flags & 0x2000) == 0 &&
      (a->game_character->flags148 & 0x10000000) == 0)
    s = g_unk009677fc;
  else
    s = g_unk00967800;
  t = obj->water_height - (obj->collision_max.y - obj->collision_min.y) * s;
  t = t - (obj->f21c + (f64)0.05f);
  if (t > 1.0f)
    t = 1.0f;
  return t;
}

void FUN_0065c720(Obj65c720 *p) {
  if (p->f964 > 0.0f) {
    p->f998 = 0.0f;
    if (g_unk00961aa0 != -1 && p->p50->tbl[g_unk00961aa0] != 0)
      p->f9d0 = g_unk00961aa0;
    else if (g_anim0065cc10 != -1 && p->p50->tbl[g_anim0065cc10] != 0)
      p->f9d0 = g_anim0065cc10;
    else
      p->f9d0 = g_unk00961a94;
  } else {
    if (p->f998 > 0.0f) {
      if (AnimPlaying((ANIMPACKET_s *)p->pkt, p->f9d0, 0, 0))
        p->f998 = p->f998 - FRAMETIME;
    } else {
      if (p->p112c->f28 > 0.0f && g_anim0065cc10 != -1 &&
          p->p50->tbl[g_anim0065cc10] != 0) {
        p->f9d0 = g_anim0065cc10;
        p->f998 = 0.3f;
      } else {
        p->f9d0 = g_unk00961a94;
        p->f998 = 0.2f;
      }
    }
    if (p->p50->tbl[p->f9d0] == 0) {
      if (g_unk00ad1dc4)
        p->f9d0 = g_unk00ad1dc4(p);
      if ((u16)p->f9d0 == 0xffff || p->p50->tbl[p->f9d0] == 0) {
        p->f9d0 = g_unk009618d0;
        if (p->f9d0 == -1 || p->p50->tbl[p->f9d0] == 0)
          p->f9d0 = ClimbDefault;
      }
    }
  }
}

i32 FUN_0065c880(char *obj) {
  if ((*(u32 *)(*(char **)(obj + 0x54) + 4) & 0x2000) == 0 &&
      *(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x9db) == 0xff &&
      (*(u8 *)(obj + 0x253) != 0 ||
       (*(u8 *)(obj + 0x24f) == 4 &&
        *(f32 *)(obj + 0x17c) < *(f32 *)(obj + 0x220)))) {
    if (*(f32 *)(obj + 0x220) - (*(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
                                 *(f32 *)(obj + 0x60)) >
        *(f32 *)(obj + 0x1e0) * 0.5) {
      return 1;
    }
  }
  return 0;
}

struct nupad_s;
void NewRumble(nupad_s *pad, f32 strength, i32 b);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 b);

void FUN_0065c900(GameObject_s *o) {
  if (o != 0 && (o->flags1fc & 0x80) != 0) {
    f32 v = (f32)(NuFabs(o->velocity.y) / o->p54->game_character->run_speed *
                      0.15f +
                  0.25);
    if (v > 1.0f) {
      v = 1.0f;
    }
    NewRumble((nupad_s *)((struct nupad_s *)o->p112c->bound_pad), v, 0);
    NewBuzzFrames((nupad_s *)((struct nupad_s *)o->p112c->bound_pad), 1, 0);
  }
}

struct Obj0065c990 {
  char pad0[8];
  char packet[0x50 - 8];    // 0x08
  CHARACTERMODEL_s *model;  // 0x50
  char pad54[0x9d0 - 0x54]; //
  i16 anim;                 // 0x9d0
};

extern i16 g_unk00961ac4;

i32 Unk_0065c990(Obj0065c990 *o) {
  if (g_unk00961ac4 != -1 && o->model->animations[g_unk00961ac4] != 0) {
    f32 *time = AnimPlaying((ANIMPACKET_s *)o->packet, g_unk00961ac4, 1, 1);
    if (time != 0) {
      f32 start = AnimListFrame(o->model, o->anim, 0);
      f32 end = AnimListFrame(o->model, o->anim, 1);
      if (!(start >= 1.0f && end >= 1.0f && start < end))
        return 1;
      if (*time >= start && *time <= end)
        return 1;
    }
    return 0;
  }
  return 1;
}

i32 Unk0065ca80(char *obj, f32 *out) {
  f32 z;
  out[0] = *(f32 *)(obj + 0x1458);
  z = *(f32 *)(obj + 0x1460);
  out[2] = z;
  if (out[0] == 0.0f && z == 0.0f) {
    return 0;
  }
  return 1;
}

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

struct TERRSURFACE_s;
extern TERRSURFACE_s LayerTypes[17];
extern nuvec_s v000;
struct GameObject_s;

i32 FUN_0065cad0(struct GameObject_s *object) {
  GameObject_s *obj = object;
  nuvec_s v;
  if ((obj->b1fc & 0x80) != 0 && g_unk00960574 != -1 &&
      obj->character_context == g_unk00960574) {
    if (obj->ground_layer >= 0) {
      if (obj->ground_layer < 0x11 &&
          (LayerTypes[obj->ground_layer].flags & 8) != 0) {
        v = v000;
        if (g_unk00967808 != 0 && g_unk00967808((char *)obj, &v) != 0) {
          u16 a = (u16)NuAtan2D(v.x, v.z);
          f32 d = NuFsqrt(v.x * v.x + v.z * v.z);
          obj->target_velocity.x +=
              NuSinApprox(a) * d * obj->p54->game_character->run_speed;
          obj->target_velocity.z +=
              NuCosApprox(a) * d * obj->p54->game_character->run_speed;
          return 1;
        }
      }
    }
  }
  return 0;
}

f32 Obj_GetAnimSpeed(GameObject_s *obj) {
  f32 speed = AnimSpeedZ(obj->p50, g_anim0065cc10);
  if (!(speed <= 0.0f)) {
    return speed;
  }
  return (f32)(obj->p54->game_character->run_speed * 0.6666666865348816);
}
extern i32 g_unk00aca588;
extern i32 g_unk00960488;
extern i32 g_unk0096048c;
extern i32 g_unk00960494;
extern i32 g_unk0096049c;
extern i32 g_unk009604a0;
extern i32 g_unk009604c4;
extern i32 g_unk00960578;
extern u32 g_unk0095f728;
extern u32 g_unk0095f72c;
extern u32 g_unk0095f730;
extern i32 g_unk009665f0;
extern i32 g_unk009665f4;
extern i32 g_unk009665f8;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern i16 g_unk00961a9c;

struct APIDEBRISSYS_s;
struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
i32 AddGameDebrisXYZ(APIDEBRISSYS_s *system, i32 type, f32 x, f32 y, f32 z);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 w);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
f32 SeekLinearF(f32 current, f32 target, f32 step);
void FUN_005cf760(GameObject_s *obj, i32 type, i32 sfx);
void Player_ClearContext(GameObject_s *object, i32 mode);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
nuvec_s *FUN_0063a750(struct Unk63a750Obj *attacker,
                      struct Unk63a750Obj *target, f32 unused, f32 gap);
void FUN_00439bf0(GameObject_s *obj, nuvec_s *pos, i32 flag);
void FUN_004c6fa0(GameObject_s *obj_, i32 arg);
struct Opp0065cc60 {
  u32 a, b, c, d;
};
struct CONTEXTOPPONENT_s;
void SelectOpponent(GameObject_s *obj, f32 range, f32 angle, i32 a, i32 b,
                    CONTEXTOPPONENT_s *out, u32 flags);

// Per w climb/ledge-grab update for a character (the ledge-hang state is
// context g_unk00960574).
void FUN_0065cc60(GameObject_s *o) {
  f32 hi, span, k8, kc, k18;
  i32 hang, step;
  i32 who;
  if (g_unk00ad1db4 != 0 || g_unk00960574 == -1)
    return;
  hi = (o->bottom1524 * o->scale) + o->position.y;
  {
    f32 lo = o->top1528 * o->scale + o->position.y;
    span = lo - hi;
  }
  if ((o->p54->model_flags & 0x2000) == 0 &&
      (o->p54->game_character->flags148 & 0x10000000) == 0) {
    k8 = 0.25f;
    k18 = 0.875f;
    kc = 0.625f;
  } else {
    k8 = 0.15f;
    k18 = 0.9f;
    kc = 0.5f;
  }
  step = ((o->p54->game_character->flags13c & 0x4000000) != 0 ||
          (o->p54->model_flags & 0x2000) != 0)
             ? 1
             : 0;
  hang = (o->ground_layer >= 0 && o->ground_layer < 0x11 &&
          (LayerTypes[o->ground_layer].flags & 8) != 0)
             ? 1
             : 0;
  if ((hang || o->ground_layer == 6) && o->water_height > hi &&
      hi - (o->position.y - o->start_position.y) >= o->water_height) {
    if (o->velocity.y < -1.0f) {
      AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138),
                       hang ? g_unk009665f0 : g_unk009665f8,
                       o->collision_position.x, o->water_height,
                       o->collision_position.z);
    }
    FUN_0065c900(o);
  }
  who = o->character_context;
  if (who == g_unk00960574) {
    f32 t;
    o->f127c = 0.0f;
    t = o->context_timer + FRAMETIME;
    o->context_timer = t;
    if (o->ground_layer == 6 && !step) {
      *(u8 *)&o->character_context = 0xff;
    } else if (!hang && o->ground_layer != 6) {
      *(u8 *)&o->character_context = 0xff;
    } else {
      CHARACTERDATA *def = o->p54;
      if ((def->model_flags & 0x2000) == 0 && t >= 0.6f &&
          (def->game_character->flags144 & 0x2000) == 0 &&
          (o->p112c->buttons_pressed & g_unk0095f728) != 0 &&
          hi + k18 * span > o->water_height) {
        FUN_005cf760(o, 0, 0x62);
        if (g_unk00ad1dbc > 0.0f)
          o->velocity.y = g_unk00ad1dbc;
        o->flags1310 |= 0x8000;
        AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138),
                         hang ? g_unk009665f0 : g_unk009665f8,
                         o->collision_position.x, o->water_height,
                         o->collision_position.z);
        FUN_00439bf0(o, &o->collision_position, 1);
        if (g_unk00ad1dc0 != 0 && g_unk00ad1dc0((char *)o) != 0)
          o->context_variant_flags |= 0x40000;
      } else {
        if (o->ground_flags != 0 && hi + kc * span > o->water_height) {
          if (((Obj0065c5e0 *)o)->Check() == 0) {
            GAMECHARACTERDATA_s *c2 = def->game_character;
            if ((c2->flags148 & 0x2000000) == 0 &&
                (c2->flags14c & 0x2000) == 0) {
              *(u8 *)&o->character_context = 0xff;
            } else {
              o->ground_flags = 0;
              o->velocity.y = -1.0f;
            }
          }
        } else if (hi + k8 * span > o->water_height) {
          GAMECHARACTERDATA_s *c2 = def->game_character;
          if ((c2->flags148 & 0x2000000) == 0 && (c2->flags14c & 0x2000) == 0) {
            *(u8 *)&o->character_context = 0xff;
            AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138),
                             hang ? g_unk009665f0 : g_unk009665f8,
                             o->collision_position.x, o->water_height,
                             o->collision_position.z);
          }
        }
      }
    }
    if ((u8)o->character_context == 0xff) {
      FUN_0065c900(o);
      return;
    }
    if (o->character_context != g_unk00960574)
      return;
    {
      f32 w;
      u8 st = o->context_phase;
      if (st == 2) {
        ((Obj0065c570 *)o)->Tick();
      } else if (st == 1) {
        f32 *p;
        o->v964.x = 0.0f;
        p = AnimPlaying((ANIMPACKET_s *)&o->anim_time, o->context_animation, 1,
                        0);
        if (p != 0) {
          i32 done = 0;
          w = AnimListFrame(o->p50, o->context_animation, 0);
          u32 flags = o->context_variant_flags;
          u32 bit6 = (flags >> 6) & 1;
          f32 t2;
          if (bit6 == 0 && w >= 1.0f && *p >= w)
            done = 1;
          t2 = o->attach_offset.z - FRAMETIME;
          o->attach_offset.z = t2;
          if (t2 <= 0.0f) {
            o->context_phase = 0;
            if (bit6 == 0)
              done = 1;
          }
          if (done) {
            o->context_variant_flags = flags | 0x40;
            FUN_0063a750((struct Unk63a750Obj *)o,
                         (struct Unk63a750Obj *)o->force_target, 0.5f, 0.5f);
          }
        }
      } else {
        if ((o->p112c->buttons_pressed & g_unk0095f72c) != 0 &&
            o->v964.y == 0.0f && st == 0 && g_unk00961a9c != -1 &&
            ((i32 *)o->p50->animations)[g_unk00961a9c] != 0 &&
            AnimPlaying((ANIMPACKET_s *)&o->anim_time, g_unk00961a9c, 1, 1) ==
                0) {
          Opp0065cc60 opp;
          o->v964.x = 0.0f;
          o->context_phase = 1;
          o->context_animation = g_unk00961a9c;
          o->context_variant_flags &= 0xffffffbf;
          o->attach_offset.z = AnimDuration(
              o->character_id, o->context_animation, 0.0f, 0.0f, 1);
          SelectOpponent(o, 2.0f, 0.75f, 1, 0, (CONTEXTOPPONENT_s *)&opp, 3);
          o->force_target = (GameObject_s *)opp.a;
          o->blowup_target = (GIZMOBLOWUP_s *)opp.b;
          o->p9b0 = (void *)opp.c;
        } else if (o->v964.x > 0.0f) {
          f32 v;
          u32 b26;
          if ((o->p112c->buttons_pressed & g_unk0095f728) != 0)
            o->flags1418 |= 0x4000000;
          v = Unk_0065c6a0(o);
          if (v < o->height * 0.75) {
            o->v964.x = 0.0f;
          } else {
            if (o->v964.x > 2.5f)
              w = 1.0f - (o->v964.x - 2.5) * 2.0;
            else if (o->v964.x > 0.5f)
              w = 1.0f;
            else
              w = o->v964.x * 2.0;
            b26 = (o->flags1418 >> 26) & 1;
            o->v964.y = v * w;
            if (b26 && o->v964.x * 2.0 > w)
              o->v964.x = 0.5f;
            if ((o->p54->game_character->flags144 & 0x10) == 0 ||
                o->v964.x * 2.0 > w || b26)
              o->v964.x = o->v964.x - FRAMETIME;
          }
        } else {
          if ((o->context_phase == 0 &&
               (o->p112c->buttons_pressed & g_unk0095f730) != 0 &&
               (o->p54->game_character->flags148 & 0x40000000) != 0 &&
               Unk_0065c4c0(o) == 0 && g_unk00ad1db8 != 0) ||
              ((o->p112c->buttons_pressed & g_unk0095f728) != 0 &&
               (o->p54->game_character->b144 & 0x10) != 0)) {
            if (((o->p54->model_flags & 0x40002010) == 0 &&
                 (o->p54->game_character->flags13c & 0x800) == 0) ||
                (o->p54->game_character->b144 & 0x10) != 0) {
              f32 v = Unk_0065c6a0(o);
              o->v964.y = v;
              if ((o->p112c->buttons_pressed & g_unk0095f728) != 0)
                o->flags1418 &= 0xfbffffff;
              if (v > o->height) {
                o->v964.x = 3.0f;
                if ((o->p54->game_character->b144 & 0x10) != 0)
                  GameAudio_PlaySfx(0xbd, &o->collision_position, 0, 0);
              }
            }
          }
        }
      }
    }
    if (o->context_phase != 1)
      FUN_0065c720((Obj65c720 *)o);
    if (o->v964.x <= 0.0f)
      o->v964.y = 0.0f;
    return;
  }
  if (o->b257 == 0 && (g_unk00960488 == -1 || who != g_unk00960488) &&
      (hang || (o->ground_layer == 6 && step)) &&
      hi + k8 * span < o->water_height && ((Obj0065c5e0 *)o)->Check() != 0 &&
      !(o->ground_flags != 0 && hi + kc * span > o->water_height) &&
      !(g_unk0096049c != -1 && who == g_unk0096049c && o->velocity.y > 0.0f) &&
      !(g_unk0096048c != -1 && who == g_unk0096048c) &&
      !(g_unk009604a0 != -1 && who == g_unk009604a0) &&
      !(g_unk00960494 != -1 && who == g_unk00960494 &&
        o->collision_max.y - 0.025 >= o->water_height) &&
      !(g_unk009604c4 != -1 && who == g_unk009604c4)) {
    o->f127c += FRAMETIME;
    if (Unk_0065c4c0(o) != 0 &&
        (g_unk00960578 == -1 ||
         (who != g_unk00960578 && (o->flags1418 & 0x4000) == 0)) &&
        (o->p54->game_character->b144 & 0x10) == 0) {
      if ((o->flags1310 & 0x2000000) == 0)
        FUN_0065c900(o);
      if (g_unk0096049c != -1 && o->character_context == g_unk0096049c)
        *(u8 *)&o->character_context = 0xff;
      if ((u8)o->character_context == 0xff && o->f127c >= 0.3f &&
          (o->p112c->buttons_held & g_unk0095f728) != 0 &&
          (o->p54->game_character->b144 & 0x10) == 0) {
        o->velocity.y =
            SeekLinearF(o->velocity.y, 0.6f, (f32)(FRAMETIME * 3.0));
      }
      GameAudio_PlaySfx(0xb2, &o->collision_position, 0, 0);
      return;
    }
    Player_ClearContext(o, 0);
    o->b9dc = (u8)o->character_context;
    o->character_context = (u8)g_unk00960574;
    o->context_timer = 0.0f;
    o->context_duration = 0.0f;
    o->v964.x = 0.0f;
    o->v964.y = 0.0f;
    o->context_phase = 0;
    FUN_0065c720((Obj65c720 *)o);
    FastWeaponIn(o, 0);
    FUN_004c6fa0(o, 0);
    if (GameTimer.time_elapsed >= 0.1f) {
      FUN_0065c900(o);
      if (g_unk00aca588 != 0) {
        GameAudio_PlaySfx(0x61, &o->collision_position, 0, 0);
        AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138),
                         g_unk009665f4, o->collision_position.x,
                         o->water_height, o->collision_position.z);
      }
    }
    return;
  }
  o->f127c = 0.0f;
  if ((o->flags1310 & 0x2000000) != 0 && Unk_0065c4c0(o) != 0 &&
      (g_unk009604c4 == -1 || who != g_unk009604c4)) {
    FUN_005cf760(o, 0, 0x62);
    if (g_unk00ad1dbc > 0.0f)
      o->velocity.y = g_unk00ad1dbc;
    o->flags1310 |= 0x8000;
    if (hang || (o->ground_layer == 6 && step)) {
      AddGameDebrisXYZ(*(APIDEBRISSYS_s **)(((char *)WORLD) + 0x138),
                       hang ? g_unk009665f0 : g_unk009665f8,
                       o->collision_position.x, o->water_height,
                       o->collision_position.z);
    }
  }
}
