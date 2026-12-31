// gameapi/unk_005cf5c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "climb_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gameobject1144_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"

i32 Unk005cf990(char *obj);
i32 Unk005cf9e0(char *obj);

f32 g_unk00960bc4 = 1.14f;
f32 g_unk00960bc8 = 1.0f;
f32 g_unk00960bcc = 0.3f;
i16 (*g_unk00960bd4)(GameObject_s *) = (i16 (*)(GameObject_s *))Unk005cf990;
i16 (*g_unk00960bd8)(char *) = (i16 (*)(char *))Unk005cf9e0;
f32 g_unk00960bdc = 3.0f;
f32 g_unk00960be0 = -15.0f;
f32 g_unk00960be4 = 1.0f;
f32 g_unk00abe2c4 = 0.0f;
i32 g_unk00abe2c8 = 0;
i32 g_unk00abe2cc = 0;
i32 g_unk00abe2d0 = 0;
i32 g_unk00abe2d4 = 0;
i32 (*g_unk00abe2d8)(GameObject_s *) = 0;
void *g_unk00abe2dc = 0;
void *g_unk00abe2e0 = 0;
i32 (*g_unk00abe2e4)(GameObject_s *) = 0;
i32 (*g_unk00abe2e8)(GameObject_s *, i32) = 0;
i32 (*g_unk00abe2ec)(GameObject_s *) = 0;
f32 g_unk00abe2f0 = 0.0f;

static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i16 g_unk009618c8;
extern i16 g_unk009618b8;

extern i32 g_unk0096049c;
extern i16 g_unk009618d0;

extern i32 g_unk00ac7454;
extern f32 g_unk00965608;
nuvec_s *FUN_0063a750(struct Unk63a750Obj *attacker,
                      struct Unk63a750Obj *target, f32 unused, f32 gap);
struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 c);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

static void Unk005cf690(GameObject_s *obj) {
  if ((obj->p54->game_character->flags148 & 0x200) &&
      !(obj->flags1418 & 0x400000)) {
    i32 sfx;
    g_unk00ac7454 = 1;
    if ((i32)FUN_0063a750((struct Unk63a750Obj *)obj,
                          (struct Unk63a750Obj *)obj->force_target, 1.0f,
                          1.0f)) {
      NewBuzzFrames((nupad_s *)obj->p112c->bound_pad, 2, 0);
      sfx = 0x70;
    } else {
      NewBuzzFrames((nupad_s *)obj->p112c->bound_pad, 1, 0);
      sfx = 0x71;
    }
    GameAudio_PlaySfx(sfx, &obj->collision_position,
                      GameAudio_GetPlrSfxBits((GameObject_s *)obj), 0);
    g_unk00ac7454 = 0;
  } else {
    FUN_0063a750((struct Unk63a750Obj *)obj,
                 (struct Unk63a750Obj *)obj->force_target, g_unk00965608,
                 g_unk00965608);
  }
}

void SuperCarry_Release(struct GameObject_s *object);
void PlayJumpSfx(struct GameObject_s *object_, i32 type);
void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);

void FUN_005cf760(GameObject_s *obj, i32 type, i32 sfx) {
  SuperCarry_Release(obj);
  i32 g = g_unk0096049c;
  if (g != -1) {
    obj->context_timer = 0.0f;
    obj->character_context = (u8)g;
    obj->action_movement_state = (u8)type;
    obj->context_animation = obj->jump_animation;
    i32 c = (type == 4 || type == 3);
    obj->jump_start_height = obj->collision_min.y;
    obj->airborne_action_timer = 0.0f;
    obj->context_variant_flags =
        ((c & 1) << 16) | (obj->context_variant_flags & 0xfff26fff);
    obj->jump_sequence = 1;
    if (sfx != -1) {
      GameAudio_PlaySfx(sfx, &obj->collision_position, 0, 0);
    } else if ((u8)type != 6 && (u8)type != 7) {
      PlayJumpSfx(obj, 0);
    }
    obj->attach_offset.z = 0.0f;
  }
  obj->ground_flags = 0;
  obj->terrain_contact_mask = 0;
  obj->velocity.y = obj->p54->game_character->jump_speed;
  obj->flags130c |= 0x400000;
  obj->delayed_turn_timer = 0.0f;
  obj->airborne_input_timer = 0.0f;
  obj->airborne_collision_target = 0;
  ResetAnimPacket((struct ANIMPACKET_s *)&obj->anim_time, -1);
  obj->pitch_angle = 0;
  obj->roll_angle = 0;
  obj->b15c2 = 2;
}

void FUN_005cf890(GameObject_s *obj, f32 height, i32 force) {
  f32 remaining_height =
      height - ((f64)obj->collision_min.y - obj->jump_start_height);
  if (remaining_height > 0.0f) {
    f32 radicand =
        (f64)obj->p54->game_character->air_gravity * -2.0 * remaining_height;
    f32 speed = NuFsqrt(radicand);
    if (force != 0 || speed > obj->velocity.y) {
      obj->velocity.y = speed;
    }
  } else if (force != 0) {
    obj->velocity.y = 0.0f;
  }
}
void Unk005cf920(GameObject_s *obj) {
  i32 v = g_unk0096049c;
  if (v != -1) {
    obj->character_context = (u8)v;
    obj->action_movement_state = 0;
    obj->context_animation = g_unk009618d0;
    obj->attach_offset.z = 0.0f;
    u32 f = obj->context_variant_flags;
    f = (f & 0xfff6afff) | 0x48000;
    obj->jump_sequence = 2;
    obj->context_variant_flags = f;
    obj->airborne_collision_target = 0;
  } else {
    obj->airborne_collision_target = 0;
  }
}

i32 Unk005cf990(char *obj) {
  i16 a = g_unk009618c8;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  a = g_unk009618b8;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  return *(i16 *)(obj + 0x1640);
}

extern i16 g_unk009618cc;
extern i16 g_unk009618c0;

i32 Unk005cf9e0(char *obj) {
  i16 a = g_unk009618cc;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  a = g_unk009618c0;
  if (a != -1 && (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[a] != 0) {
    return a;
  }
  return *(i16 *)(obj + 0x1642);
}

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;

extern i32 g_unk00960520;
void Player_ClearContext(GameObject_s *obj, i32 mode);
void Player_ResetContexts(GameObject_s *obj);

f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);

extern i32 g_unk009604a0;

i32 StartBigJump(GameObject_s *object, nuvec_s *destination, i32 mode,
                 f32 height, f32 duration_scale, i32 animation, i32 use_dest) {
  if (g_unk009604a0 == -1) {
    return 0;
  }
  if ((object->p54->model_flags & 0x200000) != 0) {
    return 0;
  }
  Player_ClearContext(object, 0);
  Player_ResetContexts(object);
  object->big_jump_animation = (u8)animation;
  object->character_context = (i8)g_unk009604a0;
  object->context_phase = 1;
  object->context_animation = (i16)g_unk00960bd4(object);
  object->context_duration = AnimDuration(
      (i16)object->character_id, object->context_animation, 0.0f, 0.0f, 0);
  if (object->context_duration == 0.0f) {
    object->context_duration = 1.0f;
    object->context_animation = g_unk009618d0;
  } else {
    ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
  }
  object->context_duration *= duration_scale;
  object->external_force = object->position;
  object->context_timer = 0.0f;
  object->launch_origin = *destination;
  object->big_jump_destination = use_dest ? destination : 0;
  object->launch_origin.y -= object->bottom1524 * object->scale;
  object->movement_angle = object->facing_angle =
      object->movement_facing_angle =
          NuAtan2D(destination->x - object->external_force.x,
                   destination->z - object->external_force.z);
  object->flags1410 = (object->flags1410 & ~0x20000) | ((mode & 1) << 17);
  PlayJumpSfx(object, 2);
  object->flags480 |= 0x2000000;
  object->path_target = 0;
  object->big_jump_height = height;
  if (height < 0.0f) {
    object->big_jump_height = 0.0f;
  }
  object->context_variant_flags &= ~0x200;
  return 1;
}

void FUN_005cfc30(GameObject_s *obj, nuvec_s *start, nuvec_s *end) {
  i32 joint;
  if (g_unk00abe2e4 != 0 && g_unk00abe2e4(obj)) {
    start->x = obj->collision_position.x;
    start->z = obj->collision_position.z;
  } else {
    joint = obj->p54->game_character->streak_joints[0][0];
    if (joint == -1 || obj->b258 == 0 || obj->p50 == 0 ||
        obj->p50->points_of_interest[joint] == 0) {
      start->x = obj->position.x;
      start->z = obj->position.z;
    } else {
      start->x = obj->locator_matrices[joint].m30;
      start->z = obj->locator_matrices[joint].m32;
    }
  }
  start->y = obj->f21c;
  if (end != 0) {
    joint = obj->p54->game_character->streak_joints[0][1];
    if (joint == -1 || obj->b258 == 0 || obj->p50 == 0 ||
        obj->p50->points_of_interest[joint] == 0) {
      *end = *start;
    } else {
      *end = *(nuvec_s *)&obj->locator_matrices[joint].m30;
    }
  }
}

