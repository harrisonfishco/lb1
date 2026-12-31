// gameapi/specialmove_unk.cpp: SpecialMove_* (Mac); file name unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "contextopponent_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gameobject_unk.h"
#include "gcdata_unk.h"
#include <string.h>

// 0x9c bytes per special move (fields as SpecialMoves_Configure parses them).
struct SPECIALMOVE_s {
  i16 attacker_action;       // 0x00
  i16 victim_action;         // 0x02
  i16 attacker_move_action;  // 0x04
  i16 victim_move_action;    // 0x06
  u32 attacker_bits[11];     // 0x08
  u32 victim_bits[11];       // 0x34
  f32 attacker_speed_x;      // 0x60
  f32 attacker_speed_z;      // 0x64
  f32 victim_speed_x;        // 0x68
  f32 victim_speed_z;        // 0x6c
  f32 distance_apart;        // 0x70
  u16 flags;                 // 0x74
  u8 percent_chance;         // 0x76
  u8 layer_bits;             // 0x77
  u8 start_attacker_trans_x; // 0x78
  u8 end_attacker_trans_x;   // 0x79
  u8 start_attacker_trans_z; // 0x7a
  u8 end_attacker_trans_z;   // 0x7b
  u8 start_victim_trans_x;   // 0x7c
  u8 end_victim_trans_x;     // 0x7d
  u8 start_victim_trans_z;   // 0x7e
  u8 end_victim_trans_z;     // 0x7f
  u8 b80;
  u8 b81;
  u8 start_attacker_rot_y; // 0x82
  u8 end_attacker_rot_y;   // 0x83
  i32 d84;
  i32 attacker_rot_dist_y; // 0x88
  i16 sfx;                 // 0x8c
  i16 sfx_delay;           // 0x8e
  f32 min_duration;        // 0x90
  f32 max_duration;        // 0x94
  i8 next_phase;           // 0x98, -1 = single phase
  u8 fps;                  // 0x99
  u8 kill_victim_frame;    // 0x9a
  u8 doomed_sfx;           // 0x9b
};
struct SPECIALMOVEFIXUP_s {
  char *name; // 0x00
  u16 *id;    // 0x04
};

f32 g_unk00964fb4 = 8.0f;
static SPECIALMOVE_s *SpecialMoves = 0;
i32 SpecialMoveCount = 0;
SPECIALMOVEFIXUP_s *g_unk00acd808 = 0;
i32 g_unk00acd80c = 0;
i32 g_unk00acd810 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern i32 LEGOCONTEXT_SPECIALMOVE;

extern i32 g_unk0096052c;

i32 SpecialMove_HasNextPhase(GameObject_s *object) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      object->character_context == LEGOCONTEXT_SPECIALMOVE &&
      SpecialMoves[object->special_move].next_phase > 0)
    return 1;
  return 0;
}

i32 SpecialMove_IsInMultiPhase(GameObject_s *object) {
  if (object != 0 &&
      (object->character_context == LEGOCONTEXT_SPECIALMOVE ||
       object->character_context == g_unk0096052c) &&
      object->special_move != -1 &&
      SpecialMoves[object->special_move].next_phase != -1)
    return 1;
  return 0;
}

void SpecialMove_AdjustLayerBits(GameObject_s *object, u32 &bits) {
  if (object == 0)
    return;
  if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
       object->character_context == LEGOCONTEXT_SPECIALMOVE) ||
      (g_unk0096052c != -1 && object->character_context == g_unk0096052c))
    bits |= SpecialMoves[object->special_move].layer_bits;
}

i32 NuFParGetWord(NUFPAR *parser);
i32 CharIDFromName(char *name);
i32 CharVariant_Find(char *name);
i32 ActionFromName(const char *name);

