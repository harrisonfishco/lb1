// nu2api/nusound/nusound3_include_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../../batman/leveldata_unk.h"
#include "../../batman/worldinfo_unk.h"
#include "../../gameapi/gamecamera_unk.h"
#include "../gamelib/socksys_unk.h"
#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nurand.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec_api.h"
#include "../numusic/numusic_unk.h"
#include "../numusic/sfx_id.h"
#include "nusound_types.h"

typedef struct nusound_filename_info_s nusound_filename_info_s;
struct SfxNamePair005a0e40 {
  char *name;
  u32 idx;
};
// GLOBAL: LEGOBATMAN 0x029f3d20
struct nucamera_s;
struct NARROWSOCKEXCEPTION {
  const char *level_name; // 0x0
  i16 level_index;        // 0x4
  i16 sock_index;         // 0x6
  f32 start_distance;     // 0x8
  f32 end_distance;       // 0xc
};
extern GAMECAMERA_s g_unk00a96130;

// GLOBAL: LEGOBATMAN 0x0095ed7c
extern i32 g_unk0095ed7c[6];
// GLOBAL: LEGOBATMAN 0x0095edac
i32 g_unk0095edac = -1;
// GLOBAL: LEGOBATMAN 0x0095edb0
i32 g_unk0095edb0 = 1;
// GLOBAL: LEGOBATMAN 0x0095edb4
i32 g_unk0095edb4 = -1;
// GLOBAL: LEGOBATMAN 0x0095edb8
i32 g_unk0095edb8 = -1;
// GLOBAL: LEGOBATMAN 0x0095edbc
i32 TitleSeqTracks[6] = {-1, -1, -1, -1, -1, -1};
// GLOBAL: LEGOBATMAN 0x0095edd8
SfxNamePair005a0e40 g_sfxNames005a0e40[222] = {
    {"jump_normal", 0},
    {"jump_astromech", 1},
    {"jump_jedi_normal", 2},
    {"jump_jedi_double", 3},
    {"jump_jedi_lunge", 4},
    {"jump_jedi_slam", 5},
    {"jump_jedi_flip", 6},
    {"land_normal", 7},
    {"land_normal_metal", 8},
    {"land_metal", 9},
    {"land_droid_metal", 10},
    {"land_lunge", 11},
    {"land_slam", 12},
    {"land_bigjump", 13},
    {"land_combatroll", 14},
    {"footstep_normal", 15},
    {"footstep_normal_metal", 16},
    {"footstep_droid", 17},
    {"footstep_droid_metal", 18},
    {"footstep_water", 19},
    {"footstep_beast_small", 20},
    {"footstep_beast_medium", 21},
    {"footstep_beast_big", 22},
    {"footstep_beast_huge", 23},
    {"footstep_magnetic_normal", 24},
    {"footstep_magnetic_surface", 25},
    {"footstep_mud", 26},
    {"footstep_climb", 27},
    {"footstep_swim", 28},
    {"footstep_tightrope_walk", 29},
    {"footstep_tightrope_hang", 30},
    {"grunt_beast", 31},
    {"grunt_girl", 32},
    {"grunt_boy", 33},
    {"hurt_beast", 34},
    {"hurt_girl", 35},
    {"hurt_boy", 36},
    {"die_vehicle", 37},
    {"die_vehicle", 38},
    {"die_vehicle", 39},
    {"die_vehicle_flying", 38},
    {"die_vehicle_floating", 39},
    {"die_minikit", 40},
    {"die_droid", 41},
    {"die_beast", 42},
    {"die_girl", 43},
    {"die_boy", 44},
    {"tick", 45},
    {"tock", 46},
    {"dropin", 47},
    {"dropout", 48},
    {"tag", 49},
    {"tag_fail", 50},
    {"swap", 51},
    {"toggle_left", 52},
    {"toggle_right", 53},
    {"minikit_appear", 54},
    {"minikit_nearby", 55},
    {"minikit_pickup", 56},
    {"minikit_hitpanel", 57},
    {"heart", 58},
    {"bolt_hit", 59},
    {"bolt_ricochet", 60},
    {"bolt_deflect", 61},
    {"award_jingle", 62},
    {"award_100percent", 63},
    {"screenwipe", 64},
    {"cutscene_skip", 190},
    {"magnet", 65},
    {"menu_move", 66},
    {"menu_select", 67},
    {"menu_back", 68},
    {"menu_noentry", 69},
    {"blowup_destroy", 70},
    {"blowup_damage", 71},
    {"doublescore", 72},
    {"pause", 73},
    {"unpause", 74},
    {"spinner_move", 75},
    {"spinner_stuck", 76},
    {"buildit_clunk", 77},
    {"buildit_piece", 78},
    {"buildit_hop", 79},
    {"lego_click", 80},
    {"lego_clatter", 81},
    {"sword_putaway", 82},
    {"sword_getout", 83},
    {"sword_block", 84},
    {"sword_swing", 85},
    {"sword_hit", 86},
    {"sword_spark", 87},
    {"sword_combo1", 88},
    {"sword_combo2", 89},
    {"gun_putaway", 90},
    {"gun_getout", 91},
    {"grapple_attach", 92},
    {"grapple_up", 93},
    {"grapple_down", 94},
    {"grapple_swing", 95},
    {"grapple_detach", 96},
    {"splash", 97},
    {"splash", 98},
    {"splash", 99},
    {"splash", 100},
    {"splash_in", 97},
    {"splash_in", 99},
    {"splash_out", 98},
    {"splash_out", 100},
    {"splash_deep_in", 97},
    {"splash_deep_out", 98},
    {"splash_shallow_in", 99},
    {"splash_shallow_out", 100},
    {"splash_mud", 101},
    {"splash_mud", 102},
    {"splash_mud", 103},
    {"splash_mud", 104},
    {"splash_mud_in", 101},
    {"splash_mud_in", 103},
    {"splash_mud_out", 102},
    {"splash_mud_out", 104},
    {"splash_mud_deep_in", 101},
    {"splash_mud_deep_out", 102},
    {"splash_mud_shallow_in", 103},
    {"splash_mud_shallow_out", 104},
    {"pushblock_start", 105},
    {"pushblock_moving", 106},
    {"shoot", 107},
    {"punch_swipe", 108},
    {"punch_hit", 109},
    {"beepbeep", 110},
    {"whip_swish", 111},
    {"whip_hit", 112},
    {"whip_miss", 113},
    {"fallapart", 114},
    {"powerup_on", 115},
    {"powerup_loop", 116},
    {"powerup_off", 117},
    {"supercounter", 118},
    {"gunshot", 119},
    {"ricochet", 120},
    {"suit_change", 121},
    {"batarang_target", 122},
    {"batarang_target", 123},
    {"batarang_target_p1", 122},
    {"batarang_target_p2", 123},
    {"batarang_throw", 124},
    {"batarang_catch", 125},
    {"batarang_spin", 126},
    {"zipup_attach", 127},
    {"zipup_wind", 128},
    {"zipup_swing", 129},
    {"zipup_detach", 130},
    {"explode", 131},
    {"detonator_drop", 132},
    {"detonator_beep", 133},
    {"detonator_explode", 134},
    {"penguin_bomb", 135},
    {"penguin_bomb_detonate", 136},
    {"grabber_idle", 137},
    {"grabber_move", 138},
    {"grabber_down", 139},
    {"grabber_grab", 140},
    {"grabber_drop", 141},
    {"grabber_up", 142},
    {"grabber_magnetattach", 143},
    {"zipdown", 144},
    {"throw", 145},
    {"pickup", 146},
    {"lever_up", 147},
    {"lever_down", 148},
    {"trampoline_low", 149},
    {"trampoline_high", 150},
    {"supercarry_impact", 151},
    {"slide", 152},
    {"teleport_hatchopen", 153},
    {"teleport_hatchclose", 154},
    {"dig_spadein", 155},
    {"dig_spadeout", 156},
    {"sonar", 157},
    {"rideengine_idle", 158},
    {"rideengine_drive", 159},
    {"mechanic", 160},
    {"wheelie", 161},
    {"puzzlesimon", 162},
    {"puzzleright", 163},
    {"puzzlewrong", 164},
    {"puzzlecomplete", 165},
    {"puzzlecursor", 166},
    {"security_access_knock", 167},
    {"lady_scream", 168},
    {"blacksleep_enter", 169},
    {"blacksleep_leave", 170},
    {"glide", 171},
    {"attracto_target_start", 172},
    {"attracto_target_loop", 173},
    {"attracto_target_end", 174},
    {"attracto_target_collect", 175},
    {"attracto_deposit_plop", 176},
    {"attracto_deposit_loop", 177},
    {"underwater", 178},
    {"techno_operate", 179},
    {"glide_start_suit", 180},
    {"glide_end_suit", 181},
    {"glide_start_brolly", 182},
    {"glide_end_brolly", 183},
    {"icecube_loop", 184},
    {"icecube_smash", 185},
    {"mindcontrol_loop", 186},
    {"vehicle_manoeuvre", 187},
    {"vehicle_impact", 188},
    {"vehicle_dive", 189},
    {"levelselect_rollover", 191},
    {"levelselect_rolloff", 192},
    {"levelselect_radarbeep", 193},
    {"TVSTATIC_2S", 194},
    {"TVSTATIC_3S", 195},
    {"grabthrow", 196},
    {"skid", 197},
    {"sonar_smash", 198},
    {"mud_sink", 199},
    {"torpedo_fire", 200},
    {0, 0xffffffff},
};
// GLOBAL: LEGOBATMAN 0x0095f624
GAMECAMERA_s *GameCam = &g_unk00a96130;
// GLOBAL: LEGOBATMAN 0x0095f628
i32 g_unk0095f628 = -1;
// GLOBAL: LEGOBATMAN 0x0095f62c
i32 g_unk0095f62c = -1;
// GLOBAL: LEGOBATMAN 0x0095f638
NUVEC PlayPlaneCorners[4] = {{-0.85f, 0.85f, 1.0f},
                             {0.85f, 0.85f, 1.0f},
                             {-0.85f, -0.85f, 1.0f},
                             {0.85f, -0.85f, 1.0f}};