i32 ObjLandReady(GameObject_s *obj_) {
  GameObject_s *obj = obj_;
  i32 id = obj->character_context;
  if ((CInfo[id].flags & 0x1004) != 0) {
    if (g_unk00960520 == -1 || id != g_unk00960520 || obj->context_phase >= 1) {
      if (g_unk009604a4 == -1 || id != g_unk009604a4) {
        return 1;
      }
    }
  }
  return 0;
}

i32 Unk005cfd70(GameObject_s *obj) {
  if ((CInfo[obj->character_context].flags & 8) != 0 && g_unk009618d0 != -1) {
    CHARACTERMODEL_s *p = obj->p50;
    i32 *list = (i32 *)p->animations;
    if (list[g_unk009618d0] != 0) {
      return 1;
    }
  }
  return 0;
}

extern i16 g_unk009619bc;
struct GameObject_s;

void NewRumble(struct nupad_s *pad, f32 strength, i32 a);

extern i32 g_unk00960504;
extern f32 g_unk00851af4;

i32 FUN_005cfdc0(GameObject_s *obj) {
  f32 zero = 0.0f;
  i16 a = obj->land_animation;
  if (a != -1 && ((i32 *)obj->p50->animations)[a] != 0) {
    i32 b = g_unk00960504;
    if (b != -1) {
      if (!(obj->p112c->input_magnitude != zero)) {
        obj->context_animation = a;
        obj->character_context = (u8)b;
        obj->context_timer = AnimDuration(obj->character_id, a, zero, zero, 1);
        obj->jump_reentry_timer = 0.2f;
        ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, -1);
        return 1;
      }
    }
  }
  *(u8 *)&obj->character_context = 0xff;
  return 0;
}

extern i16 g_unk009619a8;
extern i16 g_unk009619ac;
extern i16 g_unk009619b0;
extern i16 g_unk009618d8;
extern i16 g_unk009619e0;
extern i16 g_unk009618d4;
extern i32 (*g_unk00ab39a4)(char *);
extern i32 (*g_unk00ac757c)(char *, i32);
void PlayLandSfx(GameObject_s *object, i32 type, i32 unk);
void ResetMiniAnimPacket(struct MINIANIMPACKET_s *packet, i32 animation);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
struct GAMECAMERA_s;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void NewRumble(nupad_s *pad, f32 strength, i32 a);

struct Vehicle005cfe60 {
  u8 pad0[0x14];
  u8 b14_0 : 1;
  u8 b14_1 : 1;
  u8 b14_2 : 1; // 0x14 bit 2
  u8 b14_3 : 1; // 0x14 bit 3
  u8 b14_4 : 3;
  u8 b14_7 : 1; // 0x14 bit 7
};

// from saga-pc legoapi/jumping.cpp StartFallLand
i32 FUN_005cfe60(struct GameObject_s *obj_, i32 action) {
  GameObject_s *obj = obj_;
  PlayLandSfx(obj, 0, 0);
  if (g_unk00960504 != -1) {
    if (action != -1 && (((i32 *)obj->p50->animations)[action] != 0)) {
      obj->context_animation = (i16)action;
    } else if (obj->p1144 != 0 && ((Vehicle005cfe60 *)obj->p1144)->b14_3) {
      obj->context_animation = g_unk009619a8;
    } else if (obj->p1144 != 0 && ((Vehicle005cfe60 *)obj->p1144)->b14_2) {
      obj->context_animation = g_unk009619ac;
    } else if (obj->p1144 != 0 && ((Vehicle005cfe60 *)obj->p1144)->b14_7) {
      obj->context_animation = g_unk009619b0;
    } else if (g_unk00ab39a4 != 0 && g_unk00ab39a4((char *)obj) &&
               g_unk009618d8 != -1 &&
               (((i32 *)obj->p50->animations)[g_unk009618d8] != 0)) {
      obj->context_animation = g_unk009618d8;
    } else if (g_unk00ac757c != 0 && g_unk00ac757c((char *)obj, 0) &&
               g_unk009619e0 != -1 &&
               (((i32 *)obj->p50->animations)[g_unk009619e0] != 0)) {
      obj->context_animation = g_unk009619e0;
    } else if (g_unk009618d4 != -1 &&
               (((i32 *)obj->p50->animations)[g_unk009618d4] != 0)) {
      obj->context_animation = g_unk009618d4;
    } else if (g_unk009618c0 != -1 &&
               (((i32 *)obj->p50->animations)[g_unk009618c0] != 0)) {
      obj->context_animation = g_unk009618c0;
    } else {
      obj->context_animation = obj->land_animation;
    }
    if ((((i32 *)obj->p50->animations)[obj->context_animation] != 0)) {
      obj->character_context = (u8)g_unk00960504;
      ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, -1);
      ResetMiniAnimPacket((struct MINIANIMPACKET_s *)obj->mini_anim_packet, -1);
      obj->fall_animation_timer = 0.0f;
      obj->context_timer = AnimDuration(obj->character_id,
                                        obj->context_animation, 0.0f, 0.0f, 1);
      u32 flags = obj->flags1310;
      obj->flags1310 = (flags & ~0x4000) | ((flags & 0x2000) << 1);
      if (obj->p54->game_character->flags13c & 0x800000) {
        GameCam_Judder(GameCam, 0.5f, 0, &obj->collision_position);
        NewRumble((nupad_s *)obj->p112c->bound_pad, 0.4f, 0);
      }
      return 1;
    }
  }
  obj->flags1310 &= ~0x2000;
  return 0;
}

extern i32 g_unk009604d8;
extern i16 g_unk00961954;

i32 FUN_005d0080(GameObject_s *obj) {
  if (g_unk009604d8 == -1 || g_unk00961954 == -1 ||
      ((i32 *)obj->p50->animations)[g_unk00961954] == 0) {
    return 0;
  }
  obj->character_context = (i8)g_unk009604d8;
  ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, -1);
  obj->context_animation = g_unk00961954;
  obj->context_timer =
      AnimDuration(obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
  if (obj->context_timer <= 0.0f) {
    obj->context_timer = 1.0f;
  }
  obj->flags130c |= 0x400000;
  obj->delayed_turn_timer = 0.0f;
  obj->context_variant_flags &= ~0x8000;
  obj->airborne_input_timer = 0.0f;
  PlayJumpSfx(obj, 2);
  return 1;
}

struct GAMECAMERA_s;
extern f32 FRAMETIME;
extern u32 g_unk0095f728;
i32 CurrentAnim(ANIMPACKET_s *packet);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);

void FUN_005d0160(GameObject_s *obj) {
  if (g_unk009604d8 != -1) {
    if (obj->character_context == g_unk009604d8) {
      if ((obj->flags130c & 0x400000) &&
          !(obj->p112c->buttons_held & g_unk0095f728)) {
        obj->flags130c &= ~0x400000;
      }
      obj->context_timer = obj->context_timer;
      if (((i32 *)obj->p50->animations)[obj->context_animation] != 0 &&
          CurrentAnim((ANIMPACKET_s *)&obj->anim_time) !=
              obj->context_animation) {
        return;
      }
      obj->context_timer -= FRAMETIME;
      if (!(obj->context_timer <= 0.0f)) {
        return;
      }
      *(u8 *)&obj->character_context = 0xff;
      if (obj->p54->game_character->flags13c & 0x800000) {
        GameCam_Judder(GameCam, 0.25f, 0, &obj->collision_position);
        NewRumble((nupad_s *)obj->p112c->bound_pad, 0.3f, 0);
      }
      if ((obj->p112c->buttons_held & g_unk0095f728) &&
          !(obj->flags130c & 0x400000)) {
        FUN_005d0080(obj);
      } else {
        obj->velocity.x = 0.0f;
        obj->velocity.z = 0.0f;
      }
    }
  }
}

i32 FUN_005d02a0(GameObject_s *obj, f32 a) {
  if (g_unk0096049c != -1) {
    u32 v;
    obj->character_context = (u8)g_unk0096049c;
    obj->action_movement_state = 4;
    obj->context_animation = g_unk009619bc;
    obj->context_timer = 0.0f;
    if (obj->b1fc & 0x80) {
      obj->flags140c |= 0x8000;
    }
    obj->velocity.y = a;
    obj->jump_sequence = 0;
    PlayJumpSfx(obj, 4);
    NewRumble((nupad_s *)obj->p112c->bound_pad, 0.5f, 0);
    v = obj->context_variant_flags;
    obj->attach_offset.z = 0.0f;
    v &= 0xfff7ffff;
    v |= 0x50000;
    obj->context_variant_flags = v;
    return 1;
  }
  return 0;
}

