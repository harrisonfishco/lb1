// batman/unk_0060d0d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/area_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/fadesys_unk.h"
#include "../gameapi/streamstate_unk.h"
#include "../gameapi/timer_unk.h"
#include "../gameapi/unk_0060f560.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "credits_unk.h"
#include "leveldata_unk.h"
#include "nufpjmp_unk.h"
#include "unk_00431950.h"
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

  world->buffer_ptr.addr = (world->buffer_ptr.addr + 3u) & ~3u;
  world->camera_splines = (nugspline_s **)world->buffer_ptr.void_ptr;
  size = LEVELSPLINECOUNT * sizeof(*world->camera_splines);
  world->buffer_ptr.addr += size;
  memset(world->camera_splines, 0, size);
  if (LevSplList == NULL) {
    return;
  }
  for (i = 0; i < LEVELSPLINECOUNT; ++i) {
    nugscn_s *scene;
    nugspline_s *spline;
    if ((LevSplList[i].area != -1 && world->area_index != LevSplList[i].area) ||
        (LevSplList[i].level != -1 &&
         world->level_idx != LevSplList[i].level)) {
      continue;
    }
    scene = *(LevSplList[i].scene != NULL ? LevSplList[i].scene
                                          : &world->current_gscn);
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
      } else if (world->area_index != -1 &&
                 (ADataList[world->area_index].flags & 0x40) &&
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

// GLOBAL: LEGOBATMAN 0x00963450
f32 g_unk00963450 = -0.745f;
// GLOBAL: LEGOBATMAN 0x00963454
f32 g_unk00963454 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00963458
f32 g_unk00963458 = 1.0f;
// GLOBAL: LEGOBATMAN 0x0096345c
f32 g_unk0096345c = 1.0f;
// GLOBAL: LEGOBATMAN 0x00aca90c
Unk60f560Entry *g_unk00aca90c = 0;
i32 GetMenuID();
struct Unk60f560Obj {
  char pad0[0x12c];
  char *f12c;
  char *f130;
};
extern char **TTab;
extern i16 *g_unk00a9581c;

static __forceinline char *Unk60f560Find(Unk60f560Obj *obj) {
  Unk60f560Entry *e = g_unk00aca90c;
  if (e) {
    if (((i8 *)GameCam)[1] >= 0 && ((i8 *)GameCam)[1] < 32) {
      u32 bit = 1 << ((i8 *)GameCam)[1];
      for (; e->key; e++) {
        if (*(i32 *)&obj->f12c == *e->key && (e->mask & bit) &&
            (i16)e->idx != -1 &&
            (!(u16 *)g_unk00a9581c || e->idx != *(u16 *)g_unk00a9581c) &&
            TTab[(i16)e->idx] != 0)
          return TTab[(i16)e->idx];
      }
    }
  }
  return 0;
}
char *FUN_0060f560(Unk60f560Obj *obj);

extern f32 g_unk00aca890;
extern LEVELDATA_s *TITLES_LDATA;
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// FUNCTION: LEGOBATMAN 0x0060ee60
void Level_LoadConfigFile(WORLDINFO_s *world) {
  char name[128];

  ConfigBuffer[0] = '\0';
  NuSPrintf(name, "%s.txt", world->config_file);

  world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
  i32 bytesRead = NuFileLoadBuffer(name, world->buffer_ptr.void_ptr, 0x10000);
  world->config_count = bytesRead;
  if (bytesRead > 0) {
    ((char *)world->buffer_ptr.void_ptr)[bytesRead] = '\0';
    bytesRead =
        Text_StripComments((char *)world->buffer_ptr.void_ptr, ConfigBuffer, 1);
    world->config_count = bytesRead;
  }
}

struct Unk0060efa0Vt {
  char pad0[0x80];
  void (*callback)(void *);
};
struct Unk0060efa0Obj {
  char pad0[0x12c];
  Unk0060efa0Vt *vt;
};

extern f32 DoubleScoreTime;
extern i32 g_unk00aca418;
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
u64 Cheats_CheckFlags(u64 flags);

struct Unk0060ef10Vt {
  char pad0[0x78];
  void (*callback)(void *);
};
struct Unk0060ef10Obj {
  char pad0[0x12c];
  Unk0060ef10Vt *vt;
};
// FUNCTION: LEGOBATMAN 0x0060ef10
void FUN_0060ef10(Unk0060ef10Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
  if (DoubleScoreTime > 0.0f) {
    i32 a = (i32)(GameTimer.time_elapsed * 2.0);
    i32 b = (i32)(GameTimer.last_time_elapsed * 2.0);
    if (a != b) {
      GameAudio_PlaySfxAndSetVolume(0x48, 0, DoubleScoreTime);
    }
  }
  if (g_unk00aca418 == 0 && Cheats_CheckFlags(0x2000) != 0) {
    g_unk00aca418 = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0060efa0
void FUN_0060efa0(Unk0060efa0Obj *obj) {
  void (*cb)(void *) = obj->vt->callback;
  if (cb != NULL) {
    cb(obj);
  }
}

extern i32 g_unk00ab39e0;
// GLOBAL: LEGOBATMAN 0x00aca89c
extern LEVELDATA *NewLData;
// FUNCTION: LEGOBATMAN 0x0060efc0
void GoToNewLevel(i32 level_index) {
  NewLData = &LDataList[level_index];
  if (g_unk00ab39d0.current != -1) {
    g_unk00ab39e0 = 1;
  }
}

extern i32 g_unk00a97d5c;
extern i32 FreePlay;
LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *indexDest);

// FUNCTION: LEGOBATMAN 0x0060eff0
void CompleteLevel(WORLDINFO_s *world) {
  LEVELDATA *level;

  level = NewLData;
  g_unk00a97d5c = 1;
  if (level == NULL || ((level->flags & 0xe0) != 0 && FreePlay != 0)) {
    level = Area_FindStatusLevel(world->area, NULL);
    NewLData = level;
  }
  if (g_unk00ab39d0.current != -1) {
    g_unk00ab39e0 = 1;
  }
}

// GLOBAL: LEGOBATMAN 0x00acb710
extern GameObject_s *g_unk00acb710; // CutDeadVehiclePlayer
// GLOBAL: LEGOBATMAN 0x00ab089c
extern u32 ResetBits;
// GLOBAL: LEGOBATMAN 0x00ab3980
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x00ab3984
extern GameObject_s *player2;
// GLOBAL: LEGOBATMAN 0x009c5a5c
extern i32 g_unk009c5a5c;
// GLOBAL: LEGOBATMAN 0x009c5a58
extern i32 g_unk009c5a58;
// GLOBAL: LEGOBATMAN 0x009652c4
extern i32 pickup_gizmotype_id;
void *NewCutScene(void *info, struct cutsys_s *system, char *name);
void NewGameMode();
void GizmoTypeStoreProgress(GIZMOSYS_s *gizmo_sys, void *world,
                            i32 progress_index, i32 type_id, char *name);

// FUNCTION: LEGOBATMAN 0x0060f050
void FUN_0060f050(WORLDINFO_s *world, char *cutscene) {
  g_unk00acb710 = NULL;
  if (world != NULL && ((void *(*)(void *, void *, char *, i32))NewCutScene)(
                           NULL, world->cutscene_sys, cutscene, 0) != NULL) {
    ResetBits |= 7;
    if (player != NULL && ((u8 *)player)[0x257] != 0) {
      g_unk00acb710 = player;
    } else if (player2 != NULL && ((u8 *)player2)[0x257] != 0) {
      g_unk00acb710 = player2;
    }
    g_unk009c5a5c = 1;
  } else {
    NewGameMode();
    ResetBits |= 0x17;
    g_unk009c5a58 = 1;
    g_unk00a97d5c = 1;
    GizmoTypeStoreProgress(WORLD->gizmo_sys, WORLD,
                           ((i8 *)WORLD->current_level)[0xd8],
                           pickup_gizmotype_id, NULL);
  }
}

struct Unk5dfbd0;
Unk5dfbd0 *FUN_005dfbd0(i32 id);
// GLOBAL: LEGOBATMAN 0x00aca880
extern i32 g_unk00aca880[4];
// GLOBAL: LEGOBATMAN 0x00aca840
extern f32 LevTime[16];
extern f32 FRAMETIME;

struct Unk60f100Mission {
  char pad0[0x12];
  i8 v;
};
// GLOBAL: LEGOBATMAN 0x00ac6f40
extern void (*g_unk00ac6f40)(void);
extern i32 g_unk00ab39e4;
extern i32 g_unk009cae34;
// GLOBAL: LEGOBATMAN 0x00aca900
extern i32 g_unk00aca900;
extern i32 SuperStory;
extern i32 SuperStoryEpisode;
// GLOBAL: LEGOBATMAN 0x0096389c
extern i32 hub_from_superstory;
// GLOBAL: LEGOBATMAN 0x009638a0
extern i32 g_unk009638a0;
// GLOBAL: LEGOBATMAN 0x00aca8a0
extern LEVELDATA *PrevLevelData;
void Unk_00719d90Set(i32 v);
void Door_Reset();

// FUNCTION: LEGOBATMAN 0x0060f100
void FUN_0060f100(LEVELDATA *cur, i32 b, i32 c, i32 d) {
  if (g_unk00ac6f40 != NULL) {
    g_unk00ac6f40();
  }
  if (g_unk00ab39e4 == 0) {
    Unk_00719d90Set(1);
    g_unk00ab39d0.abort = 1;
    g_unk00ab39e4 = 1;
  }
  Door_Reset();
  NewLData = cur;
  g_unk009cae34 = 1;
  g_unk00963274 = b;
  g_unk00aca900 = c;
  (*(i32 *)&PrevLevelData) = 0;
  if (WORLD->area == NULL || !(WORLD->area->flags & 0x40)) {
    if (SuperStory != 0) {
      hub_from_superstory = SuperStoryEpisode;
    } else {
      Unk60f100Mission *m = (Unk60f100Mission *)Mission_Active(NULL);
      if (m != NULL && NewLData != NULL &&
          (*(u32 *)((u8 *)NewLData + 0x64) & 0x1000000)) {
        g_unk009638a0 = m->v;
      }
    }
  }
}

i32 Players_AveragePos(struct nuvec_s *position,
                       struct SOCKPOSITION_s *socket_position);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
extern u8 *FindDoorEntry_00615490(WORLDINFO_s *world, i32 a, i32 b,
                                  nuvec_s *pos);
extern i32 g_unk009608a0;

// FUNCTION: LEGOBATMAN 0x0060f1d0
void LevelStreaming_DoorOverride(WORLDINFO_s *world, LEVELDATA_s *level,
                                 f32 radius, f32 *distance) {
  nuvec_s position;
  if (level != NULL && Players_AveragePos(&position, NULL) != 0) {
    u8 *door = (u8 *)FindDoorEntry_00615490(
        world, -1, *(i16 *)((u8 *)level + 0x62), &position);
    if (door != NULL) {
      f32 distance_squared =
          NuVecDistSqr(&position, (nuvec_s *)(door + 0xd4), NULL);
      if (distance_squared < radius * radius) {
        g_unk009608a0 = *(i16 *)((u8 *)level + 0x62);
        if (distance != NULL) {
          *distance = NuFsqrt(distance_squared);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f270
i32 FUN_0060f270(void) {
  i32 n = 0;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      if (*(LEVELDATA **)((u8 *)WORLD + 0x12c) == &LDataList[i]) {
        return n;
      }
      n++;
    }
  }
  return -1;
}

struct Unk0060f2c0Menu {
  u8 pad00[0x34];
  i32 index; // 0x34
  u8 pad38[0x64 - 0x38];
  i32 i64; // 0x64
  i32 i68; // 0x68
};

typedef void (*LoadLevelFn0060f2c0)(LEVELDATA *, i32, i32, i32);
void BackupMenu(void);

// FUNCTION: LEGOBATMAN 0x0060f2c0
void FUN_0060f2c0(Unk0060f2c0Menu *menu) {
  if (menu->i64 != 0) {
    i32 n = 0;
    for (i32 i = 0; i < LEVELCOUNT; i++) {
      if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
        if (n == menu->index) {
          ((LoadLevelFn0060f2c0)FUN_0060f100)(&LDataList[i], -1, -1, 1);
          return;
        }
        n++;
      }
    }
  } else if (menu->i68 != 0) {
    BackupMenu();
  }
}

struct Unk0060f330Menu {
  u8 pad0[0xa];
  i16 s0a; // 0x0a
  u8 padc[2];
  i16 s0e; // 0x0e
  u8 pad10[2];
  i16 s12; // 0x12
  u8 pad14[0x90 - 0x14];
  f32 f90; // 0x90
  f32 draw_x;
  f32 f98; // 0x98
  u8 pad9c[0xa4 - 0x9c];
  f32 fa4; // 0xa4
};
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;

// FUNCTION: LEGOBATMAN 0x0060f330
void FUN_0060f330(Unk0060f330Menu *menu) {
  char buf[0x100];
  menu->f90 = g_unk009630d0;
  menu->fa4 = (f32)(menu->s12 - menu->s0e) * MENUDY * menu->f90 * 0.5;
  menu->f98 = (f32)(-menu->s0a) * MENUDY * menu->f90;
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (*(i8 *)((u8 *)&LDataList[i] + 0xab) == -1) {
      dme_sy = menu->f90;
      NuStrCpy(buf, LDataList[i].name);
      GameDrawMenuEntry((struct menu_s *)menu, buf);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f420
static i32 FUN_0060f420(i32 id, f32 t, i32 idx) {
  switch (((u8 *)g_unk00aca880)[idx]) {
  case 1: {
    f32 ft = FRAMETIME;
    LevTime[0] = LevTime[0] + ft;
    if (LevTime[0] >= t) {
      goto done;
    }
    return 0;
  }
  case 0:
    if (FUN_005dfbd0(id) != 0) {
      if (t <= 0.0f) {
      done:
        ((u8 *)g_unk00aca880)[idx] = 2;
        return 1;
      }
      ((u8 *)g_unk00aca880)[idx] = 1;
    }
    break;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f490
void FUN_0060f490(i32 id, i32 idx, f32 t) {
  if (FUN_0060f420(id, t, idx)) {
    CompleteLevel(WORLD);
  }
}

// FUNCTION: LEGOBATMAN 0x0060f4c0
void FUN_0060f4c0(i32 id, i32 idx, f32 t, i32 level) {
  if (FUN_0060f420(id, t, idx)) {
    NewLData = &LDataList[level];
    if (g_unk00ab39d0.current != -1) {
      g_unk00ab39e0 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f510
i32 FUN_0060f510(i32 id, i32 idx, f32 t, char *name) {
  if (FUN_0060f420(id, t, idx)) {
    ((void *(*)(void *, void *, char *, i32))NewCutScene)(
        NULL, WORLD->cutscene_sys, name, 1);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060f560
char *FUN_0060f560(Unk60f560Obj *obj) {
  char *r = Unk60f560Find(obj);
  if (r)
    return r;
  char *o = obj->f12c;
  u16 i = *(u16 *)(o + 0x60);
  if (i == 0xffff || ((u16 *)g_unk00a9581c && i == *(u16 *)g_unk00a9581c) ||
      TTab[(i16)i] == 0) {
    if (obj->f130) {
      u16 j = *(u16 *)(obj->f130 + 0x78);
      if (j != 0xffff &&
          (!(u16 *)g_unk00a9581c || j != *(u16 *)g_unk00a9581c) &&
          TTab[(i16)j] != 0)
        return TTab[(i16)j];
    }
    return o + 0x40;
  }
  return TTab[(i16)i];
}

// FUNCTION: LEGOBATMAN 0x0060f640
void FUN_0060f640(void) {
  GetMenuID();
  if (g_unk00aca890 > 0.0f) {
    if ((*(u8 *)(((Unk60f560Obj *)WORLD)->f12c + 0x64) & 0xe0) == 0 &&
        ((Unk60f560Obj *)WORLD)->f12c != ((char *)TITLES_LDATA) &&
        ((Unk60f560Obj *)WORLD)->f12c != (char *)CREDITS_LDATA) {
      char *text = FUN_0060f560((Unk60f560Obj *)WORLD);
      if (text != 0) {
        f32 s = NuSinApprox((i32)(g_unk00aca890 * 16384.0));
        if (FadeSys.fade > 0.0f) {
          s = (f32)((1.0 - (FadeSys.fade - 0.0)) * s);
        }
        u8 alpha = (u8)(s * 64.0);
        SmartTextEx(text, 0.0f, g_unk00963450, 1.0f,
                    g_unk00963454 * g_unk00963458, g_unk00963454, g_unk00963454,
                    0, 0xff, 0xff, 0xff, g_unk0096345c, 1, 0, 0, alpha);
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00aca950
LEVELDATA_s *Chapter1IntroALevel = 0;
extern LEVELDATA *g_unk00aca8ac;
// GLOBAL: LEGOBATMAN 0x00aca954
LEVELDATA_s *GothamStreetsIntroLevel = 0;

extern i32 g_unk009686d4;
// GLOBAL: LEGOBATMAN 0x00936e80
extern Trailer004b01d0 g_unk00936e80[];
void FUN_006748a0(const char *name, char *bik, char *sub);
i32 NuFileExists(char *name);

// GLOBAL: LEGOBATMAN 0x00aca910
char g_unk00aca910[64] = {0};

// FUNCTION: LEGOBATMAN 0x0060f790
i32 FUN_0060f790(void) {
  if (g_unk00aca910[0] == '\0') {
    return -1;
  }
  for (i32 i = 0; i < LEVELCOUNT; i++) {
    if (NuStrICmp(LDataList[i].name, g_unk00aca910) == 0) {
      return i;
    }
  }
  for (i32 j = 0; j < LEVELCOUNT; j++) {
    if (NuStrIStr(LDataList[j].name, g_unk00aca910) != NULL) {
      return j;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060f830
void FUN_0060f830() {
  char buf[128];
  i32 v = (i32)Chapter1IntroALevel;
  if (v == 0) {
    v = (i32)BatcaveLevelE;
  }
  NewLData = g_unk00aca8ac;
  if (v != 0 && g_unk00936e80[2].name != 0) {
    FUN_006748a0(g_unk00936e80[2].name, buf, 0);
    if (NuFileExists(buf) != 0) {
      NewLData = (LEVELDATA *)v;
      g_unk009686d4 = 2;
      (*(i32 *)&PrevLevelData) = (i32)GothamStreetsIntroLevel;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060f8c0
void Unk_0060f8c0(void) {}

// FUNCTION: LEGOBATMAN 0x0060f8d0
void Unk_0060f8d0(char *unused) {}

#include "../nu2api/nu3d/nuhspecial.h"

struct LEVELOBJECT;
struct SC_LEVELSAVE;
// GLOBAL: LEGOBATMAN 0x00963198
extern i32 LEVOBJREF_FIRSTOBJ;
// GLOBAL: LEGOBATMAN 0x0096319c
extern i32 LEVOBJREF_LASTOBJ;
// GLOBAL: LEGOBATMAN 0x009631a0
extern i32 LEVOBJREF_FIRSTREFOBJ;
// GLOBAL: LEGOBATMAN 0x009631a4
extern i32 LEVOBJREF_LASTREFOBJ;

// GLOBAL: LEGOBATMAN 0x00aca8dc
LEVELOBJECT *ObjTabList = 0;
// GLOBAL: LEGOBATMAN 0x00aca8e0
i32 LEVELOBJECTCOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00aca8e4
static i32 LEVELOBJECTMAX = 0;
// GLOBAL: LEGOBATMAN 0x00aca8e8
i32 EXTRALEVELOBJECTCOUNT = 0;
// GLOBAL: LEGOBATMAN 0x00aca8ec
char *ExtraLevelObject_NameTable = 0;
// GLOBAL: LEGOBATMAN 0x00aca8f0
i32 ExtraLevelObject_NameTableSize = 0;
// GLOBAL: LEGOBATMAN 0x00aca8f4
i32 ExtraLevelObject_NameTableIndex = 0;
// GLOBAL: LEGOBATMAN 0x00aca8f8
i32 g_unk00aca8f8 = 0;
// GLOBAL: LEGOBATMAN 0x00aca8fc
SC_LEVELSAVE *g_unk00aca8fc = 0;
// GLOBAL: LEGOBATMAN 0x00aca900
i32 g_unk00aca900 = 0;
// GLOBAL: LEGOBATMAN 0x00aca904
i32 dat_00aca904 = 0;
// GLOBAL: LEGOBATMAN 0x00aca908
i32 g_unk00aca908 = 0;

struct LevelObjectDef0060ea60 {
  i8 kind;
  char *name;
};

struct LevelObject0060ea60 {
  nuhspecial_s special;
  char pad0c[2];
  u8 active;
  char pad0f;
};

struct AreaData0060ea60 {
  char pad0[0x7c];
  u32 flags;
};

struct World0060ea60 {
  char pad0[0x104];
  u32 giz_buffer; // 0x104
  char pad108[0x130 - 0x108];
  AreaData0060ea60 *area; // 0x130
  char pad134[0x140 - 0x134];
  nugscn_s *gscn; // 0x140
  char pad144[0x2978 - 0x144];
  nugscn_s *icons_gscn; // 0x2978
  char pad297c[0x2b04 - 0x297c];
  LevelObject0060ea60 *lev_objs; // 0x2b04
};
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *area_scene;
// GLOBAL: LEGOBATMAN 0x00a958cc
extern nugscn_s *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00a958b4
extern nugscn_s *g_unk00a958b4;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern nugscn_s *vehicle_scene;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

nugscn_s *IconScene_FindById(i32 id);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

// FUNCTION: LEGOBATMAN 0x0060e8e0
// LEVELOBJECTMAX is a file static (Mac: local bss); as an extern its store
// was scheduled the same wherever it stood.
void LevelObjects_InitForGame(LEVELOBJECT *tab, VARIPTR *buf, VARIPTR *buf_end,
                              i32 max, i32 name_table_size) {
  LEVOBJREF_FIRSTOBJ = -1;
  LEVOBJREF_LASTOBJ = -1;
  LEVOBJREF_FIRSTREFOBJ = -1;
  LEVOBJREF_LASTREFOBJ = -1;
  LEVELOBJECTMAX = max;
  ObjTabList = tab;
  LEVELOBJECTCOUNT = 0;

  for (; tab->kind != 0xff; ++tab, ++LEVELOBJECTCOUNT) {
    if (tab->reflection == 1) {
      LEVOBJREF_LASTOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTOBJ == -1) {
        LEVOBJREF_FIRSTOBJ = LEVELOBJECTCOUNT;
      }
    }
    if (tab->reflection == 2) {
      LEVOBJREF_LASTREFOBJ = LEVELOBJECTCOUNT;
      if (LEVOBJREF_FIRSTREFOBJ == -1) {
        LEVOBJREF_FIRSTREFOBJ = LEVELOBJECTCOUNT;
      }
    }
  }

  const i32 object_range = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ;
  const i32 reflection_range = LEVOBJREF_LASTREFOBJ - LEVOBJREF_FIRSTREFOBJ;
  if (reflection_range < object_range) {
    LEVOBJREF_LASTOBJ = LEVOBJREF_FIRSTOBJ + reflection_range;
  } else if (reflection_range > object_range) {
    LEVOBJREF_LASTREFOBJ = LEVOBJREF_FIRSTREFOBJ + object_range;
  }

  if (name_table_size > 0) {
    u8 *table = buf->u8_ptr;
    ExtraLevelObject_NameTable = (char *)table;
    table += name_table_size;
    buf->u8_ptr = table;
    if (table < buf_end->u8_ptr) {
      ExtraLevelObject_NameTableSize = name_table_size;
      return;
    }
    ExtraLevelObject_NameTableSize = name_table_size;
    Unk_0060d010(name_table_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0060e9c0
i32 LevelObject_AddExtra(char *name, i32 kind) {
  if (LEVELOBJECTCOUNT >= LEVELOBJECTMAX)
    return 0;
  if (ExtraLevelObject_NameTable == 0)
    return 0;
  i32 nameLen = NuStrLen(name);
  i32 index = ExtraLevelObject_NameTableIndex;
  if (index + nameLen + 1 >= ExtraLevelObject_NameTableSize)
    return 0;
  ObjTabList[LEVELOBJECTCOUNT].kind = (u8)kind;
  char *nameDest = ExtraLevelObject_NameTable + index;
  ObjTabList[LEVELOBJECTCOUNT].name = nameDest;
  LEVELOBJECTCOUNT++;
  EXTRALEVELOBJECTCOUNT++;
  NuStrCpy(nameDest, name);
  ExtraLevelObject_NameTableIndex += nameLen + 1;
  return 1;
}

// from saga legoapi/items/objects/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x0060ea60
void LevelObjects_InitForLevel(World0060ea60 *world) {
  world->giz_buffer = (world->giz_buffer + 3) & ~3;
  world->lev_objs = (LevelObject0060ea60 *)world->giz_buffer;
  u32 size = LEVELOBJECTCOUNT * sizeof(LevelObject0060ea60);
  world->giz_buffer += size;
  memset(world->lev_objs, 0, size);

  if ((LevelObjectDef0060ea60 *)ObjTabList == 0) {
    return;
  }

  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (((LevelObjectDef0060ea60 *)ObjTabList)[i].name != 0) {
      nugscn_s *scene;
      i32 overridden = 0;
      i32 found = 0;
      i32 id;
      switch (((LevelObjectDef0060ea60 *)ObjTabList)[i].kind) {
      case 1:
        scene = world->gscn;
        break;
      case 2:
        scene = area_scene != 0 ? area_scene : world->gscn;
        break;
      case 3:
        for (id = 0; !found && id < CHARCOUNT; ++id) {
          scene = IconScene_FindById(id);
          if (scene != 0 &&
              NuSpecialFind(scene, &world->lev_objs[i].special,
                            ((LevelObjectDef0060ea60 *)ObjTabList)[i].name,
                            1) != 0) {
            found = 1;
          }
        }
        if (found) {
          goto resolved;
        }
        scene = big_icon_scene != 0 ? big_icon_scene : world->icons_gscn;
        break;
      case 4:
        scene = g_unk00a958b4;
        break;
      case 5:
        scene = vehicle_scene;
        break;
      default:
        if (area_scene != 0 && world->area != 0 &&
            (world->area->flags & 0x400) != 0) {
          scene = area_scene;
          overridden = 1;
        } else {
          scene = things_scene;
        }
        break;
      }

      if (scene != 0) {
        if (NuSpecialFind(scene, &world->lev_objs[i].special,
                          ((LevelObjectDef0060ea60 *)ObjTabList)[i].name,
                          1) == 0 &&
            overridden) {
          NuSpecialFind(things_scene, &world->lev_objs[i].special,
                        ((LevelObjectDef0060ea60 *)ObjTabList)[i].name, 1);
        }
      resolved:
        world->lev_objs[i].active =
            (u8)NuSpecialExistsFn(&world->lev_objs[i].special);
        if (world->lev_objs[i].active != 0) {
          NuSpecialSetVisibility(&world->lev_objs[i].special, 0);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060ec80
i32 LevelObject_FindIndexFromName(char *name) {
  if (ObjTabList == 0)
    return -1;
  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0060ecd0
void LevObj_FixUpPlatIDs(WORLDINFO_s *scene) {
  i32 i;
  if (ObjTabList != 0) {
    for (i = 0; i < LEVELOBJECTCOUNT; i++) {
      scene->lev_objs[i].platform_id = (i16)0xffff;
      if (scene->terrain != 0 &&
          NuSpecialExistsFn(&scene->lev_objs[i].special) != 0 &&
          ObjTabList[i].kind == 1) {
        scene->lev_objs[i].platform_id =
            FindPlatInst(NuSpecialGetInstanceix(&scene->lev_objs[i].special));
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0060ed60
void *LevObj_FindByPlatID(WORLDINFO_s *world, i32 platform_id) {
  LEVEL_OBJECT_RUNTIME_s *object = world->lev_objs;
  i32 i;
  for (i = 0; i < LEVELOBJECTCOUNT; ++i, ++object) {
    if (object->platform_id == platform_id) {
      return object;
    }
  }
  return NULL;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060eda0
char *LevelObject_FindNameFromIndex(i32 index) {
  char *name = "";
  if (ObjTabList == NULL || index < 0 || index >= LEVELOBJECTCOUNT) {
    return name;
  }
  name = ObjTabList[index].name;
  return name;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060edd0
i32 LevelObject_GetReflection(i32 index) {
  if (index != -1 && index >= LEVOBJREF_FIRSTOBJ &&
      index <= LEVOBJREF_LASTOBJ) {
    return LEVOBJREF_FIRSTREFOBJ - LEVOBJREF_FIRSTOBJ + index;
  }
  return index;
}

// from saga-pc legoapi/levels.cpp
// FUNCTION: LEGOBATMAN 0x0060ee00
i32 LevelObject_FindIndexFromName_RefOnly(char *name) {
  i32 end;
  i32 i;
  if (ObjTabList == NULL) {
    return -1;
  }
  if (LEVOBJREF_FIRSTOBJ == -1) {
    return -1;
  }
  end = LEVOBJREF_LASTOBJ - LEVOBJREF_FIRSTOBJ + 1;
  for (i = LEVOBJREF_FIRSTOBJ; i < end; ++i) {
    if (NuStrICmp(ObjTabList[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}
