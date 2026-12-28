// gameapi/unk_005e5e90.cpp: cut out of batman/unk_005e4dd0.cpp.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "bolt_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "headtarget.h"
#include "sfx_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct Unk005e7ab0Entry {
  short a;
  unsigned short b;
};
// GLOBAL: LEGOBATMAN 0x009618d0
extern i16 g_unk009618d0;
// GLOBAL: LEGOBATMAN 0x00961b34
static f32 HeadMovementThreshold = 0.0017453294f;
// GLOBAL: LEGOBATMAN 0x00961be0
static f32 CloakMovementRecoverRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961be4
static f32 CloakMovementFallRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961be8
static f32 HairMovementRecoverRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961bec
static f32 HairMovementFallRate = 2.0f;
// GLOBAL: LEGOBATMAN 0x00961bf0
static f32 HairMovementFallAngle = -1.8325958f;
// GLOBAL: LEGOBATMAN 0x00ac7580
Unk005e7ab0Entry *g_unk00ac7580 = 0;
// GLOBAL: LEGOBATMAN 0x00ac7584
int g_unk00ac7584 = 0;
// GLOBAL: LEGOBATMAN 0x00ac7588
static f32 HairMovementRestAngle = 0.0f;

struct GameObject_s;

struct HeadCharInfo {
  u32 pad0[2];
  u64 flags; // 0x08
};
extern struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
struct HeadAnimCfg {
  u32 pad0;
  u32 flags; // 0x04
  u32 pad8[7];
  u8 event[4]; // 0x24
};
struct HeadModel {
  u32 pad0[2];
  HeadAnimCfg **configs; // 0x08
  void **anims;          // 0x0c
};
struct HeadGameChar {
  u32 pad0[0x39];
  f32 head_yaw_limit;   // 0xe4
  f32 head_pitch_limit; // 0xe8
  f32 head_turn_rate;   // 0xec
  f32 lean_max;         // 0xf0
  f32 lean_min;         // 0xf4
  u32 padf8[20];
  u32 flags148; // 0x148
  u32 pad14c[50];
  i8 head_locator; // 0x214
  i8 pad215[8];
  i8 head_joint;    // 0x21d
  i8 cloak_joint;   // 0x21e
  i8 cloak_joint_2; // 0x21f
};
struct HeadCharData {
  u32 pad0;
  u32 model_flags; // 0x04
  u32 pad8[7];
  HeadGameChar *gc; // 0x24
};
struct HeadJoint {
  f32 rx, ry, rz;
  u32 pad0c[6];
  i16 rot_max[3]; // 0x24
  i16 rot_min[3]; // 0x2a
  u8 joint;       // 0x30
  u8 flags;       // 0x31
  u16 pad32;
};
struct HeadApiCharSys {
  u32 pad0[2];
  i32 model_id_capacity; // 0x08
};
struct HeadObj {
  u32 pad0[2];
  f32 time_a; // 0x08
  f32 time_b; // 0x0c
  u32 pad10[10];
  u8 pflags;     // 0x38
  u8 blending;   // 0x39
  i16 blend_src; // 0x3a
  i16 blend_tgt; // 0x3c
  i16 anim;      // 0x3e
  u32 pad40[4];
  HeadModel *model;    // 0x50
  HeadCharData *cdata; // 0x54
  u32 pad58[0x260];
  u8 pad9d8[3];
  i8 context; // 0x9db
  u32 pad9dc[0x6f];
  numtx_s loc[32]; // 0xb98
  u32 pad1398[30];
  u32 flags1410; // 0x1410
  u32 pad1414[23];
  HeadJoint ovr[3]; // 0x1470
  nuvec_s *target;  // 0x150c
  nuvec_s pos;      // 0x1510
  f32 f151c;
  f32 f1520;
  u32 pad1524[27];
  i8 pad1590;
  i8 prio; // 0x1591
  u8 pad1592[0x15c5 - 0x1592];
  u8 count; // 0x15c5
};

struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;
void PlayFootStepSfx(GameObject_s *object);

struct Unk5e6220Inner {
  char pad0[0x24];
  char *p24;
};

struct Unk5e6220B {
  char pad0[0x54];
  Unk5e6220Inner *p54;
};

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
f32 NuAtan2(f32 x, f32 y);