static void SpecialMove_ConfigParticipant(NUFPAR *parser, u32 *bits,
                                          i16 *action, i16 *move_action) {
  i32 character = -1;
  i32 variant = -1;
  u8 except = 0;
  u8 all = 0;
  u8 girls = 0;
  u8 boys = girls;
  i32 i;
  while (NuFParGetWord(parser)) {
    if (NuStrICmp(parser->word_buf, "except") == 0) {
      except = 1;
    } else if (NuStrICmp(parser->word_buf, "character") == 0) {
      if (NuFParGetWord(parser))
        character = CharIDFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "variant") == 0) {
      if (NuFParGetWord(parser))
        variant = CharVariant_Find(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "moveaction") == 0) {
      if (NuFParGetWord(parser))
        *move_action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "action") == 0) {
      if (NuFParGetWord(parser))
        *action = ActionFromName(parser->word_buf);
    } else if (NuStrICmp(parser->word_buf, "all") == 0) {
      all = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Girls") == 0) {
      girls = 1;
    } else if (NuStrICmp(parser->word_buf, "All_Boys") == 0) {
      boys = 1;
    }
  }
  if (all) {
    for (i = 0; i < 10; i++)
      bits[i] = (u32)-1;
  }
  if (girls) {
    GCDATA *g = GCDataList;
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (g->flags13c & 0x20000) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (boys) {
    GCDATA *g = GCDataList;
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (!(g->flags13c & 0x20000)) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
  if (character != -1) {
    if (except)
      bits[character / 32] &= ~(1 << (character % 32));
    else
      bits[character / 32] |= (1 << (character % 32));
  }
  if (variant != -1) {
    GCDATA *g = GCDataList;
    for (i = 0; i < CHARCOUNT; i++, g++) {
      if (g->movement_type == variant) {
        if (except)
          bits[i / 32] &= ~(1 << (i % 32));
        else
          bits[i / 32] |= (1 << (i % 32));
      }
    }
  }
}

NUFPAR *NuFParCreate(char *filename);
void NuFParDestroy(NUFPAR *parser);
i32 NuFParGetLine(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void Unk_0062ddc0(void);

void SpecialMoves_Configure(char *filename, variptr_u *buffer,
                            variptr_u *buffer_end, SPECIALMOVEFIXUP_s *fixup) {
  SPECIALMOVE_s *move;
  u16 *id;
  NUFPAR *parser;
  i32 i;
  i32 done;
  SpecialMoves = 0;
  SpecialMoveCount = 0;
  parser = NuFParCreate(filename);
  if (parser == 0) {
    ((void (*)(char *))Unk_0062ddc0)(filename);
    return;
  }
  buffer->addr = (buffer->addr + 3) & ~3;
  SpecialMoves = (SPECIALMOVE_s *)buffer->void_ptr;
  while (NuFParGetLine(parser)) {
    if (!NuFParGetWord(parser) ||
        NuStrICmp(parser->word_buf, "specialmove_start") != 0)
      continue;
    move = &SpecialMoves[SpecialMoveCount];
    memset(move->attacker_bits, 0, 7 * sizeof(u32));
    move->attacker_action = -1;
    move->victim_action = -1;
    move->attacker_move_action = -1;
    move->victim_move_action = -1;
    memset(move->victim_bits, 0, 7 * sizeof(u32));
    move->flags = 0;
    move->distance_apart = 0.0f;
    move->end_attacker_trans_x = 0xff;
    move->attacker_speed_x = 0.0f;
    move->end_attacker_trans_z = 0xff;
    move->attacker_speed_z = 0.0f;
    move->start_attacker_trans_x = 0;
    move->victim_speed_x = 0.0f;
    move->start_attacker_trans_z = 0;
    move->victim_speed_z = 0.0f;
    move->end_victim_trans_x = 0xff;
    move->min_duration = 0.0f;
    move->end_victim_trans_z = 0xff;
    move->max_duration = 8.0f;
    move->sfx_delay = 0;
    move->sfx = -1;
    move->next_phase = -1;
    move->fps = 0;
    move->kill_victim_frame = 0xff;
    move->doomed_sfx = 0xff;
    move->layer_bits = 0;
    move->b80 = 0;
    move->b81 = 0xff;
    move->start_attacker_rot_y = 0;
    move->end_attacker_rot_y = 0xff;
    move->d84 = 0;
    move->attacker_rot_dist_y = 0;
    id = 0;
    done = 0;
    move->percent_chance = 100;
    while (!done && NuFParGetLine(parser) && NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "specialmove_end") == 0) {
        u8 attacker = 0;
        u8 victim = 0;
        for (i = 0; i < 7; i++) {
          if (move->attacker_bits[i])
            attacker = 1;
          if (move->victim_bits[i])
            victim = 1;
          if (attacker && victim)
            break;
        }
        if (attacker && move->attacker_action != -1 && victim &&
            move->victim_action != -1) {
          if (id)
            *id = SpecialMoveCount;
          SpecialMoveCount++;
        }
        done = 1;
      } else if (NuStrICmp(parser->word_buf, "attacker") == 0) {
        SpecialMove_ConfigParticipant(parser, move->attacker_bits,
                                      &move->attacker_action,
                                      &move->attacker_move_action);
      } else if (NuStrICmp(parser->word_buf, "victim") == 0) {
        SpecialMove_ConfigParticipant(parser, move->victim_bits,
                                      &move->victim_action,
                                      &move->victim_move_action);
      } else if (NuStrICmp(parser->word_buf, "distance_apart") == 0) {
        move->distance_apart = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "kill_victim_at_end") == 0) {
        move->flags |= 2;
      } else if (NuStrICmp(parser->word_buf, "kill_victim_at_release") == 0) {
        move->flags |= 4;
      } else if (NuStrICmp(parser->word_buf, "flash_victim_at_attack_end") ==
                 0) {
        move->flags |= 8;
      } else if (NuStrICmp(parser->word_buf, "throw_kill_parts_up") == 0) {
        move->flags |= 0x10;
      } else if (NuStrICmp(parser->word_buf, "can_always_do") == 0) {
        move->flags |= 1;
      } else if (NuStrICmp(parser->word_buf, "can_use_on_boss") == 0) {
        move->flags |= 0x1000;
      } else if (NuStrICmp(parser->word_buf, "victim_ignores_attacks") == 0) {
        move->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "last_opponent_only") == 0) {
        move->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "stun_victim_at_end") == 0) {
        move->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "ai_only") == 0) {
        move->flags |= 0x800;
      } else if (NuStrICmp(parser->word_buf, "attacker_speed_x") == 0) {
        move->attacker_speed_x = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "attacker_speed_z") == 0) {
        move->attacker_speed_z = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "victim_speed_x") == 0) {
        move->victim_speed_x = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "victim_speed_z") == 0) {
        move->victim_speed_z = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans_x") == 0) {
        move->start_victim_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans_x") == 0) {
        move->end_victim_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans_z") == 0) {
        move->start_victim_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans_z") == 0) {
        move->end_victim_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_victim_trans") == 0) {
        move->start_victim_trans_z = move->start_victim_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_victim_trans") == 0) {
        move->end_victim_trans_z = move->end_victim_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans_x") == 0) {
        move->start_attacker_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans_x") == 0) {
        move->end_attacker_trans_x = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans_z") == 0) {
        move->start_attacker_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans_z") == 0) {
        move->end_attacker_trans_z = NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_trans") == 0) {
        move->start_attacker_trans_z = move->start_attacker_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_trans") == 0) {
        move->end_attacker_trans_z = move->end_attacker_trans_x =
            NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "percent_chance") == 0) {
        move->percent_chance = NuFParGetInt(parser);
        if (move->percent_chance > 100)
          move->percent_chance = 100;
      } else if (NuStrICmp(parser->word_buf, "sfx") == 0) {
        if (NuFParGetWord(parser))
          move->sfx = GetSfxId(parser->word_buf);
        else
          move->sfx = 1;
      } else if (NuStrICmp(parser->word_buf, "sfx_delay") == 0 &&
                 NuFParGetWord(parser)) {
        move->sfx_delay = (i32)(NuAToF(parser->word_buf) * 100.0);
      } else if (NuStrICmp(parser->word_buf, "doomed_sfx") == 0 &&
                 NuFParGetWord(parser)) {
        move->doomed_sfx = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "name") == 0 &&
                 NuFParGetWord(parser)) {
        for (i = 0; fixup && fixup[i].name; i++) {
          if (NuStrICmp(fixup[i].name, parser->word_buf) == 0) {
            id = fixup[i].id;
            break;
          }
        }
      } else if (NuStrICmp(parser->word_buf, "button") == 0) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "special") == 0)
            move->flags |= 0x200;
          else if (NuStrICmp(parser->word_buf, "auto") == 0)
            move->flags |= 0x400;
        }
      } else if (NuStrICmp(parser->word_buf, "phase") == 0 &&
                 NuFParGetWord(parser)) {
        move->next_phase = NuAToI(parser->word_buf) - 1;
      } else if (NuStrICmp(parser->word_buf, "min_duration") == 0 &&
                 NuFParGetWord(parser)) {
        move->min_duration = NuAToF(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "max_duration") == 0 &&
                 NuFParGetWord(parser)) {
        move->max_duration = NuAToF(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "fps") == 0 &&
                 NuFParGetWord(parser)) {
        move->fps = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "kill_victim_frame") == 0 &&
                 NuFParGetWord(parser)) {
        move->kill_victim_frame = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "extra_layer") == 0 &&
                 NuFParGetWord(parser)) {
        move->layer_bits |= 1 << NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "start_attacker_rot_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->start_attacker_rot_y = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "end_attacker_rot_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->end_attacker_rot_y = NuAToI(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "attacker_rot_dist_y") == 0 &&
                 NuFParGetWord(parser)) {
        move->attacker_rot_dist_y = (NuAToI(parser->word_buf) << 16) / 360;
      }
    }
    if (move->end_attacker_trans_x != -1 &&
        move->end_attacker_trans_x < move->start_attacker_trans_x) {
      u8 t = move->end_attacker_trans_x;
      move->end_attacker_trans_x = move->start_attacker_trans_x;
      move->start_attacker_trans_x = t;
    }
    if (move->end_attacker_trans_z != -1 &&
        move->end_attacker_trans_z < move->start_attacker_trans_z) {
      u8 t = move->end_attacker_trans_z;
      move->end_attacker_trans_z = move->start_attacker_trans_z;
      move->start_attacker_trans_z = t;
    }
    if (move->end_victim_trans_x != -1 &&
        move->end_victim_trans_x < move->start_victim_trans_x) {
      u8 t = move->end_victim_trans_x;
      move->end_victim_trans_x = move->start_victim_trans_x;
      move->start_victim_trans_x = t;
    }
    if (move->end_victim_trans_z != -1 &&
        move->end_victim_trans_z < move->start_victim_trans_z) {
      u8 t = move->end_victim_trans_z;
      move->end_victim_trans_z = move->start_victim_trans_z;
      move->start_victim_trans_z = t;
    }
  }
  NuFParDestroy(parser);
  if (SpecialMoveCount > 0)
    buffer->void_ptr = SpecialMoves + SpecialMoveCount;
  else
    SpecialMoves = 0;
}