// GLOBAL: LEGOBATMAN 0x0095f668
f32 PP_dist = 5.0f;
// GLOBAL: LEGOBATMAN 0x0095f66c
f32 GameCamShakeRadius = 0.1f;
// GLOBAL: LEGOBATMAN 0x0095f670
f32 GameCamShakeRetarget = 0.025f;
// GLOBAL: LEGOBATMAN 0x0095f674
f32 GameCamShakeDirSeek = 10.0f;
// GLOBAL: LEGOBATMAN 0x0095f678
f32 GameCamShakeOffsetSeek = 2.0f;
// GLOBAL: LEGOBATMAN 0x00a958e8
i32 g_unk00a958e8 = 0;
// GLOBAL: LEGOBATMAN 0x00a958ec
i32 g_unk00a958ec = 0;
// GLOBAL: LEGOBATMAN 0x00a958f0
i16 *ActionPairTab = 0;
// GLOBAL: LEGOBATMAN 0x00a958f4
f32 g_unk00a958f4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a958f8
i32 g_unk00a958f8 = 0;
// GLOBAL: LEGOBATMAN 0x00a958fc
nusound_filename_info_s *g_unk00a958fc = 0;
// GLOBAL: LEGOBATMAN 0x00a95900
i32 AreaMusic = 0;
// GLOBAL: LEGOBATMAN 0x00a95904
i32 g_unk00a95904 = 0;
// GLOBAL: LEGOBATMAN 0x00a95aa4
i32 repsfxcount = 0;
// GLOBAL: LEGOBATMAN 0x00a95aa8
i32 g_unk00a95aa8 = 0;
// GLOBAL: LEGOBATMAN 0x00a95aac
i32 g_unk00a95aac = 0;
// GLOBAL: LEGOBATMAN 0x00a95ab0
i32 g_unk00a95ab0 = 0;
// GLOBAL: LEGOBATMAN 0x00a95ab4
i32 g_unk00a95ab4 = 0;
// GLOBAL: LEGOBATMAN 0x00a95cb8
u16 CurrentSFXTAB[102] = {0};
// GLOBAL: LEGOBATMAN 0x00a95d84
i16 *AmbientPairTab = 0;
// GLOBAL: LEGOBATMAN 0x00a95d88
char *(*g_unk00a95d88)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00a95d8c
char *(*g_unk00a95d8c)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00a95d90
i32 (*g_unk00a95d90)(i32 a) = 0;
// GLOBAL: LEGOBATMAN 0x00a95d94
i32 g_unk00a95d94 = 0;
// GLOBAL: LEGOBATMAN 0x00a95d98
f32 g_unk00a95d98 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a95d9c
i32 (*g_unk00a95d9c)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00a95da0
i32 (*g_unk00a95da0)(void) = 0;
// GLOBAL: LEGOBATMAN 0x00a95da4
f32 chattersfxwait = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a95da8
void *g_unk00a95da8 = 0;
// GLOBAL: LEGOBATMAN 0x00a95dac
void (*ExtraHurtSfxFn)(GameObject_s *object) = 0;
// GLOBAL: LEGOBATMAN 0x00a95db0
void (*ExtraDieSfxFn)(GameObject_s *object) = 0;
// GLOBAL: LEGOBATMAN 0x00a95db4
i32 ticktock = 0;
// GLOBAL: LEGOBATMAN 0x00a95db8
i32 BeenAttacked = 0;
// GLOBAL: LEGOBATMAN 0x00a95dbc
i32 g_unk00a95dbc = 0;
// GLOBAL: LEGOBATMAN 0x00a95fb4
i32 g_unk00a95fb4 = 0;
// GLOBAL: LEGOBATMAN 0x00a95fb8
i32 g_unk00a95fb8 = 0;
// GLOBAL: LEGOBATMAN 0x00a95fbc
i32 g_unk00a95fbc = 0;
// GLOBAL: LEGOBATMAN 0x00a95fe0
f32 FRAMETIME = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a95fe4
f32 g_unk00a95fe4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a95fe8
i32 g_unk00a95fe8 = 0;
// GLOBAL: LEGOBATMAN 0x00a95fec
f32 DEFAULTFPS = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a96008
f32 DoubleScoreTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a9601c
f32 g_unk00a9601c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a96070
i32 g_unk00a96070 = 0;
// GLOBAL: LEGOBATMAN 0x00a96074
i32 FPSDISPLAY = 0;
// GLOBAL: LEGOBATMAN 0x00a96078
f32 g_unk00a96078 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a9607c
f32 g_unk00a9607c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a96088
i32 do_multiframe_update = 0;
// GLOBAL: LEGOBATMAN 0x00a96128
nucamera_s *pNuCam = 0;
// GLOBAL: LEGOBATMAN 0x00a96130
GAMECAMERA_s g_unk00a96130 = {0};
// GLOBAL: LEGOBATMAN 0x00a96370
i32 LookAtBoth = 0;
// GLOBAL: LEGOBATMAN 0x00a96374
i32 PlayPlanesUseRenderMtx = 0;
// GLOBAL: LEGOBATMAN 0x00a96378
static NARROWSOCKEXCEPTION *NarrowSockException = 0;
// GLOBAL: LEGOBATMAN 0x00a9637c
i32 g_unk00a9637c = 0;

