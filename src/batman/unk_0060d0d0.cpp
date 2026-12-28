// batman/unk_0060d0d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "credits_unk.h"
#include "leveldata_unk.h"
#include "nufpjmp_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

struct nufpcomjmp_s;

struct LEVELSPLINE;
// GLOBAL: LEGOBATMAN 0x00963084
i32 g_unk00963084 = -1;
// GLOBAL: LEGOBATMAN 0x00963088
i32 g_unk00963088 = -1;
// GLOBAL: LEGOBATMAN 0x0096308c
i32 g_unk0096308c = -1;
// GLOBAL: LEGOBATMAN 0x00963090
i32 g_unk00963090 = -1;
// GLOBAL: LEGOBATMAN 0x00963094
i32 g_unk00963094 = -1;
// GLOBAL: LEGOBATMAN 0x009630a4
i32 g_unk009630a4 = -1;
// GLOBAL: LEGOBATMAN 0x009630ac
i32 g_unk009630ac = -1;
// GLOBAL: LEGOBATMAN 0x009630b0
i32 g_unk009630b0 = -1;
// GLOBAL: LEGOBATMAN 0x009630b4
i32 g_unk009630b4 = -1;
// GLOBAL: LEGOBATMAN 0x009630b8
i32 g_unk009630b8 = -1;
// GLOBAL: LEGOBATMAN 0x009630bc
i32 g_unk009630bc = -1;
// GLOBAL: LEGOBATMAN 0x009630c0
i32 g_unk009630c0 = -1;
// GLOBAL: LEGOBATMAN 0x009630cc
i32 g_unk009630cc = -1;
// GLOBAL: LEGOBATMAN 0x009630d0
f32 g_unk009630d0 = 0.8f;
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
void LC_BL_mipmapmode(NUFPAR *parser);
void LC_BL_fix_strobing_anims(NUFPAR *parser);
void LC_BL_max_ter_groups(NUFPAR *parser);
void LC_BL_max_ter_platforms(NUFPAR *parser);
// GLOBAL: LEGOBATMAN 0x0096324c
nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[5] = {
    {"mipmapmode", LC_BL_mipmapmode},
    {"fix_strobing_anims", LC_BL_fix_strobing_anims},
    {"max_ter_groups", LC_BL_max_ter_groups},
    {"max_ter_platforms", LC_BL_max_ter_platforms}};
