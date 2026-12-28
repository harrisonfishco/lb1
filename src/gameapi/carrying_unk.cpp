// gameapi/carrying_unk.cpp: placed by tools/new.py; file name unproven.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "gizmoblowup_unk.h"
#include "timer_unk.h"
#include <stddef.h>
#include <string.h>

struct KnMiniKit;
// GLOBAL: LEGOBATMAN 0x00966804
char *minikit_direction_names[6] = {"NegX", "PosX", "NegY",
                                    "PosY", "NegZ", "PosZ"};
// GLOBAL: LEGOBATMAN 0x0096681c
f32 g_unk0096681c = -0.725f;
// GLOBAL: LEGOBATMAN 0x00966820
f32 g_unk00966820 = -0.7f;
// GLOBAL: LEGOBATMAN 0x00966824
f32 g_unk00966824 = -1.275f;
// GLOBAL: LEGOBATMAN 0x00966828
f32 g_unk00966828 = -1.3f;
// GLOBAL: LEGOBATMAN 0x0096682c
f32 g_unk0096682c = 0.25f;
// GLOBAL: LEGOBATMAN 0x00966830
f32 g_unk00966830 = 0.03f;
// GLOBAL: LEGOBATMAN 0x00966834
f32 g_unk00966834 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00966838
f32 g_unk00966838 = -0.1f;
// GLOBAL: LEGOBATMAN 0x0096683c
char g_unk0096683c[16] = "chars\\minikits\\";
// GLOBAL: LEGOBATMAN 0x0096685c
f32 g_unk0096685c = 0.333f;
// GLOBAL: LEGOBATMAN 0x00966860
f32 g_unk00966860 = 0.025f;
// GLOBAL: LEGOBATMAN 0x00ad10c8
f32 MiniKitScale = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad10cc
i32 g_unk00ad10cc = 0;
// GLOBAL: LEGOBATMAN 0x00ad10d8
f32 DrawMiniKitTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad10dc
f32 minikittime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad1158
KnMiniKit **Char_MiniKit = 0;
// GLOBAL: LEGOBATMAN 0x00ad115c
u8 *g_unk00ad115c = 0;
// GLOBAL: LEGOBATMAN 0x00ad1160
u8 *g_unk00ad1160 = 0;
// GLOBAL: LEGOBATMAN 0x00ad1164
u8 *g_unk00ad1164 = 0;

struct HUBMINIKITPIECE_s {
  nuhspecial_s special; // 0x00
  numtx_s matrix;       // 0x0c
  u8 pad4c[0x64 - 0x4c];
  u8 direction; // 0x64
  u8 pad65[2];
  u8 direction_index; // 0x67
};

struct MINIKIT {
  nugscn_s *gscn;            // 0x00
  HUBMINIKITPIECE_s *pieces; // 0x04
  u8 piece_count;            // 0x08
  i8 field_0x9;              // 0x09
  i16 id;                    // 0x0a
  nuhspecial_s shadow;       // 0x0c
};

struct MiniKitCharData_s {
  u8 pad0[0xc];
  char *file; // 0x0c
  u8 pad10[0x48 - 0x10];
};

struct CHARACTERDATA;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern CHARACTERDATA *CDataList;

extern "C" int sprintf(char *buf, const char *fmt, ...);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
numtx_s *NuSpecialGetInstanceMtx(nuhspecial_s *special);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
struct WORLDINFO_s;
// GLOBAL: LEGOBATMAN 0x00960894
extern WORLDINFO_s *WORLD;
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00646f60
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00647000
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from saga-pc legoapi/minikits.cpp
// FUNCTION: LEGOBATMAN 0x00647020
void MiniKits_Init(VARIPTR *buffer, VARIPTR *end) {
  buffer->addr = (buffer->addr + 3) & ~3u;
  (*(MINIKIT ***)&Char_MiniKit) = (MINIKIT **)buffer->void_ptr;
  buffer->addr += (u32)CHARCOUNT * 4u;
}

