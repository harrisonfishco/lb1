// batman/unk_00431950.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"

// FUNCTION: LEGOBATMAN 0x00431950
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a10
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00431a30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00431950(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

struct Get4_00431a60 {
  int pad0;
  int v;
  int Get();
};

// FUNCTION: LEGOBATMAN 0x00431a60
int Get4_00431a60::Get() { return v; }

struct EpisodeCheckGame {
  char pad0[0x7bd4];
  u16 v;
  char pad1[0x7be1 - 0x7bd6];
  u8 flag;
};
extern EpisodeCheckGame *g_unk009c59cc;

struct CHEAT_s;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i32 GAMEDEMO;
struct Unk431ac0Ctr {
  i32 i;
  f32 f;
  f32 g;
};

// FUNCTION: LEGOBATMAN 0x00431ac0
f32 FUN_00431ac0(Unk431ac0Ctr *c, f32 delta) {
  if (c) {
    if (Cheat_IsOn(&g_unk00937260) && BonusArea == 0 && GAMEDEMO == 0) {
      f32 v = delta + c->f;
      c->f = v;
      if (v >= 1.0f) {
        if (c->i < 4) {
          c->i++;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      } else if (v <= 0.0f) {
        if (c->i > -4) {
          c->i--;
          c->f = 0.5f;
          c->g = 0.0f;
        }
      }
    }
    return c->f;
  }
  return 0.0f;
}

extern f32 g_unk0093a4a8;
extern f32 g_unk0093a4a4;
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x00431b90
f32 FUN_00431b90(Unk431ac0Ctr *c) {
  if (c != 0) {
    if (Cheat_IsOn(&g_unk00937260) && BonusArea == 0 && GAMEDEMO == 0) {
      i32 inc;
      if (c->f < 1.0f && c->f > 1.0f - g_unk0093a4a8) {
        inc = 1;
      } else {
        inc = 0;
        if (!(c->f > 0.0f && c->f < g_unk0093a4a8 + 0.0)) {
          return c->f;
        }
      }
      c->g += FRAMETIME;
      if (c->g >= g_unk0093a4a4) {
        c->f = 0.5f;
        if (inc) {
          c->i += 1;
        } else {
          c->i += -1;
        }
        c->g = 0.0f;
      }
    }
    return c->f;
  }
  return 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00431d70
i32 GetGameU16_00431d70() { return g_unk009c59cc->v; }

struct AnimSfxObj {
  char pad0[0x50];
  void *model;
  char pad1[0x80 - 0x54];
  char position[0x9d0 - 0x80];
  i16 anim;
};
u32 AnimFlags(void *model, i32 animation);
void GameAudio_PlaySfx(i32 sfx, void *position, i32 flags, i32 volume);

struct CHEAT_s;
struct Unk432380Obj {
  char pad0[0x24c];
  u8 b24c;
};
// GLOBAL: LEGOBATMAN 0x009370c0
extern CHEAT_s g_unk009370c0;
// GLOBAL: LEGOBATMAN 0x00941774
extern i16 g_unk00941774;
// GLOBAL: LEGOBATMAN 0x00941784
extern i16 g_unk00941784;
// GLOBAL: LEGOBATMAN 0x009417a4
extern i16 g_unk009417a4;
i32 Cheat_IsOn(CHEAT_s *cheat);
i32 FUN_00426f80(Unk432380Obj *obj);

extern i32 g_unk00a96070;
extern f32 g_unk00a95fe0, g_unk00a95fe4;
// GLOBAL: LEGOBATMAN 0x00a958a0
extern u32 g_unk00a958a0; // permanent buffer cursor
// GLOBAL: LEGOBATMAN 0x009c59e0
extern u8 *g_unk009c59e0;
extern u8 *g_unk009c59d0;
extern f32 DEFAULTFPS;
// GLOBAL: LEGOBATMAN 0x00a9601c
extern f32 g_unk00a9601c;
extern u8 *g_unk00ab0578;
extern u8 *g_unk00aca8fc;
extern u8 *Game_AreaSave;
// GLOBAL: LEGOBATMAN 0x00ad11c8
extern u8 *g_unk00ad11c8;
extern u8 *Game_CharacterSave;
extern u8 *Game_CompletionSave;
// GLOBAL: LEGOBATMAN 0x00acd7fc
extern u8 *g_unk00acd7fc;
// GLOBAL: LEGOBATMAN 0x00ab08b0
extern u8 *g_unk00ab08b0;
// GLOBAL: LEGOBATMAN 0x00ab3994
extern u8 *g_unk00ab3994;
// GLOBAL: LEGOBATMAN 0x00ad0c10
extern u8 *g_unk00ad0c10;
extern u8 *g_unk00abe2c0;
// GLOBAL: LEGOBATMAN 0x00ad115c
extern u8 *g_unk00ad115c;
// GLOBAL: LEGOBATMAN 0x00ab09b0
extern u8 *g_unk00ab09b0;
// GLOBAL: LEGOBATMAN 0x00ad1160
extern u8 *g_unk00ad1160;
// GLOBAL: LEGOBATMAN 0x00ad1164
extern u8 *g_unk00ad1164;
// GLOBAL: LEGOBATMAN 0x00ab0934
extern i32 g_unk00ab0934;
struct TIMER;
extern f32 g_unk00a95ff0;
// GLOBAL: LEGOBATMAN 0x00a96050
extern f32 g_unk00a96050;
extern i32 Text_Language;
extern void (*Text_GameSetLanguageFn)(i32 language);
// GLOBAL: LEGOBATMAN 0x00a95820
extern void *g_unk00a95820;
extern i16 g_unk009cd6f8;
struct WORLDINFO_s;
extern WORLDINFO_s WorldInfo[];
// GLOBAL: LEGOBATMAN 0x00ab8db0
extern u8 g_unk00ab8db0[];
extern u32 ZeroRTL;
extern void *GameCam;
// GLOBAL: LEGOBATMAN 0x0093ab10
extern char *g_unk0093ab10[];
extern i32 g_unk009c5a00;
extern i32 g_unk00936e34;
extern i32 g_unk00961b30;
extern u8 g_unk00941058[];
extern u8 g_unk009cae40[];

extern "C" void SaveSystemInitialiseEx(i32 slots, i32 (*make_save_hash)(void),
                                       void *save, i32 save_size, i32 arg5,
                                       i32 arg6);
extern "C" void *memset(void *dst, int c, unsigned int n);
void FUN_004dbe60(void);
void ResetSeeds(void);
void ResetTimer(TIMER *timer, f32 reset_time);
void SetAnimBlendMode(i32 mode);
void SetAPIObjPlaySfxByIdFn(void (*play_sfx)(i32, nuvec_s *));
void PlaySfxById(i32 sfx_id, nuvec_s *position);
void SetUnk009a6ea4(i32 v);
i32 NuVideoGetAspect(void);
struct OPTIONSSAVE_s;
f32 SetSfxVolumeFromOptions0059f430(OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions0059f3c0(OPTIONSSAVE_s *options);
void Text_SetLanguage_Game(i32 language);
i32 NuLanguageGet(void);
void Text_SetLanguage(i32 language, i32 unused);
void SetGizActionDefsDefault(void);
i32 FUN_005c9620(void *world, int index);
extern "C" void UnlockCheat(i32 cheat);
void InitPartTable(char **names);
void GameAudio_Reset();
unsigned char NuAnimSetUseQuatsFlag(unsigned char enabled);
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r,
                    u8 entry_g, u8 entry_b, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10,
                    u8 a11, u8 a12, u8 a13, u8 a14, u8 a15, u8 a16, u8 a17);

#define SAVE_AT(off) ((u8 *)g_unk009c59cc + (off))

// STUB: LEGOBATMAN 0x00431d80
void InitGameBeforeConfig(void) {
  if (g_unk00a96070 != 0) {
    NuStrCpy(g_unk009cabdc, "BESLES-55135");
    g_unk00a95fe4 = 0.02f;
  } else {
    NuStrCpy(g_unk009cabdc, "BASLUS-21785");
    g_unk00a95fe4 = 1.0f / 60.0f;
  }
  g_unk00a95fe0 = g_unk00a95fe4;
  DEFAULTFPS = 1.0f / g_unk00a95fe4;
  g_unk00a95fe4 = 1.0f / 60.0f;
  g_unk00a9601c = 0.1f;
  u32 cursor = (g_unk00a958a0 + 15) & ~15;
  g_unk009c59cc = (EpisodeCheckGame *)cursor;
  cursor += 0x7e18;
  cursor = (cursor + 15) & ~15;
  u8 *second = (u8 *)cursor;
  cursor += 0x7e18;
  g_unk00a958a0 = cursor;
  g_unk009c59e0 = second;
  g_unk009c59d0 = SAVE_AT(0x7be8);
  SaveSystemInitialiseEx(6, GetGameU16_00431d70, g_unk009c59cc, 0x7e18, 1,
                         (i32)FUN_004dbe60);
  g_unk00ab0578 = SAVE_AT(4);
  g_unk00aca8fc = SAVE_AT(0x14);
  Game_AreaSave = SAVE_AT(0x77d8);
  g_unk00ad11c8 = SAVE_AT(0x7b38);
  Game_CharacterSave = SAVE_AT(0x7cc4);
  Game_CompletionSave = SAVE_AT(0x7bd4);
  g_unk00acd7fc = SAVE_AT(0x7c60);
  g_unk00ab08b0 = SAVE_AT(0x7bd0);
  g_unk00ab3994 = SAVE_AT(0x7e0c);
  g_unk00ad0c10 = SAVE_AT(0x7bb4);
  g_unk00abe2c0 = SAVE_AT(0x7bb8);
  g_unk00ad115c = SAVE_AT(0x7bda);
  g_unk00ab09b0 = SAVE_AT(0x7e10);
  g_unk00ad1160 = SAVE_AT(0x7be0);
  g_unk00ab0934 = 1;
  g_unk00ad1164 = SAVE_AT(0x7bdc);
  ResetSeeds();
  ResetTimer((TIMER *)&g_unk00a95ff0, 0.0f);
  ResetTimer((TIMER *)&g_unk00a96050, 0.0f);
  SetAnimBlendMode(2);
  SetAPIObjPlaySfxByIdFn(PlaySfxById);
  SetUnk009a6ea4(0);
  u8 *options = SAVE_AT(4);
  i32 aspect = NuVideoGetAspect();
  options[2] &= 0xfc;
  options[0] = 0;
  options[1] = 0;
  options[5] = 10;
  options[4] = 10;
  options[8] = 0;
  options[9] = 0;
  options[6] = 10;
  options[7] = 1;
  if (aspect != 0 && aspect != 3) {
    options[0xc] = 1;
  } else {
    options[0xc] = 0;
  }
  options[0xd] = 10;
  SetSfxVolumeFromOptions0059f430((OPTIONSSAVE_s *)SAVE_AT(4));
  SetMusicVolumeFromOptions0059f3c0((OPTIONSSAVE_s *)SAVE_AT(4));
  i32 language = Text_Language;
  Text_GameSetLanguageFn = Text_SetLanguage_Game;
  if (language != 0 && language != 1 && g_unk00a96070 != 0) {
    Text_SetLanguage(NuLanguageGet(), 0);
  }
  g_unk00a95820 = &g_unk009cd6f8;
  SetGizActionDefsDefault();
  FUN_005c9620(WorldInfo, -1);
  FUN_005c9620(g_unk00ab8db0, -1);
  UnlockCheat(0x35);
  memset(&ZeroRTL, 0, 0x2ec);
  memset(GameCam, 0, 0x240);
  InitPartTable(g_unk0093ab10);
  GameAudio_Reset();
  if (g_unk009c5a00 != 0 || g_unk00936e34 != 0) {
    NuAnimSetUseQuatsFlag(1);
    g_unk00961b30 = 0;
  }
  MenuSetColours(0, 0xff, 0, 0xff, 0xbf, 0, 0, 0x7f, 0xff, 0xff, 0, 0x1f, 0xff,
                 0xff, 0xff, 0xaf, 0xaf, 0xaf);
  g_unk00941058[0] = 0;
  g_unk00941058[1] = 0xff;
  g_unk00941058[2] = 0xff;
  g_unk009cae40[0] = 0;
  g_unk00941058[3] = 0;
  g_unk00941058[4] = 0x80;
  g_unk00941058[5] = 0xff;
  g_unk009cae40[1] = 0;
  g_unk00941058[6] = 0;
  g_unk00941058[7] = 0x50;
  g_unk009cae40[2] = 0;
}

// FUNCTION: LEGOBATMAN 0x00432380
i32 Unk_GetDefaultSfx(Unk432380Obj *obj, i32 sfx) {
  if (obj->b24c != 0xff) {
    if (Cheat_IsOn(&g_unk009370c0))
      return g_unk00941774;
    if (obj->b24c != 0xff && FUN_00426f80(obj))
      return g_unk009417a4;
  }
  if (sfx == -1)
    return g_unk00941784;
  return sfx;
}

struct GameObject_s;
void ReleaseTakeOver(GameObject_s *obj, i32 a);
void FUN_004b63a0(GameObject_s *obj);
void TightRope_Release(GameObject_s *obj);
void Obj00490af0ClearFlag(GameObject_s *obj);
void FUN_004fff00(GameObject_s *obj);
void FUN_00505aa0(GameObject_s *obj);
void FUN_004c6fa0(GameObject_s *obj, i32 arg);

// FUNCTION: LEGOBATMAN 0x00432420
void GameObject_Release_00432420(GameObject_s *obj, i32 flag) {
  FUN_004c6fa0(obj, 0);
  FUN_004b63a0(obj);
  TightRope_Release(obj);
  Obj00490af0ClearFlag(obj);
  FUN_004fff00(obj);
  if (flag != 0) {
    FUN_00505aa0(obj);
    ReleaseTakeOver(obj, 1);
  }
}

struct AISYS_s;
struct AISCRIPT;
struct Unk432480Char {
  char pad0[4];
  u32 flags4;
  char pad8[4];
  char *scriptName;
};
struct Unk432480Obj {
  char pad0[0x54];
  Unk432480Char *chr;
  char pad58[0x1fc - 0x58];
  u32 f1fc;
  char pad200[0x24c - 0x200];
  u8 b24c;
  char pad24d[0x290 - 0x24d];
  u32 f290;
  char pad294[0x2f4 - 0x294];
  u32 f2f4;
  char pad2f8[0x1418 - 0x2f8];
  u32 f1418;
};
struct Unk432480World {
  char pad0[0x12c];
  char *level;
  void *area;
  char pad134[0x2bf8 - 0x134];
  AISYS_s *aiSys;
};

int sprintf(char *buf, const char *fmt, ...);
AISCRIPT *AIScriptFind(AISYS_s *sys, char *name, i32 can_use_default, i32 a,
                       i32 b);
void *Mission_Active(void *ms);
void AIScriptProcessorInit(AISYS_s *sys, void *ai, void *process, void *a,
                           char *name, void *c, i32 d, void *script,
                           void *state);

// GLOBAL: LEGOBATMAN 0x00960894
extern Unk432480World *g_unk00960894;
// GLOBAL: LEGOBATMAN 0x00ab0894
extern i32 FreePlay;

// STUB: LEGOBATMAN 0x00432480
void InitPartyCharacterScript(Unk432480Obj *obj, i32 flag) {
  char buf[32];
  u32 f;
  obj->f1418 &= 0xffff7fff;
  if (obj->b24c == 0xff)
    return;
  if (flag != 0 && (obj->f1fc & 0x80) != 0 &&
      AIScriptFind(g_unk00960894->aiSys, "PlayerControl", 0, 1, 0) != 0) {
    sprintf(buf, "PlayerControl");
    obj->f1418 |= 0x8000;
    goto init;
  }
  if (FreePlay != 0) {
    if (AIScriptFind(g_unk00960894->aiSys, "Freeplay", 0, 1, 0) != 0) {
      sprintf(buf, "Freeplay");
    } else if (AIScriptFind(g_unk00960894->aiSys, "party", 0, 1, 0) != 0) {
      sprintf(buf, "party");
    } else {
      sprintf(buf, "GeneralParty");
    }
  } else if (Mission_Active(0) != 0) {
    if (AIScriptFind(g_unk00960894->aiSys, "Mission", 0, 1, 0) != 0) {
      sprintf(buf, "Mission");
    } else {
      goto party;
    }
  } else {
    if (AIScriptFind(g_unk00960894->aiSys, obj->chr->scriptName, 0, 1, 0) !=
        0) {
      sprintf(buf, obj->chr->scriptName);
    } else {
      f = obj->chr->flags4;
      if ((f & 8) != 0)
        sprintf(buf, "Jedi");
      else if ((i8)f < 0)
        sprintf(buf, "Blaster");
      else
        sprintf(buf, "NoWeapon");
      if (AIScriptFind(g_unk00960894->aiSys, buf, 0, 1, 0) == 0) {
      party:
        if (AIScriptFind(g_unk00960894->aiSys, "party", 0, 1, 0) != 0)
          sprintf(buf, "party");
        else
          sprintf(buf, "GeneralParty");
      }
    }
  }
init:
  obj->f290 = 0;
  obj->f2f4 = 0;
  AIScriptProcessorInit(g_unk00960894->aiSys, &obj->f290, &obj->f290, 0, buf,
                        (obj->f1fc & 0x1000) == 0 ? (void *)"InActive" : 0, 1,
                        0, 0);
}

extern i32 VehicleArea;
extern i32 g_unk00aca57c;
extern f32 g_unk009652c8;
extern f32 g_unk00ab0848;
extern f32 AreaPickupScale;
extern char *WORLD;
i32 FUN_006338d0(char *world);
i32 AddGameDebris(void *system, i32 type, nuvec_s *position);

struct Unk00432860Obj {
  char pad0[0x7c];
  f32 pos[3];
  char pad88[0x94 - 0x88];
  f32 f94;
  f32 f98;
  f32 f9c;
  char pada0[0xdc - 0xa0];
  u32 cdc;
  char pade0[0xfd - 0xe0];
  u8 bfd;
  char padfe[0x102 - 0xfe];
  u8 b102;
};

// FUNCTION: LEGOBATMAN 0x00432860
void FUN_00432860(Unk00432860Obj *obj) {
  if (obj->cdc > 0) {
    i32 area = VehicleArea;
    if (area != 0) {
      if (FUN_006338d0(WORLD) == 0) {
        g_unk00ab0848 = g_unk009652c8 + 1.0;
        return;
      }
      area = VehicleArea;
    }
    if (obj->b102 != 1) {
      if (area == 0)
        return;
    } else if (area == 0) {
      AddGameDebris(*(void **)(WORLD + 0x138), 0x16, (nuvec_s *)obj->pos);
      if (VehicleArea == 0 && g_unk00aca57c == 0)
        return;
    }
    obj->f94 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f98 += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->f9c += (qrand() * (1.0f / 65535.0f) * 0.2f - 0.1f) * AreaPickupScale;
    obj->bfd = 0;
  }
}

struct Unk432c60Blk {
  u32 w[7];
};

struct Unk432c60Obj {
  char pad0[0x3cc];
  u8 b3cc;
  char b3cd;
  char pad3ce[0x3e8 - 0x3ce];
  Unk432c60Blk blk;
  char pad404[0x490 - 0x404];
  u32 c490;
  char pad494[0x1144 - 0x494];
  char *item;
  char pad1148[0x1410 - 0x1148];
  u32 fpad : 25;
  u32 fbit : 1;
  char pad1414[0x1428 - 0x1414];
  u32 c1428;
  char pad142c[0x143c - 0x142c];
  u32 c143c;
  char pad1440[0x15b0 - 0x1440];
  i16 id;
};
char *Unk_FindItemByIds(i32 id);
char *Unk_FindItemByIdReverse(i32 id, i32 useMask);
void FUN_00427150(Unk432c60Obj *obj);

// FUNCTION: LEGOBATMAN 0x00432c60
void FUN_00432c60(Unk432c60Obj *obj, i32 flag) {
  char *old = obj->item;
  if (old) {
    if (flag) {
      obj->item = Unk_FindItemByIdReverse(obj->id, 1);
      if (obj->item == 0) {
        obj->item = Unk_FindItemByIds(obj->id);
      }
    } else {
      obj->item = Unk_FindItemByIds(obj->id);
    }
  } else {
    obj->item = 0;
  }
  if (old != obj->item) {
    u32 c = obj->c143c;
    u8 a = obj->b3cc;
    u32 bit = obj->fbit;
    char b = obj->b3cd;
    Unk432c60Blk blk = obj->blk;
    u32 d = obj->c1428;
    u32 e = obj->c490;
    FUN_00427150(obj);
    obj->c143c = c;
    obj->fbit = bit;
    obj->b3cc = a;
    obj->b3cd = b;
    obj->blk = blk;
    obj->c1428 = d;
    obj->c490 = e;
  }
}

// FUNCTION: LEGOBATMAN 0x00432df0
void AnimSfxPlay_00432df0(AnimSfxObj *obj, void *position) {
  if (AnimFlags(obj->model, obj->anim) & 0x1000000) {
    if (position != 0) {
      GameAudio_PlaySfx(0x70, position, 0, 0);
    } else {
      GameAudio_PlaySfx(0x71, obj->position, 0, 0);
    }
  }
}

extern void *g_unk009ca7a4;
extern void *g_unk009ca874;
extern void *g_unk009ca8a0;
extern void *g_unk009ca838;
i32 FUN_00503f10(void);
i32 FUN_00508840();
i32 FUN_0050c0f0();
struct Unk432eb0World {
  char pad0[0x12c];
  void *level;
};
extern "C" i32 Players_AveragePos(f32 *position, void *socket_position);
Unk432eb0World *WorldInfo_CurrentlyActive(void);

// FUNCTION: LEGOBATMAN 0x00432eb0
i32 NearbyPlayerCheck_00432eb0() {
  Unk432eb0World *w = WorldInfo_CurrentlyActive();
  struct {
    i32 a[14];
  } sock;
  struct {
    f32 x, y, z;
  } pos;
  if (Players_AveragePos((f32 *)&pos, &sock)) {
    if (w->level == g_unk009ca7a4 && pos.z < -20.0f) {
      return 1;
    }
    if (w->level == g_unk009ca874 && FUN_0050c0f0() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca8a0 && FUN_00503f10() == 1) {
      return 1;
    }
    if (w->level == g_unk009ca838 && FUN_00508840() == 1) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00433140
int ReturnZero_00433140() { return 0; }

struct EpisodeCheckEntry {
  char pad0[4];
  u16 id;
};

struct EpisodeCheckObj {
  char pad0[0xc9];
  u8 active;
  char pad1[0x128 - 0xca];
  u16 id;
};

extern EpisodeCheckEntry *EDataList;

struct CharDataView {
  char pad0[4];
  u32 flags;
};

struct CharDataBlock {
  char pad0[0x13c];
  u32 f13c;
  u32 out;
  u32 f144;
  u32 f148;
  char pad1[0x150 - 0x14c];
  u8 f150;
  char pad2[0x235 - 0x151];
  i8 f235;
  char pad3;
  i8 f237;
  char pad4[0x240 - 0x238];
};

extern "C" i32 SecurityDoorType_Find(char *name);
extern "C" i32 FUN_00641230(i32 a, i32 b);
extern CharDataView *CDataList;
extern CharDataBlock *GCDataList;
extern u32 g_unk00acb834;
extern i8 g_unk009ce749;
extern i8 g_unk009ce74a;
extern i16 g_unk00936438;

// FUNCTION: LEGOBATMAN 0x00433600
void CharFlagsUpdate_00433600() {
  CharDataBlock *g = GCDataList;
  CharDataView *c = CDataList;
  i32 noDoor = SecurityDoorType_Find("NoDoor");
  i32 loveHearts = SecurityDoorType_Find("LoveHearts");
  i32 i;

  g_unk00acb834 |= 0x3ffff;
  for (i = 0; i < CHARCOUNT; i++, c = (CharDataView *)((char *)c + 0x48), g++) {
    u32 f;
    u32 h;
    if (c->flags & 0x2000) {
      continue;
    }
    if (FUN_00641230(i, 2))
      g->out |= 1;
    if (FUN_00641230(i, 4))
      g->out |= 2;
    if (FUN_00641230(i, 8))
      g->out |= 4;
    if (FUN_00641230(i, 1))
      g->out |= 8;
    if (FUN_00641230(i, 0x80))
      g->out |= 0x10;
    if (FUN_00641230(i, 0x40))
      g->out |= 0x20;
    if (FUN_00641230(i, 0x20))
      g->out |= 0x40;
    if (FUN_00641230(i, 0x10))
      g->out |= 0x80;
    f = g->f13c;
    if (f & 0x400000)
      g->out |= 0x100;
    if (f & 0x4000000)
      g->out |= 0x200;
    if (f & 0x800000)
      g->out |= 0x400;
    h = g->f148;
    if (h & 0x4000000)
      g->out |= 0x800;
    if (f & 0x1000000) {
      u8 v = g->f237;
      if (v == g_unk009ce749)
        g->out |= 0x1000;
      if (v == g_unk009ce74a)
        g->out |= 0x2000;
    }
    if (g->f150 & 1)
      g->out |= 0x4000;
    if (h & 0x40000000)
      g->out |= 0x80;
    if (g->f144 & 0x40000)
      g->out |= 1;
    if (g->f235 == noDoor)
      g->out |= 0x20000;
    if (g->f235 == loveHearts)
      g->out |= 0x10000;
    if (i == g_unk00936438)
      g->out |= 0x8000;
  }
}

// FUNCTION: LEGOBATMAN 0x004338a0
i32 EpisodeObjMatchesFirst(EpisodeCheckObj *obj) {
  if (g_unk009c5a00 != 0 && g_unk009c59cc->flag == 0 && obj->active != 0 &&
      EPISODECOUNT > 0 && obj->id == EDataList->id) {
    return 1;
  }
  return 0;
}

extern char **TTab;
extern char *g_unk00acb7f0;
extern i16 g_unk009cd6f8;

struct Vec433c40 {
  f32 x, y, z;
};
void NuVecRotateY(Vec433c40 *v, Vec433c40 *v0, i32 a);
i32 AddGameDebris(void *system, i32 type, Vec433c40 *position);

// FUNCTION: LEGOBATMAN 0x00433c40
void FUN_00433c40(char *obj) {
  if ((*(u8 *)(obj + 0x1fc) & 0x80) && VehicleArea == 0) {
    char *p54 = *(char **)(obj + 0x54);
    u32 flags = *(u32 *)(*(char **)(p54 + 0x24) + 0x13c);
    if ((flags & 0x4000000) && (*(u8 *)(obj + 0x1310) & 0x20) &&
        *(u8 *)(obj + 0x9db) == 0xff && !(*(u32 *)(p54 + 4) & 0x40002000) &&
        !(flags & 0x101000)) {
      f32 best = -100.0f;
      Vec433c40 pos;
      pos.x = *(f32 *)(obj + 0x5c);
      pos.y = *(f32 *)(obj + 0x1524) * *(f32 *)(obj + 0xa8) +
              *(f32 *)(obj + 0x60) + 0.05f;
      pos.z = *(f32 *)(obj + 0x64);
      i32 i = 0;
      f32 *p = (f32 *)(obj + 0xbd0);
      for (; i < 20; i++, p += 16) {
        if (*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x174) &
            (1 << i)) {
          Vec433c40 tmp;
          tmp.x = p[-2] - *(f32 *)(obj + 0x5c);
          tmp.z = p[0] - *(f32 *)(obj + 0x64);
          NuVecRotateY(&tmp, &tmp, -(i32) * (u16 *)(obj + 0x246));
          if (tmp.z > best) {
            best = tmp.z;
            pos.x = p[-2];
            pos.z = p[0];
          }
        }
      }
      AddGameDebris(*(void **)(WORLD + 0x138), 0x85, &pos);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00434090
void FUN_00434090(char *dst) {
  char *s = g_unk00acb7f0;
  if (s == 0)
    s = TTab[g_unk009cd6f8];
  NuStrCpy(dst, s);
}

struct Save4_00434120 {
  i32 a, b, c, d;
};
struct Unk434120Item {
  char pad0[0x18];
  u8 b18;
  char pad19[0x50 - 0x19];
};
struct Unk434120List {
  Unk434120Item *items;
  i32 count;
};
// GLOBAL: LEGOBATMAN 0x009c59f0
extern Save4_00434120 g_9c59f0;
// GLOBAL: LEGOBATMAN 0x009c59d4
extern i32 g_9c59d4;
// GLOBAL: LEGOBATMAN 0x009c59d8
extern f32 g_9c59d8;
// GLOBAL: LEGOBATMAN 0x009c59dc
extern f32 g_9c59dc;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern char *g_ad11c0;
// GLOBAL: LEGOBATMAN 0x00ad11c4
extern i32 g_ad11c4;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_936e34;
// GLOBAL: LEGOBATMAN 0x00937260
extern char g_937260[];
// GLOBAL: LEGOBATMAN 0x00ac6f40
extern void (*g_ac6f40)();
// GLOBAL: LEGOBATMAN 0x00aca560
extern i32 g_aca560;
// GLOBAL: LEGOBATMAN 0x00aca554
extern char *g_aca554;
// GLOBAL: LEGOBATMAN 0x00853998
extern f32 g_853998;
// GLOBAL: LEGOBATMAN 0x009363b0
extern i16 g_9363b0;
// GLOBAL: LEGOBATMAN 0x009363b2
extern i16 g_9363b2;
// GLOBAL: LEGOBATMAN 0x009363b4
extern i16 g_9363b4;
// GLOBAL: LEGOBATMAN 0x009363b8
extern i16 g_9363b8;
// GLOBAL: LEGOBATMAN 0x00acb81c
extern char *g_acb81c;
// GLOBAL: LEGOBATMAN 0x00937dc0
extern u32 g_937dc0;
// GLOBAL: LEGOBATMAN 0x00937dc4
extern u32 g_937dc4;
// GLOBAL: LEGOBATMAN 0x00965a14
extern Unk434120List *g_965a14;
// GLOBAL: LEGOBATMAN 0x00ab096c
extern char *g_ab096c;
// GLOBAL: LEGOBATMAN 0x00ab09b4
extern i32 g_ab09b4;
void Cheats_TurnOff(i32 cheat);
void UnlockCheat(i32 cheat);
i32 Cheat_SetOn(void *cheat, i32 on, i32 unused);
void Unk_005d4ee0();
void FUN_004090c0();
void FUN_006145d0();
char *FUN_0060ff90(i32 a, i32 b);
void FUN_004ecdb0();
extern "C" void *memset(void *dst, int c, unsigned int n);

// STUB: LEGOBATMAN 0x00434120
// Original is a plain cdecl function; the diff is in how the compiler orders
// the global reloads between the many stores through g_unk009c59cc.
void FUN_00434120() {
  char *g;
  u8 prev = 0;
  i32 i;
  g_9c59f0 = *(Save4_00434120 *)((char *)g_unk009c59cc + 4);
  memset(g_unk009c59cc, 0, 0x7e18);
  *(Save4_00434120 *)((char *)g_unk009c59cc + 4) = g_9c59f0;
  *(u32 *)&g_9c59d8 = 0;
  g_9c59d8 = 0.5f;
  g_9c59d4 = 0;
  *(u32 *)&g_9c59dc = 0;
  g_9c59dc = 0.0f;
  ((char *)g_unk009c59cc)[1] = 5;
  if (g_ad11c0 == 0) {
    ((char *)g_unk009c59cc)[0x77da] = 1;
  } else if (g_936e34 == 0) {
    ((char *)g_unk009c59cc)[*(i16 *)(g_ad11c0 + 4) * 12 + 0x77da] = 1;
  } else {
    for (i = 0; i < g_ad11c4; i++) {
      if (g_ad11c0[i * 0x20 + 0x1b] & 1) {
        ((char *)
             g_unk009c59cc)[*(i16 *)(g_ad11c0 + i * 0x20 + 4) * 12 + 0x77da] =
            1;
      }
    }
  }
  Cheats_TurnOff(0);
  i32 c = Cheat_SetOn(g_937260, 1, 1);
  if (c != -1) {
    UnlockCheat(c);
  }
  Unk_005d4ee0();
  if (g_ac6f40 != 0) {
    g_ac6f40();
  }
  FUN_004090c0();
  for (i = 0; i < g_aca560; i++) {
    *(f32 *)((char *)g_unk009c59cc + i * 12 + 0x77d4) =
        (f32) * (u16 *)(g_aca554 + i * 0xbc + 0x8c);
  }
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b38) = g_853998;
  *(i32 *)(g + 0x7b3c) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b44) = g_853998;
  *(i32 *)(g + 0x7b48) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b50) = g_853998;
  *(i32 *)(g + 0x7b54) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b5c) = g_853998;
  *(i32 *)(g + 0x7b60) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b68) = g_853998;
  *(i32 *)(g + 0x7b6c) = 100000;
  g = (char *)g_unk009c59cc;
  *(f32 *)(g + 0x7b74) = g_853998;
  *(i32 *)(g + 0x7b78) = 100000;
  FUN_006145d0();
  if (g_9363b0 != -1) {
    ((char *)g_unk009c59cc)[g_9363b0 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b0 + 0x7cc4] |= 1;
  }
  if (g_9363b2 != -1) {
    ((char *)g_unk009c59cc)[g_9363b2 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b2 + 0x7cc4] |= 1;
  }
  if (g_9363b4 != -1) {
    ((char *)g_unk009c59cc)[g_9363b4 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b4 + 0x7cc4] |= 1;
    if (g_acb81c != 0) {
      *(u32 *)(g_acb81c + g_9363b4 * 0x48) = g_937dc0;
    }
  }
  if (g_9363b8 != -1) {
    ((char *)g_unk009c59cc)[g_9363b8 + 0x7cc4] |= 2;
    ((char *)g_unk009c59cc)[g_9363b8 + 0x7cc4] |= 1;
    if (g_acb81c != 0) {
      *(u32 *)(g_acb81c + g_9363b8 * 0x48) = g_937dc4;
    }
  }
  FUN_0060ff90(0, 0)[0x38] = 1;
  FUN_0060ff90(1, 0)[0x38] = 1;
  for (i = 0; i < g_965a14->count; i++) {
    u8 v = g_965a14->items[i].b18;
    if (v != prev) {
      prev = v;
      *(u32 *)((char *)g_unk009c59cc + 0x7bb4) |= 1 << i;
    }
  }
  FUN_004ecdb0();
  if (g_ab096c != 0) {
    for (i = 0; i < g_ab09b4; i++) {
      *(u16 *)(g_ab096c + i * 0x51c + 0x516) = 0;
    }
  }
}

struct CheatSysView434e90 {
  char **entries;
  i32 count;
};
extern CheatSysView434e90 *CheatSystem;

void FUN_004eced0(i32 n);

void FUN_004ecea0(i32 n);

// STUB: LEGOBATMAN 0x00434da0
void FUN_00434da0() {
  i32 n = 0;
  for (i32 i = 0; i < CheatSystem->count; i++) {
    char *c = *(char **)((char *)CheatSystem->entries + i * 0x1c);
    if (c && !((*(u64 *)(c + 8)) & 0x1000000)) {
      UnlockCheat(i);
      FUN_004ecea0(n);
      char *e = (char *)CheatSystem->entries + i * 0x1c + 0xf;
      if (*e != -1) {
        struct Flag {
          u8 bits;
          u8 pad[11];
        };
        if (!(((Flag *)((char *)g_unk009c59cc + 0x77df))[*e].bits & 1)) {
          ((Flag *)((char *)g_unk009c59cc + 0x77df))[*e].bits |= 1;
        }
      }
      n++;
    }
  }
  i32 m1 = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7b98) = m1;
  *(i32 *)((char *)g_unk009c59cc + 0x7b9c) = m1;
  *(i32 *)((char *)g_unk009c59cc + 0x7ba0) = m1;
}

// FUNCTION: LEGOBATMAN 0x00434e90
void Cheats_UnlockFlagged_00434e90() {
  i32 n = 0;
  for (i32 i = 0; i < CheatSystem->count; i++) {
    char *c = *(char **)((char *)CheatSystem->entries + i * 0x1c);
    if (c && ((*(u64 *)(c + 8)) & 0x2000000)) {
      UnlockCheat(i);
      FUN_004eced0(n);
      c = *(char **)((char *)CheatSystem->entries + i * 0x1c);
      if ((*(u64 *)(c + 8)) & 0x2000000) {
        Cheat_SetOn(c, 1, 1);
      }
      n++;
    }
  }
  *(i32 *)((char *)g_unk009c59cc + 0x7ba8) = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7bac) = -1;
  *(i32 *)((char *)g_unk009c59cc + 0x7bb0) = -1;
}