// GLOBAL: LEGOBATMAN 0x00963274
i32 g_unk00963274 = -1;
void LC_AL_backr(NUFPAR *parser);
void LC_AL_backg(NUFPAR *parser);
void LC_AL_backb(NUFPAR *parser);
void LC_AL_backr_top(NUFPAR *parser);
void LC_AL_backg_top(NUFPAR *parser);
void LC_AL_backb_top(NUFPAR *parser);
void LC_AL_backr_bottom(NUFPAR *parser);
void LC_AL_backg_bottom(NUFPAR *parser);
void LC_AL_backb_bottom(NUFPAR *parser);
void LC_AL_farclip_hack(NUFPAR *parser);
void LC_AL_farclip(NUFPAR *parser);
void LC_AL_nearclip(NUFPAR *parser);
void LC_AL_hover_height(NUFPAR *parser);
void LC_AL_blobshadow_alpha(NUFPAR *parser);
void LC_AL_blobshadow_fadenear(NUFPAR *parser);
void LC_AL_blobshadow_fadefar(NUFPAR *parser);
void LC_AL_reflect_range(NUFPAR *parser);
void LC_AL_reflect_y(NUFPAR *parser);
void LC_AL_metal(NUFPAR *parser);
void LC_AL_in_space(NUFPAR *parser);
void LC_AL_override_nopickupgravity(NUFPAR *parser);
void LC_AL_hidden_icons(NUFPAR *parser);
void LC_AL_underwater_hidden_icons(NUFPAR *parser);
void LC_AL_pickups_to_panel(NUFPAR *parser);
void LC_AL_forget_takeovers(NUFPAR *parser);
void LC_AL_narrow_socks(NUFPAR *parser);
void LC_AL_camera_rain(NUFPAR *parser);
void LC_AL_terrain_rain(NUFPAR *parser);
void LC_AL_double_score(NUFPAR *parser);
void LC_AL_flat_terrain(NUFPAR *parser);
void LC_AL_cam_tilt(NUFPAR *parser);
void LC_AL_raycaststep(NUFPAR *parser);
void LC_AL_plat_scan_dist(NUFPAR *parser);
void LC_AL_waterripple_startcol_r(NUFPAR *parser);
void LC_AL_waterripple_startcol_g(NUFPAR *parser);
void LC_AL_waterripple_startcol_b(NUFPAR *parser);
void LC_AL_waterripple_startcol_a(NUFPAR *parser);
void LC_AL_waterripple_endcol_r(NUFPAR *parser);
void LC_AL_waterripple_endcol_g(NUFPAR *parser);
void LC_AL_waterripple_endcol_b(NUFPAR *parser);
void LC_AL_waterripple_endcol_a(NUFPAR *parser);
void LC_AL_waterripple_life(NUFPAR *parser);
void LC_AL_cam_pullback_dist(NUFPAR *parser);
void LC_AL_cam_lateral_dist(NUFPAR *parser);
void LC_AL_cam_look_rot_mul(NUFPAR *parser);
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser);
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser);
void LC_AL_campos_seek(NUFPAR *parser);
void LC_AL_camang_seek(NUFPAR *parser);
void LC_AL_shadowtype(NUFPAR *parser);
void LC_AL_music(NUFPAR *parser);
void LC_AL_music_other(NUFPAR *parser);
void LC_AL_sfx_ambient(NUFPAR *parser);
void LC_AL_conveyor(NUFPAR *fp);
void LC_AL_char_clip_dist(NUFPAR *parser);
// GLOBAL: LEGOBATMAN 0x00963278
nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[59] = {
    {"backr", LC_AL_backr},
    {"backg", LC_AL_backg},
    {"backb", LC_AL_backb},
    {"backr_top", LC_AL_backr_top},
    {"backg_top", LC_AL_backg_top},
    {"backb_top", LC_AL_backb_top},
    {"backr_bottom", LC_AL_backr_bottom},
    {"backg_bottom", LC_AL_backg_bottom},
    {"backb_bottom", LC_AL_backb_bottom},
    {"farclip_hack", LC_AL_farclip_hack},
    {"farclip", LC_AL_farclip},
    {"nearclip", LC_AL_nearclip},
    {"farclip_pc", LC_AL_farclip},
    {"nearclip_pc", LC_AL_nearclip},
    {"hover_height", LC_AL_hover_height},
    {"blobshadow_alpha", LC_AL_blobshadow_alpha},
    {"blobshadow_fadenear", LC_AL_blobshadow_fadenear},
    {"blobshadow_fadefar", LC_AL_blobshadow_fadefar},
    {"reflect_range", LC_AL_reflect_range},
    {"reflect_y", LC_AL_reflect_y},
    {"metal", LC_AL_metal},
    {"in_space", LC_AL_in_space},
    {"override_nopickupgravity", LC_AL_override_nopickupgravity},
    {"hidden_icons", LC_AL_hidden_icons},
    {"underwater_hidden_icons", LC_AL_underwater_hidden_icons},
    {"pickups_to_panel", LC_AL_pickups_to_panel},
    {"forget_takeovers", LC_AL_forget_takeovers},
    {"narrow_socks", LC_AL_narrow_socks},
    {"camera_rain", LC_AL_camera_rain},
    {"terrain_rain", LC_AL_terrain_rain},
    {"double_score", LC_AL_double_score},
    {"flat_terrain", LC_AL_flat_terrain},
    {"cam_tilt", LC_AL_cam_tilt},
    {"raycaststep", LC_AL_raycaststep},
    {"plat_scan_dist", LC_AL_plat_scan_dist},
    {"waterripple_startcol_r", LC_AL_waterripple_startcol_r},
    {"waterripple_startcol_g", LC_AL_waterripple_startcol_g},
    {"waterripple_startcol_b", LC_AL_waterripple_startcol_b},
    {"waterripple_startcol_a", LC_AL_waterripple_startcol_a},
    {"waterripple_endcol_r", LC_AL_waterripple_endcol_r},
    {"waterripple_endcol_g", LC_AL_waterripple_endcol_g},
    {"waterripple_endcol_b", LC_AL_waterripple_endcol_b},
    {"waterripple_endcol_a", LC_AL_waterripple_endcol_a},
    {"waterripple_life", LC_AL_waterripple_life},
    {"cam_pullback_dist", LC_AL_cam_pullback_dist},
    {"cam_lateral_dist", LC_AL_cam_lateral_dist},
    {"cam_look_rot_mul", LC_AL_cam_look_rot_mul},
    {"cam_look_rot_mul_x", LC_AL_cam_look_rot_mul_x},
    {"cam_look_rot_mul_y", LC_AL_cam_look_rot_mul_y},
    {"campos_seek", LC_AL_campos_seek},
    {"camang_seek", LC_AL_camang_seek},
    {"shadowtype", LC_AL_shadowtype},
    {"shadow_type", LC_AL_shadowtype},
    {"music", LC_AL_music},
    {"music_other", LC_AL_music_other},
    {"sfx_ambient", LC_AL_sfx_ambient},
    {"conveyor", LC_AL_conveyor},
    {"char_clip_dist", LC_AL_char_clip_dist}};