// FUNCTION: LEGOBATMAN 0x00647050
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *buf_end,
                  i32 unused) {
  char path[256];
  minikit->gscn = 0;
  minikit->pieces = 0;
  minikit->piece_count = 0;
  minikit->field_0x9 = -1;
  minikit->id = (i16)id;
  if (id != -1) {
    i32 plane;
    NuStrCpy(path, g_unk0096683c);
    NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
    NuStrCat(path, "\\");
    NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
    NuStrCat(path, ".gsc");
    buf->addr = (buf->addr + 3) & ~3;
    plane = NuMtlSetCurrentRenderPlane(1);
    minikit->gscn = NuGScnRead(buf, *buf_end, path);
    NuMtlSetCurrentRenderPlane(plane);
  }
}

// FUNCTION: LEGOBATMAN 0x00647150
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf,
                        variptr_u *buf_end) {
  i32 direction_counts[6];
  i32 index;
  i32 direction;
  char name[64];
  if (minikit->gscn != NULL) {
    for (direction = 0; direction < 6; ++direction) {
      direction_counts[direction] = 0;
    }
    buf->addr = (buf->addr + 3) & ~3u;
    minikit->pieces = (HUBMINIKITPIECE_s *)buf->addr;
    minikit->piece_count = 0;
    for (index = 0; index < count; ++index) {
      for (direction = 0; direction < 6; ++direction) {
        sprintf(name, "%s_%s_%i",
                ((MiniKitCharData_s *)CDataList)[minikit->id].file,
                minikit_direction_names[direction], index);
        if (NuSpecialFind(minikit->gscn,
                          &minikit->pieces[minikit->piece_count].special, name,
                          1) != 0) {
          minikit->pieces[minikit->piece_count].matrix =
              *NuSpecialGetInstanceMtx(
                  &minikit->pieces[minikit->piece_count].special);
          minikit->pieces[minikit->piece_count].direction = (u8)direction;
          minikit->pieces[minikit->piece_count].direction_index =
              (u8)direction_counts[direction]++;
          ++minikit->piece_count;
        }
      }
    }
    sprintf(name, "%s_shadow",
            ((MiniKitCharData_s *)CDataList)[minikit->id].file);
    NuSpecialFind(minikit->gscn, &minikit->shadow, name, 1);
    if (minikit->piece_count > 0) {
      buf->addr += minikit->piece_count * sizeof(HUBMINIKITPIECE_s);
    } else {
      minikit->pieces = NULL;
    }
  } else {
    minikit->field_0x9 = -1;
  }
}

extern "C" void NuRndrEndReflectionRender(void);

extern "C" void NuRndrStartReflectionRender(i32 value);

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);

int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

int NuSpecialExistsFn(nuhspecial_s *sp);

// from saga-pc legoapi/minikits.cpp
// FUNCTION: LEGOBATMAN 0x00647310
void CharMiniKit_Draw(i32 id, NUMTX *matrix, i32 reflection_axis,
                      f32 reflection_plane, f32 reflection_height) {
  MINIKIT *kit;
  i32 i;
  if ((*(MINIKIT ***)&Char_MiniKit) == NULL) {
    return;
  }
  kit = (*(MINIKIT ***)&Char_MiniKit)[id];
  if (kit == NULL) {
    return;
  }
  for (i = 0; i < kit->piece_count; ++i) {
    NUMTX draw_matrix;
    NUMTX reflected;
    if (NuSpecialExistsFn(&kit->pieces[i].special) == 0) {
      continue;
    }
    draw_matrix = kit->pieces[i].matrix;
    NuMtxMul(&draw_matrix, &draw_matrix, matrix);
    NuSpecialDrawAt(&kit->pieces[i].special, &draw_matrix);
    if (reflection_axis != 0 && reflection_plane != 2000000.0f &&
        MatrixReflection(&draw_matrix, reflection_axis, reflection_plane,
                         reflection_height, &reflected) != 0) {
      NuRndrStartReflectionRender(0);
      NuSpecialDrawAt(&kit->pieces[i].special, &reflected);
      NuRndrEndReflectionRender();
    }
  }
}