extern i16 g_unk00961978;
struct nuvec_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

i32 FUN_005d0350(GameObject_s *obj) {
  if (g_unk00960478 != -1 && (u8)obj->surface != 0x1a) {
    obj->character_context = (u8)g_unk00960478;
    i16 id = g_unk00961978;
    obj->context_timer = 0.0f;
    obj->context_duration = 0.4f;
    obj->context_animation = id;
    obj->context_phase = 0;
    obj->big_jump_destination = 0;
    if (*(u8 *)((char *)obj->p54->game_character + 0x14f) & 1) {
      GameAudio_PlaySfx(0xb6, &obj->collision_position, 1 << (u8)obj->b24c, 0);
    } else {
      GameAudio_PlaySfx(0xb4, &obj->collision_position, 1 << (u8)obj->b24c, 0);
    }
    return 1;
  }
  return 0;
}

struct V3_5d0400 {
  f32 x;
  f32 y;
  f32 z;
};
extern u32 g_unk0095f72c;
extern i32 g_unk00960474;
extern i16 g_unk009619bc;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);

u64 Cheats_CheckFlags(u64 flags);
void FUN_005d7a10(NUVEC *points, f32 duration, u32 colour,
                  struct Unk5d7ee0Node **handle, i32 mode, void *owner);

void FUN_005d0400(GameObject_s *obj) {
  i32 a = g_unk00960478;
  i32 id;
  if (a == -1) {
    return;
  }
  id = obj->character_context;
  if (id == a) {
    if (obj->ground_flags == 0 && obj->f21c != 2000000.0 &&
        (obj->collision_min.y - obj->f21c) > obj->height &&
        (obj->p112c->buttons_pressed & g_unk0095f72c) && g_unk009619bc != -1 &&
        *(i32 *)((char *)obj->p50->animations + (i32)g_unk009619bc * 4) != 0 &&
        Cheats_CheckFlags(0x40000000) != 0 &&
        FUN_005d02a0(obj, g_unk00960bdc) != 0) {
      ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, -1);
      ResetMiniAnimPacket((MINIANIMPACKET_s *)obj->mini_anim_packet, -1);
      return;
    }
    obj->flags1310 |= 0x8000;
    {
      i32 anim = obj->context_animation;
      if (*(i32 *)((char *)obj->p50->animations + anim * 4) != 0 &&
          !AnimPlaying((ANIMPACKET_s *)&obj->anim_time, anim, 1, 0)) {
        return;
      }
    }
    obj->context_timer += FRAMETIME;
    GameAudio_PlaySfx(0xab, &obj->collision_position, 0, 0);
    if (obj->ground_flags != 0) {
      *(u8 *)&obj->character_context = 0xff;
      if (obj->p1144 != 0) {
        GameAudio_PlaySfx(0xb5, &obj->collision_position, 1 << (u8)obj->b24c,
                          0);
      } else {
        GameAudio_PlaySfx(0xb7, &obj->collision_position, 1 << (u8)obj->b24c,
                          0);
      }
      return;
    }
    if ((u8)obj->surface != 0x1a) {
      if (obj->p112c->buttons_held & g_unk0095f728) {
        if (obj->context_duration < (f64)0.1f) {
          obj->context_duration = 0.1f;
        }
        if (AnimPlaying((ANIMPACKET_s *)&obj->anim_time, obj->context_animation,
                        0, 0) &&
            obj->p1144 != 0 && obj->p134c != 0 && (obj->p1144->b14 & 2)) {
          V3_5d0400 v0;
          V3_5d0400 pts[2];
          v0.x = 0.015f;
          v0.y = 0.0f;
          v0.z = 0.0f;
          NuVecRotateY((nuvec_s *)&v0, (nuvec_s *)&v0, obj->movement_angle);
          pts[0] = pts[1] = *(V3_5d0400 *)(obj->p134c + 0x30);
          NuVecAdd((nuvec_s *)pts, (nuvec_s *)pts, (nuvec_s *)&v0);
          NuVecSub((nuvec_s *)&pts[1], (nuvec_s *)&pts[1], (nuvec_s *)&v0);
          FUN_005d7a10((nuvec_s *)pts, 0.25f, 0xffff8080,
                       (struct Unk5d7ee0Node **)((char *)obj + 0x1344), 0, obj);
          pts[0] = pts[1] = *(V3_5d0400 *)(obj->p134c + 0x70);
          NuVecAdd((nuvec_s *)pts, (nuvec_s *)pts, (nuvec_s *)&v0);
          NuVecSub((nuvec_s *)&pts[1], (nuvec_s *)&pts[1], (nuvec_s *)&v0);
          FUN_005d7a10((nuvec_s *)pts, 0.25f, 0xffff8080,
                       (struct Unk5d7ee0Node **)((char *)obj + 0x1348), 0, obj);
        }
        return;
      }
      obj->context_duration -= FRAMETIME;
      if (!(obj->context_duration <= 0.0f)) {
        return;
      }
    }
    Unk005cf920(obj);
    return;
  }
  {
    i32 grab = (obj->p54->game_character->flags144 >> 0x12) & 1;
    i32 act = (obj->p112c->buttons_held & g_unk0095f728) &&
              g_unk0096049c != -1 && id == g_unk0096049c &&
              obj->context_timer > (f64)0.1f && obj->velocity.y <= 0.0f;
    if (act && grab == 0 && obj->p1144 != 0 && (obj->p1144->b14 & 2)) {
      grab = 1;
    }
    if (obj->p54->b4 & 0x40) {
      return;
    }
    if (grab == 0 && !(obj->p1144 != 0 && (obj->p1144->b14 & 2))) {
      return;
    }
    if (!((obj->p112c->buttons_pressed & g_unk0095f728) || act != 0)) {
      return;
    }
    if (obj->ground_flags != 0) {
      return;
    }
    if (grab == 0 || !(obj->ground_contact_grace_timer <= 0.0f)) {
      if (g_unk009618d0 == -1 ||
          !AnimPlaying((ANIMPACKET_s *)&obj->anim_time, g_unk009618d0, 1, 0)) {
        return;
      }
    }
    if (obj->character_context == -1 ||
        (g_unk00960474 != -1 && obj->character_context == g_unk00960474 &&
         !(*(u8 *)((char *)obj->context_object + 0x44) & 0x20)) ||
        (g_unk0096049c != -1 && obj->character_context == g_unk0096049c &&
         obj->action_movement_state == 0 &&
         ((grab != 0 && obj->context_timer > 0.0f) ||
          (obj->context_variant_flags & 0x8000)))) {
      FUN_005d0350(obj);
    }
  }
}

struct TERRSURFACE_s;
extern TERRSURFACE_s LayerTypes[17];
extern struct TERRSURFACE_s SurfaceTypes[32];
extern i16 g_unk00961a40;
void FUN_005cf890(GameObject_s *obj, f32 a, i32 b);

struct CHARACTERMODEL_s;
extern f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

i32 FUN_005d0910(struct GameObject_s *object) {
  GameObject_s *obj = object;
  i32 anim = obj->context_animation;
  f32 speed;
  if (*(i32 *)((char *)obj->p50->animations + anim * 4) != 0) {
    speed = AnimSpeedZ(obj->p50, anim);
  } else if (obj->p54->model_flags & 0x2000) {
    speed = obj->p54->game_character->walk_speed;
  } else {
    speed = obj->p54->game_character->run_speed;
  }
  u32 bit = (obj->flags1fc >> 7) & 1;
  if (bit == 0) {
    f32 r = obj->p112c->input_magnitude / obj->p54->game_character->run_speed;
    speed = r * speed;
  }
  i32 held = *(i32 *)&obj->big_jump_destination;
  if (held != 0) {
    speed = (f32)(speed * 0.25);
  }
  u16 angle;
  if (g_unk00abe2f0 != 0.0f) {
    angle = obj->facing_angle;
  } else {
    angle = obj->movement_facing_angle;
  }
  obj->target_velocity.x = NuSinApprox(angle) * speed;
  obj->target_velocity.z = NuCosApprox(angle) * speed;
  if (held == 0) {
    if (bit != 0) {
      obj->target_velocity.y = -0.5f;
    } else if (obj->p54->model_flags & 0x2000) {
      obj->target_velocity.y = -2.0f;
    } else {
      obj->target_velocity.y = -0.375f;
    }
    if (obj->context_timer < 0.5f) {
      obj->target_velocity.y =
          obj->context_timer * 2.0f * obj->target_velocity.y;
    }
  }
  return 1;
}

