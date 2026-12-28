// batman/unk_0042f290.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/cheats_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gamecamera_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/headtarget.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "batman_types.h"
#include "leveldata_unk.h"
#include "worldinfo_unk.h"

// GLOBAL: LEGOBATMAN 0x00936c64
f32 g_unk00936c64 = 0.02f;
// GLOBAL: LEGOBATMAN 0x00936c68
f32 g_unk00936c68 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00936c6c
f32 g_unk00936c6c = 0.01f;
// GLOBAL: LEGOBATMAN 0x00936c70
f32 g_unk00936c70 = 0.1f;
// GLOBAL: LEGOBATMAN 0x00936c74
i32 g_unk00936c74 = 1033476506; // 0.075
// GLOBAL: LEGOBATMAN 0x00936c78
i32 g_unk00936c78 = 0;
// GLOBAL: LEGOBATMAN 0x00936c7c
i32 g_unk00936c7c = 1053609165; // 0.4
// GLOBAL: LEGOBATMAN 0x00936d48
f32 g_unk00936d48 = 32768.0f;

// FUNCTION: LEGOBATMAN 0x0042f290
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042f350
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042f370
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0042f290(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk42f3a0Cfg {
  char pad0[0x1ec];
  signed char idxB;
  char pad1ed[3];
  signed char idxA;
};
struct Unk42f3a0Ref {
  char pad0[0x24];
  Unk42f3a0Cfg *cfg;
};
struct Unk42f3a0Tab {
  char pad0[0x14];
  i32 v[1];
};
struct Unk42f3a0 {
  char pad0[0x50];
  Unk42f3a0Tab *tab;
  Unk42f3a0Ref *ref;
  char pad58[0x80 - 0x58];
  char base[0x258 - 0x80];
  char enabled;
};

// FUNCTION: LEGOBATMAN 0x0042f3a0
char *FUN_0042f3a0(Unk42f3a0 *o) {
  if (o->enabled != 0) {
    Unk42f3a0Cfg *c = o->ref->cfg;
    int a = c->idxA;
    if (a == -1 || o->tab->v[a] == 0) {
      a = c->idxB;
      if (a == -1 || o->tab->v[a] == 0) {
        return o->base;
      }
    }
    return (char *)o + 0xbc8 + a * 64;
  }
  return o->base;
}

struct Unk42fe30Cfg {
  char pad0[0x1ec];
  signed char idxC;
  char pad1ed[0x208 - 0x1ed];
  signed char idxA;
  signed char idxB;
};
struct Unk42fe30Ref {
  char pad0[0x24];
  Unk42fe30Cfg *cfg;
};
struct Unk42fe30 {
  char pad0[0x50];
  Unk42f3a0Tab *tab;
  Unk42fe30Ref *ref;
  char pad58[0x80 - 0x58];
  char base[0x258 - 0x80];
  char enabled;
};

struct Unk0042f410Info {
  char pad0[8];
  u64 flags;
};
struct Unk0042f410Ext {
  char pad0[0x104];
  i32 f104;
  i32 f108;
  i32 f10c;
  i32 f110;
};
struct Unk0042f410Inner {
  char pad0[0xc];
  Unk0042f410Ext *ext;
};
struct Unk0042f410Ref {
  char pad0[4];
  u32 flags4;
};
struct Unk0042f410Obj {
  char pad0[0x50];
  Unk0042f410Inner *inner;
  Unk0042f410Ref *ref;
  char pad58[0x1fc - 0x58];
  u32 flags1fc;
  char pad200[0x257 - 0x200];
  char f257;
  char pad258[0x9db - 0x258];
  signed char f9db;
};
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

// FUNCTION: LEGOBATMAN 0x0042f410
i32 FUN_0042f410(Unk0042f410Obj *o) {
  if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && o->f257 == 0) {
    Unk0042f410Ext *e = o->inner->ext;
    if (e->f104 != 0) {
      signed char c = o->f9db;
      if ((((Unk0042f410Info *)CInfo)[c].flags & 0x8000) == 0) {
        if (o->ref->flags4 & 0x20) {
          if (e->f108 == 0 || e->f10c == 0 || e->f110 == 0)
            return 0;
        }
        if (c != 0x15 && c != 0x41 && c != 0x33 && c != 0x3b && c != 0x39)
          return 1;
      }
    }
  }
  return 0;
}

