// batman/unk_0060d0d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/common.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "leveldata_unk.h"

struct nufpcomjmp_s;

// GLOBAL: LEGOBATMAN 0x00963184
i32 g_unk00963184 = 100;
// GLOBAL: LEGOBATMAN 0x00963188
i32 levspl_i_start = -1;
// GLOBAL: LEGOBATMAN 0x0096318c
i32 levspl_i_startcam = -1;
// GLOBAL: LEGOBATMAN 0x00963190
i32 g_unk00963190 = -1;
// GLOBAL: LEGOBATMAN 0x00963194
i32 PlayerStartSplineIndex = -1;
// GLOBAL: LEGOBATMAN 0x00963198
i32 LEVOBJREF_FIRSTOBJ = -1;
// GLOBAL: LEGOBATMAN 0x0096319c
i32 LEVOBJREF_LASTOBJ = -1;
// GLOBAL: LEGOBATMAN 0x009631a0
i32 LEVOBJREF_FIRSTREFOBJ = -1;
// GLOBAL: LEGOBATMAN 0x009631a4
i32 LEVOBJREF_LASTREFOBJ = -1;
// GLOBAL: LEGOBATMAN 0x009631a8
i32 g_unk009631a8 = -1; // frame special index
// GLOBAL: LEGOBATMAN 0x009631ac
i32 g_unk009631ac = -1;
// GLOBAL: LEGOBATMAN 0x009631b0
i32 g_unk009631b0 = -1;
// GLOBAL: LEGOBATMAN 0x009631b4
i32 g_unk009631b4 = -1;
// GLOBAL: LEGOBATMAN 0x009631b8
i32 g_unk009631b8 = -1;
// GLOBAL: LEGOBATMAN 0x009631bc
i32 g_unk009631bc = -1;
// GLOBAL: LEGOBATMAN 0x009631c0
i32 g_unk009631c0 = -1;
// GLOBAL: LEGOBATMAN 0x009631c4
i32 g_unk009631c4 = -1;
// GLOBAL: LEGOBATMAN 0x009631c8
i32 g_unk009631c8 = -1;
// GLOBAL: LEGOBATMAN 0x009631cc
i32 g_unk009631cc = -1;
// GLOBAL: LEGOBATMAN 0x009631d0
i32 g_unk009631d0 = -1;
// GLOBAL: LEGOBATMAN 0x009631d4
i32 g_unk009631d4 = -1;
// GLOBAL: LEGOBATMAN 0x009631d8
i32 g_unk009631d8 = -1;
// GLOBAL: LEGOBATMAN 0x009631dc
i32 g_unk009631dc = -1;
// GLOBAL: LEGOBATMAN 0x009631e0
i32 g_unk009631e0 = -1;
// GLOBAL: LEGOBATMAN 0x009631e4
i32 g_unk009631e4 = -1;
// GLOBAL: LEGOBATMAN 0x009631e8
i32 g_unk009631e8 = -1;
// GLOBAL: LEGOBATMAN 0x009631ec
i32 g_unk009631ec = -1;
// GLOBAL: LEGOBATMAN 0x009631f0
i32 g_unk009631f0 = -1;
// GLOBAL: LEGOBATMAN 0x009631f4
i32 g_unk009631f4 = -1;
// GLOBAL: LEGOBATMAN 0x009631f8
i32 g_unk009631f8 = -1;
// GLOBAL: LEGOBATMAN 0x009631fc
i32 g_unk009631fc = -1;
// GLOBAL: LEGOBATMAN 0x00963200
i32 g_unk00963200[9] = {-1, -1, -1, -1, -1, -1, -1, -1, -1};
// GLOBAL: LEGOBATMAN 0x00963224
i32 g_unk00963224 = -1;
// GLOBAL: LEGOBATMAN 0x00963228
i32 g_unk00963228 = -1;
// GLOBAL: LEGOBATMAN 0x0096322c
i32 g_unk0096322c = -1;
// GLOBAL: LEGOBATMAN 0x00963230
i32 g_unk00963230 = -1;
// GLOBAL: LEGOBATMAN 0x00963234
i32 g_unk00963234 = -1;
// GLOBAL: LEGOBATMAN 0x00963238
i32 g_unk00963238 = -1;
// GLOBAL: LEGOBATMAN 0x0096323c
i32 g_unk0096323c = -1;
// GLOBAL: LEGOBATMAN 0x00963240
i32 g_unk00963240 = -1;
// GLOBAL: LEGOBATMAN 0x00963244
i32 LevSafePlatID[2] = {-1, -1};
// GLOBAL: LEGOBATMAN 0x00963274
i32 g_unk00963274 = -1;
// GLOBAL: LEGOBATMAN 0x00aca8ac
LEVELDATA *g_unk00aca8ac = 0;
// GLOBAL: LEGOBATMAN 0x00aca8b0
LEVELDATA *g_unk00aca8b0 = 0;
// GLOBAL: LEGOBATMAN 0x00aca8b4
LEVELDATA_s *BatcaveLevelE = 0;
// GLOBAL: LEGOBATMAN 0x00aca8b8
LEVELDATA_s *BatcaveLevelA = 0;
// GLOBAL: LEGOBATMAN 0x00aca8bc
LEVELDATA_s *STATUS_LDATA = 0;
// GLOBAL: LEGOBATMAN 0x00aca8c0
LEVELDATA_s *CREDITS_LDATA = 0;
// GLOBAL: LEGOBATMAN 0x00aca8c4
i32 g_unk00aca8c4 = 0;
// GLOBAL: LEGOBATMAN 0x00aca8c8
i32 g_unk00aca8c8 = 0;
// GLOBAL: LEGOBATMAN 0x00aca8cc
nufpcomjmp_s *g_unk00aca8cc = 0;
// GLOBAL: LEGOBATMAN 0x00aca8d0
i32 g_unk_00aca8d0 = 0;
// GLOBAL: LEGOBATMAN 0x00aca8d8
i32 LEVELSPLINECOUNT = 0;