struct GameCharData00647430 {
  u8 pad0[0x144];
  u32 flags; // 0x144
  u8 pad148[0x240 - 0x148];
};
struct MiniKitList00647430 {
  i16 id; // 0x00
  u8 pad2[0x1c - 2];
};
struct MiniKitCollection00647430 {
  MiniKitList00647430 *list; // 0x00
  u8 pad4[2];
  u16 count; // 0x06
};
struct GAMECHARACTERDATA_s;
// GLOBAL: LEGOBATMAN 0x00acb82c
extern GAMECHARACTERDATA_s *GCDataList;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern variptr_u characterbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern variptr_u characterbuffer_end;

struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);

// from saga-pc legoapi/minikits.cpp (CharacterMiniKits_Load)
// FUNCTION: LEGOBATMAN 0x00647430
void CharacterMiniKits_Load(MiniKitCollection00647430 *collection, char *world,
                            variptr_u *buf, variptr_u *buf_end) {
  i32 i;
  i32 id;
  u32 table_size;
  char path[256];
  if ((*(MINIKIT ***)&Char_MiniKit) == NULL) {
    return;
  }
  g_unk00ad10cc = (*(i32 *)&characterbuffer_ptr);
  for (i = 0; i < CHARCOUNT; ++i) {
    (*(MINIKIT ***)&Char_MiniKit)[i] = NULL;
  }
  buf->addr = (buf->addr + 3) & ~3;
  *(MINIKIT ***)(world + 0x29c8) = (MINIKIT **)buf->addr;
  table_size = CHARCOUNT * sizeof(MINIKIT *);
  memset(*(MINIKIT ***)(world + 0x29c8), 0, table_size);
  buf->addr += table_size;
  for (i = 0; i < collection->count; ++i) {
    id = collection->list[i].id;
    if ((((GameCharData00647430 *)GCDataList)[id].flags & 0x400000) != 0 ||
        APICharacterLoaded(id) == NULL) {
      continue;
    }
    (*(MINIKIT ***)(world + 0x29c8))[id] = (MINIKIT *)buf->addr;
    buf->addr += 0x18;
    NuStrCpy(path, "chars\\minikits\\");
    NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
    NuStrCat(path, "\\");
    NuStrCat(path, ((MiniKitCharData_s *)CDataList)[id].file);
    NuStrCat(path, ".gsc");
    buf->addr = (buf->addr + 3) & ~3;
    if (i >= 18) {
      (*(MINIKIT ***)(world + 0x29c8))[id]->gscn = NuGScnRead(
          (variptr_u *)(i32 *)&characterbuffer_ptr, characterbuffer_end, path);
    } else {
      (*(MINIKIT ***)(world + 0x29c8))[id]->gscn =
          NuGScnRead(buf, *buf_end, path);
    }
    (*(MINIKIT ***)(world + 0x29c8))[id]->id = (i16)id;
    if ((*(MINIKIT ***)(world + 0x29c8))[id]->gscn != 0) {
      MiniKit_InitPieces((*(MINIKIT ***)(world + 0x29c8))[id], 10, buf,
                         buf_end);
      (*(MINIKIT ***)&Char_MiniKit)[id] = (*(MINIKIT ***)(world + 0x29c8))[id];
    } else {
      (*(MINIKIT ***)(world + 0x29c8))[id] = NULL;
      buf->addr -= 0x18;
    }
  }
}

struct AreaData006477f0 {
  char pad0[0x7c];
  u32 flags;
  char pad1[0xbc - 0x80];
};
struct AREADATA_s;
extern AREADATA_s *ADataList;
extern int AREACOUNT;

struct Unk647660Flags {
  char pad0[0x7c];
  u32 flags;
};
struct Unk647660Obj {
  char pad0[0x130];
  Unk647660Flags *f130;
  char pad134[0x297c - 0x134];
  void *p297c;
  i32 i2980;
  u8 b2984;
  char pad2985[0x29c8 - 0x2985];
  i32 **p29c8;
};
void NuGScnRemove(nugscn_s *obj_);

