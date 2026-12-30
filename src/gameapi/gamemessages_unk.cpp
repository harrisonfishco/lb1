// gameapi/gamemessages_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "detonator_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>

struct GameObject_s;
// as in gameapi/gamemessages_unk.cpp, with the -1 fields signed
extern nuvec_s v000;

f32 g_unk00960c94 = 3.0f;
ADDGAMEMSG AddGameMsg_Default = {NULL, &v000, &v000, 1.0f, 1.0f, 0xff, 0xff,
                                 0xff, 0x80,  0,     1.0f, 0.0f, 0,    -1,
                                 NULL, 0,     0.0f,  0.0f, NULL, NULL, NULL,
                                 NULL, NULL,  -1,    0,    0xff};
f32 g_unk00960ce8 = 4.0f;
GAMEMESSAGE_s GameMsgs[128] = {0};
i32 GameMessageIndex = 0;
nuhspecial_s *(*g_unk00ac6efc)(void *message) = 0;
// from saga-pc legoapi/hint.cpp
void *g_unk00ac6f00 = 0;
HINT g_unk00ac6f04 = {0};
HINTSYS hintsys = {0};
const u8 *g_unk00ac6f3c = 0;
void (*g_unk00ac6f40)(void) = 0;
f32 (*g_unk00ac6f44)(void) = 0;

extern i32 g_unk00960dbc;
extern i32 g_unk00960e2c;
extern i32 g_unk00960e30;
extern i32 g_unk00960e68;
extern i32 g_unk00960ecc;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);
static f32 NuFdiv(f32 a, f32 b);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

void ResetGameMessages(void) {
  u8 *p;
  for (p = &GameMsgs[0].active; (i32)p < (i32)&GameMsgs[128].active;
       p += sizeof(GAMEMESSAGE_s)) {
    *p = 0;
  }
}

struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message) {
  GAMEMESSAGE_s *slot;
  GAMEMESSAGE_s fallback;
  i32 temporary = 0;
  f32 best = 1000000.0f;
  f32 value;
  i32 index = GameMessageIndex;
  i32 slot_index = -1;
  i32 count;
  i32 text_index;
  i32 length;
  for (count = 0; count < 128; ++count) {
    slot = &GameMsgs[index];
    if (slot->active == 0) {
      GameMessageIndex = index;
      goto found;
    }
    if (!(slot->flags & 0x1000)) {
      if (slot->expired != 0) {
        value = 1.0f;
      } else {
        value = NuFdiv(slot->elapsed, slot->duration);
      }
      if (slot_index == -1 || value > best) {
        best = value;
        slot_index = index;
      }
    }
    ++index;
    if (index == 128) {
      index = 0;
    }
  }
  if (slot_index == -1 && message->allow_temp != 0) {
    slot = &fallback;
    memset(slot, 0, sizeof(GAMEMESSAGE_s));
    temporary = 1;
  } else {
    if (slot_index != -1) {
      GameMessageIndex = slot_index;
    }
    slot = &GameMsgs[GameMessageIndex];
  }
found:
  if (slot->active != 0 && slot->score > 0 &&
      (slot->player_index == 0 || slot->player_index == 1) &&
      slot->end_fn != NULL) {
    slot->end_fn(slot);
  }
  slot->text = NULL;
  text_index = 0;
  if (message->special != NULL) {
    if (!NuSpecialExistsFn((nuhspecial_s *)message->special)) {
      return NULL;
    }
  } else if (message->text != NULL) {
    length = NuStrLen(message->text);
    if (message->flags & 0x2000) {
      if (length < 1) {
        return NULL;
      }
      slot->text = message->text;
    } else {
      for (; text_index < 0x77 && text_index < length; ++text_index) {
        slot->text_buffer[text_index] = message->text[text_index];
      }
      if (text_index == 0) {
        return NULL;
      }
    }
  } else {
    return NULL;
  }
  slot->text_buffer[text_index] = 0;
  slot->clamp = 0.0f;
  slot->position = *message->position;
  slot->position_a = slot->position;
  slot->scale_initial = slot->scale_start = message->scale;
  slot->elapsed = 0.0f;
  if (message->flags & 0x80) {
    slot->duration = 0.0f;
  } else {
    slot->duration = message->duration;
  }
  slot->red = message->red;
  slot->green = message->green;
  slot->blue = message->blue;
  slot->alpha = slot->start_alpha = message->alpha;
  slot->flags = message->flags;
  if (message->target_position != NULL) {
    slot->target_position = *message->target_position;
  } else {
    slot->target_position = *message->position;
  }
  slot->target_scale = message->target_scale;
  if (slot->flags & 1) {
    slot->has_start = 0;
  } else {
    slot->scale_current = slot->scale_start;
    slot->start_position = slot->position;
    slot->has_start = 1;
    slot->behind_camera = 0;
  }
  slot->expired = 0;
  slot->active = 1;
  slot->alignment = message->b4f;
  slot->icon = message->icon;
  if (message->special != NULL) {
    slot->special = *message->special;
  } else {
    memset(&slot->special, 0, sizeof(slot->special));
  }
  slot->player_index = message->player;
  slot->score = message->score;
  slot->c4 = message->c4;
  slot->c8 = message->c8;
  slot->rotation_x = 0;
  slot->rotation_y = 0;
  slot->rotation_z = 0;
  slot->rotation_speed = 0;
  slot->delay_fn = message->delay_fn;
  slot->tick_fn = message->tick_fn;
  slot->update_fn = message->update_fn;
  slot->end_fn = message->end_fn;
  slot->draw_fn = (void (*)(GAMEMESSAGE_s *, nuvec_s *, f32))message->draw_fn;
  slot->temporary = message->allow_temp;
  slot->type = message->b4e;
  slot->delay = message->delay;
  slot->scale_multiplier = 1.0f;
  if (temporary) {
    if (slot->end_fn != NULL) {
      slot->end_fn(slot);
    }
    return NULL;
  }
  return slot;
}

struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, float scale,
                                     nuvec_s *target_position,
                                     float target_scale, unsigned char red,
                                     unsigned char green, unsigned char blue,
                                     u32 flags, float duration) {
  ADDGAMEMSG message = AddGameMsg_Default;
  message.text = text;
  message.position = position;
  message.target_position = target_position;
  message.scale = scale;
  message.target_scale = target_scale;
  message.red = red;
  message.green = green;
  message.blue = blue;
  message.flags = flags;
  message.duration = duration;
  return AddGameMsg(&message);
}

extern f32 FRAMETIME;

void UpdateGameMessages(void) {
  GAMEMESSAGE_s *message = GameMsgs;
  void (*callback)(GAMEMESSAGE_s *);
  f32 progress;
  u32 flags;
  i32 index;
  for (index = 0; index < 128; ++index, ++message) {
    if (message->active == 0) {
      continue;
    }
    if (message->expired != 0) {
      callback = message->end_fn;
      message->active = 0;
      if (callback != NULL && message->temporary == 0) {
        callback(message);
      }
      continue;
    }
    if ((message->flags & 0x80) != 0) {
      message->expired = 1;
      message->elapsed = message->duration = 1.0f;
    }
    if (message->delay > 0.0f) {
      message->delay -= FRAMETIME;
      if (message->delay <= 0.0f) {
        callback = message->delay_fn;
        if (callback != NULL) {
          callback(message);
        }
      }
      continue;
    }
    if (!(message->elapsed < message->duration)) {
      continue;
    }
    message->elapsed = message->elapsed + FRAMETIME;
    if (message->elapsed >= message->duration) {
      callback = message->end_fn;
      message->elapsed = message->duration;
      message->expired = 1;
      if (callback != NULL && message->temporary != 0) {
        callback(message);
      }
    }
    flags = message->flags;
    if ((flags & 0x50) != 0) {
      f32 ratio = message->elapsed / message->duration;
      if ((flags & 0x100) != 0) {
        progress = 1.0f - NuSinApprox(0x4000 - (i32)(ratio * -16384.0));
      } else if ((flags & 0x200) != 0) {
        progress = NuSinApprox((i32)(ratio * 16384.0));
      } else if ((flags & 0x400) != 0) {
        progress = NuSinApprox((i32)(ratio * 32768.0));
      } else if ((flags & 0x800) != 0) {
        progress = 1.0f - NuSinApprox((i32)(ratio * 32768.0));
      } else {
        progress = ratio;
      }
      if ((flags & 0x10) != 0) {
        message->position.x =
            (message->target_position.x - message->position_a.x) * progress +
            message->position_a.x;
        message->position.y =
            (message->target_position.y - message->position_a.y) * progress +
            message->position_a.y;
        message->position.z =
            (message->target_position.z - message->position_a.z) * progress +
            message->position_a.z;
      }
      if ((flags & 0x40) != 0) {
        message->scale_start =
            (message->target_scale - message->scale_initial) * progress +
            message->scale_initial;
      }
    }
    if ((flags & 0x8000) != 0) {
      message->alpha =
          (u8)(NuSinApprox(0x4000 - (i32)(message->elapsed / message->duration *
                                          -16384.0)) *
               message->start_alpha);
    } else if ((flags & 0x4000) != 0) {
      message->alpha = (u8)((1.0f - message->elapsed / message->duration) *
                            message->start_alpha);
    }
    callback = message->tick_fn;
    if (callback != NULL) {
      callback(message);
    }
  }
}

