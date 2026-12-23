// gameapi/unk_00663840.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x00663840
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006638e0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006638f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00663840(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk663db0Entry {
  void *key;
  char pad[0x34];
};
extern Unk663db0Entry lbl_00ad2198[4];

#include <string.h>

// FUNCTION: LEGOBATMAN 0x00663910
void FUN_00663910(void) { memset(lbl_00ad2198, 0, 0xe0); }

#include "../nu2api/numath/nufloat.h"

struct nuhspecial_s;
i32 ActionFromName(const char *name);
int NuStrCmp(const char *a, const char *b);
char *NuSpecialGetName(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);
// GLOBAL: LEGOBATMAN 0x00851479
extern const char g_str00851479[];

struct Unk663930Elem {
  char pad0[4];
  char special[0x1c]; // 0x04
  u16 flags;          // 0x20
  char pad22[6];
};
struct Unk663930Scene {
  char pad0[8];
  u8 count; // 0x08
  char pad9[0x24 - 9];
  Unk663930Elem *elems; // 0x24
};
struct Unk663930Ref {
  char pad0[0x34];
  Unk663930Scene *scene;
};
struct Unk663930Vec {
  u32 x, y, z;
};
struct Unk663930Entry {
  Unk663930Ref *key;   // 0x00
  Unk663930Ref *other; // 0x04
  char pad8[8];
  f32 rangeSqr;     // 0x10
  void *special;    // 0x14
  i32 action0;      // 0x18
  i32 action1;      // 0x1c
  i32 action2;      // 0x20
  u8 b24;           // 0x24
  u8 b25;           // 0x25
  u16 w26;          // 0x26
  u8 b28;           // 0x28
  char pad29[3];    //
  Unk663930Vec off; // 0x2c
};

// FUNCTION: LEGOBATMAN 0x00663930
void Unk_00663930(Unk663930Ref *key, Unk663930Ref *other, const char *name,
                  const char *a0, const char *a1, const char *a2,
                  Unk663930Vec *off, u16 w, f32 range, u8 b) {
#define T ((Unk663930Entry *)lbl_00ad2198)
  for (i32 i = 0; i < 4; i++) {
    if (T[i].key == 0) {
      T[i].key = key;
      if (other != 0) {
        T[i].other = other;
        for (i32 j = 0; j < T[i].other->scene->count; j++)
          T[i].other->scene->elems[j].flags |= 8;
      }
      T[i].b24 = 1;
      T[i].b25 = 0;
      T[i].b28 = b;
      T[i].action0 = ActionFromName(a0);
      T[i].action1 = ActionFromName(a1);
      T[i].action2 = ActionFromName(a2);
      T[i].w26 = w;
      T[i].off = *off;
      T[i].rangeSqr = range * range;
      Unk663930Scene *scene = T[i].key->scene;
      if (NuStrCmp(name, g_str00851479) != 0) {
        for (i32 j = 0; j < scene->count; j++) {
          if (NuSpecialExistsFn((nuhspecial_s *)scene->elems[j].special) &&
              NuStrCmp(
                  NuSpecialGetName((nuhspecial_s *)scene->elems[j].special),
                  name) == 0) {
            T[i].special = scene->elems[j].special;
            break;
          }
        }
      }
      if (T[i].special == 0)
        T[i].special = scene->elems[0].special;
      return;
    }
  }
#undef T
}

struct Unk663ad0Msg {
  char *text;     // 0x00
  void *position; // 0x04
  u32 pad8;
  f32 scale; // 0x0c
  u32 pad10;
  u8 r, g, b; // 0x14
  u8 alpha;   // 0x17
  u32 flags;  // 0x18
  u32 pad1c[12];
  u16 w4c;
  u8 b4e;
  u8 b4f;
};
struct Unk663ad0Vec {
  f32 x, y, z;
};
struct Unk663ad0Obj {
  char pad0[0x5c];
  Unk663ad0Vec pos;
  char pad68[0xa8 - 0x68];
  f32 fa8;
  char padac[0x17c - 0xac];
  f32 f17c;
  char pad180[0x188 - 0x180];
  f32 f188;
  char pad18c[0x1dc - 0x18c];
  f32 f1dc;
  char pad1e0[0x259 - 0x1e0];
  u8 b259;
  char pad25a[0x1524 - 0x25a];
  f32 f1524;
};

// GLOBAL: LEGOBATMAN 0x00960c98
extern Unk663ad0Msg AddGameMsg_Default;
// GLOBAL: LEGOBATMAN 0x00a95800
extern char *g_unk00a95800;
// GLOBAL: LEGOBATMAN 0x00a96020
extern f32 GameTimeElapsed;
// GLOBAL: LEGOBATMAN 0x00a96028
extern f32 g_unk00a96028;
int NuStrCpy(char *dst, const char *src);
void *AddGameMsg(Unk663ad0Msg *message);

// FUNCTION: LEGOBATMAN 0x00663ad0
void FUN_00663ad0(Unk663ad0Obj *obj, f32 scale, f32 intensity) {
  Unk663ad0Vec v;
  f32 s;
  u16 a;
  Unk663ad0Msg msg;
  char buf[128];
  v = obj->pos;
  u8 b = obj->b259;
  v.y = obj->f1524 * obj->fa8 + obj->pos.y + (obj->f188 - obj->f17c);
  s = obj->f1dc * 0.05f;
  b &= 7;
  a = (u16)(b << 13);
  v.x = NuSinApprox((u16)(i32)(NuFmod(GameTimeElapsed, 1.5f) / 1.5 * 65536.0) +
                    a) *
            s +
        v.x;
  v.y = s * 0.75 *
            NuSinApprox(
                (u16)(i32)(NuFmod(GameTimeElapsed, 1.174f) / 1.174f * 65536.0) +
                a) +
        v.y;
  v.z =
      NuSinApprox(
          (u16)(i32)(NuFmod(GameTimeElapsed, 1.259f) / 1.259f * 65536.0) + a) *
          s +
      v.z;
  NuStrCpy(buf, g_unk00a95800);
  msg = AddGameMsg_Default;
  msg.scale = scale;
  msg.text = buf;
  msg.position = &v;
  msg.alpha = (u8)(i32)((NuSinApprox((u16)(i32)(NuFmod(g_unk00a96028, 0.5f) *
                                                2.0 * 65536.0)) *
                             24.0 +
                         104.0) *
                        intensity);
  msg.flags = 0x1083;
  msg.b4f = 4;
  AddGameMsg(&msg);
}

struct Unk663d70Obj {
  char pad0[0x9db];
  u8 b9db;
};
struct Unk663d70Entry {
  void *key; // 0x00
  char pad4[4];
  Unk663d70Obj *owner; // 0x08
  f32 fc;              // 0x0c
  char pad10[0x24 - 0x10];
  u8 b24; // 0x24
  char pad25[0x38 - 0x25];
};

// FUNCTION: LEGOBATMAN 0x00663d70
void FUN_00663d70(void *key) {
  Unk663d70Entry *entries = (Unk663d70Entry *)lbl_00ad2198;
  for (i32 i = 0; i < 4; i++) {
    if (entries[i].key == key) {
      if (entries[i].owner != 0) {
        entries[i].owner->b9db = 0xff;
      }
      entries[i].fc = 0.0f;
      entries[i].owner = 0;
      entries[i].key = 0;
      entries[i].b24 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00663db0
Unk663db0Entry *FUN_00663db0(void *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (lbl_00ad2198[i].key == key) {
        return &lbl_00ad2198[i];
      }
    }
  }
  return 0;
}

struct Unk663df0Entry {
  char pad0[8];
  void *key;
  char pad[0x2c];
};

// FUNCTION: LEGOBATMAN 0x00663df0
Unk663db0Entry *RideObject_FindByObj(void *key) {
  i32 i;
  if (key != 0) {
    for (i = 0; i < 4; i++) {
      if (((Unk663df0Entry *)lbl_00ad2198)[i].key == key) {
        return &lbl_00ad2198[i];
      }
    }
  }
  return 0;
}

struct Unk663e30Id {
  short pad0;
  unsigned short val;
};
struct Unk663e30Node {
  Unk663e30Node *next;
  char pad4[0x20];
  Unk663e30Id *id;
};
struct Unk663e30Mid {
  char pad0[0x24];
  Unk663e30Node *list;
};
struct Unk663e30Ref {
  char pad0[0x34];
  Unk663e30Mid *mid;
};
struct Unk663e30Ent {
  Unk663e30Ref *ref;
  char pad4[4];
  int f8;
  char padc[0x18];
  char f24;
  char f25;
  char pad26[0x12];
};
struct Unk663e30Obj {
  char pad0[0x24a];
  unsigned short id;
};

// FUNCTION: LEGOBATMAN 0x00663e30
Unk663db0Entry *RideObject_FindAvailable(Unk663e30Obj *obj, int flag) {
  int i;
  for (i = 0; i < 4; i++) {
#define E ((Unk663e30Ent *)lbl_00ad2198)[i]
    if (E.ref && E.f24 == 1 && E.f8 == 0) {
      Unk663e30Node *n = E.ref->mid->list;
      if (n) {
        unsigned short id = obj->id;
        do {
          if ((short)id != -1 && id == n->id->val) {
            if (flag == 0 || E.f25 != 0)
              return &lbl_00ad2198[i];
          }
          n = n->next;
        } while (n);
      }
    }
  }
  return 0;
}

struct Unk664920Vec {
  f32 x, y, z;
};
struct Unk664920Mtx {
  char pad0[0x30];
  f32 x, y, z;
};
struct Unk664920Ent {
  char pad0[0x10];
  f32 radius;
  void *special;
  char pad18[0x2c - 0x18];
  Unk664920Vec off;
};
struct Unk664920Obj {
  char pad0[0x80];
  Unk664920Vec pos;
  char pad8c[0x1fc - 0x8c];
  unsigned int flags;
};
extern int MiniCutCam;
Unk664920Mtx *NuSpecialGetDrawMtx(void *sp);
f32 NuVecDistSqr(Unk664920Vec *a, Unk664920Vec *b, Unk664920Vec *d);

struct Ent00663ec0 {
  void *key;
  char pad4[4];
  void *owner;
  char pad0c[0x14 - 0xc];
  void *special;
  char pad18[0x2c - 0x18];
  Unk664920Vec off;
};
struct Obj00663ec0 {
  char pad0[0x5c];
  Unk664920Vec p5c;
  char pad68[0x80 - 0x68];
  Unk664920Vec p80;
  char pad8c[0x98c - 0x8c];
  f32 f98c;
  char pad990[0x9bc - 0x990];
  void *f9bc;
  char pad9c0[0x9d9 - 0x9c0];
  u8 b9d9;
  char pad9da;
  char b9db;
  char pad9dc[0x1608 - 0x9dc];
  Unk664920Vec p1608;
};
extern char g_unk00960594;

// FUNCTION: LEGOBATMAN 0x00663ec0
Ent00663ec0 *FUN_00663ec0(Obj00663ec0 *obj, void *key) {
  i32 i = 0;
  Ent00663ec0 *e = (Ent00663ec0 *)lbl_00ad2198;
#define A ((Ent00663ec0 *)lbl_00ad2198)
  for (; (i32)e < (i32)(A + 4); e++, i++) {
    if (e->key != 0 && e->owner == 0 && key == e->key) {
      Unk664920Mtx *m;
      obj->b9db = g_unk00960594;
      obj->f9bc = A[i].key;
      obj->f98c = 0.0f;
      obj->b9d9 = 2;
      m = NuSpecialGetDrawMtx(A[i].special);
      obj->p1608.x = obj->p5c.x = obj->p80.x = A[i].off.x + m->x;
      obj->p1608.y = obj->p5c.y = obj->p80.y = A[i].off.y + m->y;
      obj->p1608.z = obj->p5c.z = obj->p80.z = A[i].off.z + m->z;
      A[i].owner = obj;
      return &A[i];
#undef A
    }
  }
  return 0;
}

struct GIZOBSTACLE_s;
struct GIZMOSYS_s;
struct GIZMO_s;
struct GAMECAMERA_s;
struct AISYS_s;
struct AIAREA_s;
struct ANIMPACKET_s;
struct numtx_s;
struct nuhspecial_s;

struct Unk663fb0Anim {
  char pad0[0x4c];
  f32 f4c;
};
struct Unk663fb0Obst {
  char pad0[0x34];
  struct {
    char pad0[0x18];
    i32 f18;
  } *p34;
};
struct Unk663fb0Pad {
  char pad0[4];
  u32 f4;
  u32 f8;
};
struct Unk663fb0Plr {
  char pad0[0x24a];
  u16 id;
  char pad24c[0x278 - 0x24c];
  i64 mask;
};
struct Unk663fb0Ent {
  Unk663e30Ref *ref;
  Unk663fb0Obst *obst;
  struct Unk663fb0Obj *owner;
  char pad0c[4];
  f32 radius;
  void *special;
  i32 anim18;
  i32 anim1c;
  i32 anim20;
  u8 b24;
  u8 b25;
  i16 rot26;
  u8 b28;
  char pad29[3];
  Unk664920Vec off;
  char pad38[0x38 - 0x38];
};
struct Unk663fb0Obj {
  char pad0[0x5c];
  Unk664920Vec p5c;
  char pad68[0x80 - 0x68];
  Unk664920Vec pos;
  char pad8c[0xa8 - 0x8c];
  f32 fa8;
  char padac[0x1fc - 0xac];
  u32 flags1fc;
  char pad200[0x24c - 0x200];
  i8 b24c;
  char pad24d[0x98c - 0x24d];
  f32 f98c;
  char pad990[0x9bc - 0x990];
  void *f9bc;
  char pad9c0[0x9d0 - 0x9c0];
  i16 s9d0;
  char pad9d2[0x9d9 - 0x9d2];
  u8 b9d9;
  char pad9da;
  i8 b9db;
  char pad9dc[0x1098 - 0x9dc];
  char mtx1098[0x30];
  Unk664920Vec p10c8;
  char pad10d4[0x112c - 0x10d4];
  Unk663fb0Pad *pad;
  char pad1130[0x1418 - 0x1130];
  u32 flags1418;
  char pad141c[0x1524 - 0x141c];
  f32 f1524;
  f32 f1528;
  char pad152c[0x15b0 - 0x152c];
  i16 s15b0;
  char pad15b2[0x15c2 - 0x15b2];
  u8 b15c2;
};

// GLOBAL: LEGOBATMAN 0x00ad2278
extern f32 g_unk00ad2278[2];
// GLOBAL: LEGOBATMAN 0x00ad2280
extern i32 g_unk00ad2280;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern Unk663fb0Plr *g_unk00ab3980;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern Unk663fb0Plr *g_unk00ab3984;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x00960e54
extern i32 g_unk00960e54;
// GLOBAL: LEGOBATMAN 0x00967c44
extern f32 g_unk00967c44;
// GLOBAL: LEGOBATMAN 0x00967c48
extern f32 g_unk00967c48;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x0095ff24
extern i32 obstacle_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 g_unk009c5828;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
struct Unk663fb0World {
  char pad0[0x2b0c];
  GIZMOSYS_s *gizmoSys2b0c;
  char pad2b10[0x2bf8 - 0x2b10];
  AISYS_s *aiSys2bf8;
};
// GLOBAL: LEGOBATMAN 0x00960894
extern Unk663fb0World *g_unk00960894;

void NuVecAdd(Unk664920Vec *out, Unk664920Vec *a, Unk664920Vec *b);
Unk663fb0Anim *NuSpecialGetInstAnim(void *sp);
void EvalAnim(void *special, f32 frame, numtx_s *m, i32 flag);
void NuMtxPreRotateY(numtx_s *m, i32 angle);
void SeekVec(Unk664920Vec *result, Unk664920Vec *current, Unk664920Vec *target,
             f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
f32 SeekLinearF(f32 current, f32 target, f32 rate);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void GizObstacle_StopLooping(GIZOBSTACLE_s *obstacle, i32 flag);
void GizObstacle_JumpToStart(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_SetTechnoControlled(GIZOBSTACLE_s *obstacle, f32 amount);
GIZMO_s *GizmoFindByData(GIZMOSYS_s *sys, i32 type, void *data);
i32 GizmoGetOutput(GIZMOSYS_s *sys, GIZMO_s *gizmo, i32 a, i32 b);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
void Hint_SetComplete(i32 id);
void PlaySfxById(i32 sfx_id, Unk664920Vec *position);
f32 NuFmax(f32 a, f32 b);
void ConstantRumble(Unk663fb0Obj *obj, f32 a, f32 b);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 a, f32 b, f32 c);
void FUN_00663ad0_4(Unk663fb0Obj *obj, f32 scale, f32 intensity,
                    const char *text);

static void Unk663fb0AddPos(Unk664920Vec *out, Unk664920Vec *a,
                            Unk664920Mtx *m) {
  out->x = a->x + m->x;
  out->y = a->y + m->y;
  out->z = a->z + m->z;
}

// STUB: LEGOBATMAN 0x00663fb0
void FUN_00663fb0(void *unused, Unk663fb0Obj *obj) {
  Unk663fb0Ent *e;
  Unk664920Vec tgt;
  Unk664920Mtx *dm;
  if (*(i32 *)&g_unk00960594 == -1) {
    return;
  }
  if (obj->b9db == *(i32 *)&g_unk00960594) {
    e = (Unk663fb0Ent *)FUN_00663db0(obj->f9bc);
    if (e == 0) {
      return;
    }
    dm = NuSpecialGetDrawMtx(e->special);
    NuVecAdd(&tgt, (Unk664920Vec *)&dm->x, &e->off);
    obj->b15c2 = 5;
    EvalAnim(e->special, NuSpecialGetInstAnim(e->special)->f4c,
             (numtx_s *)obj->mtx1098, 1);
    NuMtxPreRotateY((numtx_s *)obj->mtx1098, e->rot26);
    if (obj->b9d9 != 1 && obj->b9d9 != 0) {
      SeekVec(&obj->pos, &obj->pos, &tgt, 100.0f);
    } else {
      obj->pos.x = SeekValF(obj->pos.x, tgt.x, 10.0f);
      obj->pos.y = SeekValF(obj->pos.y, tgt.y, 100.0f);
      obj->pos.z = SeekValF(obj->pos.z, tgt.z, 10.0f);
    }
    Unk664920Vec *pp;
    obj->p10c8 = obj->pos;
    pp = &obj->pos;
    obj->p5c = *pp;
    obj->p5c.y = obj->pos.y - (obj->f1528 + obj->f1524) * obj->fa8 * 0.5;
    switch (obj->b9d9) {
    case 0: {
      f32 t;
      ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim1c);
      obj->s9d0 = (i16)e->anim1c;
      t = AnimDuration(obj->s15b0, e->anim1c, 0.0f, 0.0f, 1);
      obj->f98c = t;
      if (t <= 0.0f) {
        obj->f98c = 0.5f;
      }
      obj->b9d9 = 1;
      return;
    }
    case 1: {
      f32 t;
      if (obj->b24c == 0 || obj->b24c == 1) {
        g_unk00ad2278[obj->b24c] = 0.0f;
      }
      t = obj->f98c - FRAMETIME;
      obj->f98c = t;
      if (t <= 0.0f) {
        obj->b9d9 = 2;
      }
      return;
    }
    case 2: {
      Unk663fb0Plr *other;
      Unk663fb0Plr *pa;
      i32 ang;
      f32 sh;
      Unk663e30Node *n;
      i32 found;
      i32 inArea;
      obj->flags1418 |= 0x1000000;
      if (obj->s9d0 != e->anim18) {
        ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim18);
        obj->s9d0 = (i16)e->anim18;
      }
      if ((obj->flags1fc & 0x80) == 0) {
        return;
      }
      if (e->obst != 0 && e->obst->p34->f18 != 2) {
        GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 1);
        return;
      }
      found = 1;
      inArea = 0;
      pa = g_unk00ab3980;
      if (pa != 0 && g_unk00ab3984 != 0) {
        g_unk00ad2280 = 1;
        other = g_unk00ab3984;
        if (e->owner != (Unk663fb0Obj *)pa) {
          other = pa;
        }
        n = e->ref->mid->list;
        if (n != 0) {
          do {
            if ((i16)other->id != -1 && other->id == n->id->val) {
              found = 1;
              g_unk00ad2280 = 0;
              break;
            }
            found = 0;
            n = n->next;
          } while (n != 0);
        }
        {
          char *area =
              (char *)AISysFindArea(g_unk00960894->aiSys2bf8, (char *)e->ref);
          if (area != 0 && *(char **)(area + 0x38) != 0) {
            i32 idx = (area - *(char **)(*(char **)(area + 0x38) + 0x244)) >> 6;
            if (((i64)(1 << idx) & other->mask) != 0) {
              inArea = 1;
            }
          }
        }
      }
      if (((obj->pad->f4 & g_unk0095f728) != 0 && found != 0) || inArea != 0) {
        if (g_unk00ad2278[obj->b24c] < 0.0f) {
          g_unk00ad2278[obj->b24c] = 0.0f;
        }
        Hint_SetComplete(g_unk00960e54);
        PlaySfxById(0x9f, &obj->pos);
        g_unk00ad2278[obj->b24c] =
            SeekLinearF(g_unk00ad2278[obj->b24c], 1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->f9bc,
                                        g_unk00ad2278[obj->b24c]);
        ang = (i32)(NuFmax(g_unk00967c44, g_unk00ad2278[obj->b24c]) * 16384.0 +
                    49152.0);
        ConstantRumble(obj, NuSinApprox(ang + 0x4000), 0.0f);
        ang = (i32)(NuFmax(g_unk00967c48, g_unk00ad2278[obj->b24c]) * 16384.0 +
                    32768.0);
        sh = NuSinApprox(ang + 0x4000);
        GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
      } else {
        if ((obj->pad->f8 & g_unk0095f734) != 0) {
          obj->b9d9 = 3;
        }
        g_unk00ad2278[obj->b24c] =
            SeekLinearF(g_unk00ad2278[obj->b24c], -1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->f9bc,
                                        g_unk00ad2278[obj->b24c]);
        ConstantRumble(obj, g_unk00967c44, 0.0f);
        ang = (i32)(NuFmax(g_unk00967c48, g_unk00ad2278[obj->b24c]) * 16384.0 +
                    32768.0);
        sh = NuSinApprox(ang + 0x4000);
        GameCam_NewShake(GameCam, sh + 1.0, 1.0f, 1.0f);
      }
      if (e->b28 != 0 &&
          GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                         GizmoFindByData(g_unk00960894->gizmoSys2b0c,
                                         obstacle_gizmotype_id, e->ref),
                         0, 1) != 0) {
        obj->b9d9 = 3;
      }
      return;
    }
    case 3: {
      f32 t;
      obj->flags1418 &= ~0x1000000;
      if (obj->s9d0 != e->anim20) {
        ResetAnimPacket((ANIMPACKET_s *)((char *)obj + 8), e->anim20);
        t = AnimDuration(obj->s15b0, e->anim20, 0.0f, 0.0f, 1);
        obj->f98c = t;
        if (t <= 0.0f) {
          obj->f98c = 0.5f;
        }
        obj->s9d0 = (i16)e->anim20;
      }
      if ((obj->flags1fc & 0x80) != 0 &&
          GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                         GizmoFindByData(g_unk00960894->gizmoSys2b0c,
                                         obstacle_gizmotype_id, obj->f9bc),
                         0, 1) == 0) {
        g_unk00ad2278[obj->b24c] =
            SeekLinearF(g_unk00ad2278[obj->b24c], -1.0f, FRAMETIME * 2.5);
        GizObstacle_SetTechnoControlled((GIZOBSTACLE_s *)obj->f9bc,
                                        g_unk00ad2278[obj->b24c]);
      }
      t = obj->f98c - FRAMETIME;
      obj->f98c = t;
      if (t <= 0.0f) {
        obj->f98c = 0.0f;
        obj->b9db = -1;
        e->owner = 0;
        if ((obj->flags1fc & 0x80) != 0) {
          if (GizmoGetOutput(g_unk00960894->gizmoSys2b0c,
                             GizmoFindByData(g_unk00960894->gizmoSys2b0c,
                                             obstacle_gizmotype_id, obj->f9bc),
                             0, 1) != 0) {
            e->b25 = 0;
          } else if (e->obst != 0) {
            GizObstacle_StopLooping((GIZOBSTACLE_s *)e->obst, 0);
            GizObstacle_JumpToStart((GIZOBSTACLE_s *)e->obst);
            GizObstacle_PlayForwards((GIZOBSTACLE_s *)e->obst);
          }
        }
        obj->p5c = tgt;
        *pp = tgt;
      }
      return;
    }
    }
  } else if (obj->b9db == -1) {
    Unk664920Mtx *m;
    Unk664920Vec dd;
    f32 d;
    e = (Unk663fb0Ent *)RideObject_FindAvailable((Unk663e30Obj *)obj, 1);
    if ((obj->flags1fc & 0x80) == 0 || e == 0) {
      return;
    }
    m = NuSpecialGetDrawMtx(e->special);
    Unk663fb0AddPos(&tgt, &e->off, m);
    d = NuVecDistSqr(&tgt, &obj->pos, &dd);
    if (!(d < e->radius)) {
      return;
    }
    if ((obj->pad->f8 & g_unk0095f734) != 0) {
      obj->b9db = g_unk00960594;
      obj->f9bc = e->ref;
      obj->f98c = 0.0f;
      obj->b9d9 = 0;
      e->owner = obj;
      return;
    }
    if (g_unk009c5828 == 0) {
      ((void (*)(Unk663fb0Obj *, f32, f32, const char *))FUN_00663ad0)(
          obj, 0.75f, 1.0f, "[T]");
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00664920
int FUN_00664920(void *unused, Unk663e30Obj *o) {
  Unk664920Obj *obj = (Unk664920Obj *)o;
  f32 d;
  Unk664920Ent *e = (Unk664920Ent *)RideObject_FindAvailable(o, 1);
  if ((obj->flags & 0x80) && e && MiniCutCam == 0) {
    Unk664920Mtx *m = NuSpecialGetDrawMtx(e->special);
    Unk664920Vec v;
    Unk664920Vec dd;
    v.x = m->x + e->off.x;
    v.y = m->y + e->off.y;
    v.z = m->z + e->off.z;
    d = NuVecDistSqr(&v, &obj->pos, &dd);
    if (d < e->radius) {
      return 1;
    }
  }
  return 0;
}