struct CoinPacket00434f60 {
  char pad0[8];
  i16 lastCoin;
};
struct Player00434f60 {
  char pad0[0xb88];
  CoinPacket00434f60 *coinPacket;
  char padb8c[0x1410 - 0xb8c];
  u32 flags1410;
};
struct CoinType00434f60 {
  char pad0[0xd];
  u8 randomCount;
  char pade[0x10 - 0xe];
  i16 firstModel;
  char pad12[0x3c - 0x12];
};
struct Object00434f60 {
  char pad0[0x1fc];
  u32 flags1fc;
  char pad200[0x1410 - 0x200];
  u32 flags1410;
  char pad1414[0x1648 - 0x1414];
};

extern GameObject_s *Player[8];
extern Object00434f60 *g_unk00ab364c;
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x0093e348
extern CoinType00434f60 g_unk0093e348[];
extern f32 g_unk009cb090;
extern i32 g_unk009c5a10;
extern i32 g_unk00aca424, g_unk00aca42c, g_unk00aca434;
// GLOBAL: LEGOBATMAN 0x00aca438
extern i32 g_unk00aca438;
extern i32 g_unk00aca89c;

void MenuReset(void);
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface);
f32 FUN_004b9f70(void);
void Jump_AvgPlayerValue();
void SetPlayer();
i32 GetRandomCoinType();
void GameFog_Reset(void);
struct UnkShadowObj;
void ConfigureComplexShadow(UnkShadowObj *object);

