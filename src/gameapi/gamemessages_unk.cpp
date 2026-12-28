// gameapi/gamemessages_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "timer_unk.h"
#include <stdio.h>
#include <string.h>

// 0x118 bytes per message; only the fields FindGameMsgs reads are declared.
typedef struct GAMEMESSAGE_s {
  u8 pad000[0x94];
  u8 f94;
  u8 pad95[0xfc - 0x95];
  u8 active; // 0xfc
  u8 padfd[0x101 - 0xfd];
  i8 player; // 0x101
  i8 type;   // 0x102
  u8 pad103[0x118 - 0x103];
} GAMEMESSAGE_s;
struct GameObject_s;
typedef struct DETONATOR_s {
  nuvec_s pos; // 0x00
  u32 padc[(0x24 - 0xc) / 4];
  GameObject_s *owner; // 0x24
  u8 pad28;
  u8 flags; // 0x29
  u8 pad2a[0x30 - 0x2a];
  f32 timer;               // 0x30
  GameObject_s *character; // 0x34
  void *node;              // 0x38
  u32 pad3c[(0x5c - 0x3c) / 4];
  u8 f5c; // 0x5c
  u8 pad5d[3];
} DETONATOR_s;
typedef struct DETONATORTYPE_s {
  f32 f00;         // 0x00
  f32 f04;         // 0x04
  u16 u08;         // 0x08
  u16 u0a;         // 0x0a
  i16 light;       // 0x0c
  u16 u0e;         // 0x0e
  u32 v10[3];      // 0x10
  u16 pad1c;       // 0x1c
  u16 u1e;         // 0x1e
  u16 u20;         // 0x20
  u16 u22;         // 0x22
  u16 u24;         // 0x24
  u16 u26;         // 0x26
  i16 u28;         // 0x28
  u16 u2a;         // 0x2a
  char name[0x10]; // 0x2c
  u32 u3c;         // 0x3c
} DETONATORTYPE;
typedef struct DETONATORSYS_s {
  DETONATOR_s *detonators; // 0x00
  DETONATORTYPE bombs[3];  // 0x04, 0x40 each (GetBombLight shl 6, bound 0xc5)
  u8 count;                // 0xc4
  u8 bomb_count;           // 0xc5
  u8 padc6[2];
  i16 param_c8;                             // 0xc8
  i16 param_ca;                             // 0xca
  i16 param_cc;                             // 0xcc
  i16 param_ce;                             // 0xce
  void (*callback)(DETONATOR_s *, float &); // 0xd0
} DETONATORSYS_s;
extern nuvec_s v000;

// GLOBAL: LEGOBATMAN 0x00960c94
f32 g_unk00960c94 = 3.0f;
// GLOBAL: LEGOBATMAN 0x00960c98
ADDGAMEMSG AddGameMsg_Default = {NULL, &v000, &v000, 1.0f, 1.0f, 0xff, 0xff,
                                 0xff, 0x80,  0,     1.0f, 0.0f, 0,    -1,
                                 NULL, 0,     0.0f,  0.0f, NULL, NULL, NULL,
                                 NULL, NULL,  -1,    0,    0xff};
// GLOBAL: LEGOBATMAN 0x00960ce8
f32 g_unk00960ce8 = 4.0f;
// GLOBAL: LEGOBATMAN 0x00960f94
f32 g_unk00960f94 = 0.3f;
// GLOBAL: LEGOBATMAN 0x00abe2f8
GAMEMESSAGE_s GameMsgs[128] = {0};
// GLOBAL: LEGOBATMAN 0x00ac6ef8
i32 GameMessageIndex = 0;
// GLOBAL: LEGOBATMAN 0x00ac6efc
nuhspecial_s *(*g_unk00ac6efc)(void *message) = 0;
// from saga-pc legoapi/hint.cpp
// GLOBAL: LEGOBATMAN 0x00ac6f00
void *g_unk00ac6f00 = 0;
// GLOBAL: LEGOBATMAN 0x00ac6f04
HINT g_unk00ac6f04 = {0};
// GLOBAL: LEGOBATMAN 0x00ac6f20
HINTSYS hintsys = {0};
// GLOBAL: LEGOBATMAN 0x00ac6f3c
const u8 *g_unk00ac6f3c = 0;
// GLOBAL: LEGOBATMAN 0x00ac6f40
void (*g_unk00ac6f40)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00ac6f44
f32 (*g_unk00ac6f44)(void) = 0;