struct Unk4b5ed0Obj;
struct Unk4b5ed0Vec;
struct nupad_s;
struct Zap4e0Obj;
struct NURAND_s;
struct Zap4e0Game {
  char pad0[0x13c];
  u32 f13c;
  char pad140[0x148 - 0x140];
  u32 f148;
  char pad14c[0x1f0 - 0x14c];
  signed char locator;
  char pad1f1[0x22b - 0x1f1];
  u8 f22b;
};
struct Zap4e0Char {
  char pad0[4];
  u32 flags4;
  char pad8[0x24 - 8];
  Zap4e0Game *game;
};
struct Zap4e0Model {
  char pad0[0xc];
  void **table;
};
struct Zap4e0Pad {
  nupad_s *pad;
};
struct Zap4e0Obj {
  char pad0[8];
  u32 packet[1];
  char padc[0x50 - 0xc];
  Zap4e0Model *model;
  Zap4e0Char *ch;
  char pad58[0x5a - 0x58];
  u16 angle;
  nuvec_s pos5c;
  char pad68[0x80 - 0x68];
  nuvec_s pos80;
  char pad8c[0x190 - 0x8c];
  nuvec_s pos190;
  char pad19c[0x1fc - 0x19c];
  u32 flags1fc;
  char pad200[0x246 - 0x200];
  u16 facing;
  char pad248[0x24d - 0x248];
  u8 b24d;
  char pad24e[0x257 - 0x24e];
  char dead;
  char pad258[0x988 - 0x258];
  f32 f988;
  f32 timer;
  char pad990[0x9a8 - 0x990];
  Zap4e0Obj *target;
  char pad9ac[0x9d0 - 0x9ac];
  i16 anim;
  char pad9d2[0x9db - 0x9d2];
  u8 state;
  char pad9dc[0x9df - 0x9dc];
  u8 b9df;
  char pad9e0[0x9e4 - 0x9e0];
  u32 flags;
  char pad9e8[0xbc8 - 0x9e8];
  char locators[0x112c - 0xbc8];
  Zap4e0Pad *pad;
  char pad1130[0x1298 - 0x1130];
  i32 light;
  char pad129c[0x131c - 0x129c];
  u8 jump_state;
  char pad131d[0x15b0 - 0x131d];
  i16 id;
  char pad15b2[0x1638 - 0x15b2];
  i16 shoot_anim;
  char pad163a[0x1648 - 0x163a];
};
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s g_unk00936f10[71];
// GLOBAL: LEGOBATMAN 0x00ac7454
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x009612e4
extern f32 Unk009612e4;
// GLOBAL: LEGOBATMAN 0x0095fd58
extern NURAND_s GAMERAND;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
i32 Cheat_IsOn(CHEAT_s *cheat);
f32 *AnimPlaying(struct ANIMPACKET_s *packet, i32 animation, i32 target,
                 i32 source);
f32 AnimListFrame(struct CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern "C" float NuAnimEndFrame(void *animation_data);
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 b,
              i32 c, i32 d);
void GameCam_HitJudder(void);
i32 qrand(void);
void GetUnk4b5ed0Pos(Unk4b5ed0Obj *obj, nuvec_s *out);
void FUN_004b5f50(WORLDINFO_s *world, Zap4e0Obj *obj, nuvec_s *a, nuvec_s *b,
                  f32 dist);
i32 ObjLandReady(GameObject_s *obj);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);
void SetWeaponOut(GameObject_s *object);
float NuFloatRand(struct NURAND *rand);