// FUNCTION: LEGOBATMAN 0x00647660
void CharacterMiniKits_Dump(Unk647660Obj *o) {
  i32 i;
  if (o->p297c) {
    NuGScnRemove((nugscn_s *)o->p297c);
    o->p297c = 0;
    o->i2980 = 0;
    o->b2984 = 0;
  }
  if (o->p29c8) {
    if (o->f130 && (o->f130->flags & 5) == 5) {
      if ((*(MINIKIT ***)&Char_MiniKit)) {
        for (i = 0; i < CHARCOUNT; i++) {
          if (o->p29c8[i] && *o->p29c8[i]) {
            NuGScnRemove((nugscn_s *)((void *)*o->p29c8[i]));
            *o->p29c8[i] = 0;
          }
          (*(MINIKIT ***)&Char_MiniKit)[i] = 0;
        }
        (*(i32 *)&characterbuffer_ptr) = g_unk00ad10cc;
      }
    } else {
      for (i = 0; i < AREACOUNT; i++) {
        if (o->p29c8[i] && *o->p29c8[i]) {
          NuGScnRemove((nugscn_s *)((void *)*o->p29c8[i]));
          *o->p29c8[i] = 0;
        }
      }
    }
  }
}

void FUN_005fcbd0(i32 v);

// FUNCTION: LEGOBATMAN 0x00647770
void CollectAllMiniKits(AREASAVE_s *save, u8 *count) {
  if (save != NULL) {
    if (count != NULL)
      *count = 0;
    for (i32 i = 0; i < AREACOUNT; i++) {
      if (((AreaData006477f0 *)ADataList)[i].flags & 0x10) {
        save[i].minikit_complete = 1;
        save[i].pad_0x4[1] = 10;
        if (count != NULL) {
          save[i].pad_0x4[0] = *count;
          *count += 1;
        } else {
          save[i].pad_0x4[0] = 0;
        }
      }
    }
    if (count != NULL)
      FUN_005fcbd0(*count);
  }
}

// FUNCTION: LEGOBATMAN 0x006477f0
int AllMiniKitsDone(char *p, u32 mask) {
  if (!p) {
    return 1;
  }
  u32 m = mask | 0x10;
  for (int i = 0; i < AREACOUNT; i++) {
    if ((m & ((AreaData006477f0 *)ADataList)[i].flags) == m &&
        p[6 + i * 12] == 0) {
      return 0;
    }
  }
  return 1;
}

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y,
                             f32 scale_z, u16 rotate_x, u16 rotate_y,
                             u16 rotate_z, nuhspecial_s *special,
                             i32 rotate_order);
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
WORLDINFO_s *WorldInfo_CurrentlyActive();
float NuFmod(float a, float b);
extern i32 ChallengeMode;
// GLOBAL: LEGOBATMAN 0x009631bc
extern i32 g_unk009631bc;
extern i32 g_unk009631c0;
// GLOBAL: LEGOBATMAN 0x009631c4
extern i32 g_unk009631c4;
// GLOBAL: LEGOBATMAN 0x009631c8
extern i32 g_unk009631c8;

