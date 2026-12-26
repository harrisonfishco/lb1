// nu2api/nusound/nusound3_include_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../nucore/common.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nurand.h"
#include "../numusic/numusic_unk.h"
#include "../numusic/sfx_id.h"
#include "nusound_types.h"

typedef struct nusound_filename_info_s nusound_filename_info_s;

// GLOBAL: LEGOBATMAN 0x0095d910
extern char *audio_ps2_music_ext;
// GLOBAL: LEGOBATMAN 0x00a958f0
i16 *ActionPairTab;
// GLOBAL: LEGOBATMAN 0x00a95d84
extern i16 *AmbientPairTab;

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

#include "../numath/nuvec.h"
#include "../numath/nuvec_api.h"

struct GAMECAMERA_s {
  u8 pad0[0x11c];
  NUVEC pos;                // 0x11c
  NUVEC desired_position;   // 0x128
  NUVEC blend_start_target; // 0x134
  NUVEC target;             // 0x140
  NUVEC blend_end_target;   // 0x14c
  u8 pad158[0x164 - 0x158];
  NUVEC blend_start_position; // 0x164
  u8 pad170[0x17c - 0x170];
  NUVEC blend_end_position; // 0x17c
  u8 pad188[0x1bc - 0x188];
  f32 blend_time;      // 0x1bc
  f32 blend_duration;  // 0x1c0
  f32 blend_curve;     // 0x1c4
  f32 judder_time;     // 0x1c8
  f32 judder_duration; // 0x1cc
  u8 pad1d0[0x204 - 0x1d0];
  u16 blend_start_pitch;   // 0x204
  u16 desired_pitch;       // 0x206
  u16 blend_start_yaw;     // 0x208
  u16 desired_yaw;         // 0x20a
  u16 blend_start_roll;    // 0x20c
  u16 desired_roll;        // 0x20e
  u8 judder_reverse;       // 0x210
  u8 judder_axis;          // 0x211
  u8 reset_blend;          // 0x212
  u8 blend_mode;           // 0x213
  i8 mode;                 // 0x214
  u8 previous_mode;        // 0x215
  u8 previous_camera_mode; // 0x216
};

#include "../../batman/leveldata_unk.h"

#include "../../batman/worldinfo_unk.h"

// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
// GLOBAL: LEGOBATMAN 0x0095f624
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;

static inline f32 NuFabs(f32 f) {
  *(u32 *)&f &= 0x7fffffff;
  return f;
}

// GLOBAL: LEGOBATMAN 0x00a95d98
f32 g_unk00a95d98;
// GLOBAL: LEGOBATMAN 0x00a958f4
f32 g_unk00a958f4;
// GLOBAL: LEGOBATMAN 0x00a958e8
i32 g_unk00a958e8;
// GLOBAL: LEGOBATMAN 0x00a95ab4
i32 g_unk00a95ab4;
// GLOBAL: LEGOBATMAN 0x0095edac
extern i32 g_unk0095edac;
// GLOBAL: LEGOBATMAN 0x00a95ab0
i32 g_unk00a95ab0;
// GLOBAL: LEGOBATMAN 0x00a958ec
i32 g_unk00a958ec;
// GLOBAL: LEGOBATMAN 0x00a95dbc
i32 g_unk00a95dbc;
// GLOBAL: LEGOBATMAN 0x00a95aa8
i32 g_unk00a95aa8;
// GLOBAL: LEGOBATMAN 0x00a95904
i32 g_unk00a95904;
// GLOBAL: LEGOBATMAN 0x0095edb0
extern i32 g_unk0095edb0;
// GLOBAL: LEGOBATMAN 0x00a958f8
i32 g_unk00a958f8;
// GLOBAL: LEGOBATMAN 0x0095edb4
extern i32 g_unk0095edb4;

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
extern i32 TitleSeqTracks[6];
extern i32 g_unk0095ed7c[];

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
i32 g_unk00a95aac;
extern i32 g_unk0095edb8;
i32 g_unk00a95d94;
extern i32 (*g_unk00a95d9c)(void);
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

extern i32 (*g_unk00a95da0)(void);
extern i32 g_unk009cca68;
struct GameObject_s;
extern GameObject_s *Player[8];
extern i32 Paused;
extern f32 FRAMETIME;
extern f32 sticky_attack_timeout[];
extern MusicCutInfo005a0af0 *g_unk00acb71c;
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
  if (g_unk00acb71c != 0) {
    MusicCutInfo005a0af0 *cut = g_unk00acb71c;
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
struct SfxNamePair005a0e40 {
  char *name;
  u32 idx;
};
extern GameAudioView005a0e40 *GameAudio;
extern GameAudioView005a0e40 GameAudio_Default;
extern SfxNamePair005a0e40 g_sfxNames005a0e40[];
nufpar_s *NuFParCreate(char *filename);
i32 NuFParGetLine(nufpar_s *p);
i32 NuFParGetWord(nufpar_s *p);
void NuFParDestroy(nufpar_s *p);
void MenuRegisterSoundFX(i32 a, i32 b, i32 c, i32 d);

// FUNCTION: LEGOBATMAN 0x005a0e40
void LoadGameAudioSfx(char *filename, i32 a, i32 b) {
  char buf[64];
  GameAudio = &GameAudio_Default;
  memset(&GameAudio_Default, 0, 0x19c);
  for (i32 i = 0; i < 201; i++)
    GameAudio_Default.sfx[i] = -1;
  GameAudio_Default.a = a;
  GameAudio_Default.b = b;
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
                GameAudio->sfx[idx] = GetSfxId(p->word_buf);
            }
          }
        }
      }
    }
    NuFParDestroy((nufpar_s *)p);
  }
  MenuRegisterSoundFX(GameAudio->sfx[66], GameAudio->sfx[67],
                      GameAudio->sfx[68], GameAudio->sfx[69]);
}