struct SMAnimView_s {
  u8 pad0[4];
  u32 flags4; // 0x04
};

struct SMMove2_s {
  u16 w0;
  u8 pad2[2];
  i16 anim;
  u8 pad6[0x9c - 6];
};

u32 FUN_0062eed0(GameObject_s *obj) {
  if (obj != 0 && obj->character_context == LEGOCONTEXT_SPECIALMOVE) {
    i32 a = SpecialMoves[obj->special_move].attacker_move_action;
    SMMove2_s *m = (SMMove2_s *)SpecialMoves + obj->special_move;
    if (a != -1 && ((i32 *)obj->p50->animations)[a] != 0 &&
        (obj->anim_blending == 0 || (i16)(u16)obj->previous_animation == a ||
         (u16)obj->previous_animation == m->w0)) {
      return ((SMAnimView_s **)obj->p50->animation_configs)[a]->flags4 & 2;
    }
  }
  return 0;
}

static i32 SpecialMove_AnimFlag2(GameObject_s *obj) {
  if (LEGOCONTEXT_SPECIALMOVE != -1 && obj != 0 &&
      obj->character_context == LEGOCONTEXT_SPECIALMOVE) {
    i32 a = SpecialMoves[obj->special_move].attacker_action;
    return ((SMAnimView_s **)obj->p50->animation_configs)[a]->flags4 & 2;
  }
  return 0;
}

struct SMMove0062f070 {
  u16 w0;
  u16 w2;
  u16 w4;
  u16 w6;
  char pad8[0x9c - 8];
};

struct SMObj0062ef90 {
  char pad0[8];
  char packet[0x9a8 - 8];
  GameObject_s *p9a8;
  char pad9ac[0x9db - 0x9ac];
  i8 b9db;
  char pad9dc[2];
  i8 b9de;
  char pad9df[0x9e4 - 0x9df];
  u32 f9e4;
};

f32 *__fastcall FUN_0062ef90(SMObj0062ef90 *obj) {
  if (obj != 0 && LEGOCONTEXT_SPECIALMOVE != -1) {
    if (g_unk0096052c != -1) {
      if (obj->b9db == LEGOCONTEXT_SPECIALMOVE) {
        SMMove0062f070 *m = (SMMove0062f070 *)&SpecialMoves[obj->b9de];
        if (obj->f9e4 & 0x400) {
          return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w4, 1, 1);
        }
        return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w0, 1, 1);
      } else if (obj->b9db == g_unk0096052c) {
        SMMove0062f070 *m = (SMMove0062f070 *)&SpecialMoves[obj->b9de];
        u16 v = m->w6;
        if ((i16)v != -1 && (obj->p9a8->context_variant_flags & 0x400)) {
          return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)v, 1, 1);
        }
        return AnimPlaying((ANIMPACKET_s *)obj->packet, (i16)m->w2, 1, 1);
      }
    }
  }
  return 0;
}

void SpecialMove_PickAnim_0062f070(GameObject_s *obj) {
  if (obj != 0 && LEGOCONTEXT_SPECIALMOVE != -1) {
    if (g_unk0096052c != -1) {
      if (obj->character_context == LEGOCONTEXT_SPECIALMOVE) {
        SMMove0062f070 *m = (SMMove0062f070 *)&SpecialMoves[obj->special_move];
        if (obj->context_variant_flags & 0x400) {
          obj->requested_anim = m->w4;
        } else {
          obj->requested_anim = m->w0;
        }
      } else if (obj->character_context == g_unk0096052c) {
        SMMove0062f070 *m = (SMMove0062f070 *)&SpecialMoves[obj->special_move];
        if ((obj->force_target->context_variant_flags & 0x400) &&
            (i16)m->w6 != -1) {
          obj->requested_anim = m->w6;
        } else {
          obj->requested_anim = m->w2;
        }
        obj->context_animation = (u16)obj->requested_anim;
      }
    }
  }
}

i32 FUN_0062f130(i32 idx) {
  if (idx != -1) {
    return SpecialMoves[idx].attacker_action;
  }
  return -1;
}

i32 FUN_0062f150(i32 idx) {
  if (idx != -1) {
    return SpecialMoves[idx].victim_action;
  }
  return -1;
}

f32 FUN_0062f170(i32 idx) {
  if (idx != -1) {
    return SpecialMoves[idx].distance_apart;
  }
  return 0.0f;
}

void FUN_0062f190(i32 idx, f32 *x, f32 *z) {
  if (idx >= 0 && idx < SpecialMoveCount) {
    if (x != 0) {
      *x = SpecialMoves[idx].attacker_speed_x;
    }
    if (z != 0) {
      *z = SpecialMoves[idx].attacker_speed_z;
    }
  }
}

void FUN_0062f1e0(i32 idx, f32 *x, f32 *z) {
  if (idx >= 0 && idx < SpecialMoveCount) {
    if (x != 0) {
      *x = SpecialMoves[idx].victim_speed_x;
    }
    if (z != 0) {
      *z = SpecialMoves[idx].victim_speed_z;
    }
  }
}