// from saga-pc legoapi/minikits.cpp (_DrawMiniKitCount)
// FUNCTION: LEGOBATMAN 0x00647850
void DrawMiniKitCount(f32 time, f32 scale, i32 amount, i32 total) {
  i32 ids[3];
  ids[1] = -1;
  ids[2] = -1;
  if (ChallengeMode != 0) {
    ids[0] = g_unk009631bc;
  } else {
    ids[0] = g_unk009631c0;
    ids[1] = g_unk009631c4;
    ids[2] = g_unk009631c8;
  }
  if (ids[0] == -1 || time <= 0.0f) {
    return;
  }
  f32 factor = NuSinApprox((i32)(time * 16384.0));
  f32 x = (g_unk0096681c - g_unk00966824) * factor + g_unk00966824;
  f32 y = (((g_unk00966820 - g_unk00966828))) * factor + g_unk00966828;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 3; i++) {
    if (world->lev_objs[ids[i]].active != 0) {
      u16 pitch;
      u16 angle;
      u16 roll;
      if (i == 0) {
        angle = (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 *
                           65536.0);
        pitch = (u16)(i32)(NuSinApprox(angle * 2) * 1820.0);
        roll = 0;
      } else {
        angle = 0;
        pitch = 0;
        if (i == 1) {
          roll = (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 *
                            -65536.0);
        } else {
          roll = (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 *
                            65536.0);
        }
      }
      factor = g_unk0096682c * scale;
      DrawPanel3DObjectNoAlpha(x, y + g_unk00966830, 1.0f, factor, factor,
                               factor, pitch, angle, roll,
                               &world->lev_objs[ids[i]].special, 2);
    }
  }
  char text[32];
  sprintf(text, "%i/%i", amount, total);
  factor = g_unk00966834 * scale;
  Text3D(text, x, y + g_unk00966838, 1.0f, factor, factor, factor, 0, 255, 0,
         127);
}

struct Unk00647eb0Msg {
  char pad0[0xe2];
  u16 fe2;
  char pade4[0xfa - 0xe4];
  u16 ffa;
};
int FindGameMsgs(int type, int unused, int clear, int player,
                 GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);

struct Unk00647b60Obj {
  char pad0[0xc0];
  f32 fc0;
  char padc4[0xe0 - 0xc4];
  u16 fe0;
  u16 fe2;
  char pade4[0xfa - 0xe4];
  u16 ffa;
};
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00647b60
void MiniKit_Tick(Unk00647b60Obj *o) {
  o->fe2 = (u16)(i32)((f32)o->ffa / o->fc0 * FRAMETIME +
                      (FRAMETIME * 16384.0 + (f64)o->fe2));
  o->fe0 = (u16)(i32)(NuSinApprox(o->fe2 * 2) * 1820.0);
}

void NewRumbleAllPlayers(float strength, float duration, i32 frames, i32);
struct GAMECAMERA_s;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, NUVEC *source);
void EndChallenge(i32 mode, i32 b);
// GLOBAL: LEGOBATMAN 0x00aca424
extern i32 g_unk00aca424;
// GLOBAL: LEGOBATMAN 0x00aca42c
extern i32 g_unk00aca42c;
// GLOBAL: LEGOBATMAN 0x00aca434
extern i32 g_unk00aca434;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;

struct Unk00647c10Msg {
  char pad0[0xe0];
  u16 pitch;            // 0xe0
  u16 angle;            // 0xe2
  u16 roll;             // 0xe4
  char pade6[2];        // 0xe6
  nuhspecial_s special; // 0xe8
};

// FUNCTION: LEGOBATMAN 0x00647c10
void FUN_00647c10(Unk00647c10Msg *msg, NUVEC *pos, f32 scale) {
  DrawPanel3DObjectNoAlpha(pos->x, pos->y, pos->z, scale, scale, scale,
                           msg->pitch, msg->angle, msg->roll, &msg->special, 2);
  i32 id = g_unk009631c4;
  if (id != -1 && WORLD->lev_objs[id].active != 0) {
    DrawPanel3DObjectNoAlpha(
        pos->x, pos->y, pos->z, scale, scale, scale, 0, 0,
        (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 * -65536.0),
        &WORLD->lev_objs[id].special, 2);
  }
  id = g_unk009631c8;
  if (id != -1 && WORLD->lev_objs[id].active != 0) {
    DrawPanel3DObjectNoAlpha(
        pos->x, pos->y, pos->z, scale, scale, scale, 0, 0,
        (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 15.0f) / 15.0 * 65536.0),
        &WORLD->lev_objs[id].special, 2);
  }
}

struct Unk00647dd0Msg {
  char pad0[0xe6];
  u16 icon;
};