// FUNCTION: LEGOBATMAN 0x00434f60
void FUN_00434f60() {
  i32 i;
  Player00434f60 **players = (Player00434f60 **)Player;
  if (g_unk00960894->level[0x64] & 2) {
    MenuReset();
  }
  for (i = 0; i < 8; ++i) {
    if (players[i] != 0 && (players[i]->flags1410 & 0x10000000) == 0) {
      ResetPlayer((char *)players[i], 1, 0, 1);
    }
  }
  f32 speed = FUN_004b9f70();
  if (speed > g_unk009cb090) {
    g_unk009cb090 = speed;
  }
  Jump_AvgPlayerValue();
  SetPlayer();
  g_unk00aca42c = g_unk00960894->area != 0 ? g_unk00aca424 : 0;
  g_unk00aca438 = g_unk00aca434;
  g_unk00aca89c = 0;
  g_unk009c5a10 = 0;
  for (i = 0; i < 2; ++i) {
    if (players[i] != 0 && players[i]->coinPacket != 0) {
      CoinType00434f60 *type = &g_unk0093e348[GetRandomCoinType()];
      players[i]->coinPacket->lastCoin = type->firstModel;
      if (type->randomCount > 0) {
        players[i]->coinPacket->lastCoin +=
            (i16)(qrand() / (0xffff / type->randomCount + 1));
      }
    }
  }
  Object00434f60 *object = g_unk00ab364c;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) != 0 && (object->flags1fc & 0x1000) != 0) {
      object->flags1410 |= 0x800;
    }
  }
  GameFog_Reset();
  ConfigureComplexShadow(0);
}