extern nuvec_s v001;

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix);

void FUN_005d39a0(nuvec_s *camera_position, nuvec_s *camera_right,
                  nuvec_s *camera_direction) {
  GAMEMESSAGE_s *message = GameMsgs;
  GAMEMESSAGE_s *end = message + 128;
  for (; message != end; ++message) {
    nuvec_s target;
    nuvec_s transformed;
    f32 width;
    f32 y;
    if (message->active == 0 || message->has_start != 0) {
      continue;
    }
    NuCameraTransformScreenClip((nuvec_s *)&message->start_position,
                                (nuvec_s *)&message->position, 1, NULL);
    y = message->position.y;
    if (((message->position.x - camera_position->x) * camera_direction->x) +
            (y - camera_position->y) * camera_direction->y +
            (message->position.z - camera_position->z) * camera_direction->z <=
        0.0) {
      message->behind_camera = 1;
    } else {
      message->behind_camera = 0;
      if ((message->flags & 4) != 0) {
        f32 x;
        target.x = message->position.x + camera_right->x * message->scale_start;
        target.y = message->position.y + camera_right->y * message->scale_start;
        target.z = message->position.z + camera_right->z * message->scale_start;
        NuCameraTransformScreenClip((nuvec_s *)&transformed, (nuvec_s *)&target,
                                    1, NULL);
        x = transformed.x;
        {
          f32 f = message->start_position.x - x;
          f32 rv;

          *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
          width = rv;
        }
        message->scale_current = (f32)(width * 0.5249999761581421);
      }
    }
    if ((message->flags & 2) == 0) {
      message->has_start = 1;
    }
    message->start_position.z = 1.0f;
  }
}

struct nuhspecial_s;
i32 DrawPanel3DObject(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                      f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                      nuhspecial_s *special, i32 rotate_order, f32 alpha);
i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