// GLOBAL: LEGOBATMAN 0x00aca8ac
LEVELDATA *g_unk00aca8ac = 0;
// GLOBAL: LEGOBATMAN 0x00aca8b0
LEVELDATA *g_unk00aca8b0 = 0;
struct LEVELDATA_s;
// GLOBAL: LEGOBATMAN 0x00aca8b4
LEVELDATA_s *BatcaveLevelE = 0;
// GLOBAL: LEGOBATMAN 0x00aca8b8
LEVELDATA_s *BatcaveLevelA = 0;
// GLOBAL: LEGOBATMAN 0x00aca8bc
LEVELDATA_s *STATUS_LDATA = 0;
struct LEVELDATA_s;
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
// GLOBAL: LEGOBATMAN 0x00aca8d4
LEVELSPLINE *LevSplList = 0;
// GLOBAL: LEGOBATMAN 0x00aca8d8
i32 LEVELSPLINECOUNT = 0;

// FUNCTION: LEGOBATMAN 0x0060d0d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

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

i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

// GLOBAL: LEGOBATMAN 0x00aca8a4
extern i32 LEVELCOUNT;

// GLOBAL: LEGOBATMAN 0x00aca894
extern LEVELDATA *LDataList;
void GameDrawMenuEntry(struct menu_s *menu_, char *text);

// FUNCTION: LEGOBATMAN 0x0060d6c0
LEVELDATA *Level_FindByName(char *name, i32 *idx_out) {
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, name) == 0) {
      if (idx_out != 0) {
        *idx_out = i;
      }

      return &LDataList[i];
    }
  }

  if (idx_out != 0) {
    *idx_out = -1;
  }

  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060d730
LEVELDATA *Level_FindByFlags(u32 mask, u32 value, i32 *idx_out) {
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if ((LDataList[i].flags & mask) == value) {
      if (idx_out != 0) {
        *idx_out = i;
      }
      return &LDataList[i];
    }
  }

  if (idx_out != 0) {
    *idx_out = -1;
  }
  return 0;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
i32 NuFParPushCom2(nufpar_s *parser, void *a, void *b);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00aca828
extern LEVELDATA *levelconfig_ldata;
// GLOBAL: LEGOBATMAN 0x0096324c
extern nufpcomjmp_s LevelConfig_BeforeLoad_GenericKeywords[];