// FUNCTION: LEGOBATMAN 0x0042f4e0
void FUN_0042f4e0(GameObject_s *obj_, i32 unused, i32 pressed) {
  Zap4e0Obj *obj = (Zap4e0Obj *)obj_;
  f32 temp;
  i32 event = 0;
  nuvec_s end;
  nuvec_s offset;
  nuvec_s candpos;
  f32 nearest;
  f32 animation_end;
  f32 lightning_start;
  f32 lightning_end;
  f32 *frame;
  Zap4e0Obj *target;
  if (obj->state == 0x16) {
    nuvec_s origin;
    frame = AnimPlaying((ANIMPACKET_s *)obj->packet, obj->anim, 1, 0);
    if (frame == 0) {
      return;
    }
    target = obj->target;
    nuvec_s *zap_origin = (nuvec_s *)FUN_0042f3a0((Unk42f3a0 *)obj);
    if ((obj->flags & 0x40) == 0) {
      f32 start = AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->anim, 0);
      if (start >= 1.0f && *frame >= start) {
        event = 1;
      }
      if (!(start >= 1.0f) || event != 0) {
        obj->flags |= 0x40;
      }
      if ((obj->flags & 0x40) != 0) {
        NewBuzz(obj->pad->pad, 0.1f, 0);
        if (target != 0) {
          NuAtan2D(obj->pos80.x - target->pos80.x,
                   obj->pos80.z - target->pos80.z);
          i32 deactivated;
          if ((obj->flags1fc & 0x80) != 0 &&
              Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERZAPPER]) != 0 &&
              (target->ch->flags4 & 0x10) != 0) {
            g_unk00ac7454 = 1;
            if (ObjHitObj((GameObject_s *)obj, (GameObject_s *)target, -1,
                          0x401, 0, 1) == 2) {
              goto after_event;
            }
            deactivated =
                DeactivatePlayer((GameObject_s *)target, Unk009612e4, 0);
          } else {
            deactivated = DeactivatePlayer((GameObject_s *)obj->target,
                                           Unk009612e4, (GameObject_s *)obj);
          }
          if (deactivated != 0 && (obj->flags1fc & 0x80) != 0) {
            GameCam_HitJudder();
            if (Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERASTROMECH]) != 0 &&
                (target->ch->flags4 & 0x10) != 0 &&
                (target->ch->game->f13c & 0x40) == 0) {
              target->b9df = 2;
              target->f988 =
                  (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * (f64)0.3f +
                        (f64)0.2f);
            }
          }
        } else {
          AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x34, zap_origin);
        }
      }
    }
  after_event:
    animation_end = NuAnimEndFrame(obj->model->table[obj->anim]);
    lightning_start =
        AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->anim, 1);
    if (lightning_start >= 1.0f && lightning_start < animation_end) {
      lightning_end =
          AnimListFrame((CHARACTERMODEL_s *)obj->model, obj->anim, 2);
      if (lightning_end > lightning_start) {
        if (animation_end < lightning_end) {
          lightning_end = animation_end;
        }
        if (*frame >= lightning_start && *frame <= lightning_end &&
            obj->light != -1) {
          signed char loc = obj->ch->game->locator;
          if (loc != -1) {
            nuvec_s *s = (nuvec_s *)(obj->locators + loc * 64);
            ((i32 *)&origin)[0] = ((i32 *)&obj->locators[loc * 64])[0];
            ((i32 *)&origin)[1] = ((i32 *)s)[1];
            ((i32 *)&origin)[2] = ((i32 *)s)[2];
          } else {
            ((i32 *)&origin)[0] = ((i32 *)&obj->pos190)[0];
            ((i32 *)&origin)[1] = ((i32 *)&obj->pos190)[1];
            ((i32 *)&origin)[2] = ((i32 *)&obj->pos190)[2];
          }
          if (target != 0) {
            GetUnk4b5ed0Pos((Unk4b5ed0Obj *)target, (nuvec_s *)&end);
          } else {
            end.x = end.y = 0.0f;
            end.z = 0.36f * 0.8f;
            offset.x =
                (f32)((f64)0.1f -
                      (f64)NuFloatRand((struct NURAND *)&GAMERAND) * (f64)0.2f);
            offset.y =
                (f32)((f64)0.1f -
                      (f64)NuFloatRand((struct NURAND *)&GAMERAND) * (f64)0.2f);
            offset.z =
                (f32)((f64)0.1f -
                      (f64)NuFloatRand((struct NURAND *)&GAMERAND) * (f64)0.2f);
            NuVecRotateY(&end, &end, obj->facing);
            NuVecAdd(&end, &end, &origin);
            NuVecAdd(&end, &end, &offset);
          }
          temp = NuVecDist(&origin, &end, 0);
          FUN_004b5f50(WORLD, obj, &origin, &end, temp);
          if (event != 0) {
            if (target != 0) {
              AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x88, &end);
            }
            GameAudio_PlaySfxById(GetSfxId("Riddler_MindControl_Zap"),
                                  &obj->pos80, GameAudio_GetPlrSfxBits(obj), 1);
          }
        }
      }
    }
    SetObjAsHeadTarget((GameObject_s *)obj, (GameObject_s *)target, 3, 1.0f,
                       0.0f, 0.0f);
    temp = obj->timer - FRAMETIME;
    obj->timer = temp;
    if (temp <= 0.0f) {
      obj->state = 0xff;
    }
    return;
  }
  if (pressed == 0) {
    return;
  }
  if ((obj->ch->game->f148 & 0x2000) == 0) {
    return;
  }
  i32 anim;
  if (obj->jump_state == 1) {
    if (obj->state != 0xff) {
      return;
    }
    if (obj->model->table[0x3c] == 0) {
      return;
    }
    anim = 0x3c;
  } else {
    void **table;
    if (obj->b24d == 0 || ObjLandReady((GameObject_s *)obj) == 0) {
      return;
    }
    table = obj->model->table;
    if (table[0x1a2] != 0) {
      anim = 0x1a2;
    } else {
      anim = obj->shoot_anim;
      if (table[obj->shoot_anim] == 0) {
        return;
      }
      anim = obj->shoot_anim;
      if (anim == -1) {
        return;
      }
    }
  }
  nearest = 0.36f;
  obj->target = 0;
  NuVecRotateY(&offset, &v001, obj->angle);
  {
    nuvec_s origin;
    Zap4e0Obj *cand = (Zap4e0Obj *)Obj;
    i32 index;
    for (index = 0; index < HIGHGAMEOBJECT; index++, cand++) {
      if (cand == obj) {
        continue;
      }
      if (FUN_0042f410((Unk0042f410Obj *)cand) == 0) {
        if ((obj->flags1fc & 0x80) == 0 || (cand->flags1fc & 1) == 0 ||
            (cand->flags1fc & 0x1000) == 0 || cand->dead != 0 ||
            cand->state == 0x17) {
          continue;
        }
        if ((obj->ch->flags4 & 0x40) == 0 || cand->ch->game->f22b != 1) {
          if (Cheat_IsOn(&g_unk00936f10[CHEAT_SUPERZAPPER]) == 0 ||
              cand->model->table[0x41] == 0) {
            continue;
          }
        }
      }
      {
        signed char loc = obj->ch->game->locator;
        if (loc != -1) {
          nuvec_s *s = (nuvec_s *)(obj->locators + loc * 64);
          ((i32 *)&origin)[0] = ((i32 *)&obj->locators[loc * 64])[0];
          ((i32 *)&origin)[1] = ((i32 *)s)[1];
          ((i32 *)&origin)[2] = ((i32 *)s)[2];
        } else {
          ((i32 *)&origin)[0] = ((i32 *)&obj->pos190)[0];
          ((i32 *)&origin)[1] = ((i32 *)&obj->pos190)[1];
          ((i32 *)&origin)[2] = ((i32 *)&obj->pos190)[2];
        }
      }
      GetUnk4b5ed0Pos((Unk4b5ed0Obj *)cand, (nuvec_s *)&candpos);
      f32 dsq = NuVecDistSqr(&candpos, &origin, &end);
      if (dsq < nearest && offset.z * end.z + offset.x * end.x > 0.0) {
        nearest = dsq;
        obj->target = cand;
      }
    }
  }
  obj->state = 0x16;
  obj->anim = anim;
  obj->timer = AnimDuration(obj->id, obj->anim, 0.0f, 0.0f, 1);
  obj->flags &= ~0x40;
  if (obj->target != 0) {
    FaceOpponent((GameObject_s *)obj, &obj->target->pos5c);
  }
  SetWeaponOut((GameObject_s *)obj);
}