void DrawGameMessages(void) {
  GAMEMESSAGE_s *message = GameMsgs;
  i32 index;
  for (index = 0; index < 128; ++index, ++message) {
    u32 flags;
    f32 progress;
    f32 scale;
    nuvec_s position;
    if (message->active == 0) {
      continue;
    }
    if (message->behind_camera != 0 && (message->flags & 0x40000) == 0) {
      continue;
    }
    if (message->delay > 0.0f) {
      continue;
    }
    if (!(message->elapsed < message->duration) && message->expired == 0) {
      continue;
    }

    flags = message->flags;
    f32 ratio = message->elapsed / message->duration;
    if ((flags & 0x100) != 0) {
      progress = 1.0f - NuSinApprox(0x4000 - (i32)(ratio * -16384.0));
    } else if ((flags & 0x200) != 0) {
      progress = NuSinApprox((i32)(ratio * 16384.0));
    } else if ((flags & 0x400) != 0) {
      progress = NuSinApprox((i32)(ratio * 32768.0));
    } else if ((flags & 0x800) != 0) {
      progress = 1.0f - NuSinApprox((i32)(ratio * 32768.0));
    } else {
      progress = ratio;
    }

    scale = (flags & 5) == 5 ? message->scale_current : message->scale_start;
    position = message->start_position;
    if (message->clamp != 0.0f && message->behind_camera == 0) {
      if (position.x < -message->clamp) {
        position.x = -message->clamp;
      } else if (position.x > message->clamp) {
        position.x = message->clamp;
      }
      if (position.y < -message->clamp) {
        position.y = -message->clamp;
      } else if (position.y > message->clamp) {
        position.y = message->clamp;
      }
    }

    if ((flags & 8) != 0) {
      if (message->update_fn != 0) {
        message->update_fn(message);
      }
      position.x =
          position.x + (message->target_position.x - position.x) * progress;
      position.y =
          position.y + (message->target_position.y - position.y) * progress;
      position.z =
          position.z + (message->target_position.z - position.z) * progress;
    }
    if ((message->flags & 0x20) != 0) {
      scale += (message->target_scale - scale) * progress;
    }
    position.x += message->c4;
    position.z += message->c8;

    if (message->draw_fn != 0) {
      message->draw_fn(message, &position, scale);
      continue;
    }

    if (NuSpecialExistsFn(&message->special) != 0) {
      u32 draw_flags = message->flags;
      if ((draw_flags & 0x20000) != 0) {
        DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale,
                                 scale, scale, message->rotation_x,
                                 message->rotation_y, message->rotation_z,
                                 &message->special, 2);
      } else {
        f32 alpha =
            (draw_flags & 0x10000) != 0 ? message->alpha * 0.0078125 : 1.0f;
        DrawPanel3DObject(position.x, position.y, position.z, scale, scale,
                          scale, message->rotation_x, message->rotation_y,
                          message->rotation_z, &message->special, 2, alpha);
      }
      if (g_unk00ac6efc != NULL) {
        nuhspecial_s *extra = g_unk00ac6efc(message);
        if (extra != NULL && NuSpecialExistsFn(extra) != 0) {
          u32 extra_flags = message->flags;
          if ((extra_flags & 0x20000) != 0) {
            DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale,
                                     scale, scale, message->rotation_x,
                                     message->rotation_y, message->rotation_z,
                                     extra, 2);
          } else {
            f32 alpha = (extra_flags & 0x10000) != 0
                            ? message->alpha * 0.0078125
                            : 1.0f;
            DrawPanel3DObject(position.x, position.y, position.z, scale, scale,
                              scale, message->rotation_x, message->rotation_y,
                              message->rotation_z, extra, 2, alpha);
          }
        }
      }
    } else {
      char *text = message->text != NULL ? message->text : message->text_buffer;
      if (text != NULL) {
        Text3DEx(text, position.x, position.y, position.z, scale, scale, scale,
                 message->alignment, message->red, message->green,
                 message->blue, message->alpha);
      }
    }
  }
}

int FindGameMsgs(int type, int unused, int clear, int player,
                 GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out) {
  i32 count = 0;
  i32 index;
  for (index = 0; index < 128; ++index) {
    GAMEMESSAGE_s *message = &GameMsgs[index];
    if (message->active != 0 && message->type == type &&
        &GameMsgs[index] != exclude &&
        (player == -1 || message->player_index == player)) {
      if (out != 0) {
        out[count] = message;
      }
      ++count;
      if (clear != 0) {
        GameMsgs[index].active = 0;
      }
    }
  }
  return count;
}

void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red,
                     unsigned char green, unsigned char blue, float clamp) {
  char text[32];
  sprintf(text, "%i/%i", count, total);

  GAMEMESSAGE_s *message = position != 0
                               ? AddGameMessage(text, position, 0.6f, 0, 0.8f,
                                                red, green, blue, 0x4023, 1.0f)
                               : AddGameMessage(text, &v001, 0.6f, 0, 0.8f, red,
                                                green, blue, 0x4020, 1.0f);
  if (message != 0) {
    message->clamp = clamp;
    message->delay = 0.1f;
  }
}

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                        i32 arg5, u8 arg6, u8 arg7, u8 arg8);