// from saga-pc legoapi/minikits.cpp (MiniKit_GameMsg_End)
// FUNCTION: LEGOBATMAN 0x00647dd0
void MiniKit_End(Unk00647dd0Msg *message) {
  MiniKitScale = 2.0f;
  if (WorldInfo_CurrentlyActive()->area != NULL && (i16)message->icon != -1) {
    if ((i16)message->icon == g_unk009631c0) {
      ++g_unk00aca42c;
      if (g_unk00aca42c > g_unk00aca424) {
        g_unk00aca42c = g_unk00aca424;
      }
    } else if ((i16)message->icon == g_unk009631bc &&
               g_unk00aca438 < g_unk00aca434) {
      ++g_unk00aca438;
      if (g_unk00aca438 == g_unk00aca434 && g_unk00aca434 >= 10) {
        EndChallenge(2, 1);
      }
    }
  }
  GameAudio_PlaySfx(0x39, NULL, 0, 0);
  NewRumbleAllPlayers(0.6f, 0.0f, 0, 0);
  GameCam_Judder(GameCam, -0.2f, 0, NULL);
}

// FUNCTION: LEGOBATMAN 0x00647eb0
void FUN_00647eb0(void) {
  Unk00647eb0Msg *msgs[0x80];
  i32 n = FindGameMsgs(5, 0, 0, -1, 0, (GAMEMESSAGE_s **)msgs);
  for (i32 i = 0; i < n; i++) {
    msgs[i]->fe2 =
        (u16)(i32)(NuFmod(g_unk00a95ff0.time_elapsed, 4.0f) * 0.25 * 65536.0);
    msgs[i]->ffa = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00647f60
i32 FUN_00647f60(void) { return (WORLD->current_level->flags >> 25) & 1; }

struct Unk00647f80Save {
  char pad0[5];
  u8 count5;
  char pad6[6];
};
struct Unk00647f80Rec {
  char name[8];
  i16 idx;
  char pada[2];
};
struct Unk00647f80Entry {
  char names[0x50];
  u8 n;
  char pad51[3];
};
extern AREASAVE_s *Game_AreaSave;
struct SC_LEVELSAVE;
extern SC_LEVELSAVE *g_unk00aca8fc;
struct SC_MINI;
extern SC_MINI g_unk00ad10e0[];

// FUNCTION: LEGOBATMAN 0x00647f80
void FUN_00647f80(i32 idx) {
  if (idx != -1 && ((Unk00647f80Save *)Game_AreaSave) != 0 &&
      (Unk00647f80Entry *)g_unk00aca8fc != 0) {
    for (i32 i = 0; i < g_unk00aca428; i++) {
      if (((Unk00647f80Save *)Game_AreaSave)[idx].count5 < 10)
        ((Unk00647f80Save *)Game_AreaSave)[idx].count5++;
      i32 k = ((Unk00647f80Rec *)g_unk00ad10e0)[i].idx;
      if (((Unk00647f80Entry *)g_unk00aca8fc)[k].n < 10) {
        NuStrCpy(((Unk00647f80Entry *)g_unk00aca8fc)[k].names +
                     ((Unk00647f80Entry *)g_unk00aca8fc)[k].n * 8,
                 ((Unk00647f80Rec *)g_unk00ad10e0)[i].name);
        ((Unk00647f80Entry *)g_unk00aca8fc)[k].n++;
      }
    }
  }
}

struct Unk00648040Ent {
  void *ptr;
  i32 val;
  u8 flag;
  char pad[0x0f];
};
struct Unk00648040Obj {
  char pad[0x2994];
  Unk00648040Ent ents[2];
};

// FUNCTION: LEGOBATMAN 0x00648040
void FUN_00648040(Unk00648040Obj *o) {
  for (i32 i = 0; i < 2; i++) {
    if (o->ents[i].ptr != 0) {
      NuGScnRemove((nugscn_s *)o->ents[i].ptr);
      o->ents[i].ptr = 0;
      o->ents[i].val = 0;
      o->ents[i].flag = 0;
    }
  }
}