f32 FUN_0062f230(GameObject_s *obj) {
  if (obj != 0 && (u8)obj->special_move != 0xff) {
    SPECIALMOVE_s *move = &SpecialMoves[(i8)obj->special_move];
    i32 type = (i8)obj->character_context;
    i32 idx;
    if (type == LEGOCONTEXT_SPECIALMOVE) {
      idx = move->attacker_action;
    } else if (type == g_unk0096052c) {
      idx = move->victim_action;
    } else {
      return 1.0f;
    }
    u8 d = (u8)(char)move->fps;
    if (d != 0) {
      char *anim = ((char **)obj->p50->animation_configs)[idx];
      return (f32)d / (f32)(i8)anim[0xe];
    }
  }
  return 1.0f;
}

u32 FUN_0062f2b0(GameObject_s *obj) {
  if (obj != 0 && obj->character_context == LEGOCONTEXT_SPECIALMOVE &&
      (u8)obj->special_move != 0xff) {
    return (obj->context_variant_flags >> 10) & 1;
  }
  return 0;
}

u32 FUN_0062f2e0(i32 idx, u32 mask) {
  if (idx != -1) {
    if (mask != 0) {
      return SpecialMoves[idx].flags & mask;
    }
    return SpecialMoves[idx].flags;
  }
  return 0;
}

extern i32 nbaddies_can_see_players;
extern u16 id_COMMIGORDON;
extern i32 g_unk009ca8a8;
struct WorldInfo0062f320 {
  char pad0[0x12c];
  i32 f12c;
};

i32 SpecialMove_CanUse_0062f320(i32 idx, GameObject_s *obj,
                                GameObject_s *player, u32 flags) {
  if (idx != -1) {
    u32 mf = SpecialMoves[idx].flags;
    if ((mf & 0x40) && nbaddies_can_see_players > 1) {
      return 0;
    }
    if ((mf ^ flags) & 0x600) {
      return 0;
    }
    WorldInfo0062f320 *w = (WorldInfo0062f320 *)WorldInfo_CurrentlyActive();
    if (!((u16)player->character_id == id_COMMIGORDON && w != 0 &&
          w->f12c == g_unk009ca8a8 && !(player->f1534 > 0.0f) &&
          !(player->flags1410 & 0x4000000))) {
      if (player->flags140c & 0x80000000) {
        if (!(SpecialMoves[idx].flags & 0x1000)) {
          return 0;
        }
      }
    }
    if (SpecialMoves[idx].flags & 0x800) {
      if (obj->b1fc & 0x80) {
        return 0;
      }
    }
    return 1;
  }
  return 0;
}

i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj_) {
  GameObject_s *obj = obj_;
  if (obj != 0 && obj->character_context == g_unk0096052c &&
      (u8)obj->special_move != 0xff) {
    if (SpecialMoves[obj->special_move].flags & 0x20)
      return 1;
  }
  return 0;
}

void FUN_0062f420(i32 idx, GameObject_s *obj, f32 *out) {
  if (obj != 0 && out != 0 && idx >= 0 && idx < SpecialMoveCount) {
    f32 s = FUN_0062f170(idx);
    u16 a = obj->movement_facing_angle;
    out[0] = NuSinApprox(a) * s;
    out[1] = 0.0f;
    out[2] = NuCosApprox(obj->movement_facing_angle) * s;
  }
}

extern u32 g_unk009623b4;
extern "C" i32 NewRayCastScaleYMask(nuvec_s *, nuvec_s *, f32, f32, i32, u32);

static i32 FUN_0062f480(GameObject_s *obj, GameObject_s *other) {
  f32 a[3];
  f32 d[3];
  a[0] = obj->position.x;
  a[1] = obj->top1528 * obj->scale + obj->position.y;
  a[2] = obj->position.z;
  if (NuVecDist(&other->position, &obj->position, (nuvec_s *)d) != 0.0f) {
    if (NewRayCastScaleYMask((nuvec_s *)a, (nuvec_s *)d, 0.0f, 1.0f, 0,
                             g_unk009623b4 | g_unk00aca1f0 | 0x5f)) {
      return 1;
    }
  }
  return 0;
}

extern i32 g_unk00960594;
int qrand(void);

i32 SpecialMove_Check(GameObject_s *player, GameObject_s *target, u32 flags,
                      i32 type) {
  i32 i = 0;
  u64 mask = 0;
  i32 count = 0;
  if (SpecialMoves == 0)
    return -1;
  if ((player->b1fc & 0x80) && player->f1238 > 0.0f)
    return -1;
  if (LEGOCONTEXT_SPECIALMOVE == -1 || g_unk0096052c == -1)
    return -1;
  if (g_unk00960594 != -1 && target->character_context == g_unk00960594)
    return -1;
  if (target->f1534 > 0.0f || (target->flags1410 & 0x4000000) ||
      target->character_context == LEGOCONTEXT_SPECIALMOVE ||
      FUN_0062f480(player, target) != 0)
    return -1;
  {
    {
      i32 r = qrand() % 100;
      if (SpecialMoveCount > 0) {
        char *p = (char *)SpecialMoves + 0x98;
        do {
          if ((((i8)*p == -1 && type == 0) || (i8)*p == type) &&
              SpecialMove_CanUse_0062f320(i, player, target, flags)) {
            i32 b = player->character_id;
            if ((*(u32 *)(p + (b / 32) * 4 - 0x90) & (1 << (b % 32))) &&
                *(i32 *)((char *)player->p50->animations +
                         *(i16 *)(p - 0x98) * 4) != 0) {
              b = target->character_id;
              if ((*(u32 *)(p + (b / 32) * 4 - 0x64) & (1 << (b % 32))) &&
                  *(i32 *)((char *)target->p50->animations +
                           *(i16 *)(p - 0x96) * 4) != 0 &&
                  (r < *(u8 *)(p - 0x22) || (flags & 0x100))) {
                mask |= (u64)1 << i;
                count++;
              }
            }
          }
          i++;
          p += 0x9c;
        } while (i < SpecialMoveCount);
        if (count > 0) {
          i = qrand() % count;
          r = 0;
          do {
            if (mask & ((u64)1 << r)) {
              if (i == 0)
                return r;
              i--;
            }
            r++;
          } while (r < 0x40);
        }
      }
    }
  }
  return -1;
}

extern i32 g_unk0096561c;
extern f32 g_unk00965620;
extern i32 g_unk00ac745c;
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time);
void ScoreMultiplier_DrawGameMessage(GameObject_s *a, GameObject_s *b);
extern "C" i32 Player_HasInvincibility(void *object);
i32 ObjHitObj(GameObject_s *a, GameObject_s *target, i32 damage, i32 b, i32 c,
              i32 context);
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern i16 id_BATMAN;
extern i16 id_ROBIN;
extern i32 g_unk00960ea4;
extern i32 g_unk00960ea8;
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                        f32 end_frame, i32 subtract_blend_out);
void Player_ClearContext(GameObject_s *object, i32 mode);
void SetWeaponIn(GameObject_s *object);
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void Hint_SetComplete(i32 id);