// GLOBAL: LEGOBATMAN 0x00960dbc
extern i32 g_unk00960dbc;
// GLOBAL: LEGOBATMAN 0x00960e2c
extern i32 g_unk00960e2c;
// GLOBAL: LEGOBATMAN 0x00960e30
extern i32 g_unk00960e30;
// GLOBAL: LEGOBATMAN 0x00960e68
extern i32 g_unk00960e68;
// GLOBAL: LEGOBATMAN 0x00960ecc
extern i32 g_unk00960ecc;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005d30c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005d30e0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005d3120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d31c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005d31d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

// FUNCTION: LEGOBATMAN 0x005d31f0
void ResetGameMessages(void) {
  u8 *p;
  for (p = &GameMsgs[0].active; (i32)p < (i32)&GameMsgs[128].active;
       p += sizeof(GAMEMESSAGE_s)) {
    *p = 0;
  }
}

struct AGMSpecial {
  void *scene;
  void *special;
  void *display_special;
};

typedef struct AGMSlot {
  char *text;
  char text_buffer[0x78];
  nuvec_s position_a;
  nuvec_s target_position;
  nuvec_s position;
  nuvec_s start_position;
  f32 scale_initial;
  f32 target_scale;
  f32 scale_start;
  f32 scale_current;
  f32 elapsed;
  f32 duration;
  f32 c4;
  f32 c8;
  f32 scale_multiplier;
  f32 f_d0;
  f32 parameter_d4;
  u32 flags;
  u32 score;
  u16 e0, e2, e4;
  u16 icon;
  AGMSpecial special;
  u8 red, green, blue, alpha, f8, pad_f9;
  u16 pfa;
  u8 active, has_start, expired, pff, b100, player_index, b102, b103;
  u32 w104, w108, w10c, w110;
  void (*end_fn)(void *);
} AGMSlot;

struct GAMEMESSAGE_s;
struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x005d3210
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message) {
  AGMSlot *slot;
  AGMSlot fallback;
  i32 temporary = 0;
  f32 best = 1000000.0f;
  f32 value;
  i32 index = GameMessageIndex;
  i32 slot_index = -1;
  i32 count;
  i32 text_index;
  i32 length;
  for (count = 0; count < 128; ++count) {
    slot = &((AGMSlot *)GameMsgs)[index];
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
    memset(slot, 0, sizeof(AGMSlot));
    temporary = 1;
  } else {
    if (slot_index != -1) {
      GameMessageIndex = slot_index;
    }
    slot = &((AGMSlot *)GameMsgs)[GameMessageIndex];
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
  slot->parameter_d4 = 0.0f;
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
  slot->alpha = slot->f8 = message->alpha;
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
    slot->pff = 0;
  }
  slot->expired = 0;
  slot->active = 1;
  slot->b100 = message->b4f;
  slot->icon = message->icon;
  if (message->special != NULL) {
    slot->special = *(AGMSpecial *)message->special;
  } else {
    memset(&slot->special, 0, sizeof(slot->special));
  }
  slot->player_index = message->player;
  slot->score = message->score;
  slot->c4 = message->c4;
  slot->c8 = message->c8;
  slot->e0 = 0;
  slot->e2 = 0;
  slot->e4 = 0;
  slot->pfa = 0;
  slot->w104 = (u32)message->delay_fn;
  slot->w108 = (u32)message->tick_fn;
  slot->w10c = (u32)message->update_fn;
  slot->end_fn = (void (*)(void *))message->end_fn;
  slot->w110 = (u32)message->draw_fn;
  slot->b103 = message->allow_temp;
  slot->b102 = message->b4e;
  slot->f_d0 = message->delay;
  slot->scale_multiplier = 1.0f;
  if (temporary) {
    if (slot->end_fn != NULL) {
      slot->end_fn(slot);
    }
    return NULL;
  }
  return (GAMEMESSAGE_s *)slot;
}