// FUNCTION: LEGOBATMAN 0x0042fe30
char *FUN_0042fe30(Unk42fe30 *o) {
  if (o->enabled != 0) {
    Unk42fe30Cfg *c = o->ref->cfg;
    int a = c->idxA;
    if (a == -1 || o->tab->v[a] == 0) {
      a = c->idxB;
      if (a == -1 || o->tab->v[a] == 0) {
        a = c->idxC;
        if (a == -1 || o->tab->v[a] == 0) {
          goto fail;
        }
      }
    }
    return (char *)o + 0xbc8 + a * 64;
  }
fail:
  return o->base;
}

struct nuvec_s;

struct Unk42fec0Target {
  char pad0[0x5a];
  u16 f5a;
  char pad5c[0x246 - 0x5c];
  u16 f246;
};

struct Unk42fec0Obj {
  char pad0[0x5a];
  u16 f5a;
  f32 f5c;
  char pad60[4];
  f32 f64;
  f32 f68;
  f32 f6c;
  f32 f70;
  char pad74[0x9a8 - 0x74];
  Unk42fec0Target *f9a8;
  char pad9ac[0x1440 - 0x9ac];
  f32 f1440;
  f32 f1444;
  f32 f1448;
};

// FUNCTION: LEGOBATMAN 0x0042fec0
void FUN_0042fec0(Unk42fec0Obj *obj) {
  Unk42fec0Target *t = obj->f9a8;
  if (t != 0) {
    i32 iv[3];
    iv[0] = g_unk00936c74;
    iv[1] = g_unk00936c78;
    iv[2] = g_unk00936c7c;
    f32 *v = (f32 *)iv;
    NuVecRotateY((nuvec_s *)v, (nuvec_s *)v, t->f246);
    NuVecAdd((nuvec_s *)v, (nuvec_s *)v, (nuvec_s *)((char *)t + 0x5c));
    obj->f68 = obj->f1440 = (v[0] - obj->f5c) * 10.0;
    obj->f6c = obj->f1444 = 0.0f;
    obj->f70 = obj->f1448 = (v[2] - obj->f64) * 10.0;
    obj->f5a = t->f5a + 0x8000;
  } else {
    obj->f68 = obj->f1440 = 0.0f;
    obj->f6c = obj->f1444 = 0.0f;
    obj->f70 = obj->f1448 = 0.0f;
  }
}