struct nuhspecial_s;
struct GAMECAMERA_s;
struct PART_s;

struct Owner00435ea0 {
  char pad0[0x68];
  nuvec_s velocity;
  char pad74[0x80 - 0x74];
  nuvec_s position;
  char pad8c[0x24c - 0x8c];
  i8 playerIndex;
};

struct PART_s {
  NUMTX transform;
  char pad40[0xd4 - 0x40];
  Owner00435ea0 *owner;
  char padd8[0xe4 - 0xd8];
  f32 radius;
  char pade8[0x10c - 0xe8];
  u32 flags;
  char pad110[0x142 - 0x110];
  i16 type;
  char pad144[0x14c - 0x144];
  nuhspecial_s *special;
  char pad150[0x1b8 - 0x150];
  void (*deflectFn)(PART_s *part);
  char pad1bc[0x228 - 0x1bc];
  i32 forceFlags;
};

struct ADDPART_s {
  NUMTX *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity;   // 0x08
  GameObject_s *owner; // 0x0c
  u32 pad10;
  f32 startRadius; // 0x14
  f32 pad18;
  f32 gravity; // 0x1c
  u32 pad20;
  nuhspecial_s *special; // 0x24
  i32 partId;            // 0x28
  u32 flags;             // 0x2c
  u32 pad30[4];
  void (*collisionFn)(PART_s *part); // 0x40
  u32 pad44[(0x9c - 0x44) / 4];
  f32 timeStep; // 0x9c
  u32 pada0[(0xd8 - 0xa0) / 4];
};