struct SMBit0View {
  u32 bit0 : 1;
};

void SpecialMove_Start(GameObject_s *a, GameObject_s *b, i32 idx, i32 flag) {
  i32 i;
  GameObject_s *o;
  SPECIALMOVE_s *move;
  i32 phase;
  i32 has2;
  f32 dur;
  i32 ph;

  if (a == 0 || b == 0 || idx < 0 || idx >= SpecialMoveCount)
    return;
  for (i = 0; i < HIGHGAMEOBJECT; i++) {
    o = &Obj[i];
    if ((o->flags1fc & 0x1000) && o->b257 == 0 &&
        o->character_context == g_unk0096052c && o != b && o->force_target == a)
      return;
  }
  move = &SpecialMoves[idx];
  phase = idx != -1 ? move->attacker_action : -1;
  has2 = *(u32 *)(((char **)a->p50->animation_configs)[phase] + 4) & 2;
  if (has2) {
    if (a->b1fc & 0x80)
      dur = g_unk00964fb4;
    else
      dur = move->max_duration;
  } else {
    if (flag)
      dur = AnimDuration(a->character_id, phase, 0.0f, 0.0f, 0);
    else
      dur = AnimDuration(a->character_id, phase, 0.0f, 0.0f, 1);
  }
  if (dur == 0.0f)
    return;
  {
    u8 c = a->big_jump_animation;
    if (c < 0xff && a->action_movement_state == 1 && (a->b1fc & 0x80))
      ph = c + 1;
    else
      ph = 1;
  }
  a->character_context = (u8)LEGOCONTEXT_SPECIALMOVE;
  a->special_move = (u8)idx;
  a->force_target = b;
  a->context_animation = phase;
  (*(nuvec_s *)((char *)a + 0x97c)) = a->collision_position;
  a->b9d8 = (u8)move->next_phase;
  a->input_latched = 0;
  a->big_jump_animation = (u8)ph;
  a->f994 = 0.0f;
  a->context_variant_flags &= 0xbfbff93f;
  a->context_duration = 0.0f;
  a->context_timer = (f64)dur / FUN_0062f230(a);
  ((SMBit0View *)&a->b1310)->bit0 =
      (a->flags130c & 0x80000) || a->weapon_scale_state == 1 ? 1 : 0;
  SetWeaponIn(a);
  if (flag)
    ResetAnimPacket((ANIMPACKET_s *)&a->anim_time, -1);
  if (a->p54->game_character->flags13c & 0x800000) {
    Hint_SetComplete(g_unk00960ea4);
  } else {
    i16 id = a->character_id;
    if (id == id_BATMAN || id == id_ROBIN)
      Hint_SetComplete(g_unk00960ea8);
  }
  phase = -1;
  if (idx != -1)
    phase = SpecialMoves[idx].victim_action;
  if (has2) {
    if (a->b1fc & 0x80)
      dur = g_unk00964fb4;
    else
      dur = move->max_duration;
  } else {
    u8 c = move->kill_victim_frame;
    if (c != 0xff)
      dur = AnimDuration(b->character_id, phase, 0.0f, (f32)c, 0);
    else if (flag)
      dur = AnimDuration(b->character_id, phase, 0.0f, 0.0f, 0);
    else
      dur = AnimDuration(b->character_id, phase, 0.0f, 0.0f, 1);
  }
  Player_ClearContext(b, 0);
  b->character_context = (u8)g_unk0096052c;
  b->special_move = (u8)idx;
  b->force_target = a;
  b->context_animation = phase;
  b->big_jump_animation = (u8)ph;
  b->context_variant_flags &= 0xffbffdff;
  b->context_timer = (f64)dur / FUN_0062f230(b);
  if (flag) {
    i32 ang;
    ResetAnimPacket((ANIMPACKET_s *)&b->anim_time, -1);
    ang =
        NuAtan2D(b->position.x - a->position.x, b->position.z - a->position.z);
    a->movement_facing_angle = ang;
    b->movement_facing_angle = (u16)ang + 0x8000;
  }
  FUN_0062f420(b->special_move, a, (f32 *)((char *)b + 0x97c));
}

// Sets r to the flag bit of the move obj is doing, or 0.

static void FUN_0062fb60(GameObject_s *obj) {
  u32 flag;
  {
    i32 m = obj->special_move;
    if (m != -1)
      flag = SpecialMoves[m].flags & (0x10);
    else
      flag = 0;
  };
  if (flag) {
    g_unk00ac745c = 1;
  }
  GameObject_s *p = obj->force_target;
  u8 t = (u8)SpecialMoves[obj->special_move].next_phase;
  i32 score = (t != 0xff ? 0x5a : 0) + 10;
  if (p != 0 && p->coin_packet->active > 1) {
    ScoreMultiplier_IncrementMultiplier(p, 1, g_unk0096561c, g_unk00965620);
    ScoreMultiplier_DrawGameMessage(p, obj);
  }
  i32 dmg;
  if ((obj->force_target->b1fc & 0x80) &&
      Player_HasInvincibility((char *)obj->force_target)) {
    dmg = 1;
  } else {
    dmg = -1;
  }
  ObjHitObj(obj->force_target, obj, dmg, 0x1000, 0, 1);
  if (score > 0) {
    AddMiscPickups(&obj->collision_position, -1, score, 0, 1);
  }
}

i32 FUN_0062fc50(GameObject_s *object) {
  GameObject_s *obj = object;
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      obj->character_context == LEGOCONTEXT_SPECIALMOVE &&
      obj->special_move != -1 && obj->force_target != 0 &&
      g_unk0096052c != -1 &&
      obj->force_target->character_context == g_unk0096052c) {
    u32 flag;
    {
      i32 m = obj->special_move;
      if (m != -1)
        flag = SpecialMoves[m].flags & (4);
      else
        flag = 0;
    };
    if (flag) {
      FUN_0062fb60(obj->force_target);
    }
    GameObject_s *other = obj->force_target;
    if (other != 0) {
      other->character_context = -1;
    }
    return 1;
  }
  return 0;
}