struct Unk430970Obj {
  char pad0[8];
  f32 frame; // 0x08
  char pad0c[0x80 - 0x0c];
  nuvec_s position; // 0x80
  char pad8c[0x246 - 0x8c];
  u16 facing; // 0x246
  char pad248[0x9db - 0x248];
  char kind; // 0x9db
  char pad9dc[0x9e4 - 0x9dc];
  u8 flags; // 0x9e4
};

extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c; // GameShadow probe height
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix, i32 flags);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
extern "C" i32 ShadowInfo(void);
void ResetShadowMapRendering(void);
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane,
                              numtx_s *result);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

struct GAMECAMERA_s;
struct ShockGame {
  char pad0[0x150];
  u32 f150;
  char pad154[0x208 - 0x154];
  signed char locator;
};
struct ShockChar {
  char pad0[4];
  u32 flags4;
  char pad8[0x24 - 8];
  ShockGame *game;
};
struct ShockModel {
  char pad0[0xc];
  void **table;
};
struct ShockPadHolder {
  nupad_s *pad;
  char pad4[0x28 - 4];
  f32 f28;
};
struct ShockObj {
  char pad0[8];
  u32 packet[1];
  char padc[0x50 - 0xc];
  ShockModel *model;
  ShockChar *ch;
  char pad58[0x5a - 0x58];
  u16 angle;
  char pad5c[0x80 - 0x5c];
  nuvec_s pos80;
  char pad8c[0x19c - 0x8c];
  nuvec_s lower;
  char pad1a8[0x1fc - 0x1a8];
  u32 flags1fc;
  char pad200[0x246 - 0x200];
  u16 facing;
  char pad248[0x24c - 0x248];
  u8 b24c;
  u8 b24d;
  char pad24e[0x257 - 0x24e];
  char dead;
  char pad258[0x94c - 0x258];
  nuvec_s rows[4];
  char pad97c[0x988 - 0x97c];
  f32 f988;
  f32 timer;
  char pad990[0x9a8 - 0x990];
  ShockObj *target;
  char pad9ac[0x9b0 - 0x9ac];
  void *p9b0;
  char pad9b4[0x9d0 - 0x9b4];
  i16 anim;
  char pad9d2[0x9da - 0x9d2];
  u8 b9da;
  char state;
  char pad9dc[0x9df - 0x9dc];
  u8 b9df;
  char pad9e0[0x9e4 - 0x9e0];
  u32 flags9e4;
  char pad9e8[0xbc8 - 0x9e8];
  char locators[0x112c - 0xbc8];
  ShockPadHolder *padh;
  char pad1130[0x1158 - 0x1130];
  void *p1158;
  char pad115c[0x130c - 0x115c];
  u32 f130c;
  char pad1310[0x131d - 0x1310];
  u8 b131d;
  char pad131e[0x140c - 0x131e];
  u32 f140c;
  u32 f1410;
  char pad1414[0x1534 - 0x1414];
  f32 f1534;
  char pad1538[0x15b0 - 0x1538];
  i16 id;
  char pad15b2[0x1634 - 0x15b2];
  i16 weapon_anim;
  char pad1636[0x1648 - 0x1636];
};
// GLOBAL: LEGOBATMAN 0x00936408
extern i16 id_PENGUIN_BOMB;
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
i32 KillGameObject(GameObject_s *obj, i32 a, i32 b);
void KillParts(GameObject_s *go, i32 animation, i32 excluded, i32 mode,
               f32 vertical_scale, i32 use_reset_velocity, u16 *angle, f32 amp);
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);
void Hint_SetComplete(i32 id);
void Player_ClearContext(GameObject_s *obj, i32 mode);
i32 CannotKill(struct Obj005dfb50 *obj);
void SlowWeaponIn(GameObject_s *object);
void FastWeaponIn(GameObject_s *obj, i32 force_sound);

