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
#include "apichar_unk.h"
#include "bolt_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "headtarget.h"
#include "jointanim_unk.h"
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

void PlayFootStepSfx(GameObject_s *object);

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
void AddFootSteps(GameObject_s *object) {
  CHARACTERANIM_s *config;
  i32 valid_interval;
  i32 crossed;
  f32 frame;
  f32 previous;
  f32 current;
  i32 index;
  if (object->anim_blending != 0) {
    return;
  }
  index = object->animation_index;
  if (index == -1 || object->p50->animations[index] == NULL) {
    return;
  }
  config = object->p50->animation_configs[index];
  if ((config->flags & 0x100) == 0) {
    return;
  }
  previous = object->anim_time_b;
  current = object->anim_time;
  if (current == previous) {
    return;
  }
  crossed = 0;
  valid_interval = 0;
  if ((object->anim_flags & 2) != 0) {
    if (previous > current) {
      valid_interval = 1;
    }
  } else if (previous < current) {
    valid_interval = 1;
  }
  if ((config->flags & 0x800) != 0) {
    frame = (f32)config->event_frames[0];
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
    frame = (f32)config->event_frames[1];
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
  frame = (f32)config->event_frames[2];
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
  frame = (f32)config->event_frames[3];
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
void SetHeadTarget(GameObject_s *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6) {
  if (target != 0) {
    if (o->p150c == 0 || (target != o->p150c && prio >= (i8)o->b1591)) {
      i32 q = qrand();
      o->p150c = target;
      o->b1591 = prio;
      f32 r = (f32)((f64)q * (f64)(1.0f / 65535.0f));
      f32 v = (1.0f - r) * a5 + r * a6;
      o->f151c = v + a4;
      o->f1520 = v;
    }
    o->v1510 = *o->p150c;
  } else {
    o->f151c = 0.0f;
    o->p150c = 0;
    o->f1520 = 0.0f;
    o->b1591 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005e6220
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target,
                        i32 priority, f32, f32, f32) {
  GameObject_s *a = (GameObject_s *)object;
  GameObject_s *b = target;
  if (a != 0 && b != 0 && b->p54 != 0) {
    i32 idx = b->p54->game_character->head_locator;
    if (idx != -1)
      SetHeadTarget(a, (nuvec_s *)((char *)b + idx * 64 + 0xbc8), 3, 1.0f, 0.0f,
                    0.0f);
    else
      SetHeadTarget(a, (nuvec_s *)((char *)b + 0x80), 3, 1.0f, 0.0f, 0.0f);
  }
}

// FUNCTION: LEGOBATMAN 0x005e6280
static void HeadMovementLegacy(GameObject_s *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->b15c5 >= 3 || object->p54->game_character->head_joint == -1) {
    return;
  }
  first = 0.0f;
  second = 0.0f;
  if (object->anim_blending) {
    animation = object->blend_target_animation;
    if (animation >= 0 && animation < apicharsys->model_id_capacity &&
        object->p50->animations[animation] != NULL &&
        (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
      allowed = 0;
    } else {
      animation = object->blend_source_animation;
      if (animation >= 0 && animation < apicharsys->model_id_capacity &&
          object->p50->animations[animation] != NULL &&
          (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
  } else {
    animation = object->animation_index;
    if (animation >= 0 && animation < apicharsys->model_id_capacity &&
        object->p50->animations[animation] != NULL &&
        (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
      allowed = 0;
    }
  }
  if (object->p150c != NULL && object->f151c >= object->f1520 &&
      object->p54->game_character->head_locator != -1 && allowed) {
    NuVecInvMtxTransform(
        &direction, &object->v1510,
        &object->locator_matrices[object->p54->game_character->head_locator]);
    if (direction.z < 0.0f) {
      f32 yaw = NuAtan2(-direction.x, -direction.z);
      first = object->joint_overrides[object->b15c5].rx - yaw;
      if (first >= object->p54->game_character->maxheadturn) {
        first = object->p54->game_character->maxheadturn;
      } else if (first <= -object->p54->game_character->maxheadturn) {
        first = -object->p54->game_character->maxheadturn;
      }
      angle = NuAtan2(-direction.y, -direction.z);
      second = object->joint_overrides[object->b15c5].ry - angle;
      if (second >= object->p54->game_character->maxheadtilt) {
        second = object->p54->game_character->maxheadtilt;
      } else if (second <= -object->p54->game_character->maxheadtilt) {
        second = -object->p54->game_character->maxheadtilt;
      }
    }
  }
  object->joint_overrides[object->b15c5].joint =
      object->p54->game_character->head_joint;
  object->joint_overrides[object->b15c5].flags = 0;
  blend = object->p54->game_character->headrotrate * FRAMETIME;
  if (blend > 1.0f) {
    blend = 1.0f;
  }
  object->joint_overrides[object->b15c5].rx =
      first * blend +
      object->joint_overrides[object->b15c5].rx * (1.0f - blend);
  object->joint_overrides[object->b15c5].rot_max[0] =
      (i32)(object->p54->game_character->maxheadturn * 10430.3779296875);
  object->joint_overrides[object->b15c5].rot_min[0] =
      (i32)(object->p54->game_character->maxheadturn * -10430.3779296875);
  object->joint_overrides[object->b15c5].ry =
      second * blend +
      object->joint_overrides[object->b15c5].ry * (1.0f - blend);
  object->joint_overrides[object->b15c5].rot_max[1] =
      (i32)(object->p54->game_character->maxheadtilt * 10430.3779296875);
  object->joint_overrides[object->b15c5].rot_min[1] =
      (i32)(object->p54->game_character->maxheadtilt * -10430.3779296875);
  object->joint_overrides[object->b15c5].rz = 0.0f;
  if (object->joint_overrides[object->b15c5].rx > HeadMovementThreshold ||
      object->joint_overrides[object->b15c5].rx < -HeadMovementThreshold ||
      object->joint_overrides[object->b15c5].ry > HeadMovementThreshold ||
      object->joint_overrides[object->b15c5].ry < -HeadMovementThreshold) {
    object->joint_overrides[object->b15c5].flags = 1;
    if (allowed) {
      if (object->joint_overrides[object->b15c5].rx != 0.0f) {
        object->joint_overrides[object->b15c5].flags |= 8;
      }
      if (object->joint_overrides[object->b15c5].ry != 0.0f) {
        object->joint_overrides[object->b15c5].flags |= 0x10;
      }
    }
  }
  if (object->p150c != NULL) {
    object->f151c -= FRAMETIME;
    if (object->f151c < 0.0f) {
      object->f151c = 0.0f;
      object->f1520 = 0.0f;
      object->p150c = NULL;
      object->b1591 = 0;
    }
  }
  object->b15c5 = object->b15c5 + 1;
}

// FUNCTION: LEGOBATMAN 0x005e6750
static void HeadMovementAlternate(GameObject_s *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->b15c5 < 3 && object->p54->game_character->head_joint != -1) {
    object->flags1410 &= ~0x100000u;
    first = 0.0f;
    second = 0.0f;
    if (object->anim_blending) {
      animation = object->blend_target_animation;
      if (animation >= 0 && animation < apicharsys->model_id_capacity &&
          object->p50->animations[animation] != NULL &&
          (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      } else {
        animation = object->blend_source_animation;
        if (animation >= 0 && animation < apicharsys->model_id_capacity &&
            object->p50->animations[animation] != NULL &&
            (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
          allowed = 0;
        }
      }
    } else {
      animation = object->animation_index;
      if (animation >= 0 && animation < apicharsys->model_id_capacity &&
          object->p50->animations[animation] != NULL &&
          (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
    if (object->p150c != NULL && object->f151c >= object->f1520 &&
        object->p54->game_character->head_locator != -1 && allowed) {
      object->flags1410 |= 0x100000u;
      NuVecInvMtxTransform(
          &direction, &object->v1510,
          &object->locator_matrices[object->p54->game_character->head_locator]);
      if (direction.z < 0.0f) {
        f32 pitch = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x +
                                                  direction.z * direction.z));
        first = pitch - object->joint_overrides[object->b15c5].ry;
        if (first >= object->p54->game_character->maxheadtilt) {
          first = object->p54->game_character->maxheadtilt;
        } else if (first <= -object->p54->game_character->maxheadtilt) {
          first = -object->p54->game_character->maxheadtilt;
        }
        angle = -NuAtan2(-direction.x, -direction.z);
        second = angle - object->joint_overrides[object->b15c5].rz;
        if (second >= object->p54->game_character->maxheadturn) {
          second = object->p54->game_character->maxheadturn;
        } else if (second <= -object->p54->game_character->maxheadturn) {
          second = -object->p54->game_character->maxheadturn;
        } else {
          object->flags1410 &= ~0x100000u;
        }
      }
    }
    object->joint_overrides[object->b15c5].joint =
        object->p54->game_character->head_joint;
    object->joint_overrides[object->b15c5].flags = 0;
    blend = object->p54->game_character->headrotrate * FRAMETIME;
    if (blend > 1.0f) {
      blend = 1.0f;
    }
    object->joint_overrides[object->b15c5].rx = 0.0f;
    object->joint_overrides[object->b15c5].ry =
        first * blend +
        object->joint_overrides[object->b15c5].ry * (1.0f - blend);
    object->joint_overrides[object->b15c5].rot_max[1] =
        (i32)(object->p54->game_character->maxheadtilt * 10430.3779296875);
    object->joint_overrides[object->b15c5].rot_min[1] =
        (i32)(object->p54->game_character->maxheadtilt * -10430.3779296875);
    object->joint_overrides[object->b15c5].rz =
        second * blend +
        object->joint_overrides[object->b15c5].rz * (1.0f - blend);
    object->joint_overrides[object->b15c5].rot_max[2] =
        (i32)(object->p54->game_character->maxheadturn * 10430.3779296875);
    object->joint_overrides[object->b15c5].rot_min[2] =
        (i32)(object->p54->game_character->maxheadturn * -10430.3779296875);
    if (object->joint_overrides[object->b15c5].ry > HeadMovementThreshold ||
        object->joint_overrides[object->b15c5].ry < -HeadMovementThreshold ||
        object->joint_overrides[object->b15c5].rz > HeadMovementThreshold ||
        object->joint_overrides[object->b15c5].rz < -HeadMovementThreshold) {
      object->joint_overrides[object->b15c5].flags = 1;
      if (allowed) {
        if (object->joint_overrides[object->b15c5].ry != 0.0f) {
          object->joint_overrides[object->b15c5].flags |= 0x10;
        }
        if (object->joint_overrides[object->b15c5].rz != 0.0f) {
          object->joint_overrides[object->b15c5].flags |= 0x20;
        }
      }
    }
    if (object->p150c != NULL) {
      object->f151c -= FRAMETIME;
      if (object->f151c < 0.0f) {
        object->f151c = 0.0f;
        object->f1520 = 0.0f;
        object->p150c = NULL;
        object->b1591 = 0;
      }
    }
    object->b15c5 = object->b15c5 + 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005e6c80
static void HeadMovementOrdinary(GameObject_s *object) {
  f32 first;
  f32 second;
  f32 blend;
  f32 angle;
  i32 allowed;
  i16 animation;
  nuvec_s direction;

  allowed = 1;
  if (object->b15c5 < 3 && object->p54->game_character->head_joint != -1) {
    object->flags1410 &= ~0x100000u;
    first = 0.0f;
    second = 0.0f;
    if (object->anim_blending) {
      animation = object->blend_target_animation;
      if (animation >= 0 && animation < apicharsys->model_id_capacity &&
          object->p50->animations[animation] != NULL &&
          (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      } else {
        animation = object->blend_source_animation;
        if (animation >= 0 && animation < apicharsys->model_id_capacity &&
            object->p50->animations[animation] != NULL &&
            (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
          allowed = 0;
        }
      }
    } else {
      animation = object->animation_index;
      if (animation >= 0 && animation < apicharsys->model_id_capacity &&
          object->p50->animations[animation] != NULL &&
          (object->p50->animation_configs[animation]->flags & 0x40) != 0) {
        allowed = 0;
      }
    }
    if (object->p150c != NULL && object->f151c >= object->f1520 &&
        object->p54->game_character->head_locator != -1 && allowed) {
      object->flags1410 |= 0x100000u;
      NuVecInvMtxTransform(
          &direction, &object->v1510,
          &object->locator_matrices[object->p54->game_character->head_locator]);
      if (direction.z < 0.0f) {
        f32 pitch = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x +
                                                  direction.z * direction.z));
        first = object->joint_overrides[object->b15c5].ry - pitch;
        if (first >= object->p54->game_character->maxheadtilt) {
          first = object->p54->game_character->maxheadtilt;
        } else if (first <= -object->p54->game_character->maxheadtilt) {
          first = -object->p54->game_character->maxheadtilt;
        }
        angle = -NuAtan2(-direction.x, -direction.z);
        second = object->joint_overrides[object->b15c5].rz - angle;
        if (second >= object->p54->game_character->maxheadturn) {
          second = object->p54->game_character->maxheadturn;
        } else if (second <= -object->p54->game_character->maxheadturn) {
          second = -object->p54->game_character->maxheadturn;
        } else {
          object->flags1410 &= ~0x100000u;
        }
      }
    }
    object->joint_overrides[object->b15c5].joint =
        object->p54->game_character->head_joint;
    object->joint_overrides[object->b15c5].flags = 0;
    blend = object->p54->game_character->headrotrate * FRAMETIME;
    if (blend > 1.0f) {
      blend = 1.0f;
    }
    object->joint_overrides[object->b15c5].rx = 0.0f;
    object->joint_overrides[object->b15c5].ry =
        first * blend +
        object->joint_overrides[object->b15c5].ry * (1.0f - blend);
    object->joint_overrides[object->b15c5].rot_max[1] =
        (i32)(object->p54->game_character->maxheadtilt * 10430.3779296875);
    object->joint_overrides[object->b15c5].rot_min[1] =
        (i32)(object->p54->game_character->maxheadtilt * -10430.3779296875);
    object->joint_overrides[object->b15c5].rz =
        second * blend +
        object->joint_overrides[object->b15c5].rz * (1.0f - blend);
    object->joint_overrides[object->b15c5].rot_max[2] =
        (i32)(object->p54->game_character->maxheadturn * 10430.3779296875);
    object->joint_overrides[object->b15c5].rot_min[2] =
        (i32)(object->p54->game_character->maxheadturn * -10430.3779296875);
    if (object->joint_overrides[object->b15c5].ry > HeadMovementThreshold ||
        object->joint_overrides[object->b15c5].ry < -HeadMovementThreshold ||
        object->joint_overrides[object->b15c5].rz > HeadMovementThreshold ||
        object->joint_overrides[object->b15c5].rz < -HeadMovementThreshold) {
      object->joint_overrides[object->b15c5].flags = 1;
      if (allowed) {
        if (object->joint_overrides[object->b15c5].ry != 0.0f) {
          object->joint_overrides[object->b15c5].flags |= 0x10;
        }
        if (object->joint_overrides[object->b15c5].rz != 0.0f) {
          object->joint_overrides[object->b15c5].flags |= 0x20;
        }
      }
    }
    if (object->p150c != NULL) {
      object->f151c -= FRAMETIME;
      if (object->f151c < 0.0f) {
        object->f151c = 0.0f;
        object->f1520 = 0.0f;
        object->p150c = NULL;
        object->b1591 = 0;
      }
    }
    object->b15c5 = object->b15c5 + 1;
  }
}

// FUNCTION: LEGOBATMAN 0x005e71b0
void HeadMovement(GameObject_s *object_) {
  GameObject_s *object = (GameObject_s *)object_;
  if ((((HeadCharInfo *)CInfo)[object->character_context].flags & 0x200000) !=
      0) {
    return;
  }
  if ((object->p54->game_character->flags148 & 0x400) != 0) {
    HeadMovementAlternate(object);
  } else if ((object->p54->model_flags & 0x20000) != 0) {
    HeadMovementLegacy(object);
  } else {
    HeadMovementOrdinary(object);
  }
}

// FUNCTION: LEGOBATMAN 0x005e7210
void CloakMovement(GameObject_s *object_) {
  GameObject_s *object = (GameObject_s *)object_;
  f32 phase;

  if (object->b15c5 >= 3 || object->p54->game_character->cloak_joint == -1) {
    return;
  }
  phase = NuFsqrt((object->joint_overrides[object->b15c5].rz -
                   object->p54->game_character->cloak_down_angle) /
                  (object->p54->game_character->cloak_up_angle -
                   object->p54->game_character->cloak_down_angle));
  if (g_unk009618d0 != -1 &&
      ((object->anim_blending &&
        object->blend_target_animation == g_unk009618d0) ||
       (!object->anim_blending && object->animation_index == g_unk009618d0))) {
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
  object->joint_overrides[object->b15c5].joint =
      object->p54->game_character->cloak_joint;
  phase = (1.0f - phase) * object->p54->game_character->cloak_down_angle +
          phase * object->p54->game_character->cloak_up_angle;
  object->joint_overrides[object->b15c5].rz = phase;
  if (object->joint_overrides[object->b15c5].rz != 0.0f) {
    object->joint_overrides[object->b15c5].flags = 0x21;
    if (object->p54->game_character->cloak_down_angle >
        object->p54->game_character->cloak_up_angle) {
      object->joint_overrides[object->b15c5].rot_max[2] =
          (i32)((f64)object->p54->game_character->cloak_down_angle *
                10430.3779296875);
      object->joint_overrides[object->b15c5].rot_min[2] =
          (i32)((f64)object->p54->game_character->cloak_up_angle *
                10430.3779296875);
    } else {
      object->joint_overrides[object->b15c5].rot_max[2] =
          (i32)((f64)object->p54->game_character->cloak_up_angle *
                10430.3779296875);
      object->joint_overrides[object->b15c5].rot_min[2] =
          (i32)((f64)object->p54->game_character->cloak_down_angle *
                10430.3779296875);
    }
  } else {
    object->joint_overrides[object->b15c5].flags = 0;
  }
  object->b15c5++;
}

// FUNCTION: LEGOBATMAN 0x005e7430
void HairMovement(GameObject_s *object_) {
  GameObject_s *object = (GameObject_s *)object_;
  f32 phase;

  if (object->b15c5 >= 3 || object->p54->game_character->cloak_joint_2 == -1) {
    return;
  }
  phase = NuFsqrt(
      (object->joint_overrides[object->b15c5].rz - HairMovementRestAngle) /
      (HairMovementFallAngle - HairMovementRestAngle));
  if (g_unk009618d0 != -1 &&
      ((object->anim_blending &&
        object->blend_target_animation == g_unk009618d0) ||
       (!object->anim_blending && object->animation_index == g_unk009618d0))) {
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
  object->joint_overrides[object->b15c5].joint =
      object->p54->game_character->cloak_joint_2;
  object->joint_overrides[object->b15c5].rz = phase;
  if (object->joint_overrides[object->b15c5].rz != 0.0f) {
    object->joint_overrides[object->b15c5].flags = 0x21;
    if (HairMovementRestAngle > HairMovementFallAngle) {
      object->joint_overrides[object->b15c5].rot_max[2] =
          (i32)((f64)HairMovementRestAngle * 10430.3779296875);
      object->joint_overrides[object->b15c5].rot_min[2] =
          (i32)((f64)HairMovementFallAngle * 10430.3779296875);
    } else {
      object->joint_overrides[object->b15c5].rot_max[2] =
          (i32)((f64)HairMovementFallAngle * 10430.3779296875);
      object->joint_overrides[object->b15c5].rot_min[2] =
          (i32)((f64)HairMovementRestAngle * 10430.3779296875);
    }
  }
  object->b15c5++;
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
