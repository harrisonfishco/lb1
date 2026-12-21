// batman/unk_0042dc90.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

#include "../nu2api/nu3d/nucamera.h"
extern NUCAMERA global_camera;
extern i32 VehicleArea;
extern f32 DrawGameObjectsVehicleFarClip;
extern f32 DrawGameObjectsFarClip;
extern "C" void NuCameraSet(void *cam);
extern "C" void DrawGameObjectsDraw(i32 a);

// FUNCTION: LEGOBATMAN 0x0042ce40
void DrawGameObjects() {
  const f32 saved_far_clip = global_camera.far_clip_override;
  global_camera.far_clip_override =
      VehicleArea != 0 ? DrawGameObjectsVehicleFarClip : DrawGameObjectsFarClip;
  if (global_camera.far_clip_override > saved_far_clip) {
    global_camera.far_clip_override = saved_far_clip;
  }
  NuCameraSet(&global_camera);
  DrawGameObjectsDraw(0);
  global_camera.far_clip_override = saved_far_clip;
  NuCameraSet(&global_camera);
}

struct GameObject_s;
struct CharSysSpawnView {
  char pad0[0x1c];
  i16 *char_map;
};
extern CharSysSpawnView *apicharsys;
GameObject_s *AddGameObject();
void FUN_0040277a(GameObject_s *obj, u32 idx, void *arg);

