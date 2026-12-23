// gameapi/unk_006573a0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x006573a0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006573c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006573a0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nufile/nufpar.h"

#include <stddef.h>
#include <string.h>

// TCS layout, from saga-pc legoapi/pulses.cpp
typedef struct PULSE {  // size 0x34
  nuhspecial_s special; // 0x00
  f32 on_time;          // 0x0c
  f32 off_time;         // 0x10
  f32 timer;            // 0x14
  f32 start_wait;       // 0x18
  u16 active;           // 0x1c
  u16 disabled;         // 0x1e
  char gizmo_name[16];  // 0x20
  void *gizmo;          // 0x30
} PULSE;

// TCS layout, from saga-pc legoapi/pulses.cpp
struct level_sfx_pulse_prefix_s {  // size 0x20
  PULSE *pulses;                   // 0x00
  u16 pulse_count;                 // 0x04
  i16 sfx_turn_on;                 // 0x06
  i16 sfx_turn_off;                // 0x08
  i16 sfx_on_loop;                 // 0x0a
  i16 sfx_off_loop;                // 0x0c
  i16 sfx_hit_player;              // 0x0e
  f32 collide_radius;              // 0x10
  f32 hit_direction_line;          // 0x14
  f32 hit_direction_radius_origin; // 0x18
  i16 debris_hit_player;           // 0x1c
  u8 radial_hit_direction;         // 0x1e
  u8 unknown_1f;                   // 0x1f
};

// TCS layout, from saga-pc legoapi/items/fx/pulses.h
typedef struct level_sfx_pulse_prefix_s LEVEL_SFX_PULSE;

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);
struct GIZMOSYS_s;
struct GIZMO_s;
struct WORLDINFO_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct WorldView2b0c {
  u8 pad[0x2b0c];
  GIZMOSYS_s *gizmo_sys;
};

struct PulseDebrisEntry {
  i32 effect;
  char pad4[0x14 - 4];
};
struct PulseDebrisSys {
  char pad0[8];
  PulseDebrisEntry *entries; // 0x08
};
struct PulseWorld {
  char pad0[0x104];
  u32 giz_buffer_addr; // 0x104
  char pad108[0x138 - 0x108];
  PulseDebrisSys *game_debris_sys; // 0x138
  char pad13c[0x140 - 0x13c];
  nugscn_s *current_gscn; // 0x140
  char pad144[0x2b0c - 0x144];
  GIZMOSYS_s *gizmo_sys; // 0x2b0c
  char pad2b10[0x51c4 - 0x2b10];
  LEVEL_SFX_PULSE *pulses_sys; // 0x51c4
};