// GLOBAL: LEGOBATMAN 0x0095d910
extern char *audio_ps2_music_ext;

// FUNCTION: LEGOBATMAN 0x005a0780
i32 ActionFromQuiet(i32 idx) {
  if (idx != -1) {
    i16 *tab = ActionPairTab;
    for (i32 entry = 0; tab[entry * 14] != -1; entry++) {
      if (tab[entry * 14] == idx)
        return tab[entry * 14 + 1];
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005a07e0
i32 AmbientFromQuiet(i32 idx) {
  if (idx != -1) {
    i16 *tab = AmbientPairTab;
    for (i32 entry = 0; tab[entry * 2] != -1; entry++) {
      if (tab[entry * 2] == idx)
        return tab[entry * 2 + 1];
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005a0830
nusound_filename_info_s *ConfigureMusic(char *file, VARIPTR *bufferStart,
                                        VARIPTR *bufferEnd) {
  nusound_filename_info_s *finfo;

  music_man.Initialise("audio\\music.cfg", 0, bufferStart, *bufferEnd);
  music_man.GetSoundFiles(&finfo, 0);

  audio_ps2_music_ext = ".mib";

  u8 *p = (u8 *)((bufferStart->addr + 3) & ~3);
  *(i32 *)p = 0;
  p += 0x1c;
  *(i16 *)p = -1;
  ActionPairTab = (i16 *)p;
  p += 0x1c;
  *(i16 *)p = -1;
  AmbientPairTab = (i16 *)p;
  p += 4;
  bufferStart->void_ptr = p;

  return finfo;
}

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

static inline f32 NuFabs(f32 f) {
  *(u32 *)&f &= 0x7fffffff;
  return f;
}

struct Unk5a08a0Obj {
  char pad0[0x64];
  u32 flags;
  char pad68[0x130 - 0x68];
  i32 s0;
  i32 pad134;
  i32 s1;
  i32 pad13c;
  i32 s2;
};
struct LEVELDATA_s;
extern LEVELDATA_s *TITLES_LDATA;
extern LEVELDATA_s *CREDITS_LDATA;

// FUNCTION: LEGOBATMAN 0x005a08a0
static void FUN_005a08a0(Unk5a08a0Obj *o, i32 **a, i32 **b, i32 **c, i32 flag) {
  if (o != 0) {
    if (o == ((Unk5a08a0Obj *)TITLES_LDATA) && flag == 0) {
      if (TitleSeqTracks[0] != -1 || TitleSeqTracks[2] != -1 ||
          TitleSeqTracks[4] != -1) {
        *a = &TitleSeqTracks[0];
        *b = &TitleSeqTracks[2];
        *c = &TitleSeqTracks[4];
        return;
      }
    }
    if ((o->flags & 0xe2) == 2 || (o->flags & 0x400) != 0 ||
        o == ((Unk5a08a0Obj *)TITLES_LDATA) ||
        o == (Unk5a08a0Obj *)CREDITS_LDATA) {
      if (o->s0 != -1 || o->s1 != -1 || o->s2 != -1) {
        *a = &o->s0;
        *b = &o->s1;
        *c = &o->s2;
        return;
      }
    }
  }
  *a = &g_unk0095ed7c[0];
  *b = &g_unk0095ed7c[2];
  *c = &g_unk0095ed7c[4];
}

extern i32 NOMUSIC;
struct Unk5a0960Flag {
  char pad0[7];
  char on;
};

// FUNCTION: LEGOBATMAN 0x005a0960
void FUN_005a0960(Unk5a08a0Obj *o, i32 same, Unk5a0960Flag *f, i32 flag) {
  i32 other = g_unk00a95aac;
  i32 music_other;
  i32 *a;
  i32 *b;
  i32 *c;

  g_unk0095edb8 = g_unk0095edb4;
  g_unk00a95aac = 0;
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return;
  }
  if (g_unk00a95d9c != 0) {
    music_other = g_unk00a95d9c();
  } else {
    music_other = 0;
  }
  g_unk00a95aac = music_other;
  if (same != 0) {
    if (music_other == other) {
      return;
    }
  } else {
    g_unk00a95d98 = 0.0f;
    g_unk00a95d94 = g_unk00a95ab4;
  }

  FUN_005a08a0(o, &a, &b, &c, flag);
  music_man.SelectTrackByHandle(1, a[g_unk00a95aac]);
  music_man.SelectTrackByHandle(2, b[g_unk00a95aac]);
  music_man.SelectTrackByHandle(0x20, c[g_unk00a95aac]);

  if (f->on == 0) {
    music_man.PlayTrack(0x20);
    return;
  }
  if (g_unk00a95d94 != 0) {
    if (music_man.GetTrackHandle(2, 0) != -1) {
      music_man.PlayTrack(2);
    } else if (music_man.GetTrackHandle(1, 0) != -1) {
      music_man.PlayTrack(1);
    } else {
      music_man.PlayTrack(0x20);
    }
  } else {
    if (music_man.GetTrackHandle(1, 0) != -1) {
      music_man.PlayTrack(1);
    } else if (music_man.GetTrackHandle(2, 0) != -1) {
      music_man.PlayTrack(2);
    } else {
      music_man.PlayTrack(0x20);
    }
  }
}

struct MusicPlayer005a0af0 {
  u8 pad0[0x257];
  u8 dead; // 0x257
  u8 pad258[0x364 - 0x258];
  MusicPlayer005a0af0 *nearest_opponent; // 0x364
  f32 nearest_opponent_metric;           // 0x368
  u8 pad36c[0x374 - 0x36c];
  MusicPlayer005a0af0 *opponent; // 0x374
};
struct MusicCutInfo005a0af0 {
  u8 pad0[0xf4];
  i16 skip_level; // 0xf4
};
struct MusicLevel005a0af0 {
  u8 pad0[0x64];
  u32 flags; // 0x64
  u8 pad68[0x150 - 0x68];
};
struct MusicOptions005a0af0 {
  u8 pad0[7];
  u8 music_enabled; // 7
};
extern i32 g_unk009cca68;
struct GameObject_s;
extern GameObject_s *Player[8];
extern i32 Paused;
extern f32 sticky_attack_timeout[];
struct CutStopInfo_unk;
extern CutStopInfo_unk *g_unk00acb71c;
struct LEVELDATA_s;
extern LEVELDATA_s *LDataList;

i32 Cheat_PowerUpActive(i32 index);
void __fastcall NuMusic_Process_005380f0(NuMusic *music, f32 delta);

// FUNCTION: LEGOBATMAN 0x005a0ae0
i32 Unk_005a0ae0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x005a0af0
// from saga-pc ProcessMusicChanges (legoapi/audio.cpp)
void ProcessMusicChanges(Unk5a08a0Obj *level, MusicOptions005a0af0 *options) {
  i32 *a;
  i32 *c;
  i32 *b;
  if (g_unk00a95da0 != 0) {
    g_unk00a95ab4 = g_unk00a95da0();
  } else if (g_unk009cca68 != 0) {
    g_unk00a95ab4 = 1;
  } else if (Cheat_PowerUpActive(-1) != 0) {
    g_unk00a95ab4 = 1;
  } else if (((MusicPlayer005a0af0 *)Player[0]) != 0 &&
             (((MusicPlayer005a0af0 *)Player[0])->opponent != 0 ||
              (((MusicPlayer005a0af0 *)Player[0])->nearest_opponent != 0 &&
               ((MusicPlayer005a0af0 *)Player[0])->nearest_opponent->dead ==
                   0 &&
               ((MusicPlayer005a0af0 *)Player[0])->nearest_opponent_metric <
                   3.0f))) {
    g_unk00a95ab4 = 1;
  } else if (((MusicPlayer005a0af0 *)Player[1]) != 0 &&
             (((MusicPlayer005a0af0 *)Player[1])->opponent != 0 ||
              (((MusicPlayer005a0af0 *)Player[1])->nearest_opponent != 0 &&
               ((MusicPlayer005a0af0 *)Player[1])->nearest_opponent->dead ==
                   0 &&
               ((MusicPlayer005a0af0 *)Player[1])->nearest_opponent_metric <
                   3.0f))) {
    g_unk00a95ab4 = 1;
  } else {
    g_unk00a95ab4 = 0;
  }
  if (g_unk00a95d9c != 0) {
    g_unk00a95aac = g_unk00a95d9c();
  } else {
    g_unk00a95aac = 0;
  }
  if (Paused == 0 && g_unk00a95d98 > 0.0f) {
    g_unk00a95d98 -= FRAMETIME;
  }
  if (g_unk00a95d94 != g_unk00a95ab4 && g_unk00a95d98 <= 0.0f) {
    g_unk00a95d94 = g_unk00a95ab4;
    g_unk00a95d98 = sticky_attack_timeout[g_unk00a95ab4];
  }
  if ((MusicCutInfo005a0af0 *)g_unk00acb71c != 0) {
    MusicCutInfo005a0af0 *cut = (MusicCutInfo005a0af0 *)g_unk00acb71c;
    if (cut->skip_level != -1 && (LDataList[cut->skip_level].flags & 1) != 0) {
      level = (Unk5a08a0Obj *)&LDataList[cut->skip_level];
    }
  }
  FUN_005a08a0(level, &a, &b, &c, 0);
  music_man.SelectTrackByHandle(1, a[g_unk00a95aac]);
  music_man.SelectTrackByHandle(2, b[g_unk00a95aac]);
  music_man.SelectTrackByHandle(0x20, c[g_unk00a95aac]);
  if (options->music_enabled == 0) {
    music_man.PlayTrack(0x20);
  } else if (g_unk00a95d94 != 0) {
    if (music_man.GetTrackHandle(2, 0) != -1)
      music_man.PlayTrack(2);
    else if (music_man.GetTrackHandle(1, 0) != -1)
      music_man.PlayTrack(1);
    else
      music_man.PlayTrack(0x20);
  } else {
    if (music_man.GetTrackHandle(1, 0) != -1)
      music_man.PlayTrack(1);
    else if (music_man.GetTrackHandle(2, 0) != -1)
      music_man.PlayTrack(2);
    else
      music_man.PlayTrack(0x20);
  }
  NuMusic_Process_005380f0(&music_man, FRAMETIME);
}

// FUNCTION: LEGOBATMAN 0x005a0dc0
void MusicClearAll(void) {
  g_unk00a95d98 = 0.0f;
  g_unk00a958f4 = 0.0f;
  g_unk00a958e8 = 0;
  g_unk00a95ab4 = 0;
  g_unk0095edac = -1;
  g_unk00a95ab0 = 0;
  g_unk00a958ec = 0;
  g_unk00a95dbc = 0;
  g_unk00a95aa8 = 0;
  g_unk00a95904 = 0;
  g_unk0095edb0 = 1;
  g_unk00a958f8 = 0;
  g_unk0095edb4 = -1;
}

// FUNCTION: LEGOBATMAN 0x005a0e20
void Unk_005a0e20(void) {}

// FUNCTION: LEGOBATMAN 0x005a0e30
void Unk_005a0e30(void) {}

struct NuFParView005a0e40 {
  char pad0[0x910];
  char *word_buf;
};
struct GameAudioView005a0e40 {
  i32 a;
  i32 b;
  i16 sfx[201];
};
struct GAMEAUDIO;
// GLOBAL: LEGOBATMAN 0x0095ed94
extern GAMEAUDIO *GameAudio;
struct GAMEAUDIO;
// GLOBAL: LEGOBATMAN 0x00a95908
extern GAMEAUDIO GameAudio_Default;
nufpar_s *NuFParCreate(char *filename);
i32 NuFParGetLine(nufpar_s *p);
i32 NuFParGetWord(nufpar_s *p);
void NuFParDestroy(nufpar_s *p);
void MenuRegisterSoundFX(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005a0e40
void LoadGameAudioSfx(char *filename, i32 a, i32 b) {
  char buf[64];
  (*(GameAudioView005a0e40 **)&GameAudio) =
      (GameAudioView005a0e40 *)&GameAudio_Default;
  memset((GameAudioView005a0e40 *)&GameAudio_Default, 0, 0x19c);
  for (i32 i = 0; i < 201; i++)
    (*(GameAudioView005a0e40 *)&GameAudio_Default).sfx[i] = -1;
  (*(GameAudioView005a0e40 *)&GameAudio_Default).a = a;
  (*(GameAudioView005a0e40 *)&GameAudio_Default).b = b;
  NuFParView005a0e40 *p = (NuFParView005a0e40 *)NuFParCreate(filename);
  if (p != 0) {
    while (NuFParGetLine((nufpar_s *)p)) {
      if (NuFParGetWord((nufpar_s *)p)) {
        NuStrCpy(buf, p->word_buf);
        if (NuFParGetWord((nufpar_s *)p)) {
          GetSfxId(p->word_buf);
          for (SfxNamePair005a0e40 *e = g_sfxNames005a0e40; e->name != 0; e++) {
            if (NuStrICmp(buf, e->name) == 0) {
              u32 idx = e->idx;
              if (idx <= 200)
                (*(GameAudioView005a0e40 **)&GameAudio)->sfx[idx] =
                    GetSfxId(p->word_buf);
            }
          }
        }
      }
    }
    NuFParDestroy((nufpar_s *)p);
  }
  MenuRegisterSoundFX((*(GameAudioView005a0e40 **)&GameAudio)->sfx[66],
                      (*(GameAudioView005a0e40 **)&GameAudio)->sfx[67],
                      (*(GameAudioView005a0e40 **)&GameAudio)->sfx[68],
                      (*(GameAudioView005a0e40 **)&GameAudio)->sfx[69]);
}

// FUNCTION: LEGOBATMAN 0x005a21e0
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source) {
  if (camera == 0)
    camera = GameCam;
  f32 absolute_amount = NuFabs(amount);
  if (!(absolute_amount > camera->judder_time))
    return;
  if (source != 0) {
    f32 distance = NuVecDist(&camera->position, source, 0);
    f32 maximum_distance = (f32)(u8)WORLD->current_level->reflect_range;
    if (distance < maximum_distance) {
      f32 attenuated_amount =
          ((maximum_distance - distance) / maximum_distance) * absolute_amount;
      if (attenuated_amount > camera->judder_time) {
        camera->judder_duration = attenuated_amount;
        camera->judder_time = attenuated_amount;
        if (amount < 0.0f)
          camera->judder_reverse = 1;
        else
          camera->judder_reverse = 0;
      }
    }
  } else {
    camera->judder_duration = absolute_amount;
    camera->judder_time = absolute_amount;
    if (amount < 0.0f)
      camera->judder_reverse = 1;
    else
      camera->judder_reverse = 0;
  }
  camera->judder_axis = (u8)axis;
}

// FUNCTION: LEGOBATMAN 0x005a2310
void GameCam_HitJudder(void) {
  f32 amount = VehicleArea != 0 ? -0.3f : -0.2f;
  if (qrand() < 0x8000) {
    amount = -amount;
  }
  GameCam_Judder(GameCam, amount, qrand() / 0x5556, 0);
}

struct SceNumtx {
  f32 m[4][4];
};
extern "C" nucamera_s global_camera;
void NuMtxInvR(numtx_s *m, numtx_s *m0);
void NuMtxScale(numtx_s *m, nuvec_s *s);
i32 Unk_ReturnOne_006ecb20(SceNumtx *m);

// FUNCTION: LEGOBATMAN 0x005a23d0
void GameCam_HitRoll(void) {
  f32 amount = qrand() < 0x8000 ? -0.25f : 0.25f;
  GameCam_Judder(GameCam, amount, 2, 0);
}

// FUNCTION: LEGOBATMAN 0x005a2460
void SetCameraEffectMatrix(void) {
  SceNumtx effect_matrix;
  nuvec_s scale;
  scale.x = 0.5f;
  scale.y = 0.5f;
  scale.z = 0.5f;
  NuMtxInvR((numtx_s *)&effect_matrix, (numtx_s *)&global_camera);
  NuMtxScale((numtx_s *)&effect_matrix, &scale);
  effect_matrix.m[3][0] = 0.5f;
  effect_matrix.m[3][1] = 0.5f;
  effect_matrix.m[3][2] = 0.0f;
  effect_matrix.m[3][3] = 1.0f;
  effect_matrix.m[2][3] = 0.0f;
  effect_matrix.m[1][3] = 0.0f;
  effect_matrix.m[0][3] = 0.0f;
  Unk_ReturnOne_006ecb20(&effect_matrix);
}

extern i32 g_unk029f1be8;
extern i32 g_unk029f1bfc;
struct nuvec_s;
struct nuvec4_s;
i32 NuRndrSetSpecularLightPS(const nuvec_s *direction,
                             const nuvec4_s *intensity);
// FUNCTION: LEGOBATMAN 0x005a24d0
void SetCameraMatrices(void) {
  g_unk029f1be8 = 1;
  g_unk029f1bfc = 0;
  NuRndrSetSpecularLightPS(0, 0);
  SetCameraEffectMatrix();
}

// FUNCTION: LEGOBATMAN 0x005a2500
void FUN_005a2500(NUVEC *center, NUVEC *player_a, NUVEC *player_b,
                  NUVEC *reference) {
  f32 distances[2];
  f32 blend;
  distances[0] = NuVecDist(reference, player_a, 0);
  distances[1] = NuVecDist(reference, player_b, 0);
  blend = distances[0] / (distances[1] + distances[0]);
  center->x = (player_b->x - player_a->x) * blend + player_a->x;
  center->y = (player_b->y - player_a->y) * blend + player_a->y;
  center->z = (player_b->z - player_a->z) * blend + player_a->z;
}
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);

// FUNCTION: LEGOBATMAN 0x005a2580
void NarrowSockExceptions_Init(NARROWSOCKEXCEPTION *exceptions) {
  i32 level_index;
  if (exceptions == 0) {
    return;
  }
  NarrowSockException = exceptions;
  for (; exceptions->level_name != 0; ++exceptions) {
    Level_FindByName((char *)exceptions->level_name, &level_index);
    exceptions->level_index = level_index;
  }
}

// FUNCTION: LEGOBATMAN 0x005a25c0
static i32 NarrowSockPositionAllowed(SOCKSYS_s *system,
                                     SOCKPOSITION_s *position,
                                     i32 level_index) {
  NARROWSOCKEXCEPTION *exception;
  NARROWSOCKEXCEPTION *list;
  if (system == 0 || position->sock_index == -1) {
    return 0;
  }
  if ((system->socks[position->sock_index].flags & 0x800) == 0) {
    return 0;
  }
  list = NarrowSockException;
  if (list != 0) {
    for (exception = list; exception->level_name != 0; ++exception) {
      if (exception->level_index == -1 ||
          exception->level_index != level_index ||
          position->sock_index != exception->sock_index) {
        continue;
      }
      if (position->distance >= exception->start_distance &&
          position->distance <= exception->end_distance) {
        return 0;
      }
    }
  }
  return 1;
}
struct GameObject_s;

struct NarrowSockObj {
  u8 pad0[0x1fc];
  u8 flags_1fc; // 0x1fc
  u8 pad1fd[0x24c - 0x1fd];
  i8 player_index; // 0x24c
  u8 pad24d[0x870 - 0x24d];
  SOCKPOSITION_s sock_position; // 0x870
};

// FUNCTION: LEGOBATMAN 0x005a2640
i32 FUN_005a2640(GameObject_s *obj_, SOCKSYS_s *system, i32 level_index) {
  u8 *obj = (u8 *)obj_;
  NarrowSockObj *object = (NarrowSockObj *)obj;
  NarrowSockObj *other = 0;
  if ((WORLD->current_level->flags & 0x200000) == 0 && VehicleArea == 0) {
    return 0;
  }
  if (g_unk00a9637c != 0) {
    return 0;
  }
  if (object->player_index != -1) {
    if ((object->flags_1fc & 0x80) != 0) {
      if (object == (NarrowSockObj *)Player[0]) {
        other = (NarrowSockObj *)Player[1];
      } else if (object == (NarrowSockObj *)Player[1]) {
        other = (NarrowSockObj *)Player[0];
      }
      if (other != 0 && (other->flags_1fc & 0x80) != 0 &&
          !NarrowSockPositionAllowed(system, &other->sock_position,
                                     level_index)) {
        return 0;
      }
    }
    if (NarrowSockPositionAllowed(system, &object->sock_position,
                                  level_index)) {
      return 1;
    }
  }
  return 0;
}

struct CamResetLevel {
  u8 pad0[0xdb];
  u8 b0db;
  u8 b0dc;
};
struct CamResetWorld {
  u8 pad0[0x12c];
  CamResetLevel *level;
};
extern i32 MiniCutCam;
struct Unk41a080Spline;
// GLOBAL: LEGOBATMAN 0x00acb114
extern Unk41a080Spline *ObstacleCamSpl;
extern void CamResetFloats_005a1720(GAMECAMERA_s *cam);
extern void FUN_00616390(void);

// FUNCTION: LEGOBATMAN 0x005a26f0
void GameCam_Reset(GAMECAMERA_s *cam_) {
  GAMECAMERA_s *cam = cam_;
  if (cam == 0) {
    cam = GameCam;
  }
  cam->judder_time = 0.0f;
  cam->previous_mode = -1;
  cam->shake_amplitude = 0.0f;
  cam->mode = -1;
  cam->shake_intensity = 0.0f;
  cam->sock_position.segment = -1;
  cam->shake_decay = 0.0f;
  cam->sock_position.sock_index = -1;
  cam->shake_freq = 1.0f;
  cam->blend_duration = 0.0f;
  cam->blend_time = 0.0f;
  ObstacleCamSpl = 0;
  MiniCutCam = 0;
  cam->position_seek = (f32)((CamResetWorld *)WORLD)->level->b0db;
  cam->angle_seek = (f32)((CamResetWorld *)WORLD)->level->b0dc;
  cam->seek_override = 0;
  cam->pullback = 0.0f;
  cam->pullback_target = 0.0f;
  cam->lateral = 0.0f;
  cam->lateral_target = 0.0f;
  CamResetFloats_005a1720(cam);
  FUN_00616390();
}

// FUNCTION: LEGOBATMAN 0x005a27c0
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode) {
  if (camera == 0)
    camera = GameCam;
  if (!(duration > 0.0f) || camera->mode == -1)
    return;

  camera->blend_start_pitch = camera->desired_pitch;
  camera->blend_start_yaw = camera->desired_yaw;
  camera->blend_start_roll = camera->desired_roll;
  camera->blend_mode = mode == 0 ? 1 : 2;
  camera->previous_camera_mode = camera->previous_mode;
  camera->reset_blend = 1;
  camera->blend_curve = curve;
  camera->blend_time = 0.0f;
  camera->blend_duration = duration;
  camera->blend_start_position = camera->desired_position;
  camera->blend_start_target = camera->target;
  camera->blend_end_position = camera->desired_position;
  camera->blend_end_target = camera->target;
}

// FUNCTION: LEGOBATMAN 0x005a28f0
u16 FUN_005a28f0(GAMECAMERA_s *camera) {
  if (camera == 0) {
    camera = GameCam;
  }
  return (u16)(camera->input_yaw + (u16)camera->adjusted_yaw_offset);
}

// FUNCTION: LEGOBATMAN 0x005a2930
void Unk_005a2930(void) {}

// FUNCTION: LEGOBATMAN 0x005a2940
void Unk_005a2940(void) {}