// from saga legoapi/world/level.cpp
// FUNCTION: LEGOBATMAN 0x0060d7a0
void Levels_FixUp(LEVELFIXUP *fixup) {
  if (fixup == NULL) {
    return;
  }
  for (; fixup->name != NULL; fixup++) {
    if (fixup->level == NULL || *fixup->level != NULL) {
      continue;
    }
    LEVELDATA *level = Level_FindByName(fixup->name, NULL);
    *fixup->level = level;
    if (level == NULL) {
      continue;
    }
    if (fixup->fns[0] != NULL) {
      level->fns[0] = fixup->fns[0];
    }
    if (fixup->fns[1] != NULL) {
      level->fns[1] = fixup->fns[1];
    }
    if (fixup->fns[2] != NULL) {
      level->fns[2] = fixup->fns[2];
    }
    if (fixup->fns[3] != NULL) {
      level->fns[3] = fixup->fns[3];
    }
    if (fixup->fns[4] != NULL) {
      level->fns[4] = fixup->fns[4];
    }
    if (fixup->fns[5] != NULL) {
      level->fns[5] = fixup->fns[5];
    }
    if (fixup->fns[6] != NULL) {
      level->fns[6] = fixup->fns[6];
    }
    if (fixup->fns[7] != NULL) {
      level->fns[7] = fixup->fns[7];
    }
    if (fixup->fns[8] != NULL) {
      level->fns[8] = fixup->fns[8];
    }
    if (fixup->fns[9] != NULL) {
      level->fns[9] = fixup->fns[9];
    }
  }
}

f32 NuFParGetFloat(NUFPAR *parser);

// GLOBAL: LEGOBATMAN 0x00963278
extern nufpcomjmp_s LevelConfig_AfterLoad_GenericKeywords[];

typedef struct LEVELOBJECT {
  u8 kind;
  u8 pad_01;
  u16 reflection;
  char *name;
} LEVELOBJECT;

// GLOBAL: LEGOBATMAN 0x00aca8e0
extern i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOBATMAN 0x00aca8ec
extern char *ExtraLevelObject_NameTable;
// GLOBAL: LEGOBATMAN 0x00aca8f4
extern i32 ExtraLevelObject_NameTableIndex;
// GLOBAL: LEGOBATMAN 0x00aca8f0
extern i32 ExtraLevelObject_NameTableSize;
// GLOBAL: LEGOBATMAN 0x00aca8dc
extern LEVELOBJECT *ObjTabList;
// GLOBAL: LEGOBATMAN 0x00aca8e8
extern i32 EXTRALEVELOBJECTCOUNT;

void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
// GLOBAL: LEGOBATMAN 0x00aca554
struct AREADATA_s;
extern AREADATA_s *ADataList;

struct LEVELSPLINE {
  struct nugscn_s **scene;
  const char *name;
  u16 min_points;
  u16 max_points;
  i16 level;
  i16 area;
};

extern LEVELSPLINE *LevSplList;
// GLOBAL: LEGOBATMAN 0x00aca8d8
extern i32 LEVELSPLINECOUNT;

// GLOBAL: LEGOBATMAN 0x00acb6bc
extern i32 RenderHubFromCutscenePlayer;

struct Unk60f100Mission;
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *ms);
nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// GLOBAL: LEGOBATMAN 0x00aa0568
extern char ConfigBuffer[];

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
i32 Text_StripComments(char *in, char *out, i32 flag);

int NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" i32 FindPlatInst(i32 instance);