extern GameObject_s *Player[8];

i32 FUN_005d0a60(void) {
  GameObject_s *obj =
      ((Player[0]) && (Player[0]->p54->game_character->flags13c & (0x400000)))
          ? Player[0]
      : ((Player[1]) && (Player[1]->p54->game_character->flags13c & (0x400000)))
          ? Player[1]
          : 0;
  if (obj && (obj->b1fc & 0x80))
    return 1;
  return 0;
}

i32 FUN_005d0ab0(GameObject_s *obj) {
  i32 g = g_unk0096049c;
  if (g == -1) {
    return 0;
  }
  if (((u8)obj->ground_flags & 2) && obj->surface >= 0 && obj->surface < 0x20 &&
      (ClimbTypes[obj->surface].flags & 0x40000)) {
    i32 r;
    if (obj->character_context == g && obj->attach_offset.z > 0.0f) {
      r = 1;
    } else {
      r = 0;
    }
    Player_ClearContext(obj, 0);
    FUN_005cf760(obj, 0, -1);
    obj->context_variant_flags |= 0x40000;
    if (g_unk00961a40 != -1 &&
        ((i32 *)obj->p50->animations)[g_unk00961a40] != 0) {
      obj->context_animation = g_unk00961a40;
    }
    if ((obj->b1fc & 0x80) && !(obj->p112c->buttons_held & g_unk0095f728) &&
        !r) {
      FUN_005cf890(obj, g_unk00960bcc, 1);
      GameAudio_PlaySfx(0x95, &obj->lower_position, r, r);
      return r + 1;
    }
    FUN_005cf890(obj, g_unk00960bc8, 1);
    GameAudio_PlaySfx(0x96, &obj->lower_position, 0, 0);
    return 1;
  }
  return 0;
}

extern i32 g_unk009604dc;
extern i16 g_unk009619b4;
struct CONTEXTOPPONENT_s;
void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode,
                    i32 gizmo_first, CONTEXTOPPONENT_s *ctx, u32 flags);
void SetWeaponOut(GameObject_s *object);

void FUN_005d0bf0(GameObject_s *obj, f32 x, f32 y) {
  i32 g = g_unk0096049c;
  if (g == -1) {
    return;
  }
  i32 h = g_unk009604dc;
  i32 mode;
  if (h != -1 && obj->character_context == h) {
    mode = 1;
  } else {
    mode = 3;
  }
  f32 zero = 0.0f;
  obj->character_context = (u8)g;
  obj->action_movement_state = 3;
  obj->context_animation = g_unk009619b4;
  obj->context_timer = zero;
  obj->context_variant_flags &= 0xffffff7f;
  if (obj->b1fc & 0x80) {
    obj->flags140c |= 0x8000;
  }
  obj->velocity.y = x;
  obj->context_variant_flags =
      (obj->context_variant_flags & 0xfff7ffff) | 0x10000;
  obj->attach_offset.z = zero;
  obj->jump_sequence = 0;
  if (y > zero) {
    f32 t = y - (obj->collision_min.y - obj->jump_start_height);
    if (t > zero) {
      f64 k = obj->p54->game_character->air_gravity * -2.0;
      t = NuFsqrt(k * t);
      if (t > obj->velocity.y) {
        obj->velocity.y = t;
      }
    }
  }
  if ((obj->p54->game_character->flags148 & 0x200) &&
      !(obj->flags1418 & 0x400000)) {
    GameAudio_PlaySfx(0x6f, &obj->collision_position,
                      GameAudio_GetPlrSfxBits((GameObject_s *)obj), 0);
  } else {
    PlayJumpSfx(obj, 3);
  }
  NewBuzzFrames((nupad_s *)obj->p112c->bound_pad, 1, 0);
  i32 anim = obj->context_animation;
  if (*(i32 *)((char *)obj->p50->animations + anim * 4) != 0) {
    obj->f988 = AnimSpeedZ(obj->p50, anim);
  } else {
    obj->f988 = 1.5f;
  }
  SelectOpponent(obj, 2.0f, 1.0f, 2, 0, (CONTEXTOPPONENT_s *)&obj->force_target,
                 mode);
  if (obj->p54->b4 & 8) {
    SetWeaponOut(obj);
  }
}

struct WORLDINFO_s;
struct EXPLOSION;
struct AISYS_s;
struct Unk_AIPacketObj;
typedef Unk_AIPacketObj APIOBJECT_s;
struct AIPACKET_s;
WORLDINFO_s *WorldInfo_CurrentlyActive(void);
void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
void AISysGetCharacterPathPos(AISYS_s *system, GameObject_s *obj,
                              AIPACKET_s *packet, i32 checks, i32 ground);
extern i16 g_unk009618c8;
extern i16 g_unk009618d0;
extern f32 g_unk009ca98c;
struct Unk5a6520Obj;
struct Unk5e7900Obj;
struct Unk5f9090View;
struct Unk00607140Obj;
struct APIDEBRISSYS_s;
struct GAMEPAD_s;
extern "C" int abs(int);
i32 qrand(void);
i32 RotDiff(u16 current, u16 target);
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
i32 AddGameDebrisRot(APIDEBRISSYS_s *system, i32 type, nuvec_s *position,
                     i32 count, u16 z_rotation, u16 y_rotation);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
void StartQuickShoot(GameObject_s *o, i32 action);
void UpdateLastSafePosition(GameObject_s *object);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
void FUN_005a0300(i32 sfx_id, GameObject_s *obj, nuvec_s *position, i32 unused);
u8 Unk5a6520_TestBits(Unk5a6520Obj *obj, u8 mask);
void FUN_005a6750(char *t, GameObject_s *o);
void Hint_SetComplete(i32 id);
void FUN_005f9090(Unk5f9090View *o, i32 flag);
i32 Unk_00607140(Unk00607140Obj *obj, i32 flag);
void FastWeaponOut(GameObject_s *object, i32 force_sound);
void FastWeaponIn(GameObject_s *object, i32 force_sound);
void FUN_0063a5a0(GameObject_s *o, u8 v);
void FUN_0063a620(GameObject_s *obj);
void FUN_00659fb0(GameObject_s *object);
void FUN_00439bf0(GameObject_s *obj, nuvec_s *pos, i32 flag);
extern u32 g_unk0095f730;
extern i32 g_unk00960488;
extern i32 g_unk00960498;
extern i32 g_unk009604a8;
extern i32 g_unk009604ac;
extern i32 LEGOCONTEXT_WEAPONIN;
extern i32 LEGOCONTEXT_WEAPONOUT;
extern i32 g_unk00960508;
extern i32 g_unk0096050c;
extern i32 g_unk00960510;
extern i32 g_unk00960514;
extern i32 g_unk00960518;
extern i32 g_unk00960534;
extern i32 LEGOCONTEXT_TECHNO;
extern i32 g_unk00960e18;
extern i32 g_unk00960e98;
extern i16 g_unk009618bc;
extern i16 g_unk009618c4;
extern i16 g_unk0096194c;
extern i16 g_unk00961950;
extern i16 g_unk009619b8;
extern i16 g_unk009619c0;
extern i16 g_unk009619c4;
extern i16 g_unk009619c8;
extern i16 g_unk009619cc;
extern i16 g_unk009619d0;
extern i16 g_unk009619d4;
extern i16 g_unk009619d8;
extern i16 g_unk009619dc;