struct Deflector00435ea0 {
  char pad0[0x5a];
  u16 facingAngle;
  char pad5c[0x1fc - 0x5c];
  u8 flags1fc;
  char pad1fd[0x9db - 0x1fd];
  i8 context;
  char pad9dc[0x112c - 0x9dc];
  void **pad;
};

extern ADDPART_s Default_ADDPART;

void KillPart(PART_s *part, i32 reason);
PART_s *AddPart(ADDPART_s *parameters);
void PartCollide_3D(PART_s *part);
void Jump_CalcLaunchVel(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav);
void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);
i32 ObjHitObj_Flags(GameObject_s *object);
struct Unk63a200Obj;
i32 FUN_0063a200(Unk63a200Obj *obj);
void NewRumble(void *pad, f32 strength, i32 a);
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void FUN_004c3920(char *p);

// FUNCTION: LEGOBATMAN 0x00435ea0
void FUN_00435ea0(PART_s *part, Deflector00435ea0 *object, f32 speed,
                  f32 gravity, i32 deflect, i32 debris) {
  NUMTX matrix = part->transform;
  u32 flags = part->flags;
  i32 type = part->type;
  Owner00435ea0 *owner = part->owner;
  nuhspecial_s *special = part->special;
  f32 radius = part->radius;
  nuvec_s velocity;
  ADDPART_s params;
  KillPart(part, 0);
  if (deflect != 0 && owner != 0) {
    if ((object->flags1fc & 0x80) != 0 && owner->playerIndex == -1) {
      Jump_CalcLaunchVel((f32 *)&velocity, (f32 *)&matrix.m30,
                         (f32 *)&owner->position, (f32 *)&owner->velocity,
                         speed, gravity);
    } else {
      velocity.x = velocity.y = 0.0f;
      velocity.z = 2.0f;
      NuVecRotateX(&velocity, &velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * -5461.0f));
      NuVecRotateY((Vec433c40 *)&velocity, (Vec433c40 *)&velocity,
                   (i32)(qrand() * (1.0f / 65535.0f) * 10922.0f +
                         (object->facingAngle - 0x1555)));
    }
    params = Default_ADDPART;
    params.matrix = &matrix;
    params.velocity = &velocity;
    params.startRadius = radius;
    params.gravity = gravity;
    params.partId = type;
    params.special = special;
    params.flags = flags;
    params.owner = (GameObject_s *)object;
    params.collisionFn = PartCollide_3D;
    params.timeStep = FRAMETIME;
    PART_s *deflected = AddPart(&params);
    if (deflected != 0) {
      deflected->forceFlags = ObjHitObj_Flags((GameObject_s *)object);
      if (part->deflectFn != 0) {
        part->deflectFn(deflected);
      }
    }
  }
  if (object != 0) {
    if (object->context == 0x18) {
      FUN_0063a200((Unk63a200Obj *)object);
    }
    NewRumble(*object->pad, 0.75f, 0);
    GameCam_Judder((GAMECAMERA_s *)GameCam, -0.2f, 0, 0);
    if (debris != -1) {
      FUN_004c3920((char *)object);
    }
  }
}