// FUNCTION: LEGOBATMAN 0x005a21e0
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source) {
  if (camera == 0)
    camera = GameCam;
  f32 absolute_amount = NuFabs(amount);
  if (!(absolute_amount > camera->judder_time))
    return;
  if (source != 0) {
    f32 distance = NuVecDist(&camera->pos, source, 0);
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
// GLOBAL: LEGOBATMAN 0x029f3d20
extern "C" SceNumtx CameraMtx;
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
  NuMtxInvR((numtx_s *)&effect_matrix, (numtx_s *)&CameraMtx);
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

struct SndRec {
  char pad0[0x68];
  u16 flags;
  char pad6a[0x184 - 0x6a];
};
struct SndBank {
  SndRec *recs;
};
struct SndInst {
  char pad0[1];
  i8 slot;
  char pad2[0x2c - 2];
  f32 f2c;
};
struct NARROWSOCKEXCEPTION {
  const char *level_name; // 0x0
  i16 level_index;        // 0x4
  i16 sock_index;         // 0x6
  f32 start_distance;     // 0x8
  f32 end_distance;       // 0xc
};
// GLOBAL: LEGOBATMAN 0x00a96378
static NARROWSOCKEXCEPTION *NarrowSockException;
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
static i32 NarrowSockPositionAllowed(SndBank *system, SndInst *position,
                                     i32 level_index) {
  NARROWSOCKEXCEPTION *exception;
  NARROWSOCKEXCEPTION *list;
  if (system == 0 || position->slot == -1) {
    return 0;
  }
  if ((system->recs[position->slot].flags & 0x800) == 0) {
    return 0;
  }
  list = NarrowSockException;
  if (list != 0) {
    for (exception = list; exception->level_name != 0; ++exception) {
      if (exception->level_index == -1 ||
          exception->level_index != level_index ||
          position->slot != exception->sock_index) {
        continue;
      }
      if (position->f2c >= exception->start_distance &&
          position->f2c <= exception->end_distance) {
        return 0;
      }
    }
  }
  return 1;
}

extern i32 g_unk00a9637c;
struct GameObject_s;

struct NarrowSockObj {
  u8 pad0[0x1fc];
  u8 flags_1fc; // 0x1fc
  u8 pad1fd[0x24c - 0x1fd];
  i8 player_index; // 0x24c
  u8 pad24d[0x870 - 0x24d];
  SndInst sock_position; // 0x870
};

// FUNCTION: LEGOBATMAN 0x005a2640
i32 FUN_005a2640(u8 *obj, SndBank *system, i32 level_index) {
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

struct CamResetView {
  u8 pad0[1];
  i8 b1;
  i16 w2;
  u8 pad4[0x1b8 - 4];
  i32 f1b8;
  f32 f1bc, f1c0;
  u8 pad1c4[4];
  f32 f1c8;
  u8 pad1cc[4];
  f32 f1d0, f1d4, f1d8, f1dc, f1e0, f1e4, f1e8, f1ec, f1f0, f1f4;
  u8 pad1f8[0x214 - 0x1f8];
  i8 b214;
  i8 b215;
};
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
extern i32 ObstacleCamSpl;
extern void CamResetFloats_005a1720(CamResetView *cam);
extern void FUN_00616390(void);

// FUNCTION: LEGOBATMAN 0x005a26f0
void GameCam_Reset(GAMECAMERA_s *cam_) {
  CamResetView *cam = (CamResetView *)cam_;
  if (cam == 0) {
    cam = (CamResetView *)GameCam;
  }
  cam->f1c8 = 0.0f;
  cam->b215 = -1;
  cam->f1d0 = 0.0f;
  cam->b214 = -1;
  cam->f1d4 = 0.0f;
  cam->w2 = -1;
  cam->f1d8 = 0.0f;
  cam->b1 = -1;
  cam->f1dc = 1.0f;
  cam->f1c0 = 0.0f;
  cam->f1bc = 0.0f;
  ObstacleCamSpl = 0;
  MiniCutCam = 0;
  cam->f1e0 = (f32)((CamResetWorld *)WORLD)->level->b0db;
  cam->f1e4 = (f32)((CamResetWorld *)WORLD)->level->b0dc;
  cam->f1b8 = 0;
  cam->f1ec = 0.0f;
  cam->f1e8 = 0.0f;
  cam->f1f4 = 0.0f;
  cam->f1f0 = 0.0f;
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
  camera->blend_start_target = camera->target;
  camera->blend_start_position = camera->desired_position;
  camera->blend_end_target = camera->target;
  camera->blend_end_position = camera->desired_position;
}

struct Unk5a28f0 {
  u8 pad0[0x1fc];
  i32 input_yaw; // 0x1fc
  u8 pad200[0x23c - 0x200];
  f32 adjusted_yaw_offset; // 0x23c
};

// FUNCTION: LEGOBATMAN 0x005a28f0
u16 FUN_005a28f0(Unk5a28f0 *camera) {
  if (camera == 0) {
    camera = (Unk5a28f0 *)GameCam;
  }
  return (u16)(camera->input_yaw + (u16)camera->adjusted_yaw_offset);
}

// FUNCTION: LEGOBATMAN 0x005a2930
void Unk_005a2930(void) {}

// FUNCTION: LEGOBATMAN 0x005a2940
void Unk_005a2940(void) {}