void FUN_0062fce0(GameObject_s *obj) {
  GameObject_s *other;
  if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
       obj->character_context == LEGOCONTEXT_SPECIALMOVE &&
       obj->special_move != -1) ||
      (g_unk0096052c != -1 && obj->character_context == g_unk0096052c)) {
    obj->character_context = -1;
    other = obj->force_target;
    if (other != 0) {
      if ((LEGOCONTEXT_SPECIALMOVE != -1 &&
           other->character_context == LEGOCONTEXT_SPECIALMOVE &&
           other->special_move != -1) ||
          (g_unk0096052c != -1 && other->character_context == g_unk0096052c)) {
        other->character_context = -1;
      }
    }
  }
}

extern f32 FRAMETIME;
i32 PlayDoomedSfx(GameObject_s *object);
void FUN_005a0200(GameObject_s *obj);
i32 FUN_005f4550(struct Unk5f4550Obj *a, u8 *b, i32 c);
i32 GizmoBlowUp_Hit(GameObject_s *obj, nuvec_s *points, i32 count, f32 radius,
                    nuvec_s *minimum, nuvec_s *maximum, struct bolt_s *bolt_ptr,
                    i32 as_bolt, u8 *hit_flags);
i32 StunGameObject(GameObject_s *target, GameObject_s *by, f32 time, i32 flags);

void FUN_0062fd70(GameObject_s *obj) {
  if (g_unk0096052c != -1 && obj->character_context == g_unk0096052c) {
    if (obj->force_target == 0) {
      obj->character_context = -1;
      return;
    }
    GameObject_s *other = obj->force_target;
    SPECIALMOVE_s *move = &SpecialMoves[obj->special_move];
    f32 *anim = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (anim != 0) {
      obj->context_timer = obj->context_timer - FRAMETIME;
      i32 t = move->doomed_sfx;
      if (t != -1 && !(obj->context_variant_flags & 0x400000) &&
          *anim > (f32)t) {
        if (PlayDoomedSfx(obj) == 0)
          FUN_005a0200(obj);
        obj->context_variant_flags |= 0x400000;
      }
      AnimListFrame(obj->p50, obj->context_animation, 0);
      if (obj->context_timer <= 0.0f) {
        if (obj->b9e1 == 0) {
          FUN_005f4550((struct Unk5f4550Obj *)obj->force_target,
                       (u8 *)(char *)obj, -1);
          obj->b9e1 = 1;
        }
        if (obj->context_timer <= 0.0f) {
          if ((char)move->kill_victim_frame != -1)
            obj->force_target->context_variant_flags |= 0x200;
          u32 flag;
          {
            i32 m = obj->special_move;
            if (m != -1)
              flag = SpecialMoves[m].flags & (2);
            else
              flag = 0;
          };
          if (flag) {
            if (other != 0) {
              f32 *pos = &obj->collision_position.x;
              f32 s = obj->radius * 1.5;
              f32 mn[3];
              f32 mx[3];
              mn[0] = obj->collision_position.x - s;
              mn[2] = obj->collision_position.z - s;
              mx[0] = obj->collision_position.x + s;
              mx[2] = obj->collision_position.z + s;
              mn[1] = obj->collision_position.y - s;
              mx[1] = obj->collision_position.y + s;
              GizmoBlowUp_Hit(other, (nuvec_s *)pos, 1, s, (nuvec_s *)mn,
                              (nuvec_s *)mx, 0, 6, 0);
            }
            FUN_0062fb60(obj);
          } else {
            {
              i32 m = obj->special_move;
              if (m != -1)
                flag = SpecialMoves[m].flags & (0x80);
              else
                flag = 0;
            };
            if (flag) {
              obj->character_context = -1;
              StunGameObject(obj, obj->force_target, 3.0f, 0x80200);
              return;
            }
          }
          obj->character_context = -1;
        }
      }
    }
  }
}

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

void FUN_0062ffc0(GameObject_s *obj) {
  nuvec_s v = obj->collision_position;
  SPECIALMOVE_s *move = &SpecialMoves[obj->special_move];
  f32 *anim = FUN_0062ef90((SMObj0062ef90 *)obj);
  f32 a;
  f32 b;
  i32 c1 = 0;
  i32 c2 = 0;
  if (anim != 0) {
    f32 t = *anim;
    if ((i16)move->sfx != -1) {
      if ((i16)move->sfx_delay < FRAMETIME + t && (i16)move->sfx_delay > t &&
          move->next_phase == -1)
        FUN_005a0200(obj);
    }
    i32 m = obj->special_move;
    if (m >= 0 && m < SpecialMoveCount) {
      a = SpecialMoves[m].attacker_speed_x;
      b = SpecialMoves[m].attacker_speed_z;
    }
    c1 = a != 0.0f && t > (f32)move->start_attacker_trans_x &&
         t < (f32)move->end_attacker_trans_x;
    c2 = b != 0.0f && t > (f32)move->start_attacker_trans_z &&
         t < (f32)move->end_attacker_trans_z;
  }
  if (c1 || c2) {
    if (c1)
      v.x = a * obj->anim_speed_mul;
    else
      v.x = 0.0f;
    v.y = obj->target_velocity.y;
    if (c2)
      v.z = b * obj->anim_speed_mul;
    else
      v.z = 0.0f;
    NuVecRotateY(&obj->target_velocity, &v, obj->movement_facing_angle);
    if (*(f32 *)((char *)obj->p112c + 0x28) > 0.0f && FUN_0062eed0(obj) != 0) {
      f32 speed = AnimSpeedZ(
          obj->p50, SpecialMoves[obj->special_move].attacker_move_action);
      if (speed <= 0.0f)
        speed = obj->p54->game_character->walk_speed;
      obj->target_velocity.x = NuSinApprox(obj->movement_angle) * speed;
      obj->target_velocity.z = NuCosApprox(obj->movement_angle) * speed;
    }
    return;
  }
  if (*(f32 *)((char *)obj->p112c + 0x28) > 0.0f && FUN_0062eed0(obj) != 0) {
    f32 speed = AnimSpeedZ(
        obj->p50, SpecialMoves[obj->special_move].attacker_move_action);
    if (speed <= 0.0f)
      speed = obj->p54->game_character->walk_speed;
    obj->target_velocity.x = NuSinApprox(obj->movement_angle) * speed;
    obj->target_velocity.z = NuCosApprox(obj->movement_angle) * speed;
  } else {
    obj->target_velocity.x = 0.0f;
    obj->velocity.x = 0.0f;
    obj->target_velocity.z = 0.0f;
    obj->velocity.z = 0.0f;
  }
}

void FUN_006302c0(GameObject_s *obj, f32 *out) {
  GameObject_s *other = obj->force_target;
  if (other != 0) {
    nuvec_s v;
    NuVecSub(&v, &other->position, &obj->position);
    if (other->character_context == LEGOCONTEXT_SPECIALMOVE &&
        other->force_target == obj) {
      out[1] = v.y;
    } else {
      out[1] = 0.0f;
    }
  }
}