struct GAMECAMERA_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration,
                        i32 message_id, u8 red, u8 green, u8 blue) {
  nuvec_s position;
  f32 doubled_scale;
  f64 half_scale;
  if (message_id != 0) {
    GameAudio_PlaySfx(0x3f, 0, 0, 0);
    GameAudio_PlaySfx(0x39, 0, 0, 0);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
    GameCam_NewShake(GameCam, 1.0f, 1.0f, 1.0f);
  }
  doubled_scale = (f64)scale + (f64)scale;
  position.x = x;
  position.y = y;
  position.z = 1.0f;
  half_scale = (f64)doubled_scale * 0.5;
  AddGameMessage(text, &position, doubled_scale, &position,
                 doubled_scale + half_scale, red, green, blue, 0x4020,
                 duration);
  AddGameMessage(text, &position, doubled_scale, &position,
                 doubled_scale - half_scale, red, green, blue, 0x4020,
                 duration);
}

// from saga-pc legoapi/gamemessages.cpp
void AddFancyMessage(char *text, float x, float y, float scale, float duration,
                     i32 message_id, i32 colour_type) {
  u8 red;
  u8 green;
  u8 blue;
  red = 0xff;
  if (colour_type != 0) {
    blue = 0xff;
    green = 0xff;
  } else {
    green = 0xbf;
    blue = 0;
  }
  AddFancyMessageRGB(text, x, y, scale, duration, message_id, red, green, blue);
}

int FUN_0073c990(float v);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern char *g_unk00a95800;
// The pooled (f64)0.3f; naming it keeps the multiply ahead of the add.
extern const f64 g_unk00851460;

struct Unk005d4220Opts {
  char pad0[0xc];
  u8 fc;
};
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
extern char *g_unk00a957fc;

void FUN_005d4220(GAMEMESSAGE_s *v, nuvec_s *pos, f32 scale) {
  f32 size = (Unk005d4220Opts *)Game_OptionsSave != 0 &&
                     ((Unk005d4220Opts *)Game_OptionsSave)->fc != 0
                 ? 0.85f
                 : 1.0f;
  f32 width = size * 0.25;
  i32 alpha =
      (i32)((NuSinApprox(
                 (i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                        0.25f) *
                                 4.0 * 65536.0)) *
                 (f64)0.2f +
             (f64)0.8f) *
            (i32)v->alpha);
  f64 rise = scale * (f64)0.3f;
  Text3DEx(g_unk00a95800, pos->x, pos->y + rise, pos->z, scale, scale, scale,
           v->alignment, v->red, v->green, v->blue, alpha);
  Text3DEx(g_unk00a957fc, pos->x, pos->y - rise, pos->z, scale, scale, scale,
           v->alignment, v->red, v->green, v->blue, alpha);
  Text3DEx(">", pos->x - scale * width, pos->y, pos->z, scale, scale, scale,
           v->alignment, v->red, v->green, v->blue, alpha);
  Text3DEx("<", pos->x + scale * width, pos->y, pos->z, scale, scale, scale,
           v->alignment, v->red, v->green, v->blue, alpha);
}

void FUN_005d4480(GAMEMESSAGE_s *v, nuvec_s *pos, f32 scale) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuFabs(0);
    NuCosApprox(0);
  }
  i32 alpha =
      (i32)((NuSinApprox(
                 (i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                        0.25f) *
                                 4.0 * 65536.0)) *
                 (f64)0.2f +
             (f64)0.8f) *
            (i32)v->alpha);
  u8 g = v->green;
  u8 r = v->red;
  u8 b = v->blue;
  u8 al = v->alignment;
  Text3DEx(g_unk00a95800, pos->x, pos->y + scale * g_unk00851460, pos->z, scale,
           scale, scale, al, r, g, b, alpha);
}