struct Unk5e7900Obj {
  char pad0[8];
  char packet[0x50 - 8];
  void *model;
  char pad54[0x9d0 - 0x54];
  i16 anim;
};

struct Unk5e76b0Ent {
  i16 f0;
  char pad2[2];
  i16 anim;
  char pad6[2];
  f32 lo;
  f32 hi;
  char pad10[4];
  u32 flags;
  char pad18[0x2c - 0x18];
};
struct Unk5e76b0Sub {
  char pad0[0x28];
  Unk5e76b0Ent *list;
};
struct Unk5e76b0Obj {
  char pad0[8];
  char packet[0x4c];
  Unk5e76b0Sub *sub;
};
i32 CurrentAnim(ANIMPACKET_s *packet);

// A range with an end past 1.0 and below its start wraps around; an end up to
// 1.0 below the start is open.
static __forceinline i32 Unk5e76b0InRange(f32 t, const Unk5e76b0Ent *e,
                                          f32 first) {
  if (e->hi > first && e->hi < e->lo) {
    if (e->lo <= t || t <= e->hi)
      return 1;
  } else if (e->lo <= t) {
    if (e->hi <= first || (e->hi > e->lo && t <= e->hi))
      return 1;
  }
  return 0;
}

struct Unk5e7980Fpar {
  char pad0[0x910];
  char *word;
};
struct nufpar_s *NuFParCreate(char *filename);
int NuFParGetLine(struct nufpar_s *parser);
int NuFParGetWord(struct nufpar_s *parser);
void NuFParDestroy(struct nufpar_s *p_);
extern i32 ActionFromName(const char *name);

// FUNCTION: LEGOBATMAN 0x005e5e90
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x005e5eb0
void AddFootSteps(HeadObj *object) {
  HeadAnimCfg *config;
  i32 valid_interval;
  i32 crossed;
  f32 frame;
  f32 previous;
  f32 current;
  i32 index;
  if (object->blending != 0) {
    return;
  }
  index = object->anim;
  if (index == -1 || object->model->anims[index] == NULL) {
    return;
  }
  config = object->model->configs[index];
  if ((config->flags & 0x100) == 0) {
    return;
  }
  previous = object->time_b;
  current = object->time_a;
  if (current == previous) {
    return;
  }
  crossed = 0;
  valid_interval = 0;
  if ((object->pflags & 2) != 0) {
    if (previous > current) {
      valid_interval = 1;
    }
  } else if (previous < current) {
    valid_interval = 1;
  }
  if ((config->flags & 0x800) != 0) {
    frame = (f32)config->event[0];
    if (frame >= 1.0f && valid_interval) {
      if (frame <= current) {
        if (previous > current) {
          crossed = 1;
        } else if (frame > previous) {
          crossed = 1;
        }
      } else if (previous > current) {
        if (frame > previous) {
          crossed = 1;
        }
      }
    }
  }
  if ((config->flags & 0x800) != 0) {
    frame = (f32)config->event[1];
    if (frame >= 1.0f && valid_interval) {
      if (frame <= current) {
        if (previous > current) {
          crossed = 1;
        } else if (frame > previous) {
          crossed = 1;
        }
      } else if (previous > current) {
        if (frame > previous) {
          crossed = 1;
        }
      }
    }
  }
  frame = (f32)config->event[2];
  if (frame >= 1.0f && valid_interval) {
    if (frame <= current) {
      if (previous > current) {
        crossed = 1;
      } else if (frame > previous) {
        crossed = 1;
      }
    } else if (previous > current) {
      if (frame > previous) {
        crossed = 1;
      }
    }
  }
  frame = (f32)config->event[3];
  if (frame >= 1.0f && valid_interval) {
    if (frame <= current) {
      if (previous > current) {
        crossed = 1;
      } else if (frame > previous) {
        crossed = 1;
      }
    } else if (previous > current) {
      if (frame > previous) {
        crossed = 1;
      }
    }
  }
  if (crossed) {
    PlayFootStepSfx((GameObject_s *)object);
  }
}