struct APIDEBRISSYS_s;
i32 GetSfxId(const char *name);
i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
int NuStrCpy(char *dst, const char *src);
int NuStrLen(const char *s);
int NuStrICmp(const char *a, const char *b);
int NuFParGetWord(NUFPAR *parser);
int NuFParGetLine(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
struct NuPadUnk006dd5b0;
void NuPadUnk006dd5b0(NuPadUnk006dd5b0 *p);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flag);
i32 NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/pulses.cpp
// FUNCTION: LEGOBATMAN 0x006573e0
void Pulses_Configure(WORLDINFO_s *info, char *config) {
  PulseWorld *world = (PulseWorld *)info;
  NUFPAR *parser;
  LEVEL_SFX_PULSE pulse_sys;
  PULSE *pulse;
  i32 done;
  world->pulses_sys = NULL;
  if (world->current_gscn == NULL) {
    return;
  }

  parser = NuFParCreateMem("pulses", config, 0xffff);
  if (parser == NULL) {
    return;
  }

  world->giz_buffer_addr = (world->giz_buffer_addr + 3U) & ~3U;
  memset(&pulse_sys, 0, sizeof(pulse_sys));

  pulse_sys.pulses = (PULSE *)world->giz_buffer_addr;
  pulse_sys.sfx_turn_on = -1;
  pulse_sys.sfx_turn_off = -1;
  pulse_sys.sfx_on_loop = -1;
  pulse_sys.sfx_off_loop = -1;
  pulse_sys.sfx_hit_player = -1;
  pulse_sys.collide_radius = 1.0f;
  pulse_sys.radial_hit_direction = 1;
  pulse_sys.debris_hit_player = -1;
  pulse = pulse_sys.pulses;

  done = 0;
  while (!done && NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "pulses_start") == 0) {
      while (!done && NuFParGetLine(parser) != 0) {
        memset(pulse, 0, sizeof(*pulse));
        if (NuFParGetWord(parser) == 0) {
          continue;
        }

        if (NuStrICmp(parser->word_buf, "pulses_end") == 0) {
          done = 1;
        } else if (NuStrICmp(parser->word_buf, "sfx_onloop") == 0 &&
                   NuFParGetWord(parser) != 0) {
          pulse_sys.sfx_on_loop = (i16)GetSfxId(parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "sfx_offloop") == 0 &&
                   NuFParGetWord(parser) != 0) {
          pulse_sys.sfx_off_loop = (i16)GetSfxId(parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "sfx_turnon") == 0 &&
                   NuFParGetWord(parser) != 0) {
          pulse_sys.sfx_turn_on = (i16)GetSfxId(parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "sfx_turnoff") == 0 &&
                   NuFParGetWord(parser) != 0) {
          pulse_sys.sfx_turn_off = (i16)GetSfxId(parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "sfx_hitplayer") == 0 &&
                   NuFParGetWord(parser) != 0) {
          pulse_sys.sfx_hit_player = (i16)GetSfxId(parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "collide_radius") == 0) {
          pulse_sys.collide_radius = NuFParGetFloat(parser);
        } else if (NuStrICmp(parser->word_buf, "hit_direction_line") == 0) {
          pulse_sys.hit_direction_line = NuFParGetFloat(parser);
          pulse_sys.hit_direction_radius_origin = NuFParGetFloat(parser);
          pulse_sys.radial_hit_direction = 0;
        } else if (NuStrICmp(parser->word_buf, "hit_direction_radius_origin") ==
                   0) {
          pulse_sys.hit_direction_line = NuFParGetFloat(parser);
          pulse_sys.hit_direction_radius_origin = NuFParGetFloat(parser);
          pulse_sys.radial_hit_direction = 1;
        } else if (NuStrICmp(parser->word_buf, "debris_hitplayer") == 0 &&
                   NuFParGetWord(parser) != 0) {
          pulse_sys.debris_hit_player = (i16)FindGameDebris(
              (APIDEBRISSYS_s *)world->game_debris_sys, parser->word_buf);
        } else if (NuStrICmp(parser->word_buf, "pulse") == 0 &&
                   NuFParGetWord(parser) != 0 &&
                   NuSpecialFind(world->current_gscn, &pulse->special,
                                 parser->word_buf, 1) != 0) {
          while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "gizmo") == 0) {
              if (NuFParGetWord(parser) != 0 &&
                  NuStrLen(parser->word_buf) < (i32)sizeof(pulse->gizmo_name)) {
                NuStrCpy(pulse->gizmo_name, parser->word_buf);
              }
            } else if (NuStrICmp(parser->word_buf, "on_time") == 0) {
              pulse->on_time = NuFParGetFloat(parser);
            } else if (NuStrICmp(parser->word_buf, "off_time") == 0) {
              pulse->off_time = NuFParGetFloat(parser);
            } else if (NuStrICmp(parser->word_buf, "start_wait") == 0) {
              pulse->start_wait = NuFParGetFloat(parser);
            }
          }

          if (NuSpecialExistsFn(&pulse->special) != 0) {
            if (pulse->on_time < 0.1f) {
              pulse->on_time = 0.1f;
            }
            if (pulse->off_time < 0.1f) {
              pulse->off_time = 0.1f;
            }
            if (pulse->start_wait < 0.0f) {
              pulse->start_wait = 0.0f;
            }
            if (pulse_sys.collide_radius < 0.1f) {
              pulse_sys.collide_radius = 0.1f;
            }
            ++pulse_sys.pulse_count;
            ++pulse;
          }
        }
      }
    }
  }

  NuPadUnk006dd5b0((struct NuPadUnk006dd5b0 *)parser);
  if (pulse_sys.pulse_count <= 0) {
    return;
  }

  world->giz_buffer_addr = (u32)pulse;
  world->pulses_sys = (LEVEL_SFX_PULSE *)world->giz_buffer_addr;
  *world->pulses_sys = pulse_sys;
  world->giz_buffer_addr =
      (world->giz_buffer_addr + sizeof(LEVEL_SFX_PULSE) + 3U) & ~3U;
}