// FUNCTION: LEGOBATMAN 0x0060d8b0
void LC_BL_mipmapmode(NUFPAR *parser) {
  levelconfig_ldata->mipmapmode = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d8d0
void LC_BL_fix_strobing_anims(NUFPAR *parser) {
  levelconfig_ldata->flags |= 0x100;
}

// FUNCTION: LEGOBATMAN 0x0060d8e0
void LC_BL_max_ter_groups(NUFPAR *parser) {
  levelconfig_ldata->max_ter_groups = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d900
void LC_BL_max_ter_platforms(NUFPAR *parser) {
  levelconfig_ldata->max_ter_platforms = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d920
void LevelConfig_BeforeLoad(LEVELDATA *level, char *buffer,
                            nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelbeforeload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_BeforeLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);
}

// FUNCTION: LEGOBATMAN 0x0060d9a0
void LC_AL_backr(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backr_top = levelconfig_ldata->backr_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060d9d0
void LC_AL_backg(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backg_top = levelconfig_ldata->backg_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060da00
void LC_AL_backb(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
  levelconfig_ldata->backb_top = levelconfig_ldata->backb_bottom;
}

// FUNCTION: LEGOBATMAN 0x0060da30
void LC_AL_backr_top(NUFPAR *parser) {
  levelconfig_ldata->backr_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da50
void LC_AL_backg_top(NUFPAR *parser) {
  levelconfig_ldata->backg_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da70
void LC_AL_backb_top(NUFPAR *parser) {
  levelconfig_ldata->backb_top = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060da90
void LC_AL_backr_bottom(NUFPAR *parser) {
  levelconfig_ldata->backr_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dab0
void LC_AL_backg_bottom(NUFPAR *parser) {
  levelconfig_ldata->backg_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dad0
void LC_AL_backb_bottom(NUFPAR *parser) {
  levelconfig_ldata->backb_bottom = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060daf0
void LC_AL_farclip_hack(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.1f)
    v = 0.1f;
  else if (v > 50.0f)
    v = 50.0f;
  levelconfig_ldata->farclip_hack = v;
}

// FUNCTION: LEGOBATMAN 0x0060db70
void LC_AL_farclip(NUFPAR *parser) {
  i32 v = NuFParGetInt(parser);
  if (v < 10)
    v = 10;
  else if (v > 20000)
    v = 20000;
  levelconfig_ldata->farclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060dbb0
void LC_AL_nearclip(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.001f)
    v = 0.001f;
  else if (v > 1.0f)
    v = 1.0f;
  levelconfig_ldata->nearclip = v;
}

// FUNCTION: LEGOBATMAN 0x0060dc20
void LC_AL_hover_height(NUFPAR *parser) {
  levelconfig_ldata->hover_height = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc40
void LC_AL_blobshadow_alpha(NUFPAR *parser) {
  levelconfig_ldata->blobshadow_alpha = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc60
void LC_AL_blobshadow_fadenear(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_near = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dc80
void LC_AL_blobshadow_fadefar(NUFPAR *parser) {
  levelconfig_ldata->blob_shadow_fade_far = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dca0
void LC_AL_reflect_range(NUFPAR *parser) {
  levelconfig_ldata->reflect_range = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dcc0
void LC_AL_reflect_y(NUFPAR *parser) {
  levelconfig_ldata->reflect_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060dce0
static void LC_AL_SetFlags(NUFPAR *parser, u32 flag) {
  levelconfig_ldata->flags |= flag;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    levelconfig_ldata->flags &= ~flag;
}

// FUNCTION: LEGOBATMAN 0x0060dd20
void LC_AL_metal(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x1000); }

// FUNCTION: LEGOBATMAN 0x0060dd70
void LC_AL_in_space(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x40000); }

// FUNCTION: LEGOBATMAN 0x0060ddc0
void LC_AL_override_nopickupgravity(NUFPAR *parser) {
  LC_AL_SetFlags(parser, 0x400000);
}

// FUNCTION: LEGOBATMAN 0x0060de10
void LC_AL_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags &= ~0x800000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags |= 0x800000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060de70
void LC_AL_underwater_hidden_icons(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "on") == 0) {
      levelconfig_ldata->flags |= 0x10000000;
      return;
    }
    if (NuStrICmp(parser->word_buf, "off") == 0)
      levelconfig_ldata->flags &= ~0x10000000;
  }
}

// FUNCTION: LEGOBATMAN 0x0060ded0
void LC_AL_pickups_to_panel(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x80000); }

// FUNCTION: LEGOBATMAN 0x0060df20
void LC_AL_forget_takeovers(NUFPAR *parser) {
  LC_AL_SetFlags(parser, 0x100000);
}

// FUNCTION: LEGOBATMAN 0x0060df70
void LC_AL_narrow_socks(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x200000); }

// FUNCTION: LEGOBATMAN 0x0060dfc0
void LC_AL_camera_rain(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x4000); }

// FUNCTION: LEGOBATMAN 0x0060e010
void LC_AL_terrain_rain(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x8000); }

// FUNCTION: LEGOBATMAN 0x0060e060
void LC_AL_double_score(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x800); }

// FUNCTION: LEGOBATMAN 0x0060e0b0
void LC_AL_flat_terrain(NUFPAR *parser) { LC_AL_SetFlags(parser, 0x10); }

// FUNCTION: LEGOBATMAN 0x0060e0f0
void LC_AL_cam_tilt(NUFPAR *parser) {
  levelconfig_ldata->cam_tilt = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e110
void LC_AL_raycaststep(NUFPAR *parser) {
  levelconfig_ldata->raycaststep = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e130
void LC_AL_plat_scan_dist(NUFPAR *parser) {
  levelconfig_ldata->plat_scan_dist = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e150
void LC_AL_waterripple_startcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e170
void LC_AL_waterripple_startcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e190
void LC_AL_waterripple_startcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1b0
void LC_AL_waterripple_startcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_startcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1d0
void LC_AL_waterripple_endcol_r(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_r = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e1f0
void LC_AL_waterripple_endcol_g(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_g = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e210
void LC_AL_waterripple_endcol_b(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_b = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e230
void LC_AL_waterripple_endcol_a(NUFPAR *parser) {
  levelconfig_ldata->waterripple_endcol_a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e250
void LC_AL_waterripple_life(NUFPAR *parser) {
  levelconfig_ldata->waterripple_life = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e270
void LC_AL_cam_pullback_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_pullback_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e2c0
void LC_AL_cam_lateral_dist(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  if (v < 0.0f)
    v = 0.0f;
  levelconfig_ldata->cam_lateral_dist = v;
}

// FUNCTION: LEGOBATMAN 0x0060e310
void LC_AL_cam_look_rot_mul(NUFPAR *parser) {
  f32 v = NuFParGetFloat(parser);
  levelconfig_ldata->cam_look_rot_mul_y = v;
  levelconfig_ldata->cam_look_rot_mul_x = v;
}

// FUNCTION: LEGOBATMAN 0x0060e340
void LC_AL_cam_look_rot_mul_x(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_x = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e360
void LC_AL_cam_look_rot_mul_y(NUFPAR *parser) {
  levelconfig_ldata->cam_look_rot_mul_y = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e380
void LC_AL_campos_seek(NUFPAR *parser) {
  levelconfig_ldata->campos_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3a0
void LC_AL_camang_seek(NUFPAR *parser) {
  levelconfig_ldata->camang_seek = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e3c0
void LC_AL_shadowtype(NUFPAR *parser) {
  levelconfig_ldata->shadowtype = NuFParGetInt(parser);
}

i32 GetSfxId(const char *name);

// FUNCTION: LEGOBATMAN 0x0060e3e0
void LC_AL_music(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][0] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][0] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][0] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e460
void LC_AL_music_other(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    levelconfig_ldata->music_tracks[0][1] =
        music_man.GetTrackHandle(1, parser->word_buf);
    levelconfig_ldata->music_tracks[1][1] =
        music_man.GetTrackHandle(2, parser->word_buf);
    levelconfig_ldata->music_tracks[2][1] =
        music_man.GetTrackHandle(0x20, parser->word_buf);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e4e0
void LC_AL_sfx_ambient(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    levelconfig_ldata->sfx_ambient = GetSfxId(parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x0060e510
void LC_AL_conveyor(NUFPAR *fp) {
  while (NuFParGetWord(fp) != 0) {
    if (NuStrICmp(fp->word_buf, "xspeed") == 0) {
      levelconfig_ldata->conveyor_x_speed = NuFParGetFloat(fp);
    } else if (NuStrICmp(fp->word_buf, "zspeed") == 0) {
      levelconfig_ldata->conveyor_z_speed = NuFParGetFloat(fp);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060e590
void LC_AL_char_clip_dist(NUFPAR *parser) {
  levelconfig_ldata->char_clip_dist = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x0060e5b0
void LevelConfig_AfterLoad(LEVELDATA *level, char *buffer,
                           nufpcomjmp_s *keywords) {
  NUFPAR *parser = NuFParCreateMem("levelafterload", buffer, 0xffff);
  if (parser == 0) {
    return;
  }

  levelconfig_ldata = level;
  NuFParPushCom2(parser, LevelConfig_AfterLoad_GenericKeywords, keywords);
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      NuFParInterpretWord(parser);
    }
  }
  NuFParDestroy(parser);

  if (level->blob_shadow_fade_near > level->blob_shadow_fade_far) {
    level->blob_shadow_fade_near = level->blob_shadow_fade_far;
  }
  level->flags |= 1;
}

// FUNCTION: LEGOBATMAN 0x0060e640
void LevelSplines_InitForGame(LEVELSPLINE *splines) {
  LevSplList = splines;
  LEVELSPLINECOUNT = 0;

  if (splines == 0) {
    return;
  }

  for (LEVELSPLINE *spline = splines; spline->name != 0; ++spline) {
    if (levspl_i_start == -1 && NuStrICmp(spline->name, "start") == 0) {
      levspl_i_start = LEVELSPLINECOUNT;
    } else if (levspl_i_startcam == -1 &&
               NuStrICmp(spline->name, "start_cam") == 0) {
      levspl_i_startcam = LEVELSPLINECOUNT;
    }
    ++LEVELSPLINECOUNT;
  }
}

// from saga legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060e6d0
void LevelSplines_InitForLevel(WORLDINFO_s *world) {
  char name[64];
  i32 i;
  u32 size;

  world->buf104.addr = (world->buf104.addr + 3u) & ~3u;
  world->camera_splines = (nugspline_s **)world->buf104.void_ptr;
  size = LEVELSPLINECOUNT * sizeof(*world->camera_splines);
  world->buf104.addr += size;
  memset(world->camera_splines, 0, size);
  if (LevSplList == NULL) {
    return;
  }
  for (i = 0; i < LEVELSPLINECOUNT; ++i) {
    nugscn_s *scene;
    nugspline_s *spline;
    if ((LevSplList[i].area != -1 && world->i124 != LevSplList[i].area) ||
        (LevSplList[i].level != -1 &&
         world->level_idx != LevSplList[i].level)) {
      continue;
    }
    scene =
        *(LevSplList[i].scene != NULL ? LevSplList[i].scene : &world->scn140);
    if (scene != NULL) {
      world->camera_splines[i] =
          (nugspline_s *)edSpline_SplineFind(world, (char *)LevSplList[i].name);
      if (world->camera_splines[i] != NULL) {
        if (LevSplList[i].min_points > 0 &&
            world->camera_splines[i]->length < LevSplList[i].min_points) {
          world->camera_splines[i] = NULL;
        } else if (LevSplList[i].max_points > 0 &&
                   LevSplList[i].max_points >= LevSplList[i].min_points &&
                   world->camera_splines[i]->length >
                       LevSplList[i].max_points) {
          world->camera_splines[i] = NULL;
        }
      }
    }
    if (levspl_i_start != -1) {
      name[0] = '\0';
      if ((Unk60f100Mission *)Mission_Active(NULL) != NULL) {
        NuStrCpy(name, "bounty_start");
      } else if (world->i124 != -1 && (ADataList[world->i124].flags & 0x40) &&
                 RenderHubFromCutscenePlayer != 0) {
        NuStrCpy(name, "shop_start");
      }
      if (name[0] != '\0') {
        spline = NuSplineFind(scene, name);
        if (spline != NULL && spline->length >= 2) {
          world->camera_splines[levspl_i_start] = spline;
          if (levspl_i_startcam != -1) {
            world->camera_splines[levspl_i_startcam] = NULL;
          }
        }
      }
    }
  }
}