// FUNCTION: LEGOBATMAN 0x005e6150
void SetHeadTarget(HeadObj *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6) {
  if (target != 0) {
    if (o->target == 0 || (target != o->target && prio >= o->prio)) {
      i32 q = qrand();
      o->target = target;
      o->prio = prio;
      f32 r = (f32)((f64)q * (f64)(1.0f / 65535.0f));
      f32 v = (1.0f - r) * a5 + r * a6;
      o->f151c = v + a4;
      o->f1520 = v;
    }
    o->pos = *o->target;
  } else {
    o->f151c = 0.0f;
    o->target = 0;
    o->f1520 = 0.0f;
    o->prio = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005e6220
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target,
                        i32 priority, f32, f32, f32) {
  HeadObj *a = (HeadObj *)object;
  Unk5e6220B *b = (Unk5e6220B *)target;
  if (a != 0 && b != 0 && b->p54 != 0) {
    i32 idx = (i8)b->p54->p24[0x214];
    if (idx != -1)
      SetHeadTarget(a, (nuvec_s *)((char *)b + idx * 64 + 0xbc8), 3, 1.0f, 0.0f,
                    0.0f);
    else
      SetHeadTarget(a, (nuvec_s *)((char *)b + 0x80), 3, 1.0f, 0.0f, 0.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x005e6280
static void HeadMovementLegacy(HeadObj *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->count >= 3 || object->cdata->gc->head_joint == -1) {
    return;
  }
  first = 0.0f;
  second = 0.0f;
  if (object->blending) {
    animation = object->blend_tgt;
    if (animation >= 0 &&
        animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
        object->model->anims[animation] != NULL &&
        (object->model->configs[animation]->flags & 0x40) != 0) {
      allowed = 0;
    } else {
      animation = object->blend_src;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
  } else {
    animation = object->anim;
    if (animation >= 0 &&
        animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
        object->model->anims[animation] != NULL &&
        (object->model->configs[animation]->flags & 0x40) != 0) {
      allowed = 0;
    }
  }
  if (object->target != NULL && object->f151c >= object->f1520 &&
      object->cdata->gc->head_locator != -1 && allowed) {
    NuVecInvMtxTransform(&direction, &object->pos,
                         &object->loc[object->cdata->gc->head_locator]);
    if (direction.z < 0.0f) {
      f32 yaw = NuAtan2(-direction.x, -direction.z);
      first = object->ovr[object->count].rx - yaw;
      if (first >= object->cdata->gc->head_yaw_limit) {
        first = object->cdata->gc->head_yaw_limit;
      } else if (first <= -object->cdata->gc->head_yaw_limit) {
        first = -object->cdata->gc->head_yaw_limit;
      }
      angle = NuAtan2(-direction.y, -direction.z);
      second = object->ovr[object->count].ry - angle;
      if (second >= object->cdata->gc->head_pitch_limit) {
        second = object->cdata->gc->head_pitch_limit;
      } else if (second <= -object->cdata->gc->head_pitch_limit) {
        second = -object->cdata->gc->head_pitch_limit;
      }
    }
  }
  object->ovr[object->count].joint = object->cdata->gc->head_joint;
  object->ovr[object->count].flags = 0;
  blend = object->cdata->gc->head_turn_rate * FRAMETIME;
  if (blend > 1.0f) {
    blend = 1.0f;
  }
  object->ovr[object->count].rx =
      first * blend + object->ovr[object->count].rx * (1.0f - blend);
  object->ovr[object->count].rot_max[0] =
      (i32)(object->cdata->gc->head_yaw_limit * 10430.3779296875);
  object->ovr[object->count].rot_min[0] =
      (i32)(object->cdata->gc->head_yaw_limit * -10430.3779296875);
  object->ovr[object->count].ry =
      second * blend + object->ovr[object->count].ry * (1.0f - blend);
  object->ovr[object->count].rot_max[1] =
      (i32)(object->cdata->gc->head_pitch_limit * 10430.3779296875);
  object->ovr[object->count].rot_min[1] =
      (i32)(object->cdata->gc->head_pitch_limit * -10430.3779296875);
  object->ovr[object->count].rz = 0.0f;
  if (object->ovr[object->count].rx > HeadMovementThreshold ||
      object->ovr[object->count].rx < -HeadMovementThreshold ||
      object->ovr[object->count].ry > HeadMovementThreshold ||
      object->ovr[object->count].ry < -HeadMovementThreshold) {
    object->ovr[object->count].flags = 1;
    if (allowed) {
      if (object->ovr[object->count].rx != 0.0f) {
        object->ovr[object->count].flags |= 8;
      }
      if (object->ovr[object->count].ry != 0.0f) {
        object->ovr[object->count].flags |= 0x10;
      }
    }
  }
  if (object->target != NULL) {
    object->f151c -= FRAMETIME;
    if (object->f151c < 0.0f) {
      object->f151c = 0.0f;
      object->f1520 = 0.0f;
      object->target = NULL;
      object->prio = 0;
    }
  }
  object->count = object->count + 1;
}

// FUNCTION: LEGOBATMAN 0x005e6750
static void HeadMovementAlternate(HeadObj *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->count < 3 && object->cdata->gc->head_joint != -1) {
    object->flags1410 &= ~0x100000u;
    first = 0.0f;
    second = 0.0f;
    if (object->blending) {
      animation = object->blend_tgt;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      } else {
        animation = object->blend_src;
        if (animation >= 0 &&
            animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
            object->model->anims[animation] != NULL &&
            (object->model->configs[animation]->flags & 0x40) != 0) {
          allowed = 0;
        }
      }
    } else {
      animation = object->anim;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
    if (object->target != NULL && object->f151c >= object->f1520 &&
        object->cdata->gc->head_locator != -1 && allowed) {
      object->flags1410 |= 0x100000u;
      NuVecInvMtxTransform(&direction, &object->pos,
                           &object->loc[object->cdata->gc->head_locator]);
      if (direction.z < 0.0f) {
        f32 pitch = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x +
                                                  direction.z * direction.z));
        first = pitch - object->ovr[object->count].ry;
        if (first >= object->cdata->gc->head_pitch_limit) {
          first = object->cdata->gc->head_pitch_limit;
        } else if (first <= -object->cdata->gc->head_pitch_limit) {
          first = -object->cdata->gc->head_pitch_limit;
        }
        angle = -NuAtan2(-direction.x, -direction.z);
        second = angle - object->ovr[object->count].rz;
        if (second >= object->cdata->gc->head_yaw_limit) {
          second = object->cdata->gc->head_yaw_limit;
        } else if (second <= -object->cdata->gc->head_yaw_limit) {
          second = -object->cdata->gc->head_yaw_limit;
        } else {
          object->flags1410 &= ~0x100000u;
        }
      }
    }
    object->ovr[object->count].joint = object->cdata->gc->head_joint;
    object->ovr[object->count].flags = 0;
    blend = object->cdata->gc->head_turn_rate * FRAMETIME;
    if (blend > 1.0f) {
      blend = 1.0f;
    }
    object->ovr[object->count].rx = 0.0f;
    object->ovr[object->count].ry =
        first * blend + object->ovr[object->count].ry * (1.0f - blend);
    object->ovr[object->count].rot_max[1] =
        (i32)(object->cdata->gc->head_pitch_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[1] =
        (i32)(object->cdata->gc->head_pitch_limit * -10430.3779296875);
    object->ovr[object->count].rz =
        second * blend + object->ovr[object->count].rz * (1.0f - blend);
    object->ovr[object->count].rot_max[2] =
        (i32)(object->cdata->gc->head_yaw_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[2] =
        (i32)(object->cdata->gc->head_yaw_limit * -10430.3779296875);
    if (object->ovr[object->count].ry > HeadMovementThreshold ||
        object->ovr[object->count].ry < -HeadMovementThreshold ||
        object->ovr[object->count].rz > HeadMovementThreshold ||
        object->ovr[object->count].rz < -HeadMovementThreshold) {
      object->ovr[object->count].flags = 1;
      if (allowed) {
        if (object->ovr[object->count].ry != 0.0f) {
          object->ovr[object->count].flags |= 0x10;
        }
        if (object->ovr[object->count].rz != 0.0f) {
          object->ovr[object->count].flags |= 0x20;
        }
      }
    }
    if (object->target != NULL) {
      object->f151c -= FRAMETIME;
      if (object->f151c < 0.0f) {
        object->f151c = 0.0f;
        object->f1520 = 0.0f;
        object->target = NULL;
        object->prio = 0;
      }
    }
    object->count = object->count + 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005e6c80
static void HeadMovementOrdinary(HeadObj *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->count < 3 && object->cdata->gc->head_joint != -1) {
    object->flags1410 &= ~0x100000u;
    first = 0.0f;
    second = 0.0f;
    if (object->blending) {
      animation = object->blend_tgt;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      } else {
        animation = object->blend_src;
        if (animation >= 0 &&
            animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
            object->model->anims[animation] != NULL &&
            (object->model->configs[animation]->flags & 0x40) != 0) {
          allowed = 0;
        }
      }
    } else {
      animation = object->anim;
      if (animation >= 0 &&
          animation < ((HeadApiCharSys *)apicharsys)->model_id_capacity &&
          object->model->anims[animation] != NULL &&
          (object->model->configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
    if (object->target != NULL && object->f151c >= object->f1520 &&
        object->cdata->gc->head_locator != -1 && allowed) {
      object->flags1410 |= 0x100000u;
      NuVecInvMtxTransform(&direction, &object->pos,
                           &object->loc[object->cdata->gc->head_locator]);
      if (direction.z < 0.0f) {
        f32 pitch = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x +
                                                  direction.z * direction.z));
        first = object->ovr[object->count].ry - pitch;
        if (first >= object->cdata->gc->head_pitch_limit) {
          first = object->cdata->gc->head_pitch_limit;
        } else if (first <= -object->cdata->gc->head_pitch_limit) {
          first = -object->cdata->gc->head_pitch_limit;
        }
        angle = -NuAtan2(-direction.x, -direction.z);
        second = object->ovr[object->count].rz - angle;
        if (second >= object->cdata->gc->head_yaw_limit) {
          second = object->cdata->gc->head_yaw_limit;
        } else if (second <= -object->cdata->gc->head_yaw_limit) {
          second = -object->cdata->gc->head_yaw_limit;
        } else {
          object->flags1410 &= ~0x100000u;
        }
      }
    }
    object->ovr[object->count].joint = object->cdata->gc->head_joint;
    object->ovr[object->count].flags = 0;
    blend = object->cdata->gc->head_turn_rate * FRAMETIME;
    if (blend > 1.0f) {
      blend = 1.0f;
    }
    object->ovr[object->count].rx = 0.0f;
    object->ovr[object->count].ry =
        first * blend + object->ovr[object->count].ry * (1.0f - blend);
    object->ovr[object->count].rot_max[1] =
        (i32)(object->cdata->gc->head_pitch_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[1] =
        (i32)(object->cdata->gc->head_pitch_limit * -10430.3779296875);
    object->ovr[object->count].rz =
        second * blend + object->ovr[object->count].rz * (1.0f - blend);
    object->ovr[object->count].rot_max[2] =
        (i32)(object->cdata->gc->head_yaw_limit * 10430.3779296875);
    object->ovr[object->count].rot_min[2] =
        (i32)(object->cdata->gc->head_yaw_limit * -10430.3779296875);
    if (object->ovr[object->count].ry > HeadMovementThreshold ||
        object->ovr[object->count].ry < -HeadMovementThreshold ||
        object->ovr[object->count].rz > HeadMovementThreshold ||
        object->ovr[object->count].rz < -HeadMovementThreshold) {
      object->ovr[object->count].flags = 1;
      if (allowed) {
        if (object->ovr[object->count].ry != 0.0f) {
          object->ovr[object->count].flags |= 0x10;
        }
        if (object->ovr[object->count].rz != 0.0f) {
          object->ovr[object->count].flags |= 0x20;
        }
      }
    }
    if (object->target != NULL) {
      object->f151c -= FRAMETIME;
      if (object->f151c < 0.0f) {
        object->f151c = 0.0f;
        object->f1520 = 0.0f;
        object->target = NULL;
        object->prio = 0;
      }
    }
    object->count = object->count + 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005e71b0
void HeadMovement(GameObject_s *object_) {
  HeadObj *object = (HeadObj *)object_;
  if ((((HeadCharInfo *)CInfo)[object->context].flags & 0x200000) != 0) {
    return;
  }
  if ((object->cdata->gc->flags148 & 0x400) != 0) {
    HeadMovementAlternate(object);
  } else if ((object->cdata->model_flags & 0x20000) != 0) {
    HeadMovementLegacy(object);
  } else {
    HeadMovementOrdinary(object);
  }
}

// FUNCTION: LEGOBATMAN 0x005e7210
void CloakMovement(GameObject_s *object_) {
  HeadObj *object = (HeadObj *)object_;
  f32 phase;

  if (object->count >= 3 || object->cdata->gc->cloak_joint == -1) {
    return;
  }
  phase =
      NuFsqrt((object->ovr[object->count].rz - object->cdata->gc->lean_min) /
              (object->cdata->gc->lean_max - object->cdata->gc->lean_min));
  if (g_unk009618d0 != -1 &&
      ((object->blending && object->blend_tgt == g_unk009618d0) ||
       (!object->blending && object->anim == g_unk009618d0))) {
    phase += FRAMETIME * CloakMovementFallRate;
    if (phase > 1.0f) {
      phase = 1.0f;
    }
  } else {
    phase -= CloakMovementRecoverRate * FRAMETIME;
    if (phase < 0.0f) {
      phase = 0.0f;
    }
  }
  phase *= phase;
  object->ovr[object->count].joint = object->cdata->gc->cloak_joint;
  phase = (1.0f - phase) * object->cdata->gc->lean_min +
          phase * object->cdata->gc->lean_max;
  object->ovr[object->count].rz = phase;
  if (object->ovr[object->count].rz != 0.0f) {
    object->ovr[object->count].flags = 0x21;
    if (object->cdata->gc->lean_min > object->cdata->gc->lean_max) {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)object->cdata->gc->lean_min * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)object->cdata->gc->lean_max * 10430.3779296875);
    } else {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)object->cdata->gc->lean_max * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)object->cdata->gc->lean_min * 10430.3779296875);
    }
  } else {
    object->ovr[object->count].flags = 0;
  }
  object->count++;
}

// FUNCTION: LEGOBATMAN 0x005e7430
void HairMovement(GameObject_s *object_) {
  HeadObj *object = (HeadObj *)object_;
  f32 phase;

  if (object->count >= 3 || object->cdata->gc->cloak_joint_2 == -1) {
    return;
  }
  phase = NuFsqrt((object->ovr[object->count].rz - HairMovementRestAngle) /
                  (HairMovementFallAngle - HairMovementRestAngle));
  if (g_unk009618d0 != -1 &&
      ((object->blending && object->blend_tgt == g_unk009618d0) ||
       (!object->blending && object->anim == g_unk009618d0))) {
    phase += FRAMETIME * HairMovementFallRate;
    if (phase > 1.0f) {
      phase = 1.0f;
    }
  } else {
    phase -= HairMovementRecoverRate * FRAMETIME;
    if (phase < 0.0f) {
      phase = 0.0f;
    }
  }
  phase *= phase;
  phase =
      (1.0f - phase) * HairMovementRestAngle + phase * HairMovementFallAngle;
  object->ovr[object->count].joint = object->cdata->gc->cloak_joint_2;
  object->ovr[object->count].rz = phase;
  if (object->ovr[object->count].rz != 0.0f) {
    object->ovr[object->count].flags = 0x21;
    if (HairMovementRestAngle > HairMovementFallAngle) {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)HairMovementRestAngle * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)HairMovementFallAngle * 10430.3779296875);
    } else {
      object->ovr[object->count].rot_max[2] =
          (i32)((f64)HairMovementFallAngle * 10430.3779296875);
      object->ovr[object->count].rot_min[2] =
          (i32)((f64)HairMovementRestAngle * 10430.3779296875);
    }
  }
  object->count++;
}