// FUNCTION: LEGOBATMAN 0x00657910
void Pulses_Reset(LEVEL_SFX_PULSE *system) {
  i32 i;
  if (system == NULL) {
    return;
  }
  for (i = 0; i < system->pulse_count; ++i) {
    NuSpecialSetVisibility(&system->pulses[i].special, 0);
    system->pulses[i].disabled = 0;
    system->pulses[i].active = 0;
    system->pulses[i].timer = system->pulses[i].start_wait;
    if (system->pulses[i].gizmo_name[0] != '\0') {
      system->pulses[i].gizmo = GizmoFindByName(
          ((WorldView2b0c *)WorldInfo_CurrentlyActive())->gizmo_sys, -1,
          system->pulses[i].gizmo_name);
    }
  }
}

struct PulsePlayer {
  char pad0[0x68];
  f32 velocity_x; // 0x68
  char pad6c[4];
  f32 velocity_z; // 0x70
  char pad74[0x80 - 0x74];
  nuvec_s collision_position; // 0x80
  char pad8c[0x1fc - 0x8c];
  u32 flags; // 0x1fc
  char pad200[0x257 - 0x200];
  u8 dead; // 0x257
  char pad258[0x9db - 0x258];
  i8 context; // 0x9db
  char pad9dc[0x1310 - 0x9dc];
  u32 bits1310_low : 19; // 0x1310
  u32 hit_side : 3;
  u32 bits1310_high : 10;
  char pad1314[0x1410 - 0x1314];
  u32 flags_ef0; // 0x1410
  char pad1414[0x1534 - 0x1414];
  f32 spawn_protection_timer; // 0x1534
  char pad1538[0x154c - 0x1538];
  f32 vehicle_hit_timer; // 0x154c
};

i32 GizmoGetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo);
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
float NuVecNorm(nuvec_s *out, nuvec_s *v);
struct GameObject_s;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, int damage, int a,
              int b, int c);
void PlayerRumblePulseMedium(GameObject_s *object);
void FUN_005a2fb0(GameObject_s *object);
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position,
                               i32 count);

// GLOBAL: LEGOBATMAN 0x009cb33c
extern i32 netclient;
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];
// GLOBAL: LEGOBATMAN 0x00960488
extern i32 g_unk00960488;
static f32 PulsesFabs(f32 f) {
  f32 rv;
  *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
  return rv;
}