f32 NuFmin(f32 a, f32 b);
void PlayHurtSfx(GameObject_s *object);
extern f32 FRAMETIME;

void FUN_00630320(GameObject_s *obj) {
  f32 P, Q;
  f32 Za = 0.0f, Zb = 0.0f;
  i32 fA = 0, fB = 0, fC = 0, fD = 0;
  GameObject_s *other = obj->force_target;
  i32 idx;
  SPECIALMOVE_s *move;
  f32 Yv, dur, q;
  nuvec_s R;
  nuvec_s W;
  nuvec_s A = (*(nuvec_s *)((char *)other + 0x97c));
  f32 *fp;
  idx = obj->special_move;
  if (idx >= 0 && idx < SpecialMoveCount) {
    P = SpecialMoves[idx].attacker_speed_x;
    Q = SpecialMoves[idx].attacker_speed_z;
  }
  move = &SpecialMoves[idx];
  if (FUN_0062eed0(other))
    FUN_0062f420(idx, other, (f32 *)((char *)obj + 0x97c));
  if (P != 0.0f || Q != 0.0f) {
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp) {
      Yv = *fp;
      if (P != 0.0f && (f32)move->start_attacker_trans_x <= Yv) {
        Za = NuFmin(Yv, (f32)move->end_attacker_trans_x);
        fA = 1;
      }
      if (Q != 0.0f && (f32)move->start_attacker_trans_z <= Yv) {
        Zb = NuFmin(Yv, (f32)move->end_attacker_trans_z);
        fB = 1;
      }
      if (fA || fB) {
        if (fA) {
          dur = AnimDuration(obj->character_id, obj->animation_index,
                             (f32)move->start_attacker_trans_x, Za, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.x = q * P;
        } else {
          W.x = 0.0f;
        }
        if (fB) {
          dur = AnimDuration(obj->character_id, obj->animation_index,
                             (f32)move->start_attacker_trans_z, Zb, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.z = q * Q;
        } else {
          W.z = 0.0f;
        }
        W.y = 0.0f;
        NuVecRotateY(&W, &W, *(u16 *)((char *)other + 0x9ce));
        A.x = *(f32 *)((char *)other + 0x97c) - W.x;
        A.z = *(f32 *)((char *)other + 0x984) - W.z;
      }
    }
  }
  R.x = *(f32 *)((char *)obj + 0x97c) + A.x;
  R.z = *(f32 *)((char *)obj + 0x984) + A.z;
  if (other->character_context == LEGOCONTEXT_SPECIALMOVE &&
      other->force_target == obj)
    R.y = other->position.y;
  else
    R.y = obj->position.y;
  if (R.y == 2000000.0)
    R.y = obj->position.y;
  idx = obj->special_move;
  if (idx >= 0 && idx < SpecialMoveCount) {
    P = SpecialMoves[idx].victim_speed_x;
    Q = SpecialMoves[idx].victim_speed_z;
  }
  if (P != 0.0f || Q != 0.0f) {
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp) {
      Yv = *fp;
      if (move->sfx != -1) {
        if (move->sfx_delay < FRAMETIME + Yv && move->sfx_delay > Yv)
          PlayHurtSfx(obj);
      }
      if (P != 0.0f && (f32)move->start_victim_trans_x < Yv) {
        Za = NuFmin(Yv, (f32)move->end_victim_trans_x);
        fC = 1;
      }
      if (Q != 0.0f && (f32)move->start_victim_trans_z < Yv) {
        Zb = NuFmin(Yv, (f32)move->end_victim_trans_z);
        fD = 1;
      }
      if (fC || fD) {
        if (fC) {
          dur = AnimDuration(obj->character_id, obj->animation_index,
                             (f32)move->start_victim_trans_x, Za, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.x = q * P;
        } else {
          W.x = 0.0f;
        }
        if (fD) {
          dur = AnimDuration(obj->character_id, obj->animation_index,
                             (f32)move->start_victim_trans_z, Zb, 0);
          q = (f64)dur / FUN_0062f230(obj);
          W.z = q * Q;
        } else {
          W.z = 0.0f;
        }
        W.y = 0.0f;
        NuVecRotateY(&W, &W, *(u16 *)((char *)other + 0x9ce));
        R.x += W.x;
        R.z += W.z;
      }
    }
  }
  {
    f32 v = (R.x - obj->position.x) * 10.0;
    obj->target_velocity.x = v;
    obj->velocity.x = v;
    v = (R.y - obj->position.y) * 10.0;
    obj->target_velocity.y = v;
    obj->velocity.y = v;
    v = (R.z - obj->position.z) * 10.0;
    obj->target_velocity.z = v;
    obj->velocity.z = v;
  }
  if (other->character_context == LEGOCONTEXT_SPECIALMOVE)
    obj->movement_facing_angle = other->movement_facing_angle + 0x8000;
}

void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode,
                    i32 gizmo_first, CONTEXTOPPONENT *ctx, u32 flags);
void FastWeaponOut(GameObject_s *obj, i32 force_sound);
void HitRumble(GameObject_s *object);
void TakeHitRumble(GameObject_s *object);
extern u32 g_unk0095f728;
extern u32 g_unk0095f72c;
extern u32 g_unk0095f730;
extern nuvec_s v001;
extern i32 g_unk00960578;
extern f32 g_unk00965608;
extern f32 g_unk00965614;
extern f32 g_unk00850fb4;

extern f32 PUNCHGAP;

// Exact, but this spelling is a guess: `flag` and the two equal arms make `a`
// and `b` count twice when registers are given out; the branch folds away.
static __declspec(noinline) void FUN_006308f0(f32 *gap, f32 *a, f32 *b,
                                              i32 flag) {
  *gap = PUNCHGAP;
  if (flag) {
    *a = g_unk00965608;
    *b = g_unk00965614;
  } else {
    *a = g_unk00965608;
    *b = g_unk00965614;
  }
}