// FUNCTION: LEGOBATMAN 0x005e7600
i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask,
                    i16 *out, i32 max) {
  i32 found = 0;
  for (i32 i = 0; i < n; i++) {
    if (mask == 0 || (ents[i].mask & mask) == mask) {
      if (obj->flags[i] != 0 && found < max) {
        out[found] = (i16)i;
        found++;
      }
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x005e7660
i32 PickRandomExcluding_005e7660(i16 *list, i32 count, i32 exclude) {
  i32 v;
  if (list == 0 || count < 1) {
    return -1;
  }
  if (count == 1) {
    return list[0];
  }
  do {
    v = list[qrand() / (0xffff / count + 1)];
  } while (exclude != -1 && v == exclude);
  return v;
}

// FUNCTION: LEGOBATMAN 0x005e76b0
i32 FUN_005e76b0(Unk5e76b0Obj *o) {
  if (o->sub->list == 0)
    return 0;
  i32 cur = CurrentAnim((ANIMPACKET_s *)o->packet);
  if (cur == -1)
    return 0;
  f32 *pt = AnimPlaying((ANIMPACKET_s *)o->packet, cur, 1, 0);
  if (pt == 0)
    return 0;
  f32 t = *pt;
  Unk5e76b0Ent *e = o->sub->list;
  if (e->f0 == -1)
    return 0;
  f32 first = 1.0f;
  for (; e->f0 != -1; e++) {
    if (e->anim != cur)
      continue;
    if (e->flags & 0x10000000) {
      if (Unk5e76b0InRange(t, e, first))
        return 1;
    } else if (e->flags & 0x20000000) {
      if (Unk5e76b0InRange(t, e, first))
        return -1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e7810
i32 FUN_005e7810(Unk5e76b0Obj *o) {
  if (o->sub->list == 0)
    return 0;
  i32 cur = CurrentAnim((ANIMPACKET_s *)o->packet);
  if (cur == -1)
    return 0;
  f32 *pt = AnimPlaying((ANIMPACKET_s *)o->packet, cur, 1, 0);
  if (pt == 0)
    return 0;
  f32 t = *pt;
  f32 one = 1.0f;
  Unk5e76b0Ent *e = o->sub->list;
  for (; e->f0 != -1; e++) {
    if (e->anim != cur || !(e->flags & 0x40000000))
      continue;
    if (e->hi > one && e->hi < e->lo) {
      if (e->lo <= t || e->hi >= t)
        return -1;
    } else if (e->lo <= t && (e->hi <= one || (e->hi > e->lo && e->hi >= t))) {
      return -1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005e7900
i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out) {
  f32 frame = AnimListFrame((CHARACTERMODEL_s *)c->model, c->anim, 2);
  f32 *p;
  if (out != NULL) {
    *out = frame;
  }
  if (frame > 0.0f) {
    p = AnimPlaying((ANIMPACKET_s *)c->packet, c->anim, 1, 0);
    if (p != NULL && *p >= frame) {
      return 2;
    }
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005e7980
void Unk_LoadActionIndex(char *filename, char **arena) {
  *arena = (char *)(((u32)*arena + 3) & ~3);
  g_unk00ac7580 = (Unk005e7ab0Entry *)*arena;
  g_unk00ac7584 = 0;
  if (filename) {
    Unk5e7980Fpar *parser = (Unk5e7980Fpar *)NuFParCreate(filename);
    if (parser) {
      while (NuFParGetLine((struct nufpar_s *)parser)) {
        if (NuFParGetWord((struct nufpar_s *)parser) &&
            NuStrICmp(parser->word, "index") == 0 &&
            NuFParGetWord((struct nufpar_s *)parser)) {
          int index = NuAToI(parser->word);
          if (index > 0) {
            g_unk00ac7580[g_unk00ac7584].b = (u16)index;
            if (NuFParGetWord((struct nufpar_s *)parser)) {
              int action = ActionFromName(parser->word);
              g_unk00ac7580[g_unk00ac7584].a = action;
              if ((short)action != -1) {
                g_unk00ac7584++;
              }
            }
          }
        }
      }
      NuFParDestroy((struct nufpar_s *)parser);
      if (g_unk00ac7584 > 0) {
        *arena = (char *)(g_unk00ac7580 + g_unk00ac7584);
        return;
      }
      g_unk00ac7580 = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005e7ab0
int FUN_005e7ab0(int key) {
  int i;
  if (g_unk00ac7580) {
    for (i = 0; i < g_unk00ac7584; i++) {
      if (g_unk00ac7580[i].b == key)
        return g_unk00ac7580[i].a;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005e7af0
void Unk_005e7af0(void) {}

// FUNCTION: LEGOBATMAN 0x005e7b00
void Unk_005e7b00(void) {}