// from saga-pc legoapi/pulses.cpp
// FUNCTION: LEGOBATMAN 0x00657990
void Pulses_Update(LEVEL_SFX_PULSE *system) {
  PulseWorld *world;
  nuvec_s hit_direction;
  i32 i;
  i32 handle;
  if (system == NULL) {
    return;
  }
  world = (PulseWorld *)WorldInfo_CurrentlyActive();
  if (system->pulse_count == 0) {
    return;
  }
  hit_direction.x = system->hit_direction_line;
  hit_direction.y = 0.0f;
  hit_direction.z = system->hit_direction_radius_origin;
  NuVecRotateY(&hit_direction, &hit_direction, 0x4000);
  for (i = 0; i < system->pulse_count; ++i) {
    nuvec_s *position;
    nuvec_s direction;
    f32 collide_radius;
    i32 player_index;
    if (system->pulses[i].gizmo != NULL) {
      i32 visible = GizmoGetVisibility(world->gizmo_sys,
                                       (GIZMO_s *)system->pulses[i].gizmo);
      if (visible == 0) {
        system->pulses[i].disabled = 1;
        NuSpecialSetVisibility(&system->pulses[i].special, 0);
      }
    }
    if (system->pulses[i].disabled != 0) {
      continue;
    }
    position = NuSpecialGetDrawPos(&system->pulses[i].special);
    system->pulses[i].timer -= FRAMETIME;
    if (system->pulses[i].timer <= 0.0f && netclient == 0) {
      if (system->pulses[i].active != 0) {
        system->pulses[i].active = 0;
        system->pulses[i].timer = system->pulses[i].off_time;
        GameAudio_PlaySfxById(system->sfx_turn_off, position, 0, 0);
      } else {
        system->pulses[i].active = 1;
        system->pulses[i].timer = system->pulses[i].on_time;
        GameAudio_PlaySfxById(system->sfx_turn_on, position, 0, 0);
      }
      NuSpecialSetVisibility(&system->pulses[i].special,
                             system->pulses[i].active);
      if (system->pulses[i].active != 0) {
        GameAudio_PlaySfxById(system->sfx_on_loop, position, 0, 0);
      } else {
        GameAudio_PlaySfxById(system->sfx_off_loop, position, 0, 0);
      }
    }
    if (system->pulses[i].active == 0) {
      continue;
    }
    collide_radius = system->collide_radius;
    if (system->radial_hit_direction == 0) {
      direction.x = hit_direction.x;
      direction.y = 0.0f;
      direction.z = hit_direction.z;
    } else {
      direction.x = position->x - hit_direction.x;
      direction.y = 0.0f;
      direction.z = position->z - hit_direction.z;
      NuVecNorm(&direction, &direction);
    }
    for (player_index = 0; player_index < 2; ++player_index) {
      PulsePlayer *player = (PulsePlayer *)Player[player_index];
      nuvec_s offset;
      f32 distance;
      if (player == NULL || (player->flags & 0x80) == 0 || player->dead != 0 ||
          (g_unk00960488 != -1 && player->context == g_unk00960488) ||
          !(player->vehicle_hit_timer <= 0.0f) ||
          player->spawn_protection_timer > 0.0f ||
          (player->flags_ef0 & 0x4000000) != 0) {
        continue;
      }
      NuVecSub(&offset, &player->collision_position, position);
      distance = direction.x * offset.x + direction.z * offset.z;
      if (system->radial_hit_direction == 1) {
        if (distance < 0.0f) {
          continue;
        }
        NuVecRotateY(&offset, &offset, 0x4000);
        distance = direction.x * offset.x + direction.z * offset.z;
      }
      if (!(PulsesFabs(distance) < collide_radius)) {
        continue;
      }
      if (system->radial_hit_direction == 0) {
        f32 side = offset.x * system->hit_direction_line +
                   offset.z * system->hit_direction_radius_origin;
        if (side < 0.0f) {
          continue;
        }
      }
      GameAudio_PlaySfxById(system->sfx_hit_player, &player->collision_position,
                            0, 0);
      if (ObjHitObj(NULL, (GameObject_s *)player, 1, 0, 0, 1) == 2) {
        PlayerRumblePulseMedium((GameObject_s *)player);
        continue;
      }
      FUN_005a2fb0((GameObject_s *)player);
      player->hit_side = distance < 0.0f ? 3 : 4;
      player->velocity_x = 0.0f;
      player->velocity_z = 0.0f;
      handle = -1;
      AddFiniteShotDebrisEffect(
          &handle,
          world->game_debris_sys->entries[system->debris_hit_player].effect,
          &player->collision_position, 1);
    }
  }
}

// from saga-pc legoapi/pulses.cpp
// FUNCTION: LEGOBATMAN 0x00657d90
void Pulses_AddSfx(LEVEL_SFX_PULSE *system, i32 *ids, i32 *count,
                   i32 capacity) {
  if (system == NULL) {
    return;
  }
  if (system->sfx_on_loop != -1) {
    AddLevelSfxFromId(system->sfx_on_loop, ids, count, capacity);
  }
  if (system->sfx_off_loop != -1) {
    AddLevelSfxFromId(system->sfx_off_loop, ids, count, capacity);
  }
  if (system->sfx_turn_on != -1) {
    AddLevelSfxFromId(system->sfx_turn_on, ids, count, capacity);
  }
  if (system->sfx_turn_off != -1) {
    AddLevelSfxFromId(system->sfx_turn_off, ids, count, capacity);
  }
  if (system->sfx_hit_player != -1) {
    AddLevelSfxFromId(system->sfx_hit_player, ids, count, capacity);
  }
}

// FUNCTION: LEGOBATMAN 0x00657e30
void Unk_00657e30(void) {}