// from saga-pc legoapi/jumping.cpp JumpCode
void JumpCode(GameObject_s *object, i32 jump_pressed, i32 jump_held,
              u32 animation_set, i32 action_pressed, i32 action_held,
              i32 hit_effect) {
  WORLDINFO_s *world;
  i32 player_flag;
  i32 flip_kind;
  i32 force_flip;
  f32 frame;
  if (FUN_005d0ab0(object)) {
    return;
  }
  if ((object->flags1310 & 0x8000) != 0) {
    return;
  }
  force_flip = -1;
  world = WorldInfo_CurrentlyActive();
  flip_kind = 0;
  player_flag = (object->flags1fc >> 7) & 1;
  if (player_flag != 0 || (object->flags140c & 0x1000) != 0) {
    if (g_unk00961954 != -1 && object->p50->animations[g_unk00961954] != 0) {
      flip_kind = 1;
    } else if ((animation_set & 2) != 0 && g_unk0096194c != -1 &&
               object->p50->animations[g_unk0096194c] != 0) {
      flip_kind = 2;
    }
  }
  if (object->jump_reentry_timer > 0.0f) {
    object->jump_reentry_timer -= FRAMETIME;
  }
  if (object->jump_chain_timer > 0.0f) {
    object->jump_chain_timer -= FRAMETIME;
  }

  if (object->character_context != -1 &&
      (object->character_context == g_unk00960504 ||
       object->character_context == g_unk00960508 ||
       object->character_context == g_unk0096050c ||
       object->character_context == g_unk00960510 ||
       object->character_context == g_unk00960514 ||
       object->character_context == g_unk00960518 ||
       object->character_context == g_unk00960520)) {
    if (object->f127c != 0.0f) {
      object->character_context = -1;
    }
    if (object->character_context == g_unk00960514) {
      if ((object->context_variant_flags & 0x40) == 0) {
        frame = AnimListFrame(object->p50, object->context_animation, 0);
        if (frame > 0.0f) {
          f32 *time = AnimPlaying((ANIMPACKET_s *)&object->anim_time,
                                  object->context_animation, 1, 0);
          if (time != 0 && *time >= frame) {
            if ((object->p54->model_flags & 8) != 0) {
              FUN_0063a5a0(object, 1);
            } else {
              Unk005cf690(object);
            }
          }
        }
      }
    } else if (object->character_context == g_unk00960520 &&
               object->context_phase == 0) {
      if ((f32)Unk_AnimState((Unk5e7900Obj *)object, &frame) == 2.0f) {
        object->context_phase = 1;
      }
    }
    if (object->character_context == g_unk00960520 &&
        object->context_phase == 1 && object->landing_followup == 1 &&
        object->ground_flags != 0) {
      goto jump_takeoff;
    }
    if (jump_pressed != 0 &&
        (g_unk00960514 == -1 || object->character_context != g_unk00960514) &&
        (g_unk00960518 == -1 || object->character_context != g_unk00960518) &&
        (g_unk00960520 == -1 || object->character_context != g_unk00960520)) {
      goto jump_takeoff;
    }
    if (((object->flags1fc >> 7) & 1) != 0 &&
        object->p112c->input_magnitude > 0.0f &&
        (object->flags1310 & 0x4000) == 0 && object->landing_followup == 0 &&
        g_unk00960520 != -1 && object->character_context == g_unk00960520 &&
        object->context_phase == 1) {
      object->character_context = -1;
      return;
    }
    if (object->p112c->input_magnitude > 0.0f &&
        (object->flags1310 & 0x4000) == 0 &&
        (((object->flags1fc >> 7) & 1) != 0 ||
         object->character_context != g_unk00960504 ||
         object->context_animation == -1 ||
         (object->context_animation != g_unk009618d4 &&
          object->context_animation != g_unk009618d8 &&
          object->context_animation != g_unk009619a8 &&
          object->context_animation != g_unk009619ac &&
          object->context_animation != g_unk009619b0)) &&
        (g_unk00960514 == -1 || object->character_context != g_unk00960514) &&
        (g_unk00960518 == -1 || object->character_context != g_unk00960518) &&
        (g_unk00960520 == -1 || object->character_context != g_unk00960520 ||
         ((object->p54->game_character->flags144 & 0x80000000) != 0 &&
          !(object->context_phase == 1 && object->landing_followup == 0)))) {
      object->character_context = -1;
      return;
    }
    if (object->character_context == g_unk00960520) {
      if (jump_pressed != 0) {
        object->landing_followup = 1;
      } else if (action_pressed != 0 && g_unk009619d0 != -1 &&
                 object->p50->animations[g_unk009619d0] != 0) {
        object->landing_followup = 2;
      }
    }
    object->context_timer -= FRAMETIME;
    if (object->context_timer <= 0.0f) {
      if ((*(void (*(*))(GameObject_s *))&g_unk00abe2dc) != 0) {
        (*(void (*(*))(GameObject_s *))&g_unk00abe2dc)(object);
      }
      if (object->character_context == g_unk00960520) {
        if (object->landing_followup == 2) {
          object->action_suppressed = 0;
          object->facing_angle = object->movement_facing_angle =
              object->movement_angle =
                  GamePad_InputAngle(object, object->p112c);
          StartQuickShoot(object, g_unk009619d0);
          object->quick_shoot_timer = 0.1f;
          return;
        }
        if (object->landing_followup == 1 && object->ground_flags != 0) {
          goto jump_takeoff;
        }
        object->character_context = -1;
        return;
      }
      if (g_unk00960514 != -1 && object->character_context == g_unk00960514 &&
          (object->context_variant_flags & 0x40) == 0 &&
          (object->p54->model_flags & 8) != 0) {
        FUN_0063a5a0(object, 1);
      }
      if ((object->character_context == g_unk00960514 ||
           object->character_context == g_unk00960518) &&
          action_held != 0) {
        FUN_0063a620(object);
        return;
      }
      object->character_context = -1;
    } else if (object->character_context == g_unk00960518) {
      i32 count = ParticlesPerSecond(25.0f, FRAMETIME);
      nuvec_s start;
      nuvec_s end;
      FUN_005cfc30(object, &start, &end);
      AddGameDebrisRot(*(APIDEBRISSYS_s **)((char *)world + 0x138), hit_effect,
                       &start, ParticlesPerSecond(20.0f, FRAMETIME), 0, 0);
      while (count > 0) {
        const f32 t = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f));
        nuvec_s position;
        position.x = (end.x - start.x) * t + start.x;
        position.y = (end.y - start.y) * t + start.y;
        position.z = (end.z - start.z) * t + start.z;
        AddGameDebrisRot(*(APIDEBRISSYS_s **)((char *)world + 0x138),
                         hit_effect, &position, 1, 0, 0);
        --count;
      }
    }
  } else if (g_unk0096049c != -1 &&
             object->character_context == g_unk0096049c) {
    if ((object->context_variant_flags & 0x1000) != 0) {
      object->flags1310 |= 0x40000;
    }
    if (jump_pressed != 0) {
      object->jump_press_timer = 0.25f;
    } else if (object->jump_press_timer > 0.0f) {
      object->jump_press_timer -= FRAMETIME;
    }
    if ((object->flags130c & 0x400000) != 0 && jump_held == 0) {
      object->flags130c &= ~0x400000;
    }
    if (object->velocity.y < 0.0f) {
      object->airborne_collision_target = 0;
    }
    if (object->action_movement_state == 5 && object->jump_variant_state == 2 &&
        object->jump_variant_timer > 0.0f) {
      object->jump_variant_timer -= FRAMETIME;
      if (object->jump_variant_timer <= 0.0f) {
        object->jump_variant_state = 3;
      }
    }
    object->context_timer += FRAMETIME;
    if (object->action_movement_state == 8 &&
        (object->context_variant_flags & 0x8000) == 0 &&
        object->p50->animations[object->context_animation] != 0 &&
        object->context_timer >= object->context_duration &&
        g_unk009619c8 != -1 && object->p50->animations[g_unk009619c8] != 0) {
      object->context_variant_flags |= 0x8000;
    }
    if ((object->action_movement_state == 8 ||
         object->action_movement_state == 2 ||
         object->action_movement_state == 0) &&
        object->context_timer >= 2.0f &&
        object->position.y >= object->start_position.y &&
        object->ground_flags == 0) {
      object->character_context = -1;
      object->jump_reentry_timer = 0.0f;
      object->fall_animation_timer = 0.2f;
      return;
    }

    if ((object->action_movement_state == 5 &&
         ((object->ground_flags & 1) != 0 ||
          (player_flag == 0 && object->contact_count != 0 &&
           object->jump_variant_state == 3))) ||
        (object->action_movement_state != 5 && object->ground_flags != 0 &&
         object->context_timer >= (f64)0.1f) ||
        ((object->action_movement_state == 4 ||
          object->action_movement_state == 3) &&
         object->context_timer >= 2.5f)) {
      i32 restart_jump = 0;
      i32 no_judder = 0;
      i32 land_sfx;
      if (player_flag != 0) {
        object->flags140c |= 0x8000;
      }
      if (jump_held != 0 && (object->flags130c & 0x400000) == 0 &&
          object->action_movement_state != 3 &&
          object->action_movement_state != 4 &&
          object->action_movement_state != 5 &&
          object->action_movement_state != 8) {
        if ((object->action_movement_state == 1 &&
             object->p112c->input_magnitude > 0.0f &&
             (object->flags130c & 0x800000) != 0 &&
             abs(RotDiff(object->movement_facing_angle,
                         object->current_input_angle)) > 0x6aaa) ||
            (object->action_movement_state == 2 &&
             object->p112c->input_magnitude > 0.0f &&
             (object->flags130c & 0x800000) != 0 &&
             abs(RotDiff(object->movement_facing_angle,
                         object->current_input_angle)) < 0x1555)) {
          force_flip = 1;
        }
        restart_jump = 1;
      }
      land_sfx = 0;
      if (object->action_movement_state == 3) {
        if (g_unk00960514 != -1 && g_unk009619b8 != -1 &&
            object->p50->animations[g_unk009619b8] != 0) {
          if ((object->p54->game_character->flags13c & 0x800000) != 0) {
            GameCam_Judder(GameCam, 0.5f, 0, &object->collision_position);
          }
          NewRumble((nupad_s *)object->p112c->bound_pad, 0.3f, 0);
          object->character_context = (i8)g_unk00960514;
          object->context_animation = g_unk009619b8;
          object->context_timer = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 1);
          object->context_variant_flags &= ~0x40;
          object->jump_reentry_timer = 0.0f;
          if (!restart_jump) {
            ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
          }
          if ((object->p54->game_character->flags148 & 0x200) != 0 &&
              (object->flags1418 & 0x400000) == 0) {
            if (object->ground_flags != 0) {
              PlayLandSfx(object, 0, 0);
            }
            land_sfx = -1;
          } else {
            land_sfx = 1;
          }
          if ((object->p54->model_flags & 8) == 0 &&
              AnimListFrame(object->p50, object->context_animation, 0) ==
                  0.0f) {
            Unk005cf690(object);
          }
          no_judder = 1;
        } else {
          if ((object->p54->model_flags & 8) == 0) {
            FUN_0063a750((struct Unk63a750Obj *)object,
                         (struct Unk63a750Obj *)object->force_target,
                         g_unk00965608, g_unk00965608);
          }
          object->character_context = -1;
          object->jump_reentry_timer = 0.2f;
          if (object->action_movement_state == 5) {
            object->jump_chain_timer = g_unk00abe2c4;
          }
        }
      } else if (object->action_movement_state == 4 && g_unk00960518 != -1 &&
                 g_unk009619c0 != -1 &&
                 object->p50->animations[g_unk009619c0] != 0) {
        GameCam_Judder(GameCam, 0.5f, 0, &object->collision_position);
        NewRumble((nupad_s *)object->p112c->bound_pad, 0.75f, 0);
        object->slam_effect = (u8)hit_effect;
        if (g_unk00abe2e8 != 0) {
          object->slam_effect = (u8)g_unk00abe2e8(object, hit_effect);
        }
        object->character_context = (i8)g_unk00960518;
        object->context_animation = g_unk009619c0;
        object->context_timer = AnimDuration(
            object->character_id, object->context_animation, 0.0f, 0.0f, 1);
        if (object->context_timer <= 0.0f) {
          object->context_timer = 0.75f;
        }
        object->jump_reentry_timer = 0.0f;
        if (!restart_jump) {
          ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
          ResetMiniAnimPacket((MINIANIMPACKET_s *)object->mini_anim_packet, -1);
        }
        land_sfx = 2;
        no_judder = 1;
      } else if (object->action_movement_state == 2 && g_unk00960510 != -1 &&
                 g_unk009618cc != -1 &&
                 object->p50->animations[g_unk009618cc] != 0) {
        if ((object->context_variant_flags & 0x2000) == 0) {
          object->movement_angle += 0x8000;
          object->facing_angle += 0x8000;
          object->movement_facing_angle += 0x8000;
          if (!restart_jump) {
            ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
          }
        }
        object->jump_reentry_timer = 0.0f;
        if (object->p112c->input_magnitude == 0.0f) {
          object->character_context = (i8)g_unk00960510;
          if ((object->context_variant_flags & 0x2000) != 0 &&
              g_unk00961950 != -1 &&
              object->p50->animations[g_unk00961950] != 0) {
            object->context_animation = g_unk00961950;
          } else {
            object->context_animation = g_unk009618cc;
          }
          object->context_timer = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 1);
        } else {
          object->character_context = -1;
        }
      } else if (object->action_movement_state == 1 && g_unk0096050c != -1 &&
                 g_unk00961950 != -1 &&
                 object->p50->animations[g_unk00961950] != 0) {
        object->jump_reentry_timer = 0.0f;
        if (object->p112c->input_magnitude == 0.0f) {
          object->character_context = (i8)g_unk0096050c;
          object->context_animation = g_unk00961950;
          object->context_timer = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 1);
          if (!restart_jump) {
            ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
          }
        } else {
          object->character_context = -1;
        }
      } else if (object->action_movement_state == 8 && g_unk00960520 != -1 &&
                 object->p50->animations[g_unk009619cc] != 0) {
        NewRumble((nupad_s *)object->p112c->bound_pad, 0.4f, 0);
        object->character_context = (i8)g_unk00960520;
        object->context_phase = 0;
        object->context_animation = g_unk009619cc;
        object->context_timer = AnimDuration(
            object->character_id, object->context_animation, 0.0f, 0.0f, 1);
        object->context_variant_flags &= ~0x40;
        object->jump_reentry_timer = 0.0f;
        if (!restart_jump) {
          ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
        }
        land_sfx = 4;
        object->landing_followup = 0;
        if (jump_held != 0 && (object->flags130c & 0x400000) == 0) {
          object->landing_followup = 1;
        } else if (action_held != 0 && g_unk009619d0 != -1 &&
                   object->p50->animations[g_unk009619d0] != 0) {
          object->landing_followup = 2;
        }
      } else if (object->action_movement_state == 0 &&
                 object->jump_sequence > 1 && g_unk00960508 != -1 &&
                 ((((object->context_variant_flags >> 14) & 1) == 0 &&
                   g_unk009618c0 != -1 &&
                   object->p50->animations[g_unk009618c0] != 0) ||
                  (((object->context_variant_flags >> 14) & 1) != 0 &&
                   ((g_unk009618c0 != -1 &&
                     object->p50->animations[g_unk009618c0] != 0) ||
                    (g_unk009618c4 != -1 &&
                     object->p50->animations[g_unk009618c4] != 0))))) {
        object->jump_reentry_timer = 0.0f;
        if (object->p112c->input_magnitude == 0.0f) {
          if (object->fall_animation_timer >= (f64)0.2f &&
              (object->context_variant_flags & 0x80000) == 0) {
            FUN_005cfe60(object, -1);
            no_judder = 1;
          } else {
            object->character_context = (i8)g_unk00960508;
            if (((object->context_variant_flags >> 14) & 1) != 0 &&
                g_unk009618c4 != -1 &&
                object->p50->animations[g_unk009618c4] != 0) {
              object->context_animation = g_unk009618c4;
            } else if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
                       g_unk009619e0 != -1 &&
                       object->p50->animations[g_unk009619e0] != 0) {
              object->context_animation = g_unk009619e0;
            } else {
              object->context_animation = g_unk009618c0;
            }
            object->context_timer = AnimDuration(
                object->character_id, object->context_animation, 0.0f, 0.0f, 1);
            if (!restart_jump) {
              ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
            }
          }
        } else {
          object->character_context = -1;
        }
      } else if ((object->action_movement_state == 0 ||
                  object->action_movement_state == 6 ||
                  object->action_movement_state == 7 ||
                  object->action_movement_state == 9) &&
                 g_unk00960504 != -1 && object->land_animation != -1 &&
                 object->p50->animations[object->land_animation] != 0 &&
                 object->p112c->input_magnitude == 0.0f) {
        if (object->fall_animation_timer >= (f64)0.2f &&
            (object->context_variant_flags & 0x80000) == 0) {
          FUN_005cfe60(object, -1);
          no_judder = 1;
        } else {
          object->character_context = (i8)g_unk00960504;
          if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
              g_unk009619dc != -1 &&
              object->p50->animations[g_unk009619dc] != 0) {
            object->context_animation = g_unk009619dc;
          } else {
            object->context_animation = object->land_animation;
          }
          object->context_timer = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 1);
          if (object->jump_sequence > 1) {
            object->jump_reentry_timer = 0.0f;
          } else {
            object->jump_reentry_timer = 0.2f;
          }
          if (!restart_jump) {
            ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
          }
        }
      } else {
        object->character_context = -1;
        object->jump_reentry_timer = 0.2f;
        if (object->action_movement_state == 5) {
          object->jump_chain_timer = g_unk00abe2c4;
        }
      }
      PlayLandSfx(object, land_sfx, 0);
      if (!no_judder &&
          (object->p54->game_character->flags13c & 0x800000) != 0) {
        GameCam_Judder(0, 0.25f, 0, 0);
        NewRumble((nupad_s *)object->p112c->bound_pad, 0.3f, 0);
      }
      if (restart_jump) {
        UpdateLastSafePosition(object);
        goto jump_takeoff;
      }
      return;
    }
    if (((action_pressed != 0 &&
          ((object->p54->game_character->flags148 >> 9) & 1) == 0) ||
         ((object->p112c->buttons_pressed & g_unk0095f730) != 0 &&
          ((object->p54->game_character->flags148 >> 9) & 1) != 0 &&
          (object->flags1418 & 0x400000) == 0)) &&
        object->velocity.y > -1.25f && (object->flags1418 & 0x20000) == 0 &&
        (object->context_variant_flags & 0x40000) == 0 &&
        ((((object->p54->game_character->flags148 >> 9) & 1) != 0 &&
          (object->flags1418 & 0x400000) == 0) ||
         object->p54->game_character->hover_fall_mode != 0 ||
         (object->p54->model_flags & 8) != 0) &&
        object->action_movement_state == 0 &&
        (object->context_variant_flags & 0x8000) == 0 &&
        object->jump_sequence < 2 && g_unk009619b4 != -1 &&
        object->p50->animations[g_unk009619b4] != 0) {
      object->force_target = 0;
      object->blowup_target = 0;
      object->p9b0 = 0;
      if ((object->p54->model_flags & 8) != 0) {
        FUN_005d0bf0(object, 0.0f, object->height);
      } else {
        FUN_005d0bf0(object, 0.0f,
                     object->velocity.y > 0.0f
                         ? object->p54->game_character->jump_2_height
                         : 0.0f);
      }
      return;
    }
    if (g_unk00abe2d4 != 0 && (animation_set & 0x10) != 0 &&
        action_pressed != 0 && object->velocity.y > -1.25f &&
        (object->context_variant_flags & 0x48000) == 0 &&
        (object->flags1418 & 0x20000) == 0 &&
        ((object->action_movement_state == 0 &&
          (object->jump_sequence == 2 ||
           (object->p54->game_character->flags148 & 0x40000) != 0)) ||
         object->action_movement_state == 1 ||
         object->action_movement_state == 2) &&
        g_unk009619bc != -1 && object->p50->animations[g_unk009619bc] != 0) {
      if (FUN_005d02a0(object, g_unk00960bdc) != 0) {
        FUN_005a0300(0, object, 0, 0);
        if (object->action_movement_state == 1 ||
            object->action_movement_state == 2) {
          ResetAnimPacket((ANIMPACKET_s *)&object->anim_time, -1);
          if (object->action_movement_state == 2 &&
              (object->context_variant_flags & 0x2000) == 0) {
            object->movement_angle += 0x8000;
            object->facing_angle += 0x8000;
            object->movement_facing_angle += 0x8000;
          }
        }
        return;
      }
    }
    if (jump_pressed != 0 && (animation_set & 8) != 0 &&
        (object->context_variant_flags & 0x40000) == 0 &&
        (object->flags1418 & 0x20000) == 0 &&
        object->action_movement_state == 0 && object->jump_sequence < 2 &&
        object->velocity.y > -1.25f) {
      if (g_unk00960488 != -1 && object->character_context == g_unk00960488) {
        return;
      }
      if ((object->p54->game_character->flags144 & 0x2000000) != 0) {
        object->jump_variant_timer = 0.0f;
        object->character_context = -1;
        object->jump_variant_state = 1;
        FastWeaponOut(object, 1);
        return;
      }
      if ((animation_set & 0x110) == 0 &&
          (object->p54->game_character->flags13c & 0x40400000) == 0) {
        return;
      }
      if ((animation_set & 0x100) != 0) {
        FUN_005cf890(object, g_unk00960bc4, 1);
        if ((object->flags1fc & 0x80) != 0) {
          Hint_SetComplete(g_unk00960e18);
        }
      } else if ((animation_set & 0x200) != 0) {
        FUN_005cf890(object, object->p54->game_character->jump_height, 0);
      } else if ((g_unk00abe2d0 != 0 || object->velocity.y > 0.0f) != 0) {
        FUN_005cf890(object, object->p54->game_character->jump_2_height, 0);
      } else {
        object->velocity.y = 0.0f;
      }
      if (g_unk00abe2ec != 0 && g_unk00abe2ec(object) && FUN_005d0350(object)) {
        return;
      }
      object->jump_sequence++;
      object->context_variant_flags |= 0x4000;
      if ((animation_set & 0x110) != 0 ||
          (object->p54->game_character->flags13c & 0x400000) != 0) {
        object->action_movement_state = 0;
        if (g_unk009618bc != -1 &&
            object->p50->animations[g_unk009618bc] != 0) {
          object->context_animation = g_unk009618bc;
        } else if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
                   g_unk009619d8 != -1 &&
                   object->p50->animations[g_unk009619d8] != 0) {
          object->context_animation = g_unk009619d8;
        } else if (g_unk009618b8 != -1 &&
                   object->p50->animations[g_unk009618b8] != 0) {
          object->context_animation = g_unk009618b8;
        } else {
          object->context_animation = object->jump_animation;
        }
        Hint_SetComplete(g_unk00960e98);
      } else if ((object->p54->game_character->flags13c & 0x40000000) != 0 &&
                 (object->flags1418 & 0x20000) == 0) {
        object->action_movement_state = 8;
        if (g_unk009619c4 != -1 &&
            object->p50->animations[g_unk009619c4] != 0) {
          object->context_animation = g_unk009619c4;
          object->context_duration = AnimDuration(
              object->character_id, object->context_animation, 0.0f, 0.0f, 1);
        } else {
          object->context_duration = 0.5f;
        }
        object->context_variant_flags &= ~0x8000;
      }
      object->context_timer = 0.0f;
      object->flags130c |= 0x400000;
      PlayJumpSfx(object, 1);
      if ((animation_set & 0x10) == 0) {
        object->context_variant_flags |= 0x1000;
      }
    }
  } else if ((animation_set & 0x80) == 0 && g_unk0096049c != -1 &&
             object->f127c == 0.0f && object->fall_acceleration_timer <= 0.0f &&
             (jump_pressed != 0 ||
              ((object->flags140c & 0x1000) != 0 && flip_kind != 0)) &&
             (object->ground_flags != 0 ||
              object->ground_contact_grace_timer > 0.0f) &&
             ((CInfo[object->character_context].flags & 0x1000) != 0 ||
              (LEGOCONTEXT_TECHNO != -1 &&
               object->character_context == LEGOCONTEXT_TECHNO &&
               Unk5a6520_TestBits((Unk5a6520Obj *)object->big_jump_destination,
                                  8)) ||
              (((object->flags1fc >> 7) & 1) != 0 && g_unk009604ac != -1 &&
               object->character_context == g_unk009604ac &&
               object->special_move == -1) ||
              (((object->flags1fc >> 7) & 1) != 0 && g_unk00960534 != -1 &&
               object->character_context == g_unk00960534 &&
               Unk_00607140((Unk00607140Obj *)object, 0)) ||
              ((object->flags1fc & 0x80) != 0 && g_unk009604a8 != -1 &&
               object->character_context == g_unk009604a8 &&
               (g_unk009618c8 == -1 ||
                object->p50->animations[g_unk009618c8] == 0))) &&
             ((animation_set & 4) == 0 ||
              (!(object->jump_chain_timer > 0.0f) &&
               (object->is_underwater == 0 ||
                object->communicate_blend == 0.0f)))) {
  jump_takeoff:
    if ((object->p54->game_character->flags144 & 0x2000) != 0) {
      return;
    }
    if (g_unk00abe2d8 != 0 && g_unk00abe2d8(object)) {
      return;
    }
    if (LEGOCONTEXT_TECHNO != -1 &&
        object->character_context == LEGOCONTEXT_TECHNO) {
      GameCam_Blend(GameCam, 0.5f, 0.0f, 1);
      if (object->big_jump_destination != 0) {
        FUN_005a6750((char *)object->big_jump_destination, 0);
      }
    }
    FUN_00659fb0(object);
    if ((object->surface == 5 || object->surface == 4) && object->p1144 != 0 &&
        (object->p1144->flags14 & 0x40) != 0 &&
        object->character_context == g_unk00960498) {
      return;
    }
    if (g_unk00abe2c8 != 0 && (object->flags1fc & 0x80) != 0) {
      Hint_SetComplete(g_unk00960e18);
    }
    if (LEGOCONTEXT_WEAPONOUT != -1 &&
        object->character_context == LEGOCONTEXT_WEAPONOUT) {
      FastWeaponOut(object, 0);
    } else if (LEGOCONTEXT_WEAPONIN != -1 &&
               object->character_context == LEGOCONTEXT_WEAPONIN) {
      FastWeaponIn(object, 0);
    }
    if (object->ground_flags != 0) {
      object->flags1414 |= 0x80000000;
    }
    if (object->jump_reentry_timer <= 0.0f) {
      object->jump_sequence = 0;
    }
    if (flip_kind == 0 ||
        (!(object->delayed_turn_timer > 0.0f) && force_flip != 1 &&
         (object->flags140c & 0x1000) == 0)) {
      if ((animation_set & 4) != 0) {
        object->action_movement_state = 5;
      } else {
        object->action_movement_state = 0;
      }
      if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
          g_unk009619d4 != -1 && object->p50->animations[g_unk009619d4] != 0) {
        object->context_animation = g_unk009619d4;
      } else {
        object->context_animation = object->jump_animation;
      }
      object->jump_start_height = object->collision_min.y;
      if ((animation_set & 1) == 0) {
        object->jump_sequence = 0;
      }
      object->jump_sequence++;
      if (object->jump_sequence > 1) {
        if (g_unk00ac757c != 0 && g_unk00ac757c((char *)object, 0) &&
            g_unk009619d8 != -1 &&
            object->p50->animations[g_unk009619d8] != 0) {
          object->context_animation = g_unk009619d8;
        } else if (g_unk009618b8 != -1 &&
                   object->p50->animations[g_unk009618b8] != 0) {
          object->context_animation = g_unk009618b8;
        } else {
          object->context_animation = object->jump_animation;
        }
        object->velocity.y = object->p54->game_character->jump_2_speed;
        ResetAnimPacket((ANIMPACKET_s *)&object->anim_time,
                        object->context_animation);
        object->context_variant_flags &= ~0x4000;
        if ((animation_set & 0x100) != 0) {
          FUN_005cf890(object, g_unk00960bc4, 1);
          if ((object->flags1fc & 0x80) != 0) {
            Hint_SetComplete(g_unk00960e18);
          }
        }
      } else {
        if ((animation_set & 0x40) != 0 &&
            (object->context_animation == -1 ||
             object->p50->animations[object->context_animation] == 0)) {
          object->context_animation = g_unk009618d0;
        }
        if (object->action_movement_state != 5) {
          ResetAnimPacket((ANIMPACKET_s *)&object->anim_time,
                          object->context_animation);
        }
        if ((object->flags1418 & 0x20000) != 0) {
          object->velocity.y = 0.85f;
        } else {
          object->velocity.y = object->p54->game_character->jump_speed;
          if ((animation_set & 0x101) == 0x100) {
            FUN_005cf890(object, g_unk00960bc4, 1);
            if ((object->flags1fc & 0x80) != 0) {
              Hint_SetComplete(g_unk00960e18);
            }
          }
        }
      }
    } else {
      if (flip_kind == 1 && FUN_005d0080(object)) {
        return;
      }
      object->action_movement_state = 1;
      object->context_animation = g_unk0096194c;
      ResetAnimPacket((ANIMPACKET_s *)&object->anim_time,
                      object->context_animation);
      object->velocity.y = object->p54->game_character->jump_2_speed;
    }
    object->character_context = (i8)g_unk0096049c;
    object->context_timer = 0.0f;
    object->context_variant_flags &= ~0x11000;
    if (object->action_movement_state == 1 && g_unk0096194c != -1 &&
        object->p50->animations[g_unk0096194c] != 0) {
      object->context_animation = g_unk0096194c;
    }
    object->flags130c |= 0x400000;
    object->ground_flags = 0;
    object->terrain_contact_mask = 0;
    object->delayed_turn_timer = 0.0f;
    object->context_variant_flags &= ~0xc0000;
    if ((animation_set & 4) != 0) {
      object->jump_variant_timer = object->p54->game_character->hover_time;
      if ((object->flags1fc & 0x80) == 0) {
        object->jump_variant_timer = object->jump_variant_timer * 1.5f;
      }
      object->jump_variant_state = 1;
    }
    object->airborne_input_timer = 0.0f;
    object->airborne_collision_target = 0;
    object->context_variant_flags &= ~0x8000;
    PlayJumpSfx(object, object->jump_sequence > 1);
    object->jump_press_timer = 0.0f;
    object->flags1310 &= ~0x800000;
    if (object->ground_layer >= 0 && object->ground_layer < 0x11 &&
        (LayerTypes[object->ground_layer].flags & 8) != 0 &&
        object->collision_min.y < object->water_height &&
        object->intersects_water != 0) {
      FUN_00439bf0(object, &object->collision_position, 1);
    } else if (object->ground_layer == 6 &&
               (object->flags1418 & 0x10000000) != 0 &&
               (object->p54->game_character->flags13c & 0x4000000) != 0) {
      FUN_005f9090((Unk5f9090View *)object, 1);
    }
  }
}