// FUNCTION: LEGOBATMAN 0x005d3640
void *AddGameMessage(char *text, nuvec_s *position, float scale,
                     nuvec_s *target_position, float target_scale,
                     unsigned char red, unsigned char green, unsigned char blue,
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

// FUNCTION: LEGOBATMAN 0x005d36c0
void UpdateGameMessages(void) {
  AGMSlot *message = (AGMSlot *)GameMsgs;
  void (*callback)(void *);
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
      if (callback != NULL && message->b103 == 0) {
        callback(message);
      }
      continue;
    }
    if ((message->flags & 0x80) != 0) {
      message->expired = 1;
      message->elapsed = message->duration = 1.0f;
    }
    if (message->f_d0 > 0.0f) {
      message->f_d0 -= FRAMETIME;
      if (message->f_d0 <= 0.0f) {
        callback = (void (*)(void *))message->w104;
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
      if (callback != NULL && message->b103 != 0) {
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
               message->f8);
    } else if ((flags & 0x4000) != 0) {
      message->alpha =
          (u8)((1.0f - message->elapsed / message->duration) * message->f8);
    }
    callback = (void (*)(void *))message->w108;
    if (callback != NULL) {
      callback(message);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095fd2c
extern nuvec_s v001;

void NuCameraTransformScreenClip(NUVEC *screen, NUVEC *world, i32 count,
                                 NUMTX *matrix);

static f32 GameMessagesFabs(f32 f) {
  f32 rv;

  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

// FUNCTION: LEGOBATMAN 0x005d39a0
void FUN_005d39a0(nuvec_s *camera_position, nuvec_s *camera_right,
                  nuvec_s *camera_direction) {
  AGMSlot *message = (AGMSlot *)GameMsgs;
  AGMSlot *end = message + 128;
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
      message->pff = 1;
    } else {
      message->pff = 0;
      if ((message->flags & 4) != 0) {
        f32 x;
        target.x = message->position.x + camera_right->x * message->scale_start;
        target.y = message->position.y + camera_right->y * message->scale_start;
        target.z = message->position.z + camera_right->z * message->scale_start;
        NuCameraTransformScreenClip((nuvec_s *)&transformed, (nuvec_s *)&target,
                                    1, NULL);
        x = transformed.x;
        width = GameMessagesFabs(message->start_position.x - x);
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

// FUNCTION: LEGOBATMAN 0x005d3ab0
void DrawGameMessages(void) {
  AGMSlot *message = (AGMSlot *)GameMsgs;
  i32 index;
  for (index = 0; index < 128; ++index, ++message) {
    u32 flags;
    f32 progress;
    f32 scale;
    nuvec_s position;
    if (message->active == 0) {
      continue;
    }
    if (message->pff != 0 && (message->flags & 0x40000) == 0) {
      continue;
    }
    if (message->f_d0 > 0.0f) {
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
    if (message->parameter_d4 != 0.0f && message->pff == 0) {
      if (position.x < -message->parameter_d4) {
        position.x = -message->parameter_d4;
      } else if (position.x > message->parameter_d4) {
        position.x = message->parameter_d4;
      }
      if (position.y < -message->parameter_d4) {
        position.y = -message->parameter_d4;
      } else if (position.y > message->parameter_d4) {
        position.y = message->parameter_d4;
      }
    }

    if ((flags & 8) != 0) {
      if (message->w10c != 0) {
        ((void (*)(void *))message->w10c)(message);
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

    if (message->w110 != 0) {
      ((void (*)(void *, nuvec_s *, f32))message->w110)(message, &position,
                                                        scale);
      continue;
    }

    if (NuSpecialExistsFn((nuhspecial_s *)&message->special) != 0) {
      u32 draw_flags = message->flags;
      if ((draw_flags & 0x20000) != 0) {
        DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale,
                                 scale, scale, message->e0, message->e2,
                                 message->e4, (nuhspecial_s *)&message->special,
                                 2);
      } else {
        f32 alpha =
            (draw_flags & 0x10000) != 0 ? message->alpha * 0.0078125 : 1.0f;
        DrawPanel3DObject(position.x, position.y, position.z, scale, scale,
                          scale, message->e0, message->e2, message->e4,
                          (nuhspecial_s *)&message->special, 2, alpha);
      }
      if (g_unk00ac6efc != NULL) {
        nuhspecial_s *extra = g_unk00ac6efc(message);
        if (extra != NULL && NuSpecialExistsFn(extra) != 0) {
          u32 extra_flags = message->flags;
          if ((extra_flags & 0x20000) != 0) {
            DrawPanel3DObjectNoAlpha(position.x, position.y, position.z, scale,
                                     scale, scale, message->e0, message->e2,
                                     message->e4, extra, 2);
          } else {
            f32 alpha = (extra_flags & 0x10000) != 0
                            ? message->alpha * 0.0078125
                            : 1.0f;
            DrawPanel3DObject(position.x, position.y, position.z, scale, scale,
                              scale, message->e0, message->e2, message->e4,
                              extra, 2, alpha);
          }
        }
      }
    } else {
      char *text = message->text != NULL ? message->text : message->text_buffer;
      if (text != NULL) {
        Text3DEx(text, position.x, position.y, position.z, scale, scale, scale,
                 message->b100, message->red, message->green, message->blue,
                 message->alpha);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005d3f60
int FindGameMsgs(int type, int unused, int clear, int player,
                 GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out) {
  i32 count = 0;
  i32 index;
  for (index = 0; index < 128; ++index) {
    GAMEMESSAGE_s *message = &GameMsgs[index];
    if (message->active != 0 && message->type == type &&
        &GameMsgs[index] != exclude &&
        (player == -1 || message->player == player)) {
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

// FUNCTION: LEGOBATMAN 0x005d3fd0
void AddGameMsgCount(nuvec_s *position, i32 count, i32 total, unsigned char red,
                     unsigned char green, unsigned char blue,
                     float field_0xd4) {
  char text[32];
  sprintf(text, "%i/%i", count, total);

  void *message = position != 0
                      ? AddGameMessage(text, position, 0.6f, 0, 0.8f, red,
                                       green, blue, 0x4023, 1.0f)
                      : AddGameMessage(text, &v001, 0.6f, 0, 0.8f, red, green,
                                       blue, 0x4020, 1.0f);
  if (message != 0) {
    *(float *)((char *)message + 0xd4) = field_0xd4;
    *(float *)((char *)message + 0xd0) = 0.1f;
  }
}

void AddFancyMessageRGB(char *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                        i32 arg5, u8 arg6, u8 arg7, u8 arg8);

struct GAMECAMERA_s;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void NewRumbleAllPlayers(f32 a, f32 b, i32 c, i32 d);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);

// FUNCTION: LEGOBATMAN 0x005d40a0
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
// FUNCTION: LEGOBATMAN 0x005d41c0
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

struct FancyView_005d4480 {
  char pad0[0xf4];
  u8 f4;
  u8 f5;
  u8 f6;
  u8 f7;
  char pad1[0x100 - 0xf8];
  u8 f100;
};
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
// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;
// GLOBAL: LEGOBATMAN 0x00a957fc
extern char *g_unk00a957fc;

// FUNCTION: LEGOBATMAN 0x005d4220
void FUN_005d4220(FancyView_005d4480 *v, nuvec_s *pos, f32 scale) {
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
            (i32)v->f7);
  f64 rise = scale * (f64)0.3f;
  Text3DEx(g_unk00a95800, pos->x, pos->y + rise, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
  Text3DEx(g_unk00a957fc, pos->x, pos->y - rise, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
  Text3DEx(">", pos->x - scale * width, pos->y, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
  Text3DEx("<", pos->x + scale * width, pos->y, pos->z, scale, scale, scale,
           v->f100, v->f4, v->f5, v->f6, alpha);
}

// FUNCTION: LEGOBATMAN 0x005d4480
void FUN_005d4480(FancyView_005d4480 *v, nuvec_s *pos, f32 scale) {
  i32 alpha =
      (i32)((NuSinApprox(
                 (i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed_mod_seconds,
                                        0.25f) *
                                 4.0 * 65536.0)) *
                 (f64)0.2f +
             (f64)0.8f) *
            (i32)v->f7);
  u8 g = v->f5;
  u8 r = v->f4;
  u8 b = v->f6;
  u8 al = v->f100;
  Text3DEx(g_unk00a95800, pos->x, pos->y + scale * g_unk00851460, pos->z, scale,
           scale, scale, al, r, g, b, alpha);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_gamemessages_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}