void FUN_00630910(GameObject_s *obj, u32 mask, i32 a3, i32 a4, f32 dt) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    FUN_006308f0(0, 0, 0, 0);
  }
  i32 has_flag = 0;
  f32 *fp;
  f32 step;
  SPECIALMOVE_s *move;
  u32 m1, m2, m3;
  WorldInfo_CurrentlyActive();
  CONTEXTOPPONENT ctx = {0};
  m1 = mask & g_unk0095f72c;
  m3 = mask & g_unk0095f730;
  m2 = mask & g_unk0095f728;
  if (obj == 0)
    return;
  if (LEGOCONTEXT_SPECIALMOVE != -1 &&
      obj->character_context == LEGOCONTEXT_SPECIALMOVE &&
      obj->special_move != -1) {
    move = &SpecialMoves[obj->special_move];
    if (!(obj->context_variant_flags & 0x200) && obj->force_target == 0) {
      if (obj->b1310 & 1)
        FastWeaponOut(obj, 1);
      obj->character_context = -1;
      if (dt != 0.0f)
        obj->hit_cooldown[4] = dt;
      return;
    }
    fp = FUN_0062ef90((SMObj0062ef90 *)obj);
    if (fp == 0)
      return;
    if (SpecialMove_AnimFlag2(obj))
      has_flag = 1;
    {
      f32 d = FUN_0062f230(obj);
      step = FRAMETIME * 30.0 * *fp * d;
    }
    if (obj->input_latched == 0 && step >= move->min_duration) {
      if (m1)
        obj->input_latched = 1;
      else if (m3)
        obj->input_latched = 2;
      else if (m2)
        obj->input_latched = 3;
    }
    if (!(obj->context_variant_flags & 0x40000000)) {
      f32 frame = AnimListFrame(obj->p50, obj->context_animation, 3);
      if (frame >= 1.0f && frame <= *fp)
        obj->context_variant_flags |= 0x40000000;
    }
    if (!(obj->b9e4 & 0x40)) {
      f32 frame = AnimListFrame(obj->p50, obj->context_animation, 0);
      if (frame > 0.0f && frame <= step) {
        void *anim = ((void **)(char *)
                          obj->p50->animation_configs)[obj->context_animation];
        if (anim != 0) {
          obj->context_variant_flags |= 0x40;
          obj->attack_locator = *(
              (u8 *)((void **)(char *)
                         obj->p50->animation_configs)[obj->context_animation] +
              0xa);
          obj->flags1310 |= 0x800;
        }
      }
    }
    obj->context_timer -= FRAMETIME;
    {
      i32 span = move->attacker_rot_dist_y;
      u16 angle;
      if (span != 0) {
        i32 lo = move->start_attacker_rot_y;
        if (*fp >= (f64)lo) {
          f32 slope = (f32)(span / (move->end_attacker_rot_y - lo));
          f32 x = (f32)move->end_attacker_rot_y < *fp
                      ? (f32)move->end_attacker_rot_y
                      : *fp;
          f32 t = (f64)lo - x;
          u16 old = *(u16 *)((char *)obj + 0x9ce);
          obj->movement_facing_angle = (u16)(t * slope + (f32)old);
          angle = old;
        }
      } else {
        angle = obj->movement_facing_angle;
      }
      (*(nuvec_s *)((char *)obj + 0x97c)) = obj->collision_position;
      *(u16 *)((char *)obj + 0x9ce) = (u16)angle;
    }
    if (FUN_0062eed0(obj) && *(f32 *)((char *)obj->p112c + 0x28) > 0.0f)
      obj->context_variant_flags |= 0x400;
    else
      obj->context_variant_flags &= ~0x400u;
    if (!(obj->context_timer <= 0.0f) &&
        (has_flag == 0 || obj->input_latched == 0))
      return;
    if (move->next_phase != -1 && obj->force_target != 0) {
      u8 phase = obj->input_latched;
      i32 type = phase == 1 ? 0 : ((phase != 2 ? 0x200 : 0) + 0x200);
      i32 next =
          SpecialMove_Check(obj, obj->force_target, type, move->next_phase + 1);
      if (next != -1 &&
          ((void **)(char *)
               obj->p50->animations)[SpecialMoves[next].attacker_action] != 0) {
        SpecialMove_Start(obj, obj->force_target, next, 0);
      } else {
        if (has_flag)
          FUN_0062fc50(obj);
        obj->character_context = -1;
        u32 flag;
        {
          i32 m = obj->special_move;
          if (m != -1)
            flag = SpecialMoves[m].flags & (8);
          else
            flag = 0;
        };
        if (flag) {
          GameObject_s *other = obj->force_target;
          if (other != 0 && (other->b1fc & 0x80))
            TakeHitRumble(obj);
          HitRumble(obj);
        }
      }
    } else {
      obj->character_context = -1;
      u32 flag;
      {
        i32 m = obj->special_move;
        if (m != -1)
          flag = SpecialMoves[m].flags & (8);
        else
          flag = 0;
      };
      if (flag) {
        GameObject_s *other = obj->force_target;
        if (other != 0 && (other->b1fc & 0x80))
          TakeHitRumble(obj);
        HitRumble(obj);
      }
    }
    if (obj->character_context == -1) {
      if (obj->b1310 & 1)
        FastWeaponOut(obj, 1);
      if (dt != 0.0f)
        obj->hit_cooldown[4] = dt;
    }
    return;
  }
  if (!(obj->b1fc & 0x80))
    return;
  if (dt != 0.0f && obj->hit_cooldown[4] > 0.0f) {
    obj->hit_cooldown[4] -= FRAMETIME;
    return;
  }
  if (obj->ground_flags == 0 || obj->character_context != -1)
    return;
  {
    i32 idx;
    i32 anim;

    if (m3) {
      nuvec_s rot;
      NuVecRotateY(&rot, &v001, obj->movement_angle);
      SelectOpponent(obj, g_unk00965614, g_unk00965608, 1, obj->use_action == 5,
                     &ctx, 3);
    } else {
      SelectOpponent(obj, g_unk00965614, g_unk00965608, 1, obj->use_action == 5,
                     &ctx, 3);
    }
    if (ctx.object == 0)
      return;
    idx = -1;
    if (ctx.object->character_context == g_unk0096052c)
      return;
    if (g_unk00960578 != -1) {
      if (ctx.object->character_context == g_unk00960578)
        return;
      if (ctx.object->flags1418 & 0x4000)
        return;
    }
    if (m1 && (idx = SpecialMove_Check(obj, ctx.object, 0, 0)) != -1) {
      anim = FUN_0062f130(idx);
    } else if (m3) {
      idx = SpecialMove_Check(obj, ctx.object, 0x200, 0);
      if (idx == -1)
        return;
      anim = FUN_0062f130(idx);
    }
    if (idx == -1)
      return;
    if (((void **)(char *)obj->p50->animations)[anim] == 0)
      return;
    {
      f32 dur = AnimDuration(obj->character_id, anim, 0.0f, 0.0f, 0);
      f32 r = (f64)dur / FUN_0062f230(obj);
      if (!(r > 0.0f))
        return;
    }
    if (!(obj->p54->game_character->b14c & 0x80))
      ResetAnimPacket((ANIMPACKET_s *)&obj->anim_time, -1);
    if (!(obj->p54->game_character->flags148 & 0x20000))
      FUN_005a0200(obj);
    SpecialMove_Start(obj, ctx.object, idx, 1);
  }
}