extern char *g_unk00ab3960;
extern char *g_unk00ab3964;
extern const f32 g_unk00851af4;
void NewBuzz(void *pad, f32 duration, i32 a);
void NewRumble(void *pad, f32 strength, i32 a);

// FUNCTION: LEGOBATMAN 0x00436ad0
void FUN_00436ad0(char *obj, i32 mode) {
  if (mode == 1) {
    u8 flags = obj[0x216];
    if (flags != 0xff) {
      if (flags & 1) {
        if (g_unk00ab3960 != 0) {
          NewBuzz(**(void ***)(g_unk00ab3960 + 0x112c), g_unk00851af4, 0);
          NewRumble(**(void ***)(g_unk00ab3960 + 0x112c), g_unk00850fa4, 0);
        }
      }
      if (obj[0x216] & 2) {
        if (g_unk00ab3964 != 0) {
          NewBuzz(**(void ***)(g_unk00ab3964 + 0x112c), g_unk00851af4, 0);
          NewRumble(**(void ***)(g_unk00ab3964 + 0x112c), g_unk00850fa4, 0);
        }
      }
    }
  }
}

extern "C" char *ADataList;
extern "C" i32 AREACOUNT;
extern "C" void FUN_00434630(char *world);
extern "C" void FUN_00496420(void);

// FUNCTION: LEGOBATMAN 0x00436c80
void FUN_00436c80(i32 flag) {
  i32 i;
  for (i = 0; i < AREACOUNT; i++) {
    if (flag == 0 || *(u16 *)(ADataList + i * 0xbc + 0x8c) != 0) {
      ((char *)g_unk009c59cc)[i * 12 + 0x77da] = 1;
      ((char *)g_unk009c59cc)[i * 12 + 0x77db] = 1;
      u16 n = *(u16 *)(ADataList + i * 0xbc + 0x8c);
      if (n > 0) {
        *(f32 *)((char *)g_unk009c59cc + i * 12 + 0x77e0) = (f32)((f64)n - 0.5);
      }
      if (flag != 0) {
        ((char *)g_unk009c59cc)[i * 12 + 0x77df] |= 2;
      }
    }
  }
  ((char *)g_unk009c59cc)[3] = 1;
  if (WORLD != 0 && *(i32 *)(WORLD + 0x12c) != 0 &&
      (*(u32 *)(*(char **)(WORLD + 0x12c) + 0x64) & 0x1000000) != 0) {
    FUN_00434630(WORLD);
  }
  FUN_00496420();
}