// FUNCTION: LEGOBATMAN 0x0060d0d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0060d0d0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }
// FUNCTION: LEGOBATMAN 0x0060d0f0
void Unk_SetPair_0060d0f0(i32 a, i32 b) {
  (*(i32 *)&g_unk00aca8cc) = a;
  g_unk_00aca8d0 = b;
}

struct NuPadUnk006dd5b0;
void NuFParDestroy(nufpar_s *p);
NUFPAR *NuFParCreate(char *filename);
int NuFParGetLine(NUFPAR *parser);
int NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
int NuStrICmp(const char *a, const char *b);
int NuStrLen(const char *s);
int NuStrCpy(char *dst, const char *src);
void Unk_0060d010(...);

// FUNCTION: LEGOBATMAN 0x0060d110
LEVELDATA *Levels_ConfigureList(char *path, VARIPTR *buffer,
                                VARIPTR *buffer_end, i32 max_count,
                                i32 *count_out,
                                void (*set_defaults_fn)(LEVELDATA *)) {
  NUFPAR *parser;
  LEVELDATA *level_data;
  LEVELDATA *current_level;
  i32 in_level_config;
  i32 level_count;

  parser = NuFParCreate(path);
  if (parser == 0) {
    Unk_0060d010(path);
  }
  g_unk00963184 = max_count;
  level_data = (LEVELDATA *)((buffer->addr + 3) & ~3u);
  buffer->void_ptr = level_data;
  current_level = level_data;
  level_count = 0;
  in_level_config = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == '\0') {
      continue;
    }

    if (in_level_config) {
      if (NuStrICmp(parser->word_buf, "level_end") == 0) {
        in_level_config = 0;
        if (current_level->dir[0] == '\0' || current_level->name[0] == '\0' ||
            (current_level->flags & 0x200) != 0) {
          continue;
        }

        if ((current_level->flags & 0x10000) != 0) {
          g_unk00aca8ac = current_level;
        }
        if ((current_level->flags & 0x20000) != 0) {
          g_unk00aca8b0 = current_level;
        }

        level_count++;
        current_level++;
        continue;
      }

      if (NuStrICmp(parser->word_buf, "dir") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40) {
          NuStrCpy(current_level->dir, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "file") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x20) {
          NuStrCpy(current_level->name, parser->word_buf);
        }
      }

      if (NuStrICmp(parser->word_buf, "test_level") == 0) {
        current_level->flags |= 0x200;
      } else if (NuStrICmp(parser->word_buf, "hub_level") == 0) {
        current_level->flags |= 0x1000000;
      } else if (NuStrICmp(parser->word_buf, "shop_level") == 0) {
        current_level->flags |= 0x8000000;
      } else if (NuStrICmp(parser->word_buf, "minikit_level") == 0) {
        current_level->flags |= 0x2000000;
      } else if (NuStrICmp(parser->word_buf, "customiser_level") == 0) {
        current_level->flags |= 0x4000000;
      } else if (NuStrICmp(parser->word_buf, "intro_level") == 0) {
        current_level->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "midtro_level") == 0 ||
                 NuStrICmp(parser->word_buf, "cutscene_level") == 0) {
        current_level->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "outro_level") == 0) {
        current_level->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "status_level") == 0) {
        current_level->flags &= ~2;
        current_level->flags &= ~8;
        current_level->flags |= 0x400;
      } else if (NuStrICmp(parser->word_buf, "newgame_level") == 0) {
        if (g_unk00aca8ac == 0) {
          current_level->flags |= 0x10000;
        }
      } else if (NuStrICmp(parser->word_buf, "loadgame_level") == 0) {
        if (g_unk00aca8b0 == 0) {
          current_level->flags |= 0x20000;
        }
      } else if (NuStrICmp(parser->word_buf, "name_id") == 0 ||
                 NuStrICmp(parser->word_buf, "name") == 0) {
        current_level->name_id = NuFParGetInt(parser);
      }
      continue;
    }

    if (NuStrICmp(parser->word_buf, "level_start") == 0 &&
        level_count < g_unk00963184) {
      in_level_config = 1;
      current_level->dir[0] = '\0';
      current_level->name[0] = '\0';
      current_level->name_id = -1;
      current_level->index = (i16)level_count;
      current_level->flags = 0xe;
      current_level->fns[0] = 0;
      current_level->fns[1] = 0;
      current_level->fns[2] = 0;
      current_level->fns[3] = 0;
      current_level->fns[4] = 0;
      current_level->fns[5] = 0;
      current_level->fns[6] = 0;
      current_level->fns[7] = 0;

      current_level->farclip_hack = 0.1f;
      current_level->nearclip = 0.15f;
      current_level->farclip = 20000;
      current_level->backr_bottom = 0;
      current_level->backr_top = 0;
      current_level->backg_bottom = 0;
      current_level->backg_top = 0;
      current_level->backb_bottom = 0;
      current_level->backb_top = 0;

      current_level->sfx_ambient = -1;
      current_level->max_ter_platforms = 0x80;
      current_level->max_ter_groups = 0x100;
      current_level->music_other_index = -1;
      current_level->mipmapmode = 3;
      current_level->blobshadow_alpha = 0x7f;
      current_level->dfs_mode = -1;
      current_level->area_index = -1;
      current_level->cam_tilt = 0.0f;
      current_level->hover_height = 0.0f;

      current_level->waterripple_startcol_r = 0x50;
      current_level->waterripple_startcol_g = 0x50;
      current_level->waterripple_startcol_b = 0x50;
      current_level->waterripple_startcol_a = 0x32;
      current_level->waterripple_endcol_r = 0;
      current_level->waterripple_endcol_g = 0;
      current_level->waterripple_endcol_b = 0;
      current_level->waterripple_endcol_a = 0;

      current_level->waterripple_life = 0.5f;
      current_level->cam_pullback_dist = 0.0f;
      current_level->cam_lateral_dist = 0.0f;
      current_level->cam_look_rot_mul_x = 1.0f;
      current_level->cam_look_rot_mul_y = 1.0f;
      current_level->reflect_y = 2000000.0f;
      current_level->shadowtype = 0;
      current_level->area_level_index = -1;
      current_level->blob_shadow_fade_near = 5;
      current_level->blob_shadow_fade_far = 10;
      current_level->campos_seek = 5;
      current_level->camang_seek = 5;
      current_level->reflect_range = 10;
      current_level->raycaststep = 5;
      current_level->plat_scan_dist = 5;
      current_level->conveyor_x_speed = 0.0f;
      current_level->conveyor_z_speed = 0.0f;
      current_level->char_clip_dist = 0.0f;

      current_level->music_tracks[0][0] = -1;
      current_level->music_tracks[1][0] = -1;
      current_level->music_tracks[2][0] = -1;
      current_level->music_tracks[0][1] = -1;
      current_level->music_tracks[1][1] = -1;
      current_level->music_tracks[2][1] = -1;

      if (set_defaults_fn != 0) {
        set_defaults_fn(current_level);
      }
    }
  }

  NuFParDestroy((nufpar_s *)((struct NuPadUnk006dd5b0 *)parser));
  if (level_count > 0) {
    buffer->void_ptr = current_level;
    if (count_out != 0) {
      *count_out = level_count;
    }
    return level_data;
  }
  Unk_0060d010(path);
  return 0;
}