// FUNCTION: LEGOBATMAN 0x0042ffd0
void ElectricShock_MoveCode(GameObject_s *go, int unused, int pressed) {
  ShockObj *obj = (ShockObj *)go;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  f32 *frame;
  f32 temp;
  f32 dist;
  ShockObj *target;
  nuvec_s forward;
  nuvec_s delta;
  if (obj->state == 0x7b) {
    target = obj->target;
    if (target == 0 || target->state != 0x71) {
      obj->state = 0xff;
      return;
    }
    temp = obj->timer - FRAMETIME;
    obj->timer = temp;
    if (temp <= 0.0f) {
      obj->state = 0xff;
    }
    frame = AnimPlaying((ANIMPACKET_s *)obj->packet, obj->anim, 0, 0);
    if (frame == 0) {
      return;
    }
    target = obj->target;
    nuvec_s *hand = (nuvec_s *)FUN_0042fe30((Unk42fe30 *)obj);
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)(*(i32 *)((char *)WORLD->p138 + 8) + 0x6f4),
        (nuvec_s *)(obj->locators + obj->ch->game->locator * 64), 0x1e,
        FRAMETIME, 0, 0, 0);
    if ((obj->flags9e4 & 0x40) == 0) {
      f32 mtx[16];
      i32 *iv = (i32 *)&forward;
      iv[0] = g_unk00936c74;
      iv[1] = g_unk00936c78;
      iv[2] = g_unk00936c7c;
      nuvec_s *v = &forward;
      NuVecRotateY(v, v, obj->facing);
      NuVecAdd(v, v, &obj->pos80);
      NuMtxSetIdentity((numtx_s *)mtx);
      NuMtxTranslate((numtx_s *)mtx, v);
      obj->rows[0] = *(nuvec_s *)&mtx[0];
      obj->rows[1] = *(nuvec_s *)&mtx[4];
      obj->rows[2] = *(nuvec_s *)&mtx[8];
      obj->rows[3] = *(nuvec_s *)&mtx[12];
      obj->flags9e4 |= 0x40;
    } else {
      if (target != 0 &&
          *(u8 *)(*(i32 *)((char *)WORLD + 0x2b04) + 0xf3e) != 0) {
        temp = obj->f988 - FRAMETIME;
        obj->f988 = temp;
        if (temp < 0.0f) {
          obj->f988 = 0.1f;
          if ((f32)qrand() < g_unk00936d48) {
            target->flags9e4 |= 1;
            obj->flags9e4 |= 1;
            GameCam_NewShake(GameCam, 1.0f, 0.5f, 1.0f);
          } else {
            target->flags9e4 &= ~1;
            obj->flags9e4 &= ~1;
          }
        }
      }
      if (obj->timer <= 0.0f) {
        obj->state = 0xff;
        AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 2, hand);
        NewBuzz(obj->padh->pad, 0.1f, 0);
        GameAudio_PlaySfxById(GetSfxId("Joker_Elec_Hand_end"), &obj->pos80,
                              GameAudio_GetPlrSfxBits(obj), 1);
        if (target != 0) {
          if (target->b24c != 0xff) {
            ObjHitObj((GameObject_s *)obj, (GameObject_s *)target, 2, 0, 0, 1);
          } else {
            i32 points;
            target->flags9e4 &= ~1;
            KillParts((GameObject_s *)target, -1, -1, 0, 0.0f, 0, 0, 0.0f);
            KillGameObject((GameObject_s *)target, 2, 0);
            points = target->b9da * 100;
            if (points > 0) {
              AddMiscPickups(&target->pos80, -1, points, 0, 1);
            }
          }
          if ((obj->flags1fc & 0x80) != 0) {
            GameCam_HitJudder();
          }
        } else {
          AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 0x34, hand);
        }
      } else {
        GameAudio_PlaySfxById(GetSfxId("Joker_Elec_Hand_Loop"), &obj->pos80,
                              GameAudio_GetPlrSfxBits(obj), 1);
      }
    }
    SetObjAsHeadTarget((GameObject_s *)obj, (GameObject_s *)target, 3, 1.0f,
                       0.0f, 0.0f);
    return;
  }
  if (obj->state == 0x71) {
    target = obj->target;
    if (target != 0 && (target->flags1fc & 0x1000) != 0 && target->dead == 0 &&
        target->state == 0x7b && target->target == obj) {
      return;
    }
    obj->state = 0xff;
    return;
  }
  if ((obj->flags1fc & 0x80) == 0) {
    return;
  }
  if (pressed == 0) {
    return;
  }
  if ((obj->ch->game->f150 & 1) == 0) {
    return;
  }
  if (ObjLandReady((GameObject_s *)obj) == 0) {
    return;
  }
  if (obj->model->table[0x117] == 0) {
    return;
  }
  if (obj->b24d == 0) {
    return;
  }
  if (ObjLandReady((GameObject_s *)obj) == 0) {
    return;
  }
  temp = 0.36f;
  obj->target = 0;
  obj->p9b0 = 0;
  NuVecRotateY(&forward, &v001, obj->angle);
  obj->target = 0;
  {
    ShockObj *cand = (ShockObj *)Obj;
    i32 index;
    for (index = 0; index < HIGHGAMEOBJECT; index++, cand++) {
      if ((cand->flags1fc & 0x1000) == 0 || cand->dead != 0 ||
          (cand->f140c & 0x80000000) != 0 || (cand->ch->flags4 & 0x2000) != 0 ||
          cand->id == id_PENGUIN_BOMB) {
        continue;
      }
      if (cand->p1158 != 0 && cand->state == 0x3b) {
        continue;
      }
      if (CannotKill((Obj005dfb50 *)cand) != 0) {
        continue;
      }
      if (cand->f1534 > 0.0f) {
        continue;
      }
      if ((cand->f1410 & 0x4000000) != 0 || cand == obj) {
        continue;
      }
      i32 can = FUN_0042f410((Unk0042f410Obj *)cand);
      if (can == 0 &&
          ((obj->flags1fc & 0x80) == 0 || (cand->flags1fc & 1) == 0 ||
           (cand->flags1fc & 0x1000) == 0 || cand->dead != can ||
           cand->state == 0x17)) {
        continue;
      }
      if (cand->lower.y > obj->pos80.y) {
        continue;
      }
      dist = NuVecDistSqr(&cand->pos80, &obj->pos80, &delta);
      if (dist < temp && delta.x * forward.x + delta.z * forward.z > 0.0) {
        temp = dist;
        obj->target = cand;
      }
    }
  }
  target = obj->target;
  if (target == 0) {
    return;
  }
  {
    u32 level;
    if (obj->b9da < 0xff && obj->b9df == 1 && (obj->flags1fc & 0x80) != 0) {
      level = obj->b9da + 1;
    } else {
      level = 1;
    }
    obj->flags9e4 &= 0xffffffbe;
    obj->timer = 1.5f;
    obj->f988 = 0.0f;
    obj->state = 0x7b;
    obj->anim = 0x117;
    obj->b9da = (u8)level;
    Player_ClearContext((GameObject_s *)target, 1);
    target->state = 0x71;
    target->target = obj;
    target->anim = target->model->table[0x117] != 0 ? 0x117 : 5;
    target->flags9e4 &= ~1;
    target->b9da = (u8)level;
    Hint_SetComplete(0x1c0);
  }
  if ((obj->f130c & 0x80000) != 0 && obj->b131d == 0 && obj->state != 6 &&
      obj->state != 7) {
    if (obj->b24d != 0 && obj->padh->f28 == 0.0f &&
        obj->model->table[obj->weapon_anim] != 0) {
      if (obj->state == -1 ||
          (((Unk0042f410Info *)CInfo)[obj->state].flags & 4) != 0) {
        SlowWeaponIn((GameObject_s *)obj);
        return;
      }
    }
    FastWeaponIn((GameObject_s *)obj, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00430970
void FUN_00430970(Unk430970Obj *obj) {
  if (obj != 0 && obj->kind == '{' && WORLD->lev_objs[0xf3].active != 0 &&
      (obj->flags & 1) != 0) {
    i32 iv[3];
    numtx_s mtx;
    numtx_s refl;
    nuvec_s pos;
    iv[0] = g_unk00936c74;
    iv[1] = g_unk00936c78;
    iv[2] = g_unk00936c7c;
    nuvec_s *v = (nuvec_s *)iv;
    EvalAnim(&WORLD->lev_objs[0xf3].special, obj->frame, &mtx, 0);
    NuMtxRotateY(&mtx, obj->facing + 0x8000);
    NuVecRotateY(v, v, obj->facing);
    NuVecAdd(v, v, &obj->position);
    NuMtxTranslate(&mtx, v);
    NuSpecialDrawAt(&WORLD->lev_objs[0xf3].special, &mtx);
    NuMtxGetTranslation(&mtx, &pos);
    f32 h = GameShadow(0, &pos, g_unk009ca98c, -1);
    if (h != 2000000.0 && ShadowInfo() == 2) {
      ResetShadowMapRendering();
      if (MatrixReflectionVU0_AXISY(&mtx, h, WORLD->current_level->reflect_y,
                                    &refl) != 0) {
        NuRndrStartReflectionRender(0);
        NuSpecialDrawAt(&WORLD->lev_objs[0xf3].special, &refl);
        NuRndrEndReflectionRender();
      }
    }
  }
}
