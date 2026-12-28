// gameapi/unk_005dfa40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "addpart_unk.h"
#include "emptystring_unk.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gizmo_unk.h"
#include "gizmoblowup_unk.h"
#include "timer_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x005dfa40
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);

i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_,
                        GameObject_s **operator_object);

// FUNCTION: LEGOBATMAN 0x005dfa60
i32 ObjHitObj_Flags(GameObject_s *object) {
  i32 flags = 0;
  if (object != 0) {
    Techno_FindOperator(object, 0, &object);
    if (object != 0) {
      if ((object->flags1fc & 0x80) || object->f135c > 0.0f) {
        flags |= 0x804;
      } else {
        flags |= 2;
      }
      if (object->flags1f8 & 0x10001)
        flags |= 0x10;
      else if (object->flags1f8 & 4)
        flags |= 0x20;
      else
        flags |= 8;
    }
  }
  return flags;
}
struct Obj005dfad0 {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x1534 - 0x8c];
  f32 f1534;
  char pad1538[0x154c - 0x1538];
  f32 f154c;
  char pad1550[0x15c6 - 0x1550];
  u8 b15c6;
  signed char b15c7;
};

// FUNCTION: LEGOBATMAN 0x005dfad0
void RegenerateHearts(Obj005dfad0 *obj) {
  if (obj->b15c7 > 0 && obj->b15c7 < obj->b15c6 && obj->f154c <= 0.0f &&
      obj->f1534 <= 0.0f) {
    if (ParticlesPerSecond(1.0f, FRAMETIME) > 0) {
      obj->b15c7++;
      GameAudio_PlaySfx(0x3a, &obj->v80, 0, 0);
    }
  }
}

struct CInfoView005dfb50 {
  char pad0[8];
  unsigned __int64 flags;
};
struct Sub24_005dfb50 {
  char pad0[0x144];
  u32 f144;
};
struct Sub54_005dfb50 {
  char pad0[0x24];
  Sub24_005dfb50 *p24;
};
struct Obj005dfb50 {
  char pad0[0x54];
  Sub54_005dfb50 *p54;
  char pad58[0x24c - 0x58];
  u8 b24c;
  char pad24d[0x9db - 0x24d];
  signed char b9db;
};
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

// FUNCTION: LEGOBATMAN 0x005dfb50
i32 CannotKill(Obj005dfb50 *obj) {
  if (((CInfoView005dfb50 *)CInfo)[obj->b9db].flags & 0x2000000)
    return 1;
  if ((obj->p54->p24->f144 & 0x800000) && obj->b24c == 0xff)
    return 1;
  return 0;
}

struct Obj005dfba0C {
  u8 pad0[0x148];
  u8 f148;
};

struct Obj005dfba0B {
  u8 pad0[0x24];
  Obj005dfba0C *f24;
};

struct Obj005dfba0 {
  u8 pad0[0x54];
  Obj005dfba0B *f54;
  u8 pad58[0x24f - 0x58];
  u8 f24f;
};

// FUNCTION: LEGOBATMAN 0x005dfba0
i32 NoLayerKill(GameObject_s *o_) {
  Obj005dfba0 *o = (Obj005dfba0 *)o_;
  if ((o->f54->f24->f148 & 8) && o->f24f == 6) {
    return 1;
  }
  return 0;
}

struct GameObject_s;
GameObject_s *FindGameObject(i32 character_id, u32 required_flags, i32 a, i32 b,
                             i32 c);
struct Unk5dfbd0 {
  char pad0[0x257];
  char c257;
  char pad1[0x140c - 0x258];
  u32 f140c;
  char pad2[0x15c7 - 0x1410];
  char c15c7;
};

// FUNCTION: LEGOBATMAN 0x005dfbd0
Unk5dfbd0 *FUN_005dfbd0(i32 id) {
  Unk5dfbd0 *obj = (Unk5dfbd0 *)FindGameObject(id, 1, 1, 1, 0);
  if (obj != 0 && (obj->f140c & 0x80000000) != 0 &&
      (obj->c257 != 0 || obj->c15c7 == 0)) {
    return obj;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005dfc10
void Unk_005dfc10(void) {}