// from saga-pc legoapi/jumping.cpp BigJumpCode
void FUN_005d2c50(GameObject_s *obj) {
  WORLDINFO_s *world;
  f32 fraction;
  f32 height;
  f32 origin[3];
  if (g_unk009604a0 == -1 || obj->character_context != g_unk009604a0)
    return;
  if (obj->context_object != 0) {
    char *height;
    (*(V3_5d0400 *)&obj->carry_basis[1].x) =
        *((V3_5d0400 *)obj->context_object);
    height = (char *)obj + 0x95c;
    *(f32 *)height = obj->launch_origin.y - obj->bottom1524 * obj->scale;
  }
  obj->respawn_timer = 0.0f;
  if (obj->big_jump_animation != 0 && obj->contact_count != 0) {
    obj->character_context = -1;
    return;
  }
  if (obj->context_phase == 2) {
    obj->context_timer += FRAMETIME;
    if (obj->context_timer >= obj->context_duration) {
      obj->character_context = -1;
      if ((*(void (*(*))(char *))&g_unk00abe2e0) != 0)
        (*(void (*(*))(char *))&g_unk00abe2e0)((char *)obj);
    }
  } else if (obj->context_phase == 1) {
    obj->context_timer += FRAMETIME;
    if (obj->context_timer >= obj->context_duration) {
      if (g_unk009618d0 != -1 && obj->context_animation == g_unk009618d0) {
        obj->character_context = -1;
      } else {
        world = WorldInfo_CurrentlyActive();
        if (g_unk009618c8 != -1 && obj->context_animation == g_unk009618c8) {
          obj->facing_angle += 0x8000;
          obj->movement_facing_angle += 0x8000;
          obj->movement_angle += 0x8000;
          ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, -1);
        }
        if ((obj->context_variant_flags & 0x200) && obj->ground_flags == 0) {
          height = GameShadow(0, &obj->launch_origin, g_unk009ca98c, -1);
          if (height != 2000000.0f && obj->launch_origin.y - height >= 0.1f) {
            Unk005cf920(obj);
            return;
          }
        }
        ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, -1);
        obj->context_phase = 2;
        obj->context_animation = g_unk00960bd8((char *)obj);
        obj->context_duration = AnimDuration(
            obj->character_id, obj->context_animation, 0.0f, 0.0f, 1);
        if (obj->context_duration == 0.0f)
          obj->context_duration = 1.0f;
        obj->context_timer = 0.0f;
        if ((obj->flags140c & 0x80000000) || (obj->flags1410 & 0x20000)) {
          GameCam_Judder(GameCam, -0.3f, 0, &obj->collision_position);
          PlayLandSfx(obj, 3, 0);
          NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
        } else if (obj->b1fc & 0x80) {
          GameCam_Judder(GameCam, -0.2f, 0, &obj->collision_position);
          PlayLandSfx(obj, 3, 0);
        } else {
          PlayLandSfx(obj, 0, 0);
        }
        (*(V3_5d0400 *)&obj->carry_basis[0].x) = *(V3_5d0400 *)&obj->position.x;
        obj->velocity.x = obj->velocity.y = obj->velocity.z = 0.0f;
        if (obj->flags1410 & 0x20000) {
          FUN_005cfc30(obj, (nuvec_s *)origin, 0);
          AddExplosion((nuvec_s *)origin, 2.0f, 0.4f, obj, (i8)obj->slam_effect,
                       0x19, -1);
        }
        AISysGetCharacterPathPos(*(AISYS_s **)((char *)world + 0x2bf8), obj,
                                 (AIPACKET_s *)&obj->u290, 0xff, 1);
      }
    } else {
      fraction = obj->context_timer / obj->context_duration;
      obj->position.x =
          obj->external_force.x +
          (obj->launch_origin.x - obj->external_force.x) * fraction;
      obj->position.y =
          obj->external_force.y +
          (obj->launch_origin.y - obj->external_force.y) * fraction;
      obj->position.z =
          obj->external_force.z +
          (obj->launch_origin.z - obj->external_force.z) * fraction;
      obj->position.y += NuSinApprox((i32)(fraction * 32768.0)) *
                         obj->p54->game_character->jump_2_height * 2.0f *
                         obj->big_jump_height;
      NuVecSub(&obj->velocity, &obj->position, &obj->start_position);
      NuVecScale(&obj->velocity, &obj->velocity, 1.0f / FRAMETIME);
    }
  }
  if (obj->character_context != -1)
    obj->flags480 |= 0x2000000;
}