// FUNCTION: LEGOBATMAN 0x0042d1c0
GameObject_s *FUN_0042d1c0(u32 idx, void *arg) {
  if (idx <= 0x147 && apicharsys->char_map[idx] != -1) {
    GameObject_s *obj = AddGameObject();
    if (obj == 0) {
      return 0;
    }
    FUN_0040277a(obj, idx, arg);
    return obj;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0042dc90
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042dd50
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0042dd70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0042dc90(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Unk42de40V3 {
  f32 x, y, z;
};
struct Unk42de40Flags {
  int pad0;
  unsigned int flags;
};
struct Unk42de40 {
  char pad0[0x54];
  Unk42de40Flags *fl;
  char pad58[4];
  Unk42de40V3 pos;
  f32 f68;
  f32 f6c;
  char pad70[0x24d - 0x70];
  char f24d;
  char pad24e[0x98c - 0x24e];
  f32 timer;
  char pad990[8];
  f32 limit;
  char pad99c[0x9db - 0x99c];
  unsigned char type;
};
extern f32 FRAMETIME;
extern Unk42de40 *Player[8];
extern Unk42de40 *g_unk00ab3964;
extern const f32 g_unk00852304;

struct Unk42ddb0Fl {
  u32 f0;
  u32 f4;
};
struct Unk42ddb0 {
  u32 f0;
  u32 f4;
  u32 f8;
  char pad0[0x54 - 0xc];
  Unk42ddb0Fl *f54;
  char pad1[0x98c - 0x58];
  f32 f98c;
  char pad2[0x998 - 0x990];
  f32 f998;
  char pad3[0x9d0 - 0x99c];
  u16 f9d0;
  char pad4[0x9db - 0x9d2];
  u8 f9db;
};
extern f32 g_unk008510a4;
i32 CurrentAnim(void *packet);

// STUB: LEGOBATMAN 0x0042ddb0
// (the original takes the object in eax; only its caller 0x42e500 is outside
// this file)
static void FUN_0042ddb0(Unk42ddb0 *o) {
  Unk42ddb0Fl *fl = o->f54;
  o->f9db = 0x23;
  i16 t = (i16)(fl->f4 >> 11);
  o->f98c = 0.0f;
  o->f998 = g_unk008510a4;
  t = ~t;
  t &= 4;
  t |= 1;
  o->f9d0 = t;
}

// Keeps FUN_0042ddb0 alive and static until its caller (0x42e500) is in this
// file.
void Unk_InlineUser_0042ddb0(Unk42ddb0 *o) { FUN_0042ddb0(o); }

// STUB: LEGOBATMAN 0x0042de00
static void FUN_0042de00(Unk42ddb0 *o) {
  o->f9db = 0x24;
  i32 anim = CurrentAnim(&o->f8);
  o->f98c = 0.0f;
  o->f998 = g_unk008510a4;
  o->f9d0 = (u16)anim;
}

// FUNCTION: LEGOBATMAN 0x0042de40
void FUN_0042de40(Unk42de40 *o) {
  if (o->type == 0x23 || o->type == 0x24) {
    o->timer = o->timer + FRAMETIME;
    if (o->timer >= o->limit) {
      if (o->type == 0x24) {
        Unk42de40 *p = Player[0];
        if (o == p)
          p = g_unk00ab3964;
        o->pos = p->pos;
      }
      o->type = 0xff;
      if (!(o->fl->flags & 0x2000)) {
        o->f6c = g_unk00852304;
        o->f24d = 0;
      }
    }
  }
}

struct Unk42e480 {
  char pad0[0x98c];
  f32 a;
  char pad1[0x998 - 0x990];
  f32 b;
  char pad2[0x9db - 0x99c];
  char kind;
};

struct Unk42def0Fl {
  char pad0[0xbc];
  f32 f_bc;
};
struct Unk42def0Mid {
  char pad0[0x24];
  Unk42def0Fl *p24;
};
struct Unk42def0B {
  char pad0[0x54];
  Unk42def0Mid *f54;
  char pad1[0x9db - 0x58];
  u8 f9db;
};
struct Unk42def0A {
  char pad0[0x1fc];
  u32 f1fc;
};
struct Unk42def0C {
  char pad0[0x24d];
  u8 f24d;
  char pad1[0x9ed - 0x24e];
  u8 f9ed;
  char pad2[0x131c - 0x9ee];
  u8 f131c;
  char pad3[0x140c - 0x131d];
  u32 f140c;
};
extern "C" void FUN_004a3e80(void *a, void *b, i32 c);

// FUNCTION: LEGOBATMAN 0x0042def0
void FUN_0042def0() {
  Unk42de40 **a = Player;
  for (i32 ii = 0; ii < 2; ii++) {
    Unk42de40 **i = &Player[ii];
    if (*i != 0 && !(((Unk42def0A *)*i)->f1fc & 0x1000)) {
      for (i32 jj = 2; jj < 8; jj++) {
        Unk42de40 *o = Player[jj];
        if (o != 0 && !(((Unk42def0C *)o)->f9ed & 2) &&
            !(((Unk42def0C *)o)->f140c & 0x40000000) &&
            ((Unk42def0B *)o)->f9db != 0x24 &&
            ((Unk42def0B *)o)->f9db != 0x1f) {
          if (((Unk42def0C *)o)->f24d != 0 ||
              (((Unk42def0C *)o)->f131c == 1 &&
               (((Unk42def0B *)o)->f54->p24->f_bc > 0.0f))) {
            FUN_004a3e80(*i, o, 1);
          }
        }
      }
    }
  }
}

struct Unk42e280Pad {
  u8 pad[0x60];
};
struct Unk42e280Slot {
  u8 b0;
  u8 pad[19];
};
struct Unk42e280Obj {
  char pad0[0x54];
  void *f54;
  char pad1[0x80 - 0x58];
  nuvec_s pos80;
  char pad2[0x257 - 0x8c];
  u8 f257;
  char pad3[0x9db - 0x258];
  u8 f9db;
  char pad4[0x112c - 0x9dc];
  Unk42e280Pad *f112c;
  char pad5[0x1278 - 0x1130];
  f32 f1278;
  char pad6[0x1304 - 0x127c];
  i16 f1304;
  i16 f1306;
  i16 f1308;
  char pad7[0x15c6 - 0x130a];
  u8 f15c6;
  u8 f15c7;
};
extern Unk42e280Obj *g_unk00ab3960[8];
extern Unk42e280Slot g_unk00ab3660[8];
extern u8 g_unk00aca818[2];
extern Unk42e280Pad g_unk00a96388[];
extern i32 g_unk00ab0938;
extern void *g_unk0095f624;
extern "C" void NuPadSetStatus(i32 slot, i32 state);
extern "C" void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags,
                                  i32 volume);
extern "C" void ReleaseTakeOver(void *obj, i32 a);
extern "C" void FUN_004bf8c0(void *obj);
extern "C" void FUN_0041db30(void *obj, void *p);
extern "C" void SetPlayerControl(void *obj, i32 on);
extern "C" void FUN_0041e4f0(void *obj);
extern "C" void GameCam_Blend(void *camera, f32 duration, f32 curve, i32 mode);
extern "C" void FUN_005bdb90(i32 play_sound);
extern "C" i32 Unk_00499190(void);

// FUNCTION: LEGOBATMAN 0x0042e280
void FUN_0042e280(i32 player, i32 resume, i32 quiet) {
  Unk42e280Obj *o = g_unk00ab3960[player];
  if (o != 0) {
    if (quiet == 0) {
      NuPadSetStatus(o->f112c - g_unk00a96388, 0);
      GameAudio_PlaySfx(0x30, &o->pos80, 0, 0);
    }
    ReleaseTakeOver(o, 1);
    i32 a = o->f1306;
    i32 b = o->f1304;
    i32 c = o->f1308;
    FUN_004bf8c0(o);
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      FUN_0041db30(o, o->f54);
      o->f1306 = a;
      o->f1304 = b;
      o->f1308 = c;
    }
    SetPlayerControl(o, 0);
    FUN_0041e4f0(o);
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      FUN_0042de00((Unk42ddb0 *)o);
    }
    if (o->f257 == 0 && o->f9db != 0x2b) {
      g_unk00ab3660[player].b0 = o->f15c7;
    } else {
      g_unk00ab3660[player].b0 = o->f15c6;
    }
    o->f1278 = 0.0f;
    if (VehicleArea != 0 && g_unk00ab0938 != 0) {
      GameCam_Blend(g_unk0095f624, g_unk008510a4, 0.0f, 1);
    } else {
      GameCam_Blend(g_unk0095f624, 1.0f, 0.0f, 1);
    }
    if (resume != 0) {
      FUN_005bdb90(1);
    }
    if (Unk_00499190() != 0) {
      g_unk00aca818[player] = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0042e480
f32 FUN_0042e480(Unk42e480 *o) {
  if (o->kind == 0x23) {
    return NuSinApprox((i32)(o->a / o->b * 16384.0));
  }
  if (o->kind == 0x24) {
    return NuSinApprox(0x4000 - (i32)(o->a / o->b * -16384.0));
  }
  return 1.0f;
}
