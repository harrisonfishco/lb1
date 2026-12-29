// gameapi/saveload_unk.cpp: placed by tools/new.py. The leaked __FILE__ says
// gameapi/gui/gamemenu/apisave.c (C linkage below to match).

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include "menu_unk.h"
#include <stddef.h>
#include <stdio.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// GLOBAL: LEGOBATMAN 0x0099efd0
extern i32 SAVESLOTS;
typedef void (*SAVE_VOID_FN)(void);
// GLOBAL: LEGOBATMAN 0x0099efd4
extern f32 memcard_autosavecanceldelay;
// GLOBAL: LEGOBATMAN 0x00ad73d0
extern f32 memcard_loadmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e4
extern f32 memcard_loadresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73d4
extern f32 memcard_savemessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e8
extern f32 memcard_saveresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad7398
extern f32 memcard_autosavepredelay;
// GLOBAL: LEGOBATMAN 0x00ad739c
extern f32 memcard_autosavepostdelay;
// GLOBAL: LEGOBATMAN 0x00ad73a0
extern i32 memcard_autosaveinprogress;
// GLOBAL: LEGOBATMAN 0x00ad73d8
extern f32 memcard_formatmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73ec
extern f32 memcard_formatresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73dc
extern f32 memcard_createmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f0
extern f32 memcard_createresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e0
extern f32 memcard_deletemessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f4
extern f32 memcard_deleteresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f8
extern f32 memcard_message_delay;
// GLOBAL: LEGOBATMAN 0x00ad73fc
extern f32 memcard_result_delay;
// GLOBAL: LEGOBATMAN 0x00969010
extern i32 saveload_cardtype;
// GLOBAL: LEGOBATMAN 0x00ad73c0
extern i32 memcard_justformatted;
// GLOBAL: LEGOBATMAN 0x00ad3434
extern i32 saveload_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x00ad7394
extern i32 memcard_autosavestarted;
// GLOBAL: LEGOBATMAN 0x00ad738c
extern i32 memcard_savefailed;
// GLOBAL: LEGOBATMAN 0x00ad7390
extern i32 memcard_autosaveneeded;
// GLOBAL: LEGOBATMAN 0x00ad73a4
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x00ad7374
extern i32 memcard_loadneeded;
// GLOBAL: LEGOBATMAN 0x00969018
extern i32 saveload_cardformatted;
// GLOBAL: LEGOBATMAN 0x00ad7368
extern i32 memcard_slot;
// GLOBAL: LEGOBATMAN 0x00ad7380
extern i32 memcard_loadcorrupt;
// GLOBAL: LEGOBATMAN 0x00ad7378
extern i32 memcard_loadstarted;
// GLOBAL: LEGOBATMAN 0x00ad737c
extern i32 memcard_loadfailed;
// GLOBAL: LEGOBATMAN 0x00ad3420
extern i32 saveload_error;
// GLOBAL: LEGOBATMAN 0x0096901c
extern i32 saveload_autosave;
// GLOBAL: LEGOBATMAN 0x00ad72cc
extern i32 MenuLoadOccurred;
// GLOBAL: LEGOBATMAN 0x00ad7384
extern i32 memcard_saveneeded;
// GLOBAL: LEGOBATMAN 0x00ad7388
extern i32 memcard_savestarted;
// GLOBAL: LEGOBATMAN 0x00ad73a8
extern i32 memcard_deleteneeded;
// GLOBAL: LEGOBATMAN 0x00ad73ac
extern i32 memcard_deletestarted;
// GLOBAL: LEGOBATMAN 0x00ad73b0
extern i32 memcard_deletefailed;
// GLOBAL: LEGOBATMAN 0x00ad73b4
extern i32 memcard_formatme;
// GLOBAL: LEGOBATMAN 0x00ad73b8
extern i32 memcard_formatting;
// GLOBAL: LEGOBATMAN 0x00ad73bc
extern i32 memcard_formatfailed;
// GLOBAL: LEGOBATMAN 0x00ad72d4
extern i32 MenuSaveOccurred;
// GLOBAL: LEGOBATMAN 0x00ad7430
extern SAVE_VOID_FN savesuccessfn;

extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00ad7355
extern u8 MENUFLASH0R;
// GLOBAL: LEGOBATMAN 0x0099e3d7
extern u8 MENUFLASH0G;
// GLOBAL: LEGOBATMAN 0x0099e3d8
extern u8 MENUFLASH0B;
// GLOBAL: LEGOBATMAN 0x0099e3d9
extern u8 MENUFLASH1R;
// GLOBAL: LEGOBATMAN 0x00ad7356
extern u8 MENUFLASH1G;
// GLOBAL: LEGOBATMAN 0x0099e3da
extern u8 MENUFLASH1B;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 menu_pulsate;
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 MENUENTRYR;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 MENUENTRYG;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 MENUENTRYB;
// GLOBAL: LEGOBATMAN 0x0099e474
extern unsigned short *g_txt_GEN_NEWSAVE;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;
extern f32 MenuTextScale;
// GLOBAL: LEGOBATMAN 0x00ad742c
extern i32 memcard_slotsused;
// GLOBAL: LEGOBATMAN 0x00ad7350
extern u8 MENUNORMALB;
// GLOBAL: LEGOBATMAN 0x0099e3d0
extern u8 MENUNORMALR;
// GLOBAL: LEGOBATMAN 0x0099e3d1
extern u8 MENUNORMALG;
// GLOBAL: LEGOBATMAN 0x0099e418
extern unsigned short *g_txt_GEN_SLOT;
// GLOBAL: LEGOBATMAN 0x0099e41c
extern unsigned short *g_txt_GEN_PRESENT;
// GLOBAL: LEGOBATMAN 0x00969014
extern i32 saveload_freespace;
// GLOBAL: LEGOBATMAN 0x0099efdc
extern i32 SAVESIZE_ADDITIONAL;
// GLOBAL: LEGOBATMAN 0x0099e420
extern unsigned short *g_txt_GEN_EMPTY;
// GLOBAL: LEGOBATMAN 0x0099e424
extern unsigned short *g_txt_GEN_NOSPACE;
// GLOBAL: LEGOBATMAN 0x00ad7354
extern u8 MENUWARNB;
// GLOBAL: LEGOBATMAN 0x00ad7353
extern u8 MENUWARNG;
// GLOBAL: LEGOBATMAN 0x0099e3d6
extern u8 MENUWARNR;
// GLOBAL: LEGOBATMAN 0x0099e3a8
extern void (*drawslotinfofn)(f32, f32, i32, i32);

typedef i32 (*SAVE_HASH_FN)(void);
// GLOBAL: LEGOBATMAN 0x00ad7418
extern SAVE_HASH_FN memcard_hashfn;
// GLOBAL: LEGOBATMAN 0x00ad7408
extern void *memcard_savedata;
// GLOBAL: LEGOBATMAN 0x00ad7410
extern i32 memcard_savedatasize;
// GLOBAL: LEGOBATMAN 0x00ad740c
extern void *memcard_savedatabuffer;
// GLOBAL: LEGOBATMAN 0x00ad7414
extern i32 memcard_autosave;
// GLOBAL: LEGOBATMAN 0x00ad741c
extern i32 g_saveUnk00ad741c;

// Batman's version: no header data, at most 6 slots.
// FUNCTION: LEGOBATMAN 0x006c1590
extern "C" void SaveSystemInitialiseEx(i32 slots, SAVE_HASH_FN make_save_hash,
                                       void *save, i32 save_size, i32 arg5,
                                       i32 arg6) {
  SAVESLOTS = slots;
  if (slots >= 6)
    SAVESLOTS = 6;
  memcard_hashfn = make_save_hash;
  memcard_savedata = save;
  memcard_savedatasize = save_size;
  memcard_savedatabuffer = NuMemAllocFn(
      save_size + 4, SOURCE_DIR "\\gameapi\\gui\\gamemenu\\apisave.c", 0x6d);
  memcard_autosave = arg5;
  g_saveUnk00ad741c = arg6;
}

// GLOBAL: LEGOBATMAN 0x00ad7420
extern void *memcard_headerdata;
// GLOBAL: LEGOBATMAN 0x00ad7428
extern i32 memcard_headerdatasize;
// GLOBAL: LEGOBATMAN 0x00ad7424
extern void *memcard_headerdatabuffer;

// The version with header data (the Mac build's SaveSystemInitialiseEx; the C
// name is taken by the one above, which src/batman calls).
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c15f0
extern "C" void SaveSystemInitialiseExHeader(i32 slots,
                                             SAVE_HASH_FN make_save_hash,
                                             void *save, i32 save_size,
                                             void *header, i32 header_size,
                                             i32 autosave, i32 draw_save_icon) {
  memcard_hashfn = make_save_hash;
  memcard_savedata = save;
  memcard_savedatasize = save_size;
  memcard_savedatabuffer = NuMemAllocFn(
      save_size + 4, SOURCE_DIR "\\gameapi\\gui\\gamemenu\\apisave.c", 0x7f);
  memcard_autosave = autosave;
  g_saveUnk00ad741c = draw_save_icon;
  memcard_headerdata = header;
  memcard_headerdatasize = header_size;
  memcard_headerdatabuffer = NuMemAllocFn(
      header_size + 4, SOURCE_DIR "\\gameapi\\gui\\gamemenu\\apisave.c", 0x84);
  if (header != NULL) {
    SAVESLOTS = slots < 5 ? slots : 5;
  } else {
    SAVESLOTS = slots < 6 ? slots : 6;
  }
}

// FUNCTION: LEGOBATMAN 0x006c16a0
void FUN_006c16a0(SAVE_VOID_FN fn) { savesuccessfn = fn; }

void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale,
                   f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c16b0
i32 ChecksumSaveData(void *buffer, i32 size) {
  u32 sum;
  i32 i;
  sum = 0x5c0999;
  for (i = 0; i < size / 4; i++) {
    sum += ((u32 *)buffer)[i];
  }
  return (i32)sum;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

extern struct vufnt_s *QFont3D;

extern struct vufnt_s *QFont2DZ;

void NuQFntDestroy(VUFNT *);

extern struct vufnt_s *QFont2DLower;

extern i32 memcard_autosave;

extern i32 memcard_autosaveenabled;

extern i32 memcard_autosave_blocked;

f32 NuTimeGetFrameTime(void);

void saveloadASLoad(i32 slot, void *buffer, i32 size);

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash);

void SaveGame_SetSlotName(i32 slot);

void Unk_0067b6c0(void);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c16e0
void UpdateSaveSlots(void) {
  const f32 elapsed = NuTimeGetFrameTime();
  if (memcard_autosavecanceldelay > 0.0f) {
    memcard_autosavecanceldelay -= elapsed;
  }
  if (memcard_loadmessage_delay > 0.0f) {
    memcard_loadmessage_delay -= elapsed;
  } else if (memcard_loadresult_delay > 0.0f) {
    memcard_loadresult_delay -= elapsed;
  }
  if (memcard_savemessage_delay > 0.0f) {
    memcard_savemessage_delay -= elapsed;
  } else if (memcard_saveresult_delay > 0.0f) {
    memcard_saveresult_delay -= elapsed;
  }
  if (memcard_autosavepredelay > 0.0f) {
    memcard_autosavepredelay -= elapsed;
  } else if (memcard_autosavepostdelay > 0.0f) {
    memcard_autosavepostdelay -= elapsed;
    if (memcard_autosavepostdelay <= 0.0f) {
      memcard_autosaveinprogress = 0;
    }
  }
  if (memcard_formatmessage_delay > 0.0f) {
    memcard_formatmessage_delay -= elapsed;
  } else if (memcard_formatresult_delay > 0.0f) {
    memcard_formatresult_delay -= elapsed;
  }
  if (memcard_createmessage_delay > 0.0f) {
    memcard_createmessage_delay -= elapsed;
  } else if (memcard_createresult_delay > 0.0f) {
    memcard_createresult_delay -= elapsed;
  }
  if (memcard_deletemessage_delay > 0.0f) {
    memcard_deletemessage_delay -= elapsed;
  } else if (memcard_deleteresult_delay > 0.0f) {
    memcard_deleteresult_delay -= elapsed;
  }
  if (memcard_message_delay > 0.0f) {
    memcard_message_delay -= elapsed;
  } else if (memcard_result_delay > 0.0f) {
    memcard_result_delay -= elapsed;
  }

  if (saveload_cardtype != 2) {
    memcard_justformatted = 0;
  }
  if (saveload_autosavedisabled != 0) {
    if (memcard_autosavestarted != 0) {
      memcard_savefailed = 1;
      memcard_saveresult_delay = 1.5f;
    }
    memcard_autosavestarted = 0;
    memcard_autosavepredelay = 0.0f;
    memcard_autosaveinprogress = 0;
    memcard_autosaveneeded = 0;
    memcard_autosavepostdelay = 0.0f;
    memcard_autosavedisabled = 1;
    saveload_autosavedisabled = 0;
  }

  if (memcard_loadneeded != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2 &&
        saveload_cardformatted != 0) {
      memcard_loadmessage_delay = 1.5f;
      if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
        memcard_loadneeded = 0;
        memcard_loadstarted = 0;
        memcard_loadfailed = 1;
        return;
      }
      saveloadASLoad(memcard_slot, memcard_savedatabuffer,
                     memcard_savedatasize + 4);
      memcard_loadneeded = 0;
      memcard_loadcorrupt = 0;
      if (saveload_status != 1) {
        memcard_loadstarted = 1;
        memcard_loadfailed = 0;
      } else {
        memcard_loadstarted = 0;
        memcard_loadfailed = 1;
      }
    }
  } else if (memcard_loadstarted != 0 && saveload_status == 1) {
    memcard_loadstarted = 0;
    if (saveload_error == 0) {
      if (ChecksumSaveData(memcard_savedatabuffer, memcard_savedatasize) !=
          *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize)) {
        memcard_loadcorrupt = 1;
        saveload_autosave = -1;
      } else {
        NuMemCpy(memcard_savedata, memcard_savedatabuffer,
                 memcard_savedatasize);
        MenuLoadOccurred = 1;
      }
    } else {
      memcard_loadfailed = 1;
      saveload_autosave = -1;
    }
  }

  if (memcard_autosaveneeded != 0) {
    memcard_autosaveneeded = 0;
    if (saveload_autosave != -1) {
      memcard_autosavepredelay = 1.0f;
      memcard_autosavestarted = 1;
      memcard_autosaveinprogress = 1;
    }
  } else if (memcard_autosavestarted != 0 && memcard_saveneeded == 0 &&
             memcard_savestarted == 0 && memcard_autosavepredelay <= 0.0f) {
    memcard_slot = saveload_autosave;
    memcard_saveneeded = 1;
  }

  if (memcard_saveneeded != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2 &&
        saveload_cardformatted != 0) {
      i32 save_hash;
      memcard_savemessage_delay = 1.5f;
      if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
        memcard_saveneeded = 0;
        memcard_savestarted = 0;
        memcard_savefailed = 1;
        return;
      }
      save_hash = memcard_hashfn != NULL ? memcard_hashfn() : -1;
      if (memcard_slot != -1) {
        NuMemCpy(memcard_savedatabuffer, memcard_savedata,
                 memcard_savedatasize);
        *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize) =
            ChecksumSaveData(memcard_savedatabuffer, memcard_savedatasize);
        saveloadASSave(memcard_slot, memcard_savedatabuffer,
                       memcard_savedatasize + 4, (u32)save_hash);
      }
      memcard_saveneeded = 0;
      memcard_savestarted = 1;
      memcard_savefailed = 0;
      memcard_justformatted = 0;
    }
  } else if (memcard_savestarted != 0 && saveload_status == 1) {
    memcard_savestarted = 0;
    if (saveload_error == 0) {
      MenuSaveOccurred = 1;
      if (savesuccessfn != NULL) {
        savesuccessfn();
      }
    } else {
      memcard_savefailed = 1;
      if (saveload_autosave != -1) {
        saveload_autosavedisabled = 1;
        memcard_saveresult_delay = 1.5f;
        saveload_autosave = -1;
        memcard_autosavedisabled = 1;
      }
      memcard_autosavestarted = 0;
      memcard_autosaveinprogress = 0;
    }
    if (memcard_autosavestarted != 0) {
      memcard_autosavestarted = 0;
      memcard_autosavepostdelay = 1.0f;
    }
  }

  if (memcard_deleteneeded != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2 &&
        saveload_cardformatted != 0) {
      SaveGame_SetSlotName(memcard_slot);
      memcard_deleteneeded = 0;
      memcard_deletemessage_delay = 1.5f;
      memcard_deletestarted = 1;
      memcard_deletefailed = 0;
    }
  } else if (memcard_deletestarted != 0 && saveload_status == 1) {
    memcard_deletestarted = 0;
    memcard_deletefailed = 0;
    if (saveload_error != 0) {
      memcard_deletefailed = 1;
    }
  }
  if (memcard_formatme != 0) {
    if (saveload_status == 1 && saveload_cardtype == 2) {
      Unk_0067b6c0();
      memcard_formatme = 0;
      memcard_formatmessage_delay = 1.5f;
      memcard_formatting = 1;
      memcard_formatfailed = 0;
      memcard_justformatted = 0;
    }
  } else if (memcard_formatting != 0 && saveload_status == 3) {
    memcard_formatting = 0;
    if (saveload_error == 0) {
      memcard_justformatted = 1;
    } else {
      memcard_formatfailed = 1;
    }
  }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c1d40
i32 TriggerAutoSave(void) {
  if (memcard_autosave_blocked == 0 && memcard_autosave != 0 &&
      memcard_autosaveenabled != 0 && saveload_autosave != -1) {
    memcard_autosaveneeded = 1;
    MenuSaveOccurred = 0;
    return 1;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ad746c
extern i32 buttonmapfn;
int PcInput_GetCtrlStringPlayer();
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out);

typedef struct vufnt_s VUFNT;
u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// FUNCTION: LEGOBATMAN 0x006c1d80
i32 Unk_006c1d80(void) { return saveload_status; }

// FUNCTION: LEGOBATMAN 0x006c1d90
void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font) {
  u16 *dst2 = destination;
  u16 character;
  if (*source != '\0') {
    do {
      source = NuUnicodeCharFromUTF8(&character, source);
      if (character == 0xac) {
        character = ' ';
      } else if (character == '~') {
        if (*source == '\0') {
          break;
        }
        source = NuUnicodeCharFromUTF8(&character, source);
        continue;
      }
      *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
      if (*destination == 0xffff) {
        NuUnicodeCharFromUTF8(&character,
                              (unsigned char *)((char *)("\xe2\x96\xa1")));
        *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
        if (*destination == 0xffff) {
          *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
        }
      }
      ++destination;
    } while (*source != '\0');
    *destination = 0;
    return;
  }
  *destination = 0;
}

extern VUFNT *SmartTextFont;
// GLOBAL: LEGOBATMAN 0x00ad7434
extern struct vufnt_s *QFont2D;
// FUNCTION: LEGOBATMAN 0x006c1e50
void Text3DStringEncode(char *source, u16 *destination) {
  void *font = SmartTextFont;
  if (font == 0) {
    font = (*(void **)&QFont2D);
  }
  Text3DStringEncodeEx((u8 *)source, destination, font);
}

// FUNCTION: LEGOBATMAN 0x006c1e80
void TextRegisterButtonMapFn(i32 v) {
  if (v) {
    (*(i32 *)&buttonmapfn) = v;
  }
}

// GLOBAL: LEGOBATMAN 0x0099f030
extern char *TextInputButtonGlyphs[12];
// GLOBAL: LEGOBATMAN 0x0099f060
extern char *TextInputAxisGlyphs[4];

// FUNCTION: LEGOBATMAN 0x006c1e90
extern "C" void _UCToString(i32 code, char *destination) {
  if ((u32)code <= 11) {
    NuStrCpy(destination, TextInputButtonGlyphs[code]);
  } else if ((u32)code - 128 <= 3) {
    NuStrCpy(destination, TextInputAxisGlyphs[(u32)code - 128]);
  } else {
    *destination = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006c1ee0
// from saga-pc gameapi/gamemenuall.cpp
void TextDecodeCodeword(char *source, char *destination) {
  i32 button;
  i32 device;
  if ((*(void (*(*))(char *, char *))&buttonmapfn) != NULL) {
    (*(void (*(*))(char *, char *))&buttonmapfn)(source, source);
  }
  if (NuStrICmp(source, "back") == 0) {
    NuStrCpy(source, "circle");
  }
  if (NuStrICmp(source, "accept") == 0) {
    NuStrCpy(source, "cross");
  }
  if (NuStrICmp(source, "back") == 0) {
    NuStrCpy(source, "triangle");
  }
  if (NuStrICmp(source, "wii") == 0) {
    NuStrCpy(source, "logo");
  }
  if (NuStrICmp(source, "playstation") == 0) {
    NuStrCpy(source, "logo");
  }
  NuStrCpy(destination, source);
  button = -1;
  if (NuStrICmp(source, "padup") == 0) {
    button = 8;
  } else if (NuStrICmp(source, "padright") == 0) {
    button = 9;
  } else if (NuStrICmp(source, "paddown") == 0) {
    button = 10;
  } else if (NuStrICmp(source, "padleft") == 0) {
    button = 11;
  } else if (NuStrICmp(source, "triangle") == 0) {
    button = 12;
  } else if (NuStrICmp(source, "circle") == 0) {
    button = 13;
  } else if (NuStrICmp(source, "cross") == 0) {
    button = 14;
  } else if (NuStrICmp(source, "square") == 0) {
    button = 15;
  } else if (NuStrICmp(source, "l1") == 0) {
    button = 16;
  } else if (NuStrICmp(source, "l2") == 0) {
    button = 17;
  } else if (NuStrICmp(source, "r1") == 0) {
    button = 18;
  } else if (NuStrICmp(source, "r2") == 0) {
    button = 19;
  } else if (NuStrICmp(source, "l3") == 0) {
    button = 20;
  } else if (NuStrICmp(source, "r3") == 0) {
    button = 21;
  } else if (NuStrICmp(source, "select") == 0) {
    button = 22;
  } else if (NuStrICmp(source, "start") == 0) {
    button = 23;
  }
  device = PcInput_GetCtrlStringPlayer();
  if (device < 0) {
    device = 0;
  }
  PcInput_GetCtrlInputString(device, button, destination);
}

extern i32 g_unk00ad7470;

extern VUFNT *SmartTextFont;

extern void *g_unk00ad744c;
extern f32 g_unk0099f02c;
// GLOBAL: LEGOBATMAN 0x0099eff0
extern f32 QFONTSCALEY;
// GLOBAL: LEGOBATMAN 0x0099efec
extern f32 QFONTSCALEX;
struct Fnt006c2370 {
  char pad0[0x14];
  f32 f14;
};
void NuQFntSet(VUFNT *font);
void NuQFntSetScale(VUFNT *font, f32 x, f32 y);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font);
f32 NuQFntPrintLenW(vufnt_s *font_, u16 *str);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c2150
void TextDecode(char *text, u8 *destination) {
  u8 *source = (u8 *)text;
  i32 input = 0;
  i32 output = 0;
  char codeword[512];
  char decoded[512];
  if (source[0] != 0) {
    do {
      if (source[input] == '[' && source[input + 1] == '[') {
        i32 length = 0;
        i32 index;
        input += 2;
        while (source[input] != 0 && source[input] != ']') {
          codeword[length++] = source[input++];
        }
        while (source[input] == ']') {
          ++input;
        }
        codeword[length] = 0;
        TextDecodeCodeword(codeword, decoded);
        for (index = 0; decoded[index] != 0; ++index) {
          destination[output++] = decoded[index];
        }
      } else if (source[input] == 0xe3 && source[input + 1] == 0x80 &&
                 source[input + 2] == 0x80) {
        destination[output++] = ' ';
        input += 3;
      } else if (source[input] == 0xe3 && source[input + 1] == 0x80 &&
                 source[input + 2] == 0x81) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else if (source[input] == 0xe3 && source[input + 1] == 0x80 &&
                 source[input + 2] == 0x82) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else if (source[input] == 0xef && source[input + 1] == 0xbc &&
                 source[input + 2] == 0x81) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else if (source[input] == 0xef && source[input + 1] == 0xbc &&
                 source[input + 2] == 0x9f) {
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = source[input++];
        destination[output++] = ' ';
      } else {
        destination[output++] = source[input++];
        while (source[input] >= 0x80 && source[input] <= 0xbf) {
          destination[output++] = source[input++];
        }
      }
    } while (output < 480 && source[input] != 0);
  }
  destination[output] = 0;
}

// FUNCTION: LEGOBATMAN 0x006c2370
f32 FUN_006c2370(void *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, u32 colour,
                 i32 flag) {
  void *base = SmartTextFont ? SmartTextFont : (*(void **)&QFont2D);
  void *font;
  f32 relative_scale;
  u16 encoded[512];
  f32 width;
  if (flag != 0 && g_unk00ad744c != NULL) {
    relative_scale = ((Fnt006c2370 *)base)->f14 /
                     ((Fnt006c2370 *)g_unk00ad744c)->f14 * g_unk0099f02c;
    font = g_unk00ad744c;
  } else {
    font = SmartTextFont ? SmartTextFont : (*(void **)&QFont2D);
    relative_scale = 1.0f;
  }
  NuQFntSet((VUFNT *)font);
  NuQFntSetScale((VUFNT *)font, sx * QFONTSCALEX * relative_scale,
                 sy * QFONTSCALEY * relative_scale);
  Text3DStringEncodeEx((u8 *)text, encoded, font);
  width = NuQFntPrintLenW((vufnt_s *)font, encoded);
  NuQFntSetColour((VUFNT *)font, colour);
  NuQFntMove((VUFNT *)font, x, y, z);
  NuQFntPrintW((VUFNT *)font, encoded);
  return width;
}

// FUNCTION: LEGOBATMAN 0x006c24a0
void SetUnk00ad7470(i32 v) { g_unk00ad7470 = v; }

extern VUFNT *SmartTextFont;

extern VUFNT *SmartTextFont;
// GLOBAL: LEGOBATMAN 0x0099efe4
extern f32 TextScaleX;
// GLOBAL: LEGOBATMAN 0x0099efe8
extern f32 TextScaleY;
enum { TEXT_ALIGN_TOP = 1, TEXT_ALIGN_BOTTOM = 4 };
// GLOBAL: LEGOBATMAN 0x00ad7290
extern f32 text3d_width;
// GLOBAL: LEGOBATMAN 0x00ad69c8
extern f32 text3d_height;
// GLOBAL: LEGOBATMAN 0x00ad7468
extern i32 TextPrintMode;
// GLOBAL: LEGOBATMAN 0x00ad7464
extern i32 followon_line;
// GLOBAL: LEGOBATMAN 0x0099f024
extern i32 Unk0099f024;
// GLOBAL: LEGOBATMAN 0x0099f020
extern u32 Unk0099f020;
// GLOBAL: LEGOBATMAN 0x0099f070
extern i32 Unk0099f070;
// GLOBAL: LEGOBATMAN 0x0099f074
extern i32 g_unk0099f074;
// GLOBAL: LEGOBATMAN 0x0099f078
extern i32 Unk0099f078;
// GLOBAL: LEGOBATMAN 0x0099effc
extern u8 text_preset_r[12];
// GLOBAL: LEGOBATMAN 0x0099f008
extern u8 text_preset_g[12];
// GLOBAL: LEGOBATMAN 0x0099f014
extern u8 text_preset_b[12];
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
f32 NuQFntHeight(VUFNT *font);
f32 NuQFntBaseline(VUFNT *font);

#define IS_BUTTON(d, i)                                                        \
  (((d)[i] == 0xd4 && (d)[(i) + 1] >= 0xb1 && (d)[(i) + 1] <= 0xbf) ||         \
   ((d)[i] == 0xd5 && (d)[(i) + 1] == 0x80))

// FUNCTION: LEGOBATMAN 0x006c24b0
void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale,
                   f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14) {
  u8 alpha_byte = alpha;
  i32 chars;
  f32 width;
  f32 height;
  f32 baseline_y;
  f32 button_scale;
  f32 button_width;
  f32 normal_width;
  f32 ratio;
  f32 scaled_width;
  f64 half_height;
  u8 decoded[512];
  u8 normal[512];
  u8 buttons[512];
  u8 fragment[512];
  u16 encoded[512];
  u16 button_encoded[512];
  u16 normal_encoded[512];
  i32 button_count;
  i32 normal_count;
  i32 count;
  i32 button_font;
  i32 preset;
  i32 i;
  u32 colour;

  if (limit == 0) {
    return;
  }
  text3d_width = 0.0f;
  text3d_height = 0.0f;
  if ((SmartTextFont != NULL ? SmartTextFont : QFont2D) == NULL ||
      text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
    return;
  }
  x_scale = TextScaleX * x_scale;
  y_scale = TextScaleY * y_scale;
  if (x < -2.0f || x > 2.0f || y < -2.0f || y > 2.0f) {
    return;
  }
  if (TextPrintMode != 0) {
    NuQFntPushPrintMode(3);
  } else {
    NuQFntPushPrintMode(2);
  }

  TextDecode((char *)text, decoded);
  if (followon_line == 0) {
    NuQFntSet((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  }

  Text3DStringEncode((char *)decoded, encoded);
  NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                 QFONTSCALEX * x_scale, QFONTSCALEY * y_scale);
  text3d_width = NuQFntPrintLenW(
      (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
  width = text3d_width;
  text3d_height =
      NuQFntHeight((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  height = text3d_height;
  baseline_y =
      NuQFntBaseline((SmartTextFont != NULL ? SmartTextFont : QFont2D)) + y;
  half_height = (f64)height * 0.5;
  y = baseline_y - half_height;
  if (Unk0099f070 != -1) {
    red = Unk0099f070;
  }
  if (g_unk0099f074 != -1) {
    green = g_unk0099f074;
  }
  if (Unk0099f078 != -1) {
    blue = Unk0099f078;
  }
  if (x_scale != y_scale) {
    i = 0;
    button_width = 0.0f;
    normal_width = 0.0f;
    button_count = 0;
    normal_count = 0;
    switch (g_unk00ad7470) {
    case 1:
      button_scale = x_scale;
      break;
    case 2:
      button_scale = y_scale;
      break;
    default:
      button_scale = (y_scale + x_scale) * 0.5;
      break;
    }

    for (; decoded[i] != 0;) {
      if (IS_BUTTON(decoded, i)) {
        buttons[button_count++] = decoded[i++];
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          buttons[button_count++] = decoded[i++];
        }
      } else {
        normal[normal_count++] = decoded[i++];
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          normal[normal_count++] = decoded[i++];
        }
      }
    }
    buttons[button_count] = 0;
    normal[normal_count] = 0;

    if (button_count != 0) {
      Text3DStringEncode((char *)buttons, button_encoded);
      NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                     QFONTSCALEX * button_scale, QFONTSCALEY * button_scale);
      button_width = NuQFntPrintLenW(
          (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)),
          button_encoded);
    }
    if (normal_count != 0) {
      Text3DStringEncode((char *)normal, normal_encoded);
      NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                     QFONTSCALEX * x_scale, QFONTSCALEY * y_scale);
      normal_width = NuQFntPrintLenW(
          (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)),
          normal_encoded);
    }
    if (normal_width != 0.0f) {
      ratio = (width - button_width) / normal_width;
      x_scale = ratio * x_scale;
    } else {
      switch (g_unk00ad7470) {
      case 2:
        button_scale = y_scale;
        scaled_width = y_scale * width;
        width = scaled_width / x_scale;
        break;
      default:
        button_scale = x_scale;
        break;
      }
    }
  } else {
    button_scale = x_scale;
  }
  if ((alignment & TEXT_ALIGN_BOTTOM) != 0) {
    y = (f32)((f64)y - g_unk0099f02c * half_height);
  } else if ((alignment & TEXT_ALIGN_TOP) != 0) {
    y = (f32)((f64)y + g_unk0099f02c * half_height);
  }
  if ((alignment & 2) == 0) {
    if ((alignment & 8) != 0) {
      x -= width;
    } else {
      x -= width * 0.5;
    }
  }
  count = 0;
  i = 0;
  button_font = 0;
  if (followon_line == 0) {
    if (Unk0099f024 != 0) {
      Unk0099f020 = ((u32)alpha_byte << 24) | ((u32)(blue >> 1) << 16) |
                    ((u32)(green >> 1) << 8) | (red >> 1);
    } else {
      Unk0099f020 =
          ((u32)alpha_byte << 24) | ((u32)blue << 16) | ((u32)green << 8) | red;
    }
  }

  chars = 0;
  if (decoded[0] != 0) {
    do {
      if (limit != -1 && chars >= limit) {
        break;
      }
      if (decoded[i] == '~') {
        ++i;
        if (decoded[i] == '~') {
          if (Unk0099f024 != 0) {
            colour = ((u32)alpha_byte << 24) | ((u32)(blue >> 1) << 16) |
                     ((u32)(green >> 1) << 8) | (red >> 1);
          } else {
            colour = ((u32)alpha_byte << 24) | ((u32)blue << 16) |
                     ((u32)green << 8) | red;
          }
        } else {
          preset = decoded[i] - '0';
          if (red == 0 && green == 0 && blue == 0) {
            colour = (u32)alpha_byte << 24;
          } else if (Unk0099f024 != 0) {
            colour = ((u32)alpha_byte << 24) |
                     ((u32)text_preset_b[preset] << 16) |
                     ((u32)text_preset_g[preset] << 8) | text_preset_r[preset];
          } else {
            colour = ((2 * text_preset_r[preset]) & 255) |
                     (((2 * text_preset_b[preset]) & 255) << 16) |
                     (((2 * text_preset_g[preset]) & 255) << 8) |
                     ((u32)alpha_byte << 24);
          }
        }
        ++i;
        if (count > 0 && colour != Unk0099f020) {
          fragment[count] = 0;
          if (button_font != 0) {
            x += FUN_006c2370(fragment, x, y, z, button_scale, button_scale,
                              Unk0099f020, button_font);
          } else {
            x += FUN_006c2370(fragment, x, y, z, x_scale, y_scale, Unk0099f020,
                              button_font);
          }
          count = 0;
        }
        Unk0099f020 = colour;
      } else if (IS_BUTTON(decoded, i)) {
        if (count > 0 && button_font == 0) {
          fragment[count] = 0;
          x += FUN_006c2370(fragment, x, y, z, x_scale, y_scale, Unk0099f020,
                            button_font);
          count = 0;
        }
        button_font = 1;
        fragment[count++] = decoded[i++];
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          fragment[count++] = decoded[i++];
        }
      } else {
        if (count > 0 && button_font != 0) {
          fragment[count] = 0;
          x += FUN_006c2370(fragment, x, y, z, button_scale, button_scale,
                            Unk0099f020, button_font);
          count = 0;
        }
        fragment[count++] = decoded[i++];
        button_font = 0;
        while (decoded[i] >= 0x80 && decoded[i] <= 0xbf) {
          fragment[count++] = decoded[i++];
        }
      }
      if (count > 508) {
        break;
      }
      ++chars;
    } while (decoded[i] != 0);
    if (count > 0) {
      if (limit != -1 && a14 != 0 && chars == limit) {
        fragment[count++] = a14;
      }
      fragment[count] = 0;
      if (button_font != 0) {
        FUN_006c2370(fragment, x, y, z, button_scale, button_scale, Unk0099f020,
                     button_font);
      } else {
        FUN_006c2370(fragment, x, y, z, x_scale, y_scale, Unk0099f020,
                     button_font);
      }
    }
  }
  NuQFntPopPrintMode();
}

#undef IS_BUTTON

// FUNCTION: LEGOBATMAN 0x006c2fd0
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
  Text3DExLimit(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha,
                -1, 0);
}

// FUNCTION: LEGOBATMAN 0x006c3030
void Text3DEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
               u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
  if (QFont2DLower != NULL) {
    VUFNT *saved_font = SmartTextFont;
    SmartTextFont = QFont2DLower;
    Text3DEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha);
    SmartTextFont = saved_font;
  }
}

struct MSGMTL_s {
  u8 pad0[0x40];
  u32 b0 : 4;
  u32 b4 : 2;
  u32 b6 : 2;
  u32 b8 : 2;
  u32 b10 : 2;
  u32 b12 : 2;
  u32 b14 : 2;
  u32 b16 : 2;
  u32 b18 : 1;
};
numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(struct numtl_s *mtl);
MSGMTL_s *MessageMtl = 0;
extern i32 MessageMtlInit;

i32 NuLanguageGet(void);
#define NULANGUAGE_JAPANESE 0

i32 NuStrLen(const char *text);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c30b0
i32 FindNextBreak(u8 *text, i32 index) {
  i32 japanese = 0;
  i32 ascii_start;
  i32 length;
  i32 count;
  if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
    japanese = 1;
  }
  count = 0;
  length = NuStrLen((char *)text);
  while (text[index] >= 0x80 && text[index] <= 0xbf) {
    --index;
  }
  if (((text[index] == ' ' && text[index + 1] != '!' &&
        text[index + 1] != '?' && text[index + 1] != ';' &&
        text[index + 1] != ':') ||
       (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' ||
       text[index] == ',')) {
    return index;
  }
  ascii_start = text[index] <= 0x7f;
  for (;;) {
    ++count;
    if ((japanese && count > 10 && !ascii_start) || count > 20) {
      break;
    }
    if (++index >= length) {
      return length;
    }
    while (text[index] >= 0x80 && text[index] <= 0xbf) {
      ++index;
    }
    if (((text[index] == ' ' && text[index + 1] != '!' &&
          text[index + 1] != '?' && text[index + 1] != ';' &&
          text[index + 1] != ':') ||
         (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' ||
         text[index] == ',' || text[index] == '_')) {
      return index;
    }
    if (japanese && ((text[index] <= 0x7f && !ascii_start) ||
                     (text[index] >= 0x80 && ascii_start))) {
      break;
    }
  }
  if (text[index] == '~') {
    if (index > 0 && text[index - 1] == '~') {
      --index;
    }
  } else if (index > 0 && text[index - 1] == '~' && index > 1 &&
             text[index - 2] != '~') {
    --index;
  }
  return index;
}

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c3240
i32 FindNearestBreak(u8 *text, i32 index) {
  i32 japanese = 0;
  i32 ascii_start;
  i32 length;
  i32 forward;
  i32 backward;
  i32 count;
  if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
    japanese = 1;
  }
  while (text[index] >= 0x80 && text[index] <= 0xbf) {
    --index;
  }
  if (text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' &&
      text[index + 1] != ';' && text[index + 1] != ':') {
    return index;
  }
  if (text[index] == '.' && text[index + 1] != '.') {
    return index;
  }
  if (text[index] == '-') {
    return index;
  }
  if (text[index] == ',') {
    return index;
  }
  backward = forward = index;
  count = 0;
  ascii_start = text[index] <= 0x7f;
  length = NuStrLen((char *)text);
  for (;;) {
    ++count;
    if ((japanese && count > 10 && !ascii_start) || count > 30) {
      break;
    }
    if (forward < length - 1) {
      ++forward;
    }
    while (text[forward] >= 0x80 && text[forward] <= 0xbf) {
      ++forward;
    }
    if (backward > 0) {
      --backward;
    }
    while (text[backward] >= 0x80 && text[backward] <= 0xbf) {
      --backward;
    }
    if (text[forward] == ' ' && text[forward + 1] != '!' &&
        text[forward + 1] != '?' && text[forward + 1] != ';' &&
        text[forward + 1] != ':') {
      return forward;
    }
    if (text[forward] == '.' && text[forward + 1] != '.') {
      return forward;
    }
    if (text[forward] == '-') {
      return forward;
    }
    if (text[forward] == ',') {
      return forward;
    }
    if (japanese && ((text[forward] <= 0x7f && !ascii_start) ||
                     (text[forward] >= 0x80 && ascii_start))) {
      if (text[forward] == '~') {
        if (forward > 0 && text[forward - 1] == '~') {
          --forward;
        }
      } else if (forward > 0 && text[forward - 1] == '~' && forward > 1 &&
                 text[forward - 2] != '~') {
        --forward;
      }
      return forward;
    }
    if (((text[backward] == ' ' && text[backward + 1] != '!' &&
          text[backward + 1] != '?' && text[backward + 1] != ';' &&
          text[backward + 1] != ':') ||
         (text[backward] == '.' && text[backward + 1] != '.') ||
         text[backward] == '-' || text[backward] == ',')) {
      return backward;
    }
    if (japanese && ((text[backward] <= 0x7f && !ascii_start) ||
                     (text[backward] >= 0x80 && ascii_start))) {
      ++backward;
      if (text[backward] == '~') {
        if (backward > 0 && text[backward - 1] == '~') {
          --backward;
        }
      } else if (backward > 0 && text[backward - 1] == '~' && backward > 1 &&
                 text[backward - 2] != '~') {
        --backward;
      }
      return backward;
    }
  }
  if (text[index] == '~') {
    if (index > 0 && text[index - 1] == '~') {
      --index;
    }
  } else if (index > 0 && text[index - 1] == '~' && index > 1 &&
             text[index - 2] != '~') {
    --index;
  }
  return index;
}

// FUNCTION: LEGOBATMAN 0x006c3500
void MessageBoxInitMtl(void) {
  MessageMtl = (MSGMTL_s *)NuMtlCreate(1);
  MessageMtl->b14 = 3;
  MessageMtl->b4 = 1;
  MessageMtl->b16 = 2;
  MessageMtl->b8 = 1;
  MessageMtl->b10 = 1;
  MessageMtl->b18 = 1;
  MessageMtl->b0 = 1;
  NuMtlUpdate((struct numtl_s *)MessageMtl);
  MessageMtlInit = 1;
}

// GLOBAL: LEGOBATMAN 0x00851018
extern const f64 g_unk00851018;

i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);
void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1,
                         f32 v1, u32 *colours, numtl_s *material);

#define DRAW_MESSAGE_EDGE(x, y, w, h, u0, v0, u1, v1, c0, c1, c2, c3)          \
  do {                                                                         \
    u32 colours[4];                                                            \
    colours[0] = c0;                                                           \
    colours[1] = c1;                                                           \
    colours[2] = c2;                                                           \
    colours[3] = c3;                                                           \
    NuRndrGradRectUV2di(x, y, w, h, u0, v0, u1, v1, colours,                   \
                        (numtl_s *)MessageMtl);                                \
  } while (0)

// FUNCTION: LEGOBATMAN 0x006c35a0
void DrawMessageBox(i32 unused, f32 x, f32 y, f32 width, f32 height) {
  i32 box_width;
  i32 box_height;
  i32 screen_x;
  i32 screen_y;
  if (MessageMtlInit == 0) {
    MessageBoxInitMtl();
  }
  if (!NuRndrBeginScene(1)) {
    return;
  }
  box_width = width * 10240.0 * g_unk00851018;
  box_height = height * 3584.0 * g_unk00851018;
  screen_x = -(box_width / 2) - (i32)((x + 1.0f) * g_unk00851018 * -10240.0);
  screen_y = -(box_height / 2) - (i32)((y + 1.0f) * g_unk00851018 * -3584.0);
  NuRndrRect2di(screen_x, screen_y, box_width, box_height, 0x80808080,
                MessageMtl);
  DRAW_MESSAGE_EDGE(screen_x - 30, screen_y, 60, box_height, 0.0f, 0.0f, 0.0f,
                    1.0f, 0x808080, 0x80808080, 0x808080, 0x80808080);
  DRAW_MESSAGE_EDGE(screen_x + box_width, screen_y, 60, box_height, 1.0f, 0.0f,
                    1.0f, 1.0f, 0x80808080, 0x808080, 0x80808080, 0x808080);
  DRAW_MESSAGE_EDGE(screen_x, screen_y - 7, box_width, 30, 0.0f, 0.0f, 1.0f,
                    0.0f, 0x808080, 0x808080, 0x80808080, 0x80808080);
  DRAW_MESSAGE_EDGE(screen_x, screen_y + box_height - 15, box_width, 30, 0.0f,
                    1.0f, 1.0f, 1.0f, 0x80808080, 0x80808080, 0x808080,
                    0x808080);
  NuRndrEndScene();
}

// FUNCTION: LEGOBATMAN 0x006c3790
void Unk_006c3790(i32 value) { TextPrintMode = value; }

// FUNCTION: LEGOBATMAN 0x006c37a0
void SetUnk00ad7448(i32 v) { SmartTextFont = (VUFNT *)v; }

// FUNCTION: LEGOBATMAN 0x006c37b0
void FUN_006c37b0(void *font) { (*(void **)&QFont2D) = font; }

// GLOBAL: LEGOBATMAN 0x00ad7444
extern struct vufnt_s *QFont3DZ;

// FUNCTION: LEGOBATMAN 0x006c37c0
void FUN_006c37c0(void *font) { (*(void **)&QFont3DZ) = font; }

VUFNT *NuQFntLoadPtr(char *, char *, i32, i32, VARIPTR *, VARIPTR *);

extern i32 create_qfont2dlower;

VUFNT *NuQFntDuplicate(VUFNT *, i32, i32, VARIPTR *, VARIPTR *);

extern i32 create_qfont2dz;

extern i32 create_qfont3d;

extern i32 create_qfont3dz;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c37d0
VUFNT *LoadGameFont(char *path, char *texture_path, VARIPTR *buffer,
                    VARIPTR *end, i32 plane) {
  QFont2D = NuQFntLoadPtr(path, texture_path, 4, plane, buffer, end);
  if (QFont2D != NULL) {
    if (create_qfont2dlower != 0) {
      QFont2DLower = NuQFntDuplicate(QFont2D, 4, plane - 1, buffer, end);
    }
    if (create_qfont2dz != 0) {
      QFont2DZ = NuQFntDuplicate(QFont2D, 4, 0x40000, buffer, end);
    }
    if (create_qfont3d != 0) {
      QFont3D = NuQFntDuplicate(QFont2D, 0x18, plane, buffer, end);
    }
    if (create_qfont3dz != 0) {
      QFont3DZ = NuQFntDuplicate(QFont2D, 0x4c, plane, buffer, end);
    }
  }
  return QFont2D;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c38a0
void UnloadGameFont(i32 unused) {
  if (QFont2DLower != NULL) {
    NuQFntDestroy(QFont2DLower);
    QFont2DLower = NULL;
  }
  if (QFont2DZ != NULL) {
    NuQFntDestroy(QFont2DZ);
    QFont2DZ = NULL;
  }
  if (QFont3D != NULL) {
    NuQFntDestroy(QFont3D);
    QFont3D = NULL;
  }
  if (QFont3DZ != NULL) {
    NuQFntDestroy(QFont3DZ);
    QFont3DZ = NULL;
  }
  NuQFntDestroy(QFont2D);
}

i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSet(VUFNT *font);
void NuQFntSetSpaceWidth(VUFNT *font, f32 width);

// FUNCTION: LEGOBATMAN 0x006c3920
void SetQFont2D() {
  NuQFntSetCoordinateSystem(3);
  NuQFntSet(QFont2D);
  NuQFntSetSpaceWidth(QFont2D, 12.0f);
}

// GLOBAL: LEGOBATMAN 0x0099f028
extern f32 STCOORDSCALE;

// FUNCTION: LEGOBATMAN 0x006c3950
void SetUnk0099efec(f32 a, f32 b) {
  QFONTSCALEX = a;
  STCOORDSCALE = b;
}

// FUNCTION: LEGOBATMAN 0x006c3970
void FUN_006c3970(f32 *x, f32 *y) {
  if (x != 0)
    *x = QFONTSCALEX;
  if (y != 0)
    *y = STCOORDSCALE;
}

// FUNCTION: LEGOBATMAN 0x006c39a0
void Unk_006c39a0(void) {}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c39b0
i32 SplitTextFindNextWS(u8 *text, i32 position) {
  u8 character = text[position];
check_character:
  if (character == ' ') {
    const u8 next = text[position + 1];
    if (next == '!' || next == '?' || next == ';' || next == ':') {
      goto next_character;
    }
    return position;
  }
  if (character == '\0') {
    return position;
  }
  if (character == '\\' && text[position + 1] == 'n') {
    return position;
  }
next_character:
  ++position;
  character = text[position];
  while (character >= 0x80 && character <= 0xbf) {
    ++position;
    character = text[position];
  }
  goto check_character;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

void TextDecode(char *text, u8 *destination);
extern int NuStrLenU(u8 *str);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c3a20
extern "C" i32 PcControlWrapText(char *string, f32 max_width) {
  u8 *text = (u8 *)string;
  i32 line_start = 0;
  i32 line_count = 1;
  i32 position = 0;
  i32 previous_break = 0;
  u8 substring[512];
  u8 decoded[512];
  u16 encoded[512];
  f32 width;
  if (max_width <= 0.0f) {
    return -1;
  }
  for (;;) {
    i32 stop = 0;
    width = 0.0f;
    while (width < max_width && !stop) {
      previous_break = position;
      position = SplitTextFindNextWS(text, position);
      i32 length = position - line_start;
      if (length > 511) {
        length = 511;
      }
      NuMemCpy(substring, text + line_start, length);
      substring[length] = 0;
      TextDecode((char *)substring, decoded);
      Text3DStringEncodeEx((u8 *)decoded, encoded,
                           SmartTextFont ? SmartTextFont : QFont2D);
      width = NuQFntPrintLenW((vufnt_s *)QFont2D, encoded);
      while (text[position] == ' ') {
        ++position;
      }
      if (!text[position]) {
        stop = 1;
      }
      if (text[position] == '\\' && text[position + 1] == 'n') {
        stop = 1;
      }
    }
    if (!text[position]) {
      break;
    }
    if (text[position] == '\\' && text[position + 1] == 'n') {
      text[position + 1] = ' ';
      previous_break = position + 1;
    }
    if (previous_break == line_start) {
      previous_break = position;
    }
    ++line_count;
    text[previous_break - 1] = '\n';
    line_start = previous_break;
  }
  if (width >= max_width) {
    ++line_count;
    text[previous_break - 1] = '\n';
  }
  return line_count;
}

// FUNCTION: LEGOBATMAN 0x006c3c00
int TextTrueCharLength(void *src) {
  u8 buf[0x200];
  TextDecode((char *)src, buf);
  return NuStrLenU(buf);
}
// write it here

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c3c50
extern "C" void MatrixTextStringEncode(void *font, unsigned char *source,
                                       u16 *destination) {
  u16 character;
  while (*source != '\0') {
    source = NuUnicodeCharFromUTF8(&character, source);
    if (character == '~') {
      if (*source == '\0') {
        break;
      }
      source = NuUnicodeCharFromUTF8(&character, source);
      continue;
    }

    *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
    if (*destination == 0xffff) {
      NuUnicodeCharFromUTF8(&character,
                            (unsigned char *)((char *)("\xe2\x96\xa1")));
      *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
      if (*destination == 0xffff) {
        *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
      }
    }
    ++destination;
  }
  *destination = 0;
}

struct FntEnt006c3f10 {
  u16 id;
  u16 idx;
};
struct FntGlyph006c3f10 {
  char pad0[8];
  f32 f8;
};
struct Fnt006c3f10 {
  char pad0[0xc];
  i32 count;
  char pad10[4];
  f32 f14;
  char pad18[0x34 - 0x18];
  FntGlyph006c3f10 *tab34;
  FntEnt006c3f10 *list38;
};
extern void *g_unk00ad744c;
extern f32 g_unk0099f02c;

void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
void NuQFntPushCoordinateSystem(i32 mode);
void NuQFntPopCoordinateSystem(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

f32 NuQFntHeight(VUFNT *font);
void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntSetICGap(VUFNT *font, f32 gap);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
numtx_s *NuCameraGetMtx(void);

extern f32 g_unk0099eff8;

// FUNCTION: LEGOBATMAN 0x006c3d00
extern "C" void MatrixText(void *font, unsigned char *text, f32 x, f32 y, f32 z,
                           f32 x_scale, f32 y_scale, u32 alignment, u32 colour,
                           numtx_s *matrix, i32 camera_relative) {
  u16 encoded[512];
  f32 width;
  f32 height;
  numtx_s draw_matrix;
  if (text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
    return;
  }
  if (font == NULL) {
    font = (*(void **)&QFont3DZ);
  }
  if (font == NULL) {
    return;
  }
  NuQFntPushPrintMode(4);
  NuQFntPushCoordinateSystem(4);
  NuQFntSet((VUFNT *)font);
  MatrixTextStringEncode(font, text, encoded);
  NuQFntSetScale((VUFNT *)font, x_scale * g_unk0099eff8,
                 y_scale * g_unk0099eff8);
  width = NuQFntPrintLenW((vufnt_s *)font, encoded);
  height = NuQFntHeight((VUFNT *)font);
  y -= height * 0.5;
  if ((alignment & 4) != 0) {
    y -= height * 0.5;
  } else if ((alignment & 1) != 0) {
    y += height * 0.5;
  }
  if ((alignment & 2) == 0) {
    if ((alignment & 8) != 0) {
      x -= width;
    } else {
      x -= width * 0.5;
    }
  }
  if (camera_relative != 0) {
    NuMtxMul((struct numtx_s *)&draw_matrix, (struct numtx_s *)matrix,
             (struct numtx_s *)NuCameraGetMtx());
  } else {
    draw_matrix = *matrix;
  }
  NuQFntSetMtx((VUFNT *)font, (struct numtx_s *)&draw_matrix);
  NuQFntSetColour((VUFNT *)font, colour);
  NuQFntSetICGap((VUFNT *)font, 2.0f);
  NuQFntMove((VUFNT *)font, x, y, z);
  NuQFntPrintW((VUFNT *)font, encoded);
  NuQFntPopCoordinateSystem();
  NuQFntPopPrintMode();
}

// FUNCTION: LEGOBATMAN 0x006c3f10
void FUN_006c3f10(Fnt006c3f10 *dst, Fnt006c3f10 *src) {
  Fnt006c3f10 *game = dst;
  Fnt006c3f10 *btn = src;
  if (game == NULL) {
    game = (Fnt006c3f10 *)(*(void **)&QFont2D);
  }
  if (btn == NULL) {
    btn = (Fnt006c3f10 *)g_unk00ad744c;
  }
  dst = game;
  src = btn;
  if (dst != NULL && src != NULL) {
    f32 ratio = dst->f14 / src->f14 * g_unk0099f02c;
    for (i32 i = 0; i < src->count; i++) {
      for (i32 j = 0; j < dst->count; j++) {
        if (dst->list38[j].id == src->list38[i].id) {
          if (src->list38[i].id >= 0x531 && src->list38[i].id <= 0x540) {
            f32 v = src->tab34[src->list38[i].idx].f8 * ratio;
            dst->tab34[dst->list38[j].idx].f8 = v;
          }
          break;
        }
      }
    }
  }
}

extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4);
int NuPadGetPort(int i);
// GLOBAL: LEGOBATMAN 0x0099f120
extern char g_getbutton_buf[80];

extern "C" void *memset(void *, int, unsigned);

// FUNCTION: LEGOBATMAN 0x006c3fe0
void Unk_006c3fe0(void) {}

// FUNCTION: LEGOBATMAN 0x006c3ff0
void Unk_006c3ff0(void) {}

// FUNCTION: LEGOBATMAN 0x006c4000
void Unk_006c4000(void) {}

// FUNCTION: LEGOBATMAN 0x006c4010
void Unk_006c4010(void) {}

extern const char g_str00851479[];

// FUNCTION: LEGOBATMAN 0x006c4020
extern "C" char *getbutton(int ctrl, int pad0, int pad1) {
  char a[32] = {g_str00851479[0]};
  char b[32] = {g_str00851479[0]};
  int p0 = NuPadGetPort(0);
  int p1 = NuPadGetPort(1);
  if (pad0 != 0 && p0 >= 0) {
    NuStrCpy(a, PcInput_GetInputName(p0, ctrl, 0, 0));
  }
  if (pad1 != 0 && p1 >= 0) {
    NuStrCpy(b, PcInput_GetInputName(p1, ctrl, 0, 0));
  }
  if (a[0] != 0 && b[0] != 0) {
    NuSPrintf(g_getbutton_buf, "~0%s~~ \\ ~0%s~~", a, b);
  } else {
    NuSPrintf(g_getbutton_buf, "~0%s%s~~", a, b);
  }
  return g_getbutton_buf;
}

void DrawMenuButtonPromptsEx(i32, i32, i32, i32, u8, u8, u8, u8);

extern i32 MenuDrawDropShadows;

// GLOBAL: LEGOBATMAN 0x0099e380
extern i32 MenuSFX;
// GLOBAL: LEGOBATMAN 0x0099e398
extern i32 MENUSFX_MENUBACK;

void BackupMenu(void);
extern "C" void PcQuitToWindows(void);
MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

// GLOBAL: LEGOBATMAN 0x00ad72c0
extern i32 MenuVideoConfirmWait;
// GLOBAL: LEGOBATMAN 0x00ad72bc
extern f32 MenuVideoConfirmDuration;

struct CD3DCore {
  i32 HaveVideoChangesPending();
  void FUN_0052a890();
  void FUN_0052a9a0();
  void FUN_0052aab0();
  void FUN_0052ab20();
  void FUN_0052ab90();
  void SetNextDisplayMode(unsigned int width, unsigned int height,
                          unsigned int depth);
  void BuildDeviceFromResolution(i32 reposition);
};
struct CD3DCoreRes : CD3DCore {
  void FUN_0052e230();
};
struct PC_DEVICE_BACKEND : CD3DCoreRes {
  bool SupportsMultisample(i32 type);
};
struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

// The video options being edited by the menu.
struct Unk6befa0 {
  i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
  void Fill();
  bool Differs();
  void Apply();
};
// GLOBAL: LEGOBATMAN 0x00ad7294
extern Unk6befa0 g_unk00ad7294;

// GLOBAL: LEGOBATMAN 0x0099e390
extern i32 MENUSFX_MENUMOVE;
// GLOBAL: LEGOBATMAN 0x0099e39c
extern i32 MENUSFX_MENUNOENTRY;

i32 MenuCanChangeMultisample(void);
i32 MenuCanChangeShadows(void);
// GLOBAL: LEGOBATMAN 0x0099e394
extern i32 g_unk0099e394;

// FUNCTION: LEGOBATMAN 0x006c4140
void FUN_006c4140(bool confirmed) {
  if (confirmed) {
    u8 a = g_PCSettings.use_hires;
    u8 b = g_PCSettings.use_hires_pending;
    u8 c = g_PCSettings.f47d;
    i32 d = g_PCSettings.force_shader_model;
    g_PCSettings.FUN_00524140();
    g_PCSettings.use_hires = a;
    g_PCSettings.use_hires_pending = b;
    g_PCSettings.f47d = c;
    g_PCSettings.force_shader_model = d;
    g_unk00ad7294.Fill();
    g_unk00ad7294.f18 = c;
    (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab)
        .SetNextDisplayMode(g_PCSettings.screen_width,
                            g_PCSettings.screen_height,
                            g_PCSettings.screen_refresh_rate);
    g_d3dCoreGrab.next_vsync = g_PCSettings.vertical_sync;
    g_d3dCoreGrab.next_multisample = g_PCSettings.fsaa;
  }
  if ((char)(*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).HaveVideoChangesPending()) {
    MenuSFX = g_unk0099e394;
    g_unk00ad7294.Apply();
    (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).BuildDeviceFromResolution(1);
    BackupMenu();
    NewMenuBatte(0x403, 0, -1);
  } else if (g_unk00ad7294.Differs()) {
    MenuSFX = g_unk0099e394;
    g_unk00ad7294.Apply();
    if (g_PCSettings.use_hires_pending != g_PCSettings.use_hires) {
      NewMenuBatte(0x404, 0, -1);
    } else {
      BackupMenu();
    }
  } else {
    MenuSFX = MENUSFX_MENUBACK;
    BackupMenu();
  }
}

#define MenuCancelVideo()                                                      \
  do {                                                                         \
    (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).FUN_0052ab90();                     \
    g_unk00ad7294.Fill();                                                      \
    MenuSFX = MENUSFX_MENUBACK;                                                \
    BackupMenu();                                                              \
  } while (0)

// FUNCTION: LEGOBATMAN 0x006c4290
void FUN_006c4290(void) { MenuCancelVideo(); }

// FUNCTION: LEGOBATMAN 0x006c42c0
void Unk_006c42c0(MENU *menu) {
  if (menu->cancel_pressed != 0) {
    MenuCancelVideo();
    return;
  }
  switch (menu->selected_row) {
  case 0:
    if (menu->right_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).FUN_0052a890();
    } else if (menu->left_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).FUN_0052a9a0();
    }
    break;
  case 1:
    if (menu->right_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).FUN_0052aab0();
    } else if (menu->left_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).FUN_0052ab20();
    }
    break;
  case 2:
    if (menu->right_pressed != 0 || menu->left_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      g_d3dCoreGrab.next_vsync = g_d3dCoreGrab.next_vsync == 0;
    }
    break;
  case 3:
    if (menu->right_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      if (++g_unk00ad7294.f0 > 3) {
        g_unk00ad7294.f0 = 0;
      }
    } else if (menu->left_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      if (--g_unk00ad7294.f0 < 0) {
        g_unk00ad7294.f0 = 3;
      }
    }
    break;
  case 4:
    if (menu->right_pressed != 0 || menu->left_pressed != 0 ||
        menu->confirm_pressed != 0) {
      MenuSFX = MENUSFX_MENUMOVE;
      g_unk00ad7294.f1c = 1 - g_unk00ad7294.f1c;
    }
    break;
  case 5:
    if (menu->right_pressed != 0 || menu->left_pressed != 0 ||
        menu->confirm_pressed != 0) {
      if (g_PCSettings.f47d == 0) {
        MenuSFX = MENUSFX_MENUNOENTRY;
      } else {
        MenuSFX = MENUSFX_MENUMOVE;
        g_unk00ad7294.f18 = 1 - g_unk00ad7294.f18;
      }
    }
    break;
  case 6:
    if (menu->confirm_pressed != 0) {
      FUN_006c4140(0);
    }
    break;
  case 7:
    if (menu->confirm_pressed != 0) {
      FUN_006c4140(1);
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006c44b0
void Unk_006c44b0(MENU *menu) {
  if (menu->cancel_pressed != 0) {
    MenuCancelVideo();
    return;
  }
  switch (menu->selected_row) {
  case 0:
    if (menu->right_pressed != 0 || menu->left_pressed != 0) {
      if (g_PCSettings.use_hires != 0) {
        if (g_PCSettings.f475 == 0) {
          MenuSFX = MENUSFX_MENUNOENTRY;
        } else {
          MenuSFX = MENUSFX_MENUMOVE;
          g_unk00ad7294.f20 = g_unk00ad7294.f20 == 0;
          g_d3dCoreGrab.next_multisample = 0;
        }
      } else if (!(u8)MenuCanChangeMultisample()) {
        MenuSFX = MENUSFX_MENUNOENTRY;
      } else {
        MenuSFX = MENUSFX_MENUMOVE;
        i32 index = g_d3dCoreGrab.next_multisample;
        if (menu->left_pressed != 0) {
          --index;
        } else {
          ++index;
        }
        if (index < 0) {
          index = 4;
        } else if (index >= 5) {
          index = 0;
        }
        while (!(*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab)
                    .SupportsMultisample(index)) {
          if (++index >= 5) {
            index = 0;
          }
        }
        g_d3dCoreGrab.next_multisample = index;
      }
    }
    break;
  case 1:
    if (menu->right_pressed != 0 || menu->left_pressed != 0 ||
        menu->confirm_pressed != 0) {
      if (!(u8)MenuCanChangeShadows()) {
        MenuSFX = MENUSFX_MENUNOENTRY;
        return;
      }
      MenuSFX = MENUSFX_MENUMOVE;
      g_unk00ad7294.f4 = 1 - g_unk00ad7294.f4;
    }
    break;
  case 2:
    if (menu->right_pressed != 0 || menu->left_pressed != 0 ||
        menu->confirm_pressed != 0) {
      if (g_PCSettings.f456 == 0) {
        MenuSFX = MENUSFX_MENUNOENTRY;
        return;
      }
      MenuSFX = MENUSFX_MENUMOVE;
      g_unk00ad7294.fc = 1 - g_unk00ad7294.fc;
    }
    break;
  case 3:
    if (menu->right_pressed != 0 || menu->left_pressed != 0 ||
        menu->confirm_pressed != 0) {
      if (g_PCSettings.f459 == 0) {
        MenuSFX = MENUSFX_MENUNOENTRY;
        return;
      }
      MenuSFX = MENUSFX_MENUMOVE;
      g_unk00ad7294.f10 = 1 - g_unk00ad7294.f10;
    }
    break;
  case 4:
    if (menu->right_pressed != 0 || menu->left_pressed != 0 ||
        menu->confirm_pressed != 0) {
      if (g_PCSettings.f477 == 0) {
        MenuSFX = MENUSFX_MENUNOENTRY;
        return;
      }
      MenuSFX = MENUSFX_MENUMOVE;
      g_unk00ad7294.f24 = 1 - g_unk00ad7294.f24;
    }
    break;
  case 5:
    if (menu->confirm_pressed != 0) {
      FUN_006c4140(0);
    }
    break;
  case 6:
    if (menu->confirm_pressed != 0) {
      FUN_006c4140(1);
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006c4710
void Unk_006c4710(MENU *menu) {
  if (MenuVideoConfirmWait != 0) {
    --MenuVideoConfirmWait;
    menu->menu_time = 0.0f;
    menu->selected_row = 1;
  }
  if (menu->selected_row == 0 && menu->confirm_pressed != 0) {
    MenuSFX = MENUSFX_MENUBACK;
    BackupMenu();
    if (g_PCSettings.use_hires_pending != g_PCSettings.use_hires) {
      NewMenuBatte(0x404, 0, -1);
    }
    return;
  }
  if ((menu->selected_row == 1 && menu->confirm_pressed != 0) ||
      menu->menu_time >= MenuVideoConfirmDuration) {
    (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).FUN_0052e230();
    g_unk00ad7294.Fill();
    MenuSFX = MENUSFX_MENUBACK;
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x006c47b0
void MenuUpdateHiresNotice(MENU *menu) {
  if (menu->confirm_pressed != 0 || menu->cancel_pressed != 0) {
    MenuSFX = MENUSFX_MENUBACK;
    BackupMenu();
  }
}

// FUNCTION: LEGOBATMAN 0x006c47d0
extern "C" void MenuUpdateQuit(MENU *menu) {
  if ((menu->selected_row == 0 && menu->confirm_pressed != 0) ||
      menu->cancel_pressed != 0) {
    MenuSFX = MENUSFX_MENUBACK;
    BackupMenu();
    return;
  }
  if (menu->selected_row == 1 && menu->confirm_pressed != 0) {
    PcQuitToWindows();
  }
}

// FUNCTION: LEGOBATMAN 0x006c4810
void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                      u32 alignment, u8 red, u8 green, u8 blue, u8 alpha) {
  if (MenuDrawDropShadows != 0) {
    f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
    f32 shadow_y = y - sy * 0.015f;
    Text3DEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0,
              (u8)alpha >> 2);
  }
  Text3DExLimit(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha,
                -1, 0);
}

// GLOBAL: LEGOBATMAN 0x0099e480
extern unsigned short *g_txt_GEN_SELECT;
// GLOBAL: LEGOBATMAN 0x0099e484
extern unsigned short *g_txt_GEN_BACK;
// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
extern f32 g_unk0099f02c;
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
extern "C" i32 PcInput_PortIsUC(i32 port);
extern "C" i32 PcInput_GetValue_0051ff60();

// FUNCTION: LEGOBATMAN 0x006c48f0
void DrawMenuButtonPromptsEx(i32 confirm, i32 cancel, i32 flags, i32 enabled,
                             u8 red, u8 green, u8 blue, u8 alpha) {
  char accept_text[128];
  char cancel_text[128];
  char axes_text[128];
  char *accept = "[[accept]]";
  char *back = "[[back]]";
  char *left = "[[padleft]]";
  char *right = "[[padright]]";
  char **keys;
  i32 device;
  f64 row_delta;
  f32 y;
  f32 scale;
  f64 x;
  device = NuPadGetPort(PcInput_GetCtrlStringPlayer());
  if (PcInput_PortIsKeyboard(device)) {
    keys = (char **)PcInput_GetValue_0051ff60();
    accept = keys[0x70 / 4];
    back = keys[1];
    left = keys[0x32c / 4];
    right = keys[0x334 / 4];
  }
  if (enabled) {
    sprintf(accept_text, "%s ~0%s", g_txt_GEN_SELECT, accept);
    sprintf(cancel_text, "%s ~0%s", g_txt_GEN_BACK, back);
  } else {
    sprintf(accept_text, "~0$s~~ %s", accept, g_txt_GEN_SELECT);
    sprintf(cancel_text, "~0%s~~ %s", back, g_txt_GEN_BACK);
  }
  if (!PcInput_PortIsUC(device)) {
    sprintf(axes_text, "%s ~0%s~~ / ~0$s", g_txt_GEN_SELECT, left, right);
  } else {
    sprintf(axes_text, "~0$s~~ %s ~0$s", left, g_txt_GEN_SELECT, right);
  }

  row_delta = (f64)MENUDY * (f64)0.8f * g_unk0099f02c;
  y = (f32)(row_delta - (f64)0.85f);
  y = y + row_delta;
  y = y - 0.05f;
  if (confirm) {
    y = (f32)((f64)y - row_delta);
  }
  if (cancel) {
    y = (f32)((f64)y - row_delta);
  }
  if (flags) {
    y = (f32)((f64)y - row_delta);
  }
  if (confirm) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * MenuTextScale;
    MenuText3DShadow(accept_text, x, y, 1, scale, scale, scale,
                     enabled ? 12 : 6, red, green, blue, alpha);
    row_delta = (f64)MENUDY * (f64)0.8f * g_unk0099f02c;
    y = y + row_delta;
  }
  if (cancel) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * MenuTextScale;
    MenuText3DShadow(cancel_text, x, y, 1, scale, scale, scale,
                     enabled ? 12 : 6, red, green, blue, alpha);
    row_delta = (f64)MENUDY * (f64)0.8f * g_unk0099f02c;
    y = y + row_delta;
  }
  if (flags) {
    x = enabled ? 0.85f : -0.85f;
    scale = 0.8f * MenuTextScale;
    MenuText3DShadow(axes_text, x, y, 1, scale, scale, scale, enabled ? 12 : 6,
                     red, green, blue, alpha);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c4c60
void DrawMenuButtonPrompts(i32 confirm, i32 cancel, i32 enabled, u8 red,
                           u8 green, u8 blue, u8 alpha) {
  DrawMenuButtonPromptsEx(confirm, cancel, 0, enabled, red, green, blue, alpha);
}

void saveloadASCallEachFrame(void);
void UpdateSaveSlots(void);
// GLOBAL: LEGOBATMAN 0x00ad3424
extern i32 saveload_cardchanged;
extern i32 saveload_slotused[];

static i32 lastslot = 0;
static i32 slideright = 0;
static i32 slideleft = 0;

extern char MenuHeader[];
// GLOBAL: LEGOBATMAN 0x0099e4e0
extern MENUFNINFO MenuInfo[0x64];
struct GAMEMENU_s;
// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad72e8
extern i32 MenuValidated;
// GLOBAL: LEGOBATMAN 0x00ad7318
extern void (*predrawfn)(MENU *menu);
// GLOBAL: LEGOBATMAN 0x0099e3b0
extern void (*headerdrawfn)(void);
// GLOBAL: LEGOBATMAN 0x0099e3a0
extern i32 g_enableButtonPrompts;
// GLOBAL: LEGOBATMAN 0x0099e3a4
extern f32 g_menuPromptAlphaMin;

// FUNCTION: LEGOBATMAN 0x006c4c90
void DrawMenu(i32 paused) {
  MENU *menu;
  f32 centre;
  if (memcard_autosavestarted != 0 || memcard_autosavepostdelay > 0.0f ||
      memcard_autosavepredelay > 0.0f) {
    if (g_saveUnk00ad741c != 0) {
      ((void (*)(void))g_saveUnk00ad741c)();
    }
    return;
  }
  if (g_unk0099e384 < 0)
    return;
  menu = &((MENU *)GameMenu)[g_unk0099e384];
  if (menu->menu == -1)
    return;
  menu->item_scale = 1.0f;
  menu->draw_offset = 0.0f;
  menu->draw_item = menu->first_row;
  MenuValidated = 1;
  centre = (f32)((f64)(menu->last_row - menu->first_row) * MENUDY * 0.5);
  menu->paused = paused;
  MenuHeader[0] = 0;
  menu->centre_offset = centre;
  menu->draw_x = 0.0f;
  menu->draw_y = -centre;
  menu->draw_z = 1.0f;
  if (predrawfn != 0) {
    predrawfn(menu);
  }
  if (MenuInfo[menu->menu].draw_fn != 0) {
    MenuInfo[menu->menu].draw_fn(menu);
  }
  if (headerdrawfn != 0) {
    headerdrawfn();
  }
  if (MenuAlpha >= g_menuPromptAlphaMin && g_enableButtonPrompts != 0) {
    DrawMenuButtonPrompts(
        MenuInfo[menu->menu].confirm_prompt, MenuInfo[menu->menu].cancel_prompt,
        1, MENUNORMALR, MENUNORMALG, MENUNORMALB,
        (i32)(NuSinApprox((i32)((MenuAlpha - g_menuPromptAlphaMin) /
                                (1.0f - g_menuPromptAlphaMin) * 16384.0)) *
              128.0) &
            0xff);
  }
}

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c4e70
void APIMenuDrawMemCardSlots(MENU *menu, f32 y) {
  i32 count;
  i32 first;
  i32 last;
  i32 slot;
  i32 highlight;
  i32 red;
  i32 green;
  i32 blue;
  f32 x;
  f32 scale;
  if (slideleft > 0) {
    --slideleft;
  }
  if (slideright > 0) {
    --slideright;
  }
  if (SAVESLOTS > 3) {
    if (menu->selected_column != lastslot) {
      if (lastslot > menu->selected_column) {
        slideleft = 10;
      } else {
        slideright = 10;
      }
      lastslot = menu->selected_column;
    }
  }
  if (SAVESLOTS <= 3) {
    first = 0;
    last = SAVESLOTS - 1;
  } else {
    first = menu->selected_column - 1;
    if (slideright != 0) {
      --first;
    }
    last = menu->selected_column + 1;
    if (slideleft != 0) {
      ++last;
    }
  }
  if (SAVESLOTS <= 6) {
    count = SAVESLOTS;
  } else {
    count = memcard_slotsused;
  }
  if (SAVESLOTS <= 3) {
    x = (SAVESLOTS - 1) * -0.25;
  } else {
    x = 0.0 - (menu->selected_column - first) * 0.5 - slideleft * 0.5 / 10.0 +
        slideright * 0.5 / 10.0;
  }
  for (slot = first; slot <= last; ++slot, x += 0.5) {
    highlight = menu->selected_row == menu->first_row &&
                menu->selected_column == slot && slideright == 0 &&
                slideleft == 0;
    if (slot < 0 || slot > menu->last_column) {
      continue;
    }
    if (slot < count) {
      drawslotinfofn(x, y, highlight, slot);
    } else {
      if (menu->selected_column == count && menu->selected_row == 0) {
        if (menu_flash != 0) {
          red = MENUFLASH0R;
          green = MENUFLASH0G;
          blue = MENUFLASH0B;
        } else {
          red = MENUFLASH1R;
          green = MENUFLASH1G;
          blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
          red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                      MENUFLASH1R * (1.0 - menu_pulsate));
          green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                        MENUFLASH1G * (1.0 - menu_pulsate));
          blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                       MENUFLASH1B * (1.0 - menu_pulsate));
        }
      } else {
        red = MENUENTRYR;
        green = MENUENTRYG;
        blue = MENUENTRYB;
      }
      MenuText3DShadow((char *)g_txt_GEN_NEWSAVE, x, y, 1.0f,
                       (f32)(MenuTextScale * (f64)0.85f),
                       (f32)(MenuTextScale * (f64)0.85f), MenuTextScale, 0, red,
                       green, blue, (u8)MenuA);
    }
  }
  if (menu->selected_row == 0) {
    if (menu_flash != 0) {
      red = MENUFLASH0R;
      green = MENUFLASH0G;
      blue = MENUFLASH0B;
    } else {
      red = MENUFLASH1R;
      green = MENUFLASH1G;
      blue = MENUFLASH1B;
    }
    if (menu_pulsate > 0.0f) {
      red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                  MENUFLASH1R * (1.0 - menu_pulsate));
      green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                    MENUFLASH1G * (1.0 - menu_pulsate));
      blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                   MENUFLASH1B * (1.0 - menu_pulsate));
    }
  } else {
    red = MENUENTRYR;
    green = MENUENTRYG;
    blue = MENUENTRYB;
  }
  scale = MenuTextScale + MenuTextScale;
  if (slideright == 0 && slideleft == 0) {
    if (first > 0) {
      MenuText3DShadow("<", -0.8f, y, 1.0f, scale, scale, scale, 0, red, green,
                       blue, (u8)MenuA);
    }
    if (last < menu->last_column) {
      MenuText3DShadow(">", 0.8f, y, 1.0f, scale, scale, scale, 0, red, green,
                       blue, (u8)MenuA);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00ad7404
extern i32 memcard_cardchanged;

// FUNCTION: LEGOBATMAN 0x006c5350
void loadsaveCallEachFrame(void) {
  saveloadASCallEachFrame();
  if (saveload_cardchanged != 0) {
    memcard_cardchanged = 1;
  }
  UpdateSaveSlots();
  memcard_slotsused = 0;
  if (saveload_savepresent != 0) {
    i32 i;
    for (i = 0; i < SAVESLOTS; ++i) {
      if (saveload_slotused[i] != 0) {
        ++memcard_slotsused;
      }
    }
  }
}

// Text3DExLimit takes two more arguments than saga's Text3DEx.
// FUNCTION: LEGOBATMAN 0x006c53b0
extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue) {
  Text3DExLimit(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green,
                blue, 128, -1, 0);
}

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                 f32 y_scale, f32 z_scale, u32 alignment,
                                 u8 red, u8 green, u8 blue, f32 max_width,
                                 i32 max_lines, void *message_box,
                                 i32 suppress_draw, u32 alpha, i32 limit,
                                 u8 a18);

// GLOBAL: LEGOBATMAN 0x0099eff4
extern f32 SmartTextDefaultWidth;
// GLOBAL: LEGOBATMAN 0x00ad697c
extern f32 SmartTextLongestWidth;

i32 NuStrFindPosU(u8 *, i32);

// FUNCTION: LEGOBATMAN 0x006c5410
extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                 f32 y_scale, f32 z_scale, u32 alignment,
                                 u8 red, u8 green, u8 blue, f32 max_width,
                                 i32 max_lines, void *message_box,
                                 i32 suppress_draw, u32 alpha, i32 limit,
                                 u8 a18) {
  typedef struct box_geometry_s {
    f32 reserved;
    f32 x; // 0x4
    f32 y; // 0x8
    f32 z;
    f32 width;  // 0x10
    f32 height; // 0x14
  } BOX_GEOMETRY;

  BOX_GEOMETRY *box = (BOX_GEOMETRY *)message_box;
  i32 widest_line = -1;
  f32 saved_x_scale;
  f32 saved_y_scale;
  f32 draw_x_scale;
  f32 width;
  f32 longest;
  f32 line_height;
  f32 line_y;
  i32 explicit_breaks;
  i32 last_line;
  i32 constrained;
  i32 characters;
  i32 bytes;
  i32 begin;
  i32 line;
  i32 end;
  i32 length;
  i32 next;
  i32 pos;
  unsigned char decoded[512];
  u16 encoded[512];
  unsigned char candidate[512];
  unsigned char lines[15][512];
  if (limit == 0 || (SmartTextFont != NULL ? SmartTextFont : QFont2D) == NULL ||
      text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
    return;
  }

  lines[0][0] = '\0';
  x_scale = TextScaleX * x_scale;
  y_scale = TextScaleY * y_scale;
  saved_x_scale = TextScaleX;
  saved_y_scale = TextScaleY;

  TextScaleX = 1.0f;
  TextScaleY = 1.0f;
  x = STCOORDSCALE * x;
  max_width = STCOORDSCALE * max_width;
  TextDecode((char *)text, decoded);
  Text3DStringEncode((char *)decoded, encoded);
  NuQFntSet((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                 QFONTSCALEX * x_scale, QFONTSCALEY * y_scale);
  width = NuQFntPrintLenW(
      (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)), encoded);
  line_height = NuQFntHeight((SmartTextFont != NULL ? SmartTextFont : QFont2D));
  NuQFntBaseline((SmartTextFont != NULL ? SmartTextFont : QFont2D));

  if (max_width <= 0.0f) {
    max_width = SmartTextDefaultWidth;
  }

  explicit_breaks = 0;
  for (line = 0; decoded[line] != '\0';) {
    if (decoded[line] == '\\') {
      ++line;
      if (decoded[line] == 'n') {
        ++explicit_breaks;
      }
    }
    ++line;
    while (decoded[line] >= 0x80 && decoded[line] <= 0xbf) {
      ++line;
    }
  }
  last_line = (i32)(width / max_width);
  if (width / (last_line + 1) > max_width * (f64)0.9f) {
    ++last_line;
  }
  constrained = 0;
  if (max_lines > 15) {
    max_lines = 15;
  }
  if (max_lines > 0 && last_line + 1 > max_lines) {
    last_line = max_lines - 1;
    constrained = 1;
  }
  characters = NuStrLenU(decoded);
  bytes = NuStrLen((char *)(decoded));
  longest = 0.0f;
  if (explicit_breaks > 0) {
    for (line = 0, end = 0; line <= explicit_breaks; ++line) {
      begin = line == 0 ? 0 : end + 3;
      while (decoded[begin] == ' ') {
        ++begin;
      }
      for (end = begin; end < bytes; ++end) {
        if (decoded[end] == '\\' && decoded[end + 1] == 'n') {
          break;
        }
      }
      --end;
      length = end - begin + 1;
      if (length > 511) {
        length = 511;
      }
      NuMemCpy(lines[line], decoded + begin, length);
      lines[line][length] = '\0';
      Text3DStringEncodeEx((u8 *)lines[line], encoded,
                           (SmartTextFont != NULL ? SmartTextFont : QFont2D));
      width = NuQFntPrintLenW(
          (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)),
          encoded);
      if (width > longest) {
        longest = width;
        widest_line = line;
      }
    }
    last_line = explicit_breaks;
  } else if (last_line > 0) {
    if ((alignment & 10) != 0 && constrained == 0) {
      for (line = 0, end = 0; line <= last_line; ++line) {
        f64 break_width = 0.0;
        begin = line == 0 ? 0 : end + 1;
        while (decoded[begin] == ' ') {
          ++begin;
        }
        next = begin;
        if (line == last_line) {
          end = bytes - 1;
        } else {
          while (break_width < max_width) {
            end = next;
            ++next;
            while (decoded[next] == ' ') {
              ++next;
            }
            if (next == bytes) {
              end = next - 1;
              break;
            }
            next = FindNextBreak(decoded, next);
            if (decoded[next] != '-' && decoded[next] != '.' &&
                decoded[next] != ',' && decoded[next] != '_') {
              --next;
            }
            while (decoded[next] == ' ') {
              --next;
            }
            length = next - begin + 1;
            if (length > 511) {
              length = 511;
            }
            NuMemCpy(candidate, decoded + begin, length);
            candidate[length] = '\0';
            Text3DStringEncodeEx(
                (u8 *)candidate, encoded,
                (SmartTextFont != NULL ? SmartTextFont : QFont2D));
            break_width = NuQFntPrintLenW(
                (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)),
                encoded);
          }
        }
        if (begin == end) {
          end = next;
        }
        length = end - begin + 1;
        if (length > 511) {
          length = 511;
        }
        NuMemCpy(lines[line], decoded + begin, length);
        lines[line][length] = '\0';
        Text3DStringEncode((char *)(lines[line]), encoded);
        width = NuQFntPrintLenW(
            (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)),
            encoded);
        if (width > longest) {
          longest = width;
          widest_line = line;
        }
      }
    } else {
      for (line = 0; line <= last_line; ++line) {
        if (line == 0) {
          begin = 0;
        } else {
          begin = FindNearestBreak(
              decoded,
              NuStrFindPosU(decoded, characters / (last_line + 1) * line));
        }
        if (line == last_line) {
          end = bytes;
        } else {
          end = FindNearestBreak(
              decoded, NuStrFindPosU(decoded, characters / (last_line + 1) *
                                                  (line + 1)));
        }
        if (decoded[end] >= 0xc0) {
          ++end;
          while (decoded[end] >= 0x80 && decoded[end] <= 0xbf) {
            ++end;
          }
        }
        if (decoded[end] != '-' && decoded[end] != '.' && decoded[end] != ',') {
          --end;
        }
        while (decoded[end] == ' ') {
          --end;
        }
        while (decoded[begin] == ' ' || decoded[begin] == '-' ||
               decoded[begin] == '.' || decoded[begin] == ',') {
          ++begin;
        }
        if (end > begin) {
          length = end - begin + 1;
          if (length > 511) {
            length = 511;
          }
          NuMemCpy(lines[line], decoded + begin, length);
          lines[line][length] = '\0';
        } else {
          lines[line][0] = '\0';
        }
        Text3DStringEncode((char *)(lines[line]), encoded);
        width = NuQFntPrintLenW(
            (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)),
            encoded);
        if (width > longest) {
          longest = width;
          widest_line = line;
        }
      }
    }
  } else {
    longest = width;
  }
  if (last_line > 0 && lines[last_line][0] == '\0') {
    --last_line;
  }
  SmartTextLongestWidth = longest;
  if (max_width < longest) {
    draw_x_scale = max_width / longest * x_scale;
    SmartTextLongestWidth = max_width;
  } else {
    draw_x_scale = x_scale;
  }
  if (box != NULL) {
    NuQFntSetScale((SmartTextFont != NULL ? SmartTextFont : QFont2D),
                   draw_x_scale, y_scale);
    if (widest_line > -1) {
      Text3DStringEncode((char *)(lines[widest_line]), encoded);
      width = NuQFntPrintLenW(
          (vufnt_s *)((SmartTextFont != NULL ? SmartTextFont : QFont2D)),
          encoded);
    } else {
      width = longest;
    }
    box->x = x;
    box->y = y;
    box->width = width;
    box->height = (f32)((last_line + 1) * line_height * -1.0);
  }
  followon_line = 0;
  if (suppress_draw == 0) {
    if (last_line > 0) {
      for (line = 0; line <= last_line; ++line) {
        if ((alignment & TEXT_ALIGN_TOP) != 0) {
          line_y = y + line_height * line;
        } else if ((alignment & TEXT_ALIGN_BOTTOM) != 0) {
          line_y = y - last_line * line_height + line_height * line;
        } else {
          line_y = y - last_line * 0.5f * line_height + line_height * line;
        }
        if (line != 0) {
          followon_line = 1;
        }
        Text3DExLimit((char *)(lines[line]), x, line_y, z, draw_x_scale,
                      y_scale, z_scale, alignment, red, green, blue, alpha,
                      limit, a18);
        if (limit != -1) {
          limit -= TextTrueCharLength(lines[line]);
          if (limit < 0) {
            limit = 0;
          }
        }
      }
    } else {
      Text3DExLimit((char *)(decoded), x, y, z, draw_x_scale, y_scale, z_scale,
                    alignment, red, green, blue, alpha, limit, a18);
    }
  }
  TextScaleX = saved_x_scale;
  followon_line = 0;
  TextScaleY = saved_y_scale;
}

// FUNCTION: LEGOBATMAN 0x006c5f00
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha) {
  SmartTextExLimit(text, x, y, z, x_scale, y_scale, z_scale, alignment, red,
                   green, blue, max_width, max_lines, message_box,
                   suppress_draw, alpha, -1, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c5f80
void SmartTextEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                  u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                  i32 max_lines, void *box, i32 suppress, u32 alpha) {
  VUFNT *saved_font = SmartTextFont;
  if (QFont2DLower != NULL) {
    SmartTextFont = QFont2DLower;
  }
  SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width,
              max_lines, box, suppress, alpha);
  SmartTextFont = saved_font;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c6010
extern "C" void SmartTextExDrop(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                                f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                                u8 green, u8 blue, f32 max_width, i32 max_lines,
                                void *message_box, i32 suppress_draw,
                                u32 alpha) {
  SmartTextEx2(text, x - x_scale * 0.007f, y - y_scale * 0.01f, z, x_scale,
               y_scale, z_scale, alignment, 0, 0, 0, max_width, max_lines,
               message_box, suppress_draw, alpha);
  SmartTextEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green,
              blue, max_width, max_lines, message_box, suppress_draw, alpha);
}

void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32,
                     i32, void *, i32, i32);

// GLOBAL: LEGOBATMAN 0x0099e4d8
extern unsigned short *apitxt_NOTENOUGHSPACE;

// FUNCTION: LEGOBATMAN 0x006c6110
VUFNT *FUN_006c6110(char *path, char *name, variptr_u *buf, variptr_u *buf_end,
                    i32 render_plane, f32 scale) {
  g_unk0099f02c = scale;
  VUFNT *r = (VUFNT *)g_unk00ad744c;
  if (r == NULL) {
    r = NuQFntLoadPtr(path, name, 4, render_plane, buf, buf_end);
    g_unk00ad744c = r;
    if (r != NULL) {
      FUN_006c3f10((Fnt006c3f10 *)(*(void **)&QFont2D), (Fnt006c3f10 *)r);
      r = (VUFNT *)g_unk00ad744c;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x006c6170
VUFNT *LoadButtonFont(char *path, char *name, variptr_u *buf,
                      variptr_u *buf_end, i32 render_plane) {
  g_unk0099f02c = 1.0f;
  VUFNT *r = (VUFNT *)g_unk00ad744c;
  if (r == NULL) {
    r = NuQFntLoadPtr(path, name, 4, render_plane, buf, buf_end);
    g_unk00ad744c = r;
    if (r != NULL) {
      FUN_006c3f10((Fnt006c3f10 *)(*(void **)&QFont2D), (Fnt006c3f10 *)r);
      r = (VUFNT *)g_unk00ad744c;
    }
  }
  return r;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c61d0
void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
                     u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha) {
  if (MenuDrawDropShadows != 0) {
    f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
    f32 shadow_y = y - sy * 0.015f;
    SmartTextEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0,
                 max_width, max_lines, box, suppress, alpha >> 2);
  }
  SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width,
              max_lines, box, suppress, alpha);
}

// GLOBAL: LEGOBATMAN 0x0099e3b4
extern f32 MenuTopY;

static i32 header_b = 0;
char MenuHeader[64] = {0};

static i32 header_g = 0;

static i32 header_r = 0;

// GLOBAL: LEGOBATMAN 0x00ad72c4
extern i32 MenuDisableHeaders;
// FUNCTION: LEGOBATMAN 0x006c62e0
void DrawMenuHeader(void) {
  if (MenuDisableHeaders == 0) {
    MenuSmartTextEx(MenuHeader, 0, MenuTopY, 1, MenuTextScale, MenuTextScale,
                    MenuTextScale, 0, (u8)header_r, (u8)header_g, (u8)header_b,
                    1.2f, 1, NULL, 0, MenuA);
  }
}

// FUNCTION: LEGOBATMAN 0x006c6360
void Unk_006c6360(char *text, i32 red, i32 green, i32 blue) {
  MenuSmartTextEx(text, 0.0f, MenuTopY, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 1, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c63c0
void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue) {
  MenuSmartTextEx(text, 0.0f, 0.15f, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c6420
void Unk_006c6420(char *text, i32 red, i32 green, i32 blue) {
  MenuSmartTextEx(text, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e3dc
extern f32 dme_sx;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;
// GLOBAL: LEGOBATMAN 0x0099e3e4
extern f32 g_unk0099e3e4;
extern i32 dme_align;

extern i32 dme_rgb;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
// GLOBAL: LEGOBATMAN 0x00ad6970
extern u8 dme_b;
// GLOBAL: LEGOBATMAN 0x00ad6971
extern u8 dme_r;
// GLOBAL: LEGOBATMAN 0x00ad6972
extern u8 dme_g;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;

// FUNCTION: LEGOBATMAN 0x006c6480
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha) {
  MENU *view = menu;
  f32 scale;
  f32 spacing;
  union {
    u8 byte;
    u32 slot;
  } red, green, blue;

  alpha = alpha > 128 ? 128 : alpha;
  scale = (view->item_scale_x == 0.0f ? MenuTextScale : view->item_scale_x) *
          dme_sy;
  spacing = (view->item_spacing == 0.0f ? MENUDY : view->item_spacing) * dme_sy;
  if (view->item_offsets != NULL) {
    f32 *offs = view->item_offsets;
    Text3DEx2(text,
              (f32)(view->draw_x + (f64)(offs[0] * view->item_offset_scale)),
              (f32)(view->draw_y + (f64)offs[1] * view->item_offset_scale),
              view->draw_z, (f32)((f64)scale * dme_sx), scale, scale, dme_align,
              0, 0, 0, alpha >> 2);
  }
  if (view->draw_item >= *(i16 *)((u8 *)view + 0xe) &&
      view->draw_item <= *(i16 *)((u8 *)view + 0x12)) {
    if (view->draw_item == *(i16 *)((u8 *)menu + 0xa)) {
      if (menu_flash != 0) {
        red.byte = MENUFLASH0R;
        green.byte = MENUFLASH0G;
        blue.byte = MENUFLASH0B;
      } else {
        red.byte = MENUFLASH1R;
        green.byte = MENUFLASH1G;
        blue.byte = MENUFLASH1B;
      }
      if (menu_pulsate > 0.0f) {
        red.byte = (u8)(MENUFLASH0R * (f64)menu_pulsate +
                        MENUFLASH1R * (1.0 - menu_pulsate));
        green.byte = (u8)(MENUFLASH0G * (f64)menu_pulsate +
                          MENUFLASH1G * (1.0 - menu_pulsate));
        blue.byte = (u8)(MENUFLASH0B * (f64)menu_pulsate +
                         MENUFLASH1B * (1.0 - menu_pulsate));
      }
    } else if (dme_rgb != 0) {
      red.byte = dme_r;
      green.byte = dme_g;
      blue.byte = dme_b;
    } else {
      red.byte = MENUENTRYR;
      green.byte = MENUENTRYG;
      blue.byte = MENUENTRYB;
    }
    if (view->item_offsets != NULL) {
      Text3DEx(text, view->draw_x, view->draw_y, view->draw_z,
               (f32)((f64)scale * dme_sx), scale, scale, dme_align, red.slot,
               green.slot, blue.slot, alpha);
    } else {
      MenuSmartTextEx(text, view->draw_x, view->draw_y, view->draw_z,
                      (f32)((f64)scale * dme_sx), scale, scale, dme_align,
                      red.slot, green.slot, blue.slot, g_unk0099e3e4, 1, NULL,
                      0, alpha);
    }
  }
  ++view->draw_item;
  view->draw_y += spacing;
  dme_rgb = 0;
  dme_align = 0;
  dme_sx = 1.0f;
  dme_sy = 1.0f;
}

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c6870
void APIMenuDrawGameState(f32 x, f32 y, i32 highlight, i32 slot) {
  char label[32];
  i32 red;
  i32 green;
  i32 blue;
  if (highlight != 0) {
    if (menu_flash != 0) {
      red = MENUFLASH0R;
      green = MENUFLASH0G;
      blue = MENUFLASH0B;
    } else {
      red = MENUFLASH1R;
      green = MENUFLASH1G;
      blue = MENUFLASH1B;
    }
    if (menu_pulsate > 0.0f) {
      red = (i32)(MENUFLASH0R * (f64)menu_pulsate +
                  MENUFLASH1R * (1.0 - menu_pulsate));
      green = (i32)(MENUFLASH0G * (f64)menu_pulsate +
                    MENUFLASH1G * (1.0 - menu_pulsate));
      blue = (i32)(MENUFLASH0B * (f64)menu_pulsate +
                   MENUFLASH1B * (1.0 - menu_pulsate));
    }
  } else {
    red = MENUFLASH1R;
    green = MENUFLASH1G;
    blue = MENUFLASH1B;
  }
  sprintf(label, "%s %i", g_txt_GEN_SLOT, slot + 1);
  MenuText3DShadow(label, x, y, 1.0f, MenuTextScale, MenuTextScale,
                   MenuTextScale, 0, red, green, blue, (u8)MenuA);
  if (saveload_slotused[slot] != 0) {
    MenuSmartTextEx((char *)g_txt_GEN_PRESENT, x,
                    (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale,
                    MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                    MENUNORMALB, 0.4f, 2, NULL, 0, MenuA);
  } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
    MenuSmartTextEx((char *)g_txt_GEN_EMPTY, x, (f32)(y + MenuTextScale * 0.5),
                    1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0,
                    MENUNORMALR, MENUNORMALG, MENUNORMALB, 0.4f, 2, NULL, 0,
                    MenuA);
  } else {
    MenuSmartTextEx((char *)g_txt_GEN_NOSPACE, x,
                    (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale,
                    MenuTextScale, MenuTextScale, 0, MENUWARNR, MENUWARNG,
                    MENUWARNB, 0.4f, 2, NULL, 0, MenuA);
  }
}

// The compiled-out sprintf leaves only the buffer's security cookie.
// FUNCTION: LEGOBATMAN 0x006c6b60
void Unk_006c6b60(void) {
  char message[1024];
  if (0) {
    sprintf(message, "");
  }
}

// FUNCTION: LEGOBATMAN 0x006c6b80
void Unk_006c6b80(void) {}

// FUNCTION: LEGOBATMAN 0x006c6b90
static void MenuDrawNotEnoughSpaceMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)apitxt_NOTENOUGHSPACE, 0.0f, 0.3f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                  NULL, 0, MenuA);
}

void SmartTextEx2(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32,
                  i32, void *, i32, u32);

extern VUFNT *SmartTextFont;

// GLOBAL: LEGOBATMAN 0x00ad731c
extern i32 MenuDrawDropShadows;

// GLOBAL: LEGOBATMAN 0x0099e4b4
extern unsigned short *g_txt_PC_GAMESAVING;

// GLOBAL: LEGOBATMAN 0x0099e4c8
extern unsigned short *g_txt_PC_NODATAAVAILABLE;

// GLOBAL: LEGOBATMAN 0x0099f29c
extern unsigned short *g_txt_GAMENAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c6c10
void Unk_006c6c10(void) {
  char message[1024];
  f32 scale = MenuTextScale;
  sprintf(message, (char *)g_txt_PC_NODATAAVAILABLE, g_txt_GAMENAME);
  MenuSmartTextEx(message, 0.0f, -0.4f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.7f, 4, NULL, 0,
                  MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c6cd0
static void MenuDrawSavingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_PC_GAMESAVING, 0.0f, -0.2f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                  NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e438
extern unsigned short *g_txt_GEN_GAMESAVED;

// FUNCTION: LEGOBATMAN 0x006c6d50
static void MenuDrawSavedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_GEN_GAMESAVED, 0.0f, -0.2f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                  NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e4c0
extern unsigned short *g_txt_PC_FAILEDTOSAVE;

// GLOBAL: LEGOBATMAN 0x0099e4c4
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;

// GLOBAL: LEGOBATMAN 0x00ad72dc
extern i32 Menu_Overwriteflag;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c6dd0
static void MenuDrawSaveFailedMessage(void) {
  f32 scale = MenuTextScale;
  if (Menu_Overwriteflag != 0) {
    MenuSmartTextEx((char *)g_txt_PC_FAILEDTOOVERWRITE, 0.0f, 0.3f, 1.0f, scale,
                    scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB,
                    1.6f, 3, NULL, 0, MenuA);
  } else {
    MenuSmartTextEx((char *)g_txt_PC_FAILEDTOSAVE, 0.0f, 0.3f, 1.0f, scale,
                    scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB,
                    1.6f, 3, NULL, 0, MenuA);
  }
}

// GLOBAL: LEGOBATMAN 0x0099e4b8
extern unsigned short *g_txt_PC_GAMELOADING;

// FUNCTION: LEGOBATMAN 0x006c6eb0
void Unk_006c6eb0(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_PC_GAMELOADING, 0.0f, -0.4f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                  NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e440
extern unsigned short *g_txt_GEN_GAMELOADED;

// FUNCTION: LEGOBATMAN 0x006c6f30
void Unk_006c6f30(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_GEN_GAMELOADED, 0.0f, -0.4f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                  NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e4bc
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
// GLOBAL: LEGOBATMAN 0x0099e4dc
extern char *g_unk0099e4dc;
// GLOBAL: LEGOBATMAN 0x00ad7334
extern i32 g_unk00ad7334;

// FUNCTION: LEGOBATMAN 0x006c6fb0
void Unk_006c6fb0(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_PC_FAILEDTOLOAD, 0.0f, 0.3f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3,
                  NULL, 0, MenuA);
  if (saveload_cardtype != 2) {
    g_unk00ad7334 = 1;
  }
  if (g_unk00ad7334 != 0) {
    MenuSmartTextEx(g_unk0099e4dc, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0,
                    MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3, NULL, 0,
                    MenuA);
  }
}

// GLOBAL: LEGOBATMAN 0x0099e450
extern unsigned short *g_txt_GEN_CORRUPTLOAD;

// FUNCTION: LEGOBATMAN 0x006c70b0
void Unk_006c70b0(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_GEN_CORRUPTLOAD, 0.0f, 0.0f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                  NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e448
extern unsigned short *g_txt_GEN_FORMATTING;

// FUNCTION: LEGOBATMAN 0x006c7120
static void MenuDrawFormattingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_GEN_FORMATTING, 0.0f, 0.2f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                  NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e4d0
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;

// FUNCTION: LEGOBATMAN 0x006c71a0
static void MenuDrawFormattedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_PC_FORMATTINGCOMPLETE, 0.0f, 0.0f, 1.0f, scale,
                  scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f,
                  3, NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e444
extern unsigned short *g_txt_GEN_DELETING;

// FUNCTION: LEGOBATMAN 0x006c7210
static void MenuDrawDeletingMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_GEN_DELETING, 0.0f, 0.2f, 1.0f, scale, scale,
                  scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2,
                  NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e4d4
extern unsigned short *g_txt_PC_DELETECOMPLETE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7290
static void MenuDrawDeletedMessage(void) {
  f32 scale = MenuTextScale;
  MenuSmartTextEx((char *)g_txt_PC_DELETECOMPLETE, 0.0f, 0.0f, 1.0f, scale,
                  scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f,
                  3, NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e4cc
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7300
void Unk_006c7300(void) {
  char message[1024];
  f32 scale = MenuTextScale;
  sprintf(message, (char *)g_txt_PC_AUTOSAVE_ENABLED, saveload_autosave + 1);
  MenuSmartTextEx(message, 0.0f, 0.45f, 1.0f, scale, scale, scale, 0,
                  MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                  MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c73c0
void Unk_006c73c0(void) {
  char message[1024];
  if (0) {
    sprintf(message, "");
  }
}

// FUNCTION: LEGOBATMAN 0x006c73e0
void MenuDrawNotEnoughSpace(MENU *menu) {
  char message[1024];
  if (0) {
    sprintf(message, "");
  }
  MenuDrawNotEnoughSpaceMessage();
}

static i32 MenuFormattingResultShown = 0;
static i32 MenuDeleteResultShown = 0;
static i32 MenuSaveResultShown = 0;
// GLOBAL: LEGOBATMAN 0x00ad7488
static i32 MenuLoadResultShown = 0;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7400
extern "C" void MenuDrawFormatting(MENU *menu) {
  if (memcard_formatting != 0 || memcard_formatme != 0 ||
      memcard_formatmessage_delay > 0.0f) {
    MenuFormattingResultShown = 0;
    MenuDrawFormattingMessage();
    return;
  }
  if (memcard_formatfailed != 0) {
    if (MenuFormattingResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuFormattingResultShown = 1;
    }
    return;
  }
  if (MenuFormattingResultShown == 0) {
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuFormattingResultShown = 1;
  }
  MenuDrawFormattedMessage();
}

static u8 MENUHEADERG = 0x7f;
static u8 MENUHEADERB = 0xff;

static u8 MENUHEADERR = 0;
extern char MenuHeader[];

// GLOBAL: LEGOBATMAN 0x0099e434
extern unsigned short *apitxt_DELETEGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7490
void MenuDrawDeleting(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)apitxt_DELETEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (memcard_deleteneeded != 0 || memcard_deletestarted != 0 ||
      memcard_deletemessage_delay > 0.0f) {
    MenuDeleteResultShown = 0;
    MenuDrawDeletingMessage();
  } else if (memcard_deletefailed != 0) {
    if (MenuDeleteResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuDeleteResultShown = 1;
    }
  } else {
    if (MenuDeleteResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuDeleteResultShown = 1;
    }
    MenuDrawDeletedMessage();
  }
}

// FUNCTION: LEGOBATMAN 0x006c7550
void MenuDrawFileCorrupt(MENU *menu) {
  char message[1024];
  sprintf(message, (char *)g_txt_GEN_CORRUPTLOAD);
  MenuSmartTextEx(message, 0.0f, 0.0f, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.7f,
                  4, NULL, 0, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e42c
extern unsigned short *g_txt_GEN_SAVEGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c75f0
void MenuDrawSaving(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (memcard_saveneeded != 0 || memcard_savestarted != 0 ||
      memcard_savemessage_delay > 0.0f) {
    MenuSaveResultShown = 0;
    MenuDrawSavingMessage();
  } else if (memcard_savefailed != 0) {
    if (MenuSaveResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuSaveResultShown = 1;
    }
    MenuDrawSaveFailedMessage();
  } else {
    if (MenuSaveResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuSaveResultShown = 1;
    }
    MenuDrawSavedMessage();
  }
}

// GLOBAL: LEGOBATMAN 0x0099e430
extern unsigned short *apitxt_LOADGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c76c0
void MenuDrawLoading(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (memcard_loadneeded != 0 || memcard_loadstarted != 0 ||
      memcard_loadmessage_delay > 0.0f) {
    g_unk00ad7334 = 0;
    MenuLoadResultShown = 0;
    Unk_006c6eb0();
  } else if (memcard_loadfailed != 0) {
    if (MenuLoadResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuLoadResultShown = 1;
    }
    Unk_006c6fb0();
  } else if (memcard_loadcorrupt != 0) {
    if (MenuLoadResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuLoadResultShown = 1;
    }
    Unk_006c70b0();
  } else {
    if (MenuLoadResultShown == 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
      MenuLoadResultShown = 1;
    }
    Unk_006c6f30();
  }
}

// GLOBAL: LEGOBATMAN 0x0099e410
extern unsigned short *g_txt_GEN_CANCEL;

void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

// GLOBAL: LEGOBATMAN 0x0099e414
extern unsigned short *apitxt_RETRY;

// GLOBAL: LEGOBATMAN 0x0099e3b8
extern f32 MENUBOTY;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c77d0
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy,
                          f32 sz, i32 align, i32 red, i32 green, i32 blue,
                          f32 max_width, i32 center) {
  SmartTextEx(text, x, y, z, sx, sy, sz, align, red, green, blue, max_width,
              center, NULL, 0, 128);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7840
extern "C" void DrawMenuEntry(MENU *menu, char *text) {
  _DrawMenuEntryEx(menu, text, MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e40c
extern unsigned short *g_txt_GEN_OK;

// FUNCTION: LEGOBATMAN 0x006c7860
void DrawMenuEntryOk(MENU *menu) {
  menu->draw_y = MENUBOTY;
  _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c7890
void DrawMenuEntryCancel(MENU *menu) {
  menu->draw_y = MENUBOTY;
  _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

extern void (*drawslotsfn)(MENU *, f32);
extern i32 Menu_DisableCancel;

// FUNCTION: LEGOBATMAN 0x006c78c0
void MenuDrawSave(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (drawslotsfn != NULL && MenuAlpha > (f64)0.2f && MenuStopDraw == 0) {
    drawslotsfn(menu, -0.3f);
  }
  ++menu->draw_item;
  menu->draw_y = MENUBOTY;
  if (Menu_DisableCancel == 0) {
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
  }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7970
void MenuDrawNoMemoryCard(MENU *menu) {
  menu->draw_y = MENUBOTY - MENUDY;
  _DrawMenuEntryEx(menu, (char *)apitxt_RETRY, (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c79c0
void MenuDrawWarningCancel(MENU *menu) {
  Unk_006c6c10();
  menu->draw_y = MENUBOTY;
  _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e408
extern unsigned short *apitxt_NO;

// GLOBAL: LEGOBATMAN 0x0099e404
extern unsigned short *apitxt_YES;

// GLOBAL: LEGOBATMAN 0x0099e48c
extern unsigned short *apitxt_CONFIRMDELETE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c79f0
void MenuDrawDeleteConfirm(MENU *menu) {
  MenuSmartTextEx((char *)apitxt_CONFIRMDELETE, 0.0f, 0.0f, 1.0f, MenuTextScale,
                  MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                  MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e4a0
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
// GLOBAL: LEGOBATMAN 0x0099e458
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
// GLOBAL: LEGOBATMAN 0x0099e45c
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7aa0
void MenuDrawSaveConfirm(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (Menu_Overwriteflag != 0) {
    MenuDrawTextColoured((char *)g_txt_GEN_OVERWRITEWARNING, MENUNORMALR,
                         MENUNORMALG, MENUNORMALB);
    MenuSmartTextEx((char *)g_txt_GEN_CONFIRMOVERWRITE, 0.0f, -0.3f, 1.0f,
                    MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
  } else {
    MenuSmartTextEx((char *)g_txt_GEN_CONFIRMSAVE, 0.0f, -0.3f, 1.0f,
                    MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
  }
  menu->draw_y = MENUBOTY - MENUDY;
  _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c7c20
void MenuDrawWarningOk(MENU *menu) {
  Unk_006c7300();
  menu->draw_y = MENUBOTY;
  _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x00ad72e4
extern i32 MenuASCancelFinished;

// FUNCTION: LEGOBATMAN 0x006c7c50
void MenuDrawAutoSaveCancel(MENU *menu) {
  if (!MenuASCancelFinished) {
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, (char *)g_txt_GEN_OK, (u8)MenuA);
  }
}

void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8,
                      u8);

// GLOBAL: LEGOBATMAN 0x0099e454
extern unsigned short *apitxt_CONFIRMLOAD;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7c90
void MenuDrawLoad(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (drawslotsfn != NULL && MenuAlpha > (f64)0.2f && MenuStopDraw == 0) {
    drawslotsfn(menu, -0.2f);
  }
  ++menu->draw_item;
  menu->draw_y = MENUBOTY;
  _DrawMenuEntryEx(menu, (char *)g_txt_GEN_CANCEL, (u8)MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7d40
void MenuDrawLoadConfirm(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  MenuText3DShadow((char *)apitxt_CONFIRMLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale,
                   MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                   MENUNORMALB, (u8)MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e464
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7e20
void MenuDrawSaveCancel(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  MenuSmartTextEx((char *)g_txt_GEN_DOYOUWANTTOABORT, 0.0f, -0.3f, 1.0f,
                  MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                  MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e468
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c7f10
void MenuDrawLoadCancel(MENU *menu) {
  NuStrCpy(MenuHeader, (char *)apitxt_LOADGAME);
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  MenuSmartTextEx((char *)g_txt_GEN_DOYOUWANTTOABORTLOAD, 0.0f, -0.3f, 1.0f,
                  MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                  MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e46c
extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c8000
void MenuDrawFormatCancel(MENU *menu) {
  MenuSmartTextEx((char *)apitxt_DOYOUWANTTOABORTFORMAT, 0.0f, -0.3f, 1.0f,
                  MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                  MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
  menu->draw_y = MENUBOTY - MENUDY;
  _DrawMenuEntryEx(menu, (char *)apitxt_YES, (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)apitxt_NO, (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c80b0
void Unk_006c80b0(void) {
  char message[1024];
  if (0) {
    sprintf(message, "");
  }
}

// GLOBAL: LEGOBATMAN 0x009d5850
extern const char *g_pcStringTable[40];
// GLOBAL: LEGOBATMAN 0x009d58f0
extern i32 g_pcStringsInit;
void PCInitStrings(void);

static inline const char *MenuSettingsString(i32 index) {
  if (!g_pcStringsInit) {
    PCInitStrings();
  }
  return g_pcStringTable[index];
}

struct DisplayMode006c80d0 {
  i32 width;
  i32 height;
  i32 refresh_rate;
  i32 fc;
};
struct NUDISPLAYMODE;
// GLOBAL: LEGOBATMAN 0x00ad7300
extern f32 MenuAlpha;

// FUNCTION: LEGOBATMAN 0x006c80d0
extern "C" void MenuPCVideoSettingsDraw(MENU *menu) {
  char text[256];
  DisplayMode006c80d0 *mode =
      &((DisplayMode006c80d0 *)((NUDISPLAYMODE *)g_d3dCoreGrab
                                    .modes))[g_d3dCoreGrab.next_mode];
  NuSPrintf(text, "%s: %d x %d", MenuSettingsString(19), mode->width,
            mode->height);
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
  NuSPrintf(text, "%s: %dHz", MenuSettingsString(20), mode->refresh_rate);
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
  const char *value;
  if (g_d3dCoreGrab.next_vsync) {
    value = MenuSettingsString(15);
  } else {
    value = MenuSettingsString(16);
  }
  NuSPrintf(text, "%s: %s", MenuSettingsString(21), value);
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
  switch (g_unk00ad7294.f0) {
  case 0:
    NuSPrintf(text, "%s: 4:3", MenuSettingsString(22));
    break;
  case 1:
    NuSPrintf(text, "%s: 16:9", MenuSettingsString(22));
    break;
  case 2:
    NuSPrintf(text, "%s: 16:10", MenuSettingsString(22));
    break;
  case 3: {
    const char *automatic = MenuSettingsString(24);
    NuSPrintf(text, "%s: %s", MenuSettingsString(22), automatic);
    break;
  }
  default:
    NuSPrintf(text, "%s: ERROR", MenuSettingsString(22));
    break;
  }
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
  if (g_unk00ad7294.f1c) {
    value = MenuSettingsString(6);
  } else {
    value = MenuSettingsString(4);
  }
  NuSPrintf(text, "%s: %s", MenuSettingsString(26), value);
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
  if (g_unk00ad7294.f18) {
    value = MenuSettingsString(15);
  } else {
    value = MenuSettingsString(16);
  }
  NuSPrintf(text, "%s: %s", MenuSettingsString(23), value);
  _DrawMenuEntryEx(menu, text,
                   (u8)((g_PCSettings.f47d ? 255 : 64) * MenuAlpha));
  if (!(char)(*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).HaveVideoChangesPending() &&
      !g_unk00ad7294.Differs()) {
    NuSPrintf(text, "%s", MenuSettingsString(10));
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
  } else {
    NuSPrintf(text, "%s", MenuSettingsString(8));
    _DrawMenuEntryEx(menu, text, (u8)((menu_flash ? 255 : 0) * MenuAlpha));
  }
  NuSPrintf(text, "%s", MenuSettingsString(17));
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
}

static inline bool MenuShadowsChangeable(void) {
  return g_d3dCoreGrab.next_multisample == 0 || g_PCSettings.f45c == 1;
}

// FUNCTION: LEGOBATMAN 0x006c8510
extern "C" void MenuPCEffectsSettingsDraw(MENU *menu) {
  char text[256];
  const char *value;
  if (g_PCSettings.use_hires) {
    if (g_d3dCoreGrab.next_multisample == 6) {
      value = MenuSettingsString(31);
      NuSPrintf(text, "%s: %s", MenuSettingsString(30), value);
    } else if (g_unk00ad7294.f20) {
      value = MenuSettingsString(37);
      NuSPrintf(text, "%s: %s", MenuSettingsString(30), value);
    } else {
      value = MenuSettingsString(16);
      NuSPrintf(text, "%s: %s", MenuSettingsString(30), value);
    }
    _DrawMenuEntryEx(menu, text, (u8)(MenuAlpha * 255.0));
  } else {
    switch (g_d3dCoreGrab.next_multisample) {
    case 1:
      NuSPrintf(text, "%s: 2X", MenuSettingsString(30));
      break;
    case 2:
      NuSPrintf(text, "%s: 4X", MenuSettingsString(30));
      break;
    case 3:
      NuSPrintf(text, "%s: 8X", MenuSettingsString(30));
      break;
    case 4:
      NuSPrintf(text, "%s: 16X", MenuSettingsString(30));
      break;
    case 6:
      value = MenuSettingsString(31);
      NuSPrintf(text, "%s: %s", MenuSettingsString(30), value);
      break;
    default:
      value = MenuSettingsString(16);
      NuSPrintf(text, "%s: %s", MenuSettingsString(30), value);
      break;
    }
    _DrawMenuEntryEx(
        menu, text,
        (u8)(((u8)MenuCanChangeMultisample() ? 255 : 64) * MenuAlpha));
  }
  if (MenuShadowsChangeable() && g_unk00ad7294.f4) {
    value = MenuSettingsString(15);
  } else {
    value = MenuSettingsString(16);
  }
  NuSPrintf(text, "%s: %s", MenuSettingsString(32), value);
  _DrawMenuEntryEx(menu, text,
                   (u8)((MenuShadowsChangeable() ? 255 : 64) * MenuAlpha));
  if (g_unk00ad7294.fc) {
    value = MenuSettingsString(15);
  } else {
    value = MenuSettingsString(16);
  }
  NuSPrintf(text, "%s: %s", MenuSettingsString(33), value);
  _DrawMenuEntryEx(menu, text,
                   (u8)((g_PCSettings.f456 ? 255 : 64) * MenuAlpha));
  if (g_unk00ad7294.f10) {
    value = MenuSettingsString(15);
  } else {
    value = MenuSettingsString(16);
  }
  NuSPrintf(text, "%s: %s", MenuSettingsString(34), value);
  _DrawMenuEntryEx(menu, text,
                   (u8)((g_PCSettings.f459 ? 255 : 64) * MenuAlpha));
  if (g_unk00ad7294.f24) {
    value = MenuSettingsString(15);
  } else {
    value = MenuSettingsString(16);
  }
  NuSPrintf(text, "%s: %s", MenuSettingsString(38), value);
  _DrawMenuEntryEx(menu, text,
                   (u8)((g_PCSettings.f477 ? 255 : 64) * MenuAlpha));
  if (!(char)(*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).HaveVideoChangesPending() &&
      !g_unk00ad7294.Differs()) {
    NuSPrintf(text, "%s", MenuSettingsString(10));
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
  } else {
    NuSPrintf(text, "%s", MenuSettingsString(8));
    _DrawMenuEntryEx(menu, text, (u8)((menu_flash ? 255 : 0) * MenuAlpha));
  }
  NuSPrintf(text, "%s", MenuSettingsString(17));
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOBATMAN 0x006c8bb0
extern "C" void MenuPCConfirmSettingsDraw(MENU *menu) {
  char text[256];
  _DrawMenuEntryEx(menu, (char *)MenuSettingsString(25), (u8)MenuA);
  NuSPrintf(text, "%s (%ds)", MenuSettingsString(27),
            (i32)(MenuVideoConfirmDuration - menu->menu_time) + 1);
  _DrawMenuEntryEx(menu, text, (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c8c60
void FUN_006c8c60(MENU *menu) {
  MenuDrawTextColoured((char *)MenuSettingsString(28), 255, 255, 255);
  _DrawMenuEntryEx(menu, (char *)MenuSettingsString(13), (u8)MenuA);
}

// FUNCTION: LEGOBATMAN 0x006c8cc0
void MenuDrawQuit(MENU *menu) {
  _DrawMenuEntryEx(menu, (char *)MenuSettingsString(3), (u8)MenuA);
  _DrawMenuEntryEx(menu, (char *)MenuSettingsString(1), (u8)MenuA);
}

void (*drawslotinfofn)(f32, f32, i32, i32) = APIMenuDrawGameState;

void (*headerdrawfn)(void) = DrawMenuHeader;

// GLOBAL: LEGOBATMAN 0x0099e404
extern unsigned short *apitxt_YES;
// GLOBAL: LEGOBATMAN 0x0099e408
extern unsigned short *apitxt_NO;
// GLOBAL: LEGOBATMAN 0x0099e40c
extern unsigned short *g_txt_GEN_OK;
// GLOBAL: LEGOBATMAN 0x0099e410
extern unsigned short *g_txt_GEN_CANCEL;
// GLOBAL: LEGOBATMAN 0x0099e414
extern unsigned short *apitxt_RETRY;
// GLOBAL: LEGOBATMAN 0x0099e418
extern unsigned short *g_txt_GEN_SLOT;
// GLOBAL: LEGOBATMAN 0x0099e41c
extern unsigned short *g_txt_GEN_PRESENT;
// GLOBAL: LEGOBATMAN 0x0099e420
extern unsigned short *g_txt_GEN_EMPTY;
// GLOBAL: LEGOBATMAN 0x0099e424
extern unsigned short *g_txt_GEN_NOSPACE;
// GLOBAL: LEGOBATMAN 0x0099e430
extern unsigned short *apitxt_LOADGAME;
// GLOBAL: LEGOBATMAN 0x0099e434
extern unsigned short *apitxt_DELETEGAME;
// GLOBAL: LEGOBATMAN 0x0099e438
extern unsigned short *g_txt_GEN_GAMESAVED;
// GLOBAL: LEGOBATMAN 0x0099e440
extern unsigned short *g_txt_GEN_GAMELOADED;
// GLOBAL: LEGOBATMAN 0x0099e444
extern unsigned short *g_txt_GEN_DELETING;
// GLOBAL: LEGOBATMAN 0x0099e448
extern unsigned short *g_txt_GEN_FORMATTING;
// GLOBAL: LEGOBATMAN 0x0099e450
extern unsigned short *g_txt_GEN_CORRUPTLOAD;
// GLOBAL: LEGOBATMAN 0x0099e454
extern unsigned short *apitxt_CONFIRMLOAD;
// GLOBAL: LEGOBATMAN 0x0099e458
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
// GLOBAL: LEGOBATMAN 0x0099e45c
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
// GLOBAL: LEGOBATMAN 0x0099e464
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;
// GLOBAL: LEGOBATMAN 0x0099e468
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
// GLOBAL: LEGOBATMAN 0x0099e46c
extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;
// GLOBAL: LEGOBATMAN 0x0099e480
extern unsigned short *g_txt_GEN_SELECT;
// GLOBAL: LEGOBATMAN 0x0099e484
extern unsigned short *g_txt_GEN_BACK;
// GLOBAL: LEGOBATMAN 0x0099e48c
extern unsigned short *apitxt_CONFIRMDELETE;
// GLOBAL: LEGOBATMAN 0x0099e4a0
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
// GLOBAL: LEGOBATMAN 0x0099e4b4
extern unsigned short *g_txt_PC_GAMESAVING;
// GLOBAL: LEGOBATMAN 0x0099e4b8
extern unsigned short *g_txt_PC_GAMELOADING;
// GLOBAL: LEGOBATMAN 0x0099e4bc
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
// GLOBAL: LEGOBATMAN 0x0099e4c0
extern unsigned short *g_txt_PC_FAILEDTOSAVE;
// GLOBAL: LEGOBATMAN 0x0099e4c4
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;
// GLOBAL: LEGOBATMAN 0x0099e4c8
extern unsigned short *g_txt_PC_NODATAAVAILABLE;
// GLOBAL: LEGOBATMAN 0x0099e4cc
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;
// GLOBAL: LEGOBATMAN 0x0099e4d0
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;
// GLOBAL: LEGOBATMAN 0x0099e4d4
extern unsigned short *g_txt_PC_DELETECOMPLETE;
// GLOBAL: LEGOBATMAN 0x0099e4d8
extern unsigned short *apitxt_NOTENOUGHSPACE;
// GLOBAL: LEGOBATMAN 0x0099f29c
extern unsigned short *g_txt_GAMENAME;
// GLOBAL: LEGOBATMAN 0x0099f030
extern char *TextInputButtonGlyphs[12];
// GLOBAL: LEGOBATMAN 0x0099f060
extern char *TextInputAxisGlyphs[4];

// GLOBAL: LEGOBATMAN 0x0099e4dc
extern char *g_unk0099e4dc;
// GLOBAL: LEGOBATMAN 0x0099efd4
extern f32 memcard_autosavecanceldelay;
// GLOBAL: LEGOBATMAN 0x0099efe4
extern f32 TextScaleX;
// GLOBAL: LEGOBATMAN 0x0099efe8
extern f32 TextScaleY;
// GLOBAL: LEGOBATMAN 0x0099efec
extern f32 QFONTSCALEX;
// GLOBAL: LEGOBATMAN 0x0099eff0
extern f32 QFONTSCALEY;
// GLOBAL: LEGOBATMAN 0x0099eff4
extern f32 SmartTextDefaultWidth;
// GLOBAL: LEGOBATMAN 0x0099eff8
extern f32 g_unk0099eff8;
// GLOBAL: LEGOBATMAN 0x0099effc
extern u8 text_preset_r[12];
// GLOBAL: LEGOBATMAN 0x0099f008
extern u8 text_preset_g[12];
// GLOBAL: LEGOBATMAN 0x0099f014
extern u8 text_preset_b[12];
// GLOBAL: LEGOBATMAN 0x0099f020
extern u32 Unk0099f020;
// GLOBAL: LEGOBATMAN 0x0099f024
extern i32 Unk0099f024;
// GLOBAL: LEGOBATMAN 0x0099f028
extern f32 STCOORDSCALE;
// GLOBAL: LEGOBATMAN 0x0099f02c
extern f32 g_unk0099f02c;
// GLOBAL: LEGOBATMAN 0x0099f030
extern char *TextInputButtonGlyphs[12];
// GLOBAL: LEGOBATMAN 0x0099f060
extern char *TextInputAxisGlyphs[4];
// GLOBAL: LEGOBATMAN 0x0099f070
extern i32 Unk0099f070;
// GLOBAL: LEGOBATMAN 0x0099f074
extern i32 g_unk0099f074;
// GLOBAL: LEGOBATMAN 0x0099f078
extern i32 Unk0099f078;
// GLOBAL: LEGOBATMAN 0x0099f120
extern char g_getbutton_buf[80];
// GLOBAL: LEGOBATMAN 0x00ad7358
extern i32 dme_rgb;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad7368
extern i32 memcard_slot;
// GLOBAL: LEGOBATMAN 0x00ad7374
extern i32 memcard_loadneeded;
// GLOBAL: LEGOBATMAN 0x00ad7378
extern i32 memcard_loadstarted;
// GLOBAL: LEGOBATMAN 0x00ad737c
extern i32 memcard_loadfailed;
// GLOBAL: LEGOBATMAN 0x00ad7380
extern i32 memcard_loadcorrupt;
// GLOBAL: LEGOBATMAN 0x00ad7384
extern i32 memcard_saveneeded;
// GLOBAL: LEGOBATMAN 0x00ad7388
extern i32 memcard_savestarted;
// GLOBAL: LEGOBATMAN 0x00ad738c
extern i32 memcard_savefailed;
// GLOBAL: LEGOBATMAN 0x00ad7390
extern i32 memcard_autosaveneeded;
// GLOBAL: LEGOBATMAN 0x00ad7394
extern i32 memcard_autosavestarted;
// GLOBAL: LEGOBATMAN 0x00ad7398
extern f32 memcard_autosavepredelay;
// GLOBAL: LEGOBATMAN 0x00ad739c
extern f32 memcard_autosavepostdelay;
// GLOBAL: LEGOBATMAN 0x00ad73a0
extern i32 memcard_autosaveinprogress;
// GLOBAL: LEGOBATMAN 0x00ad73a4
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOBATMAN 0x00ad73a8
extern i32 memcard_deleteneeded;
// GLOBAL: LEGOBATMAN 0x00ad73ac
extern i32 memcard_deletestarted;
// GLOBAL: LEGOBATMAN 0x00ad73b0
extern i32 memcard_deletefailed;
// GLOBAL: LEGOBATMAN 0x00ad73b4
extern i32 memcard_formatme;
// GLOBAL: LEGOBATMAN 0x00ad73b8
extern i32 memcard_formatting;
// GLOBAL: LEGOBATMAN 0x00ad73bc
extern i32 memcard_formatfailed;
// GLOBAL: LEGOBATMAN 0x00ad73c0
extern i32 memcard_justformatted;
// GLOBAL: LEGOBATMAN 0x00ad73d0
extern f32 memcard_loadmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73d4
extern f32 memcard_savemessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73d8
extern f32 memcard_formatmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73dc
extern f32 memcard_createmessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e0
extern f32 memcard_deletemessage_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e4
extern f32 memcard_loadresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73e8
extern f32 memcard_saveresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73ec
extern f32 memcard_formatresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f0
extern f32 memcard_createresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f4
extern f32 memcard_deleteresult_delay;
// GLOBAL: LEGOBATMAN 0x00ad73f8
extern f32 memcard_message_delay;
// GLOBAL: LEGOBATMAN 0x00ad73fc
extern f32 memcard_result_delay;
// GLOBAL: LEGOBATMAN 0x00ad7400
extern i32 memcard_autosaveenabled;
// GLOBAL: LEGOBATMAN 0x00ad7404
extern i32 memcard_cardchanged;
// GLOBAL: LEGOBATMAN 0x00ad7408
extern void *memcard_savedata;
// GLOBAL: LEGOBATMAN 0x00ad740c
extern void *memcard_savedatabuffer;
// GLOBAL: LEGOBATMAN 0x00ad7410
extern i32 memcard_savedatasize;
// GLOBAL: LEGOBATMAN 0x00ad7414
extern i32 memcard_autosave;
// GLOBAL: LEGOBATMAN 0x00ad7418
extern SAVE_HASH_FN memcard_hashfn;
// GLOBAL: LEGOBATMAN 0x00ad741c
extern i32 g_saveUnk00ad741c;
// GLOBAL: LEGOBATMAN 0x00ad7420
extern void *memcard_headerdata;
// GLOBAL: LEGOBATMAN 0x00ad7424
extern void *memcard_headerdatabuffer;
// GLOBAL: LEGOBATMAN 0x00ad7428
extern i32 memcard_headerdatasize;
// GLOBAL: LEGOBATMAN 0x00ad7430
extern SAVE_VOID_FN savesuccessfn;
// GLOBAL: LEGOBATMAN 0x00ad7434
extern struct vufnt_s *QFont2D;
// GLOBAL: LEGOBATMAN 0x00ad7438
extern struct vufnt_s *QFont2DLower;
// GLOBAL: LEGOBATMAN 0x00ad743c
extern struct vufnt_s *QFont2DZ;
// GLOBAL: LEGOBATMAN 0x00ad7440
extern struct vufnt_s *QFont3D;
// GLOBAL: LEGOBATMAN 0x00ad7444
extern struct vufnt_s *QFont3DZ;
// GLOBAL: LEGOBATMAN 0x00ad7448
extern VUFNT *SmartTextFont;
// GLOBAL: LEGOBATMAN 0x00ad744c
extern void *g_unk00ad744c;
// GLOBAL: LEGOBATMAN 0x00ad7450
extern i32 create_qfont2dlower;
// GLOBAL: LEGOBATMAN 0x00ad7454
extern i32 create_qfont2dz;
// GLOBAL: LEGOBATMAN 0x00ad7458
extern i32 create_qfont3d;
// GLOBAL: LEGOBATMAN 0x00ad745c
extern i32 create_qfont3dz;
// GLOBAL: LEGOBATMAN 0x00ad7460
extern f32 TextCrawlTime;
// GLOBAL: LEGOBATMAN 0x00ad7464
extern i32 followon_line;
// GLOBAL: LEGOBATMAN 0x00ad7468
extern i32 TextPrintMode;
// GLOBAL: LEGOBATMAN 0x00ad746c
extern i32 buttonmapfn;
// GLOBAL: LEGOBATMAN 0x00ad7470
extern i32 g_unk00ad7470;
// GLOBAL: LEGOBATMAN 0x00ad7474
extern i32 MessageMtlInit;
// GLOBAL: LEGOBATMAN 0x00ad7478
extern i32 MenuMemCardFade;

// GLOBAL: LEGOBATMAN 0x0099e4dc
char *g_unk0099e4dc = " ";
void MenuEnterSave(MENU *menu);
void MenuDrawSave(MENU *menu);
void Unk_006c0660(MENU *menu);
void Unk_006c05c0(void);
void Unk_006c0640(void);
void Unk_006c03f0(void);
void Unk_006c73c0(void);
void MenuUpdateNotEnoughSpace(MENU *menu);
void Unk_006c0400(void);
void MenuDrawNoMemoryCard(MENU *menu);
void MenuUpdateNoMemoryCard(MENU *menu);
void MenuDrawNotEnoughSpace(MENU *menu);
void Unk_006c07f0(void);
void MenuDrawWarningCancel(MENU *menu);
void Unk_006c0800(MENU *menu);
void Unk_006c0650(void);
void Unk_006c0830(MENU *menu);
void MenuUpdateFormatting(MENU *menu);
void MenuEnterSaveConfirm(MENU *menu);
void MenuDrawSaveConfirm(MENU *menu);
void MenuUpdateSaveConfirm(MENU *menu);
void MenuDrawSaving(MENU *menu);
void MenuUpdateSaving(MENU *menu);
void Unk_006c0440(void);
void MenuDrawWarningOk(MENU *menu);
void FUN_006c0b70(MENU *menu);
void MenuEnterAutoSaveCancel(MENU *menu);
void MenuDrawAutoSaveCancel(MENU *menu);
void FUN_006c0bc0(MENU *menu);
void FUN_006c0480(MENU *menu);
void MenuDrawLoad(MENU *menu);
void FUN_006c0c20(MENU *menu);
void Unk_006c05d0(void);
void MenuDrawLoadConfirm(MENU *menu);
void MenuUpdateLoadConfirm(MENU *menu);
void MenuDrawLoading(MENU *menu);
void MenuUpdateLoading(MENU *menu);
void MenuDrawDeleting(MENU *menu);
void MenuUpdateDeleting(MENU *menu);
void Unk_006c0550(void);
void MenuDrawSaveCancel(MENU *menu);
void Unk_006c0df0(MENU *menu);
void MenuDrawLoadCancel(MENU *menu);
void Unk_006c0e40(MENU *menu);
void MenuDrawFormatCancel(MENU *menu);
void FUN_006c0e90(MENU *menu);
void Unk_006c0560(void);
void Unk_006c80b0(void);
void FUN_006c0f40(MENU *menu);
void Unk_006c05e0(void);
void MenuDrawFileCorrupt(MENU *menu);
void FUN_006c0850(MENU *menu);
void Unk_006c0570(void);
void Unk_006c05a0(void);
void MenuDrawDeleteConfirm(MENU *menu);
void MenuUpdateDeleteConfirm(MENU *menu);
void Unk_006bf140(void);
void Unk_006c42c0(MENU *menu);
void Unk_006bf150(void);
void Unk_006bf1c0(void);
void Unk_006c44b0(MENU *menu);
void Unk_006bf1d0(void);
void MenuEnterVideoConfirm(MENU *menu);
void Unk_006c4710(MENU *menu);
void Unk_006bf210(void);
void Unk_006bf220(i16 *menu);
void FUN_006c8c60(MENU *menu);
void MenuUpdateHiresNotice(MENU *menu);
void Unk_006bf230(void);
void Unk_006bf240(i16 *menu);
void MenuDrawQuit(MENU *menu);
void Unk_006bf250(void);
void Unk_006bf260(void);
void Unk_006bf270(void);
void Unk_006bf280(void);
void Unk_006bf290(void);

extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu);
extern "C" void MenuDrawFormatting(MENU *menu);
extern "C" void MenuPCVideoSettingsDraw(MENU *menu);
extern "C" void MenuPCEffectsSettingsDraw(MENU *menu);
extern "C" void MenuPCConfirmSettingsDraw(MENU *menu);
extern "C" void MenuUpdateQuit(MENU *menu);
// GLOBAL: LEGOBATMAN 0x0099e4e0
MENUFNINFO MenuInfo[0x64] = {
    {1000, MenuEnterSave, MenuDrawSave, Unk_006c0660, (MENUFN)Unk_006c05c0, -1,
     -1, 0, 1, 0},
    {1001, 0, (MENUFN)Unk_006c0640, MenuUpdateDoNotRemoveCard, 0, -1, -1, 0, 0,
     0},
    {1002, (MENUFN)Unk_006c03f0, (MENUFN)Unk_006c73c0, MenuUpdateNotEnoughSpace,
     0, -1, -1, 0, 1, 0},
    {1004, (MENUFN)Unk_006c0400, MenuDrawNoMemoryCard, MenuUpdateNoMemoryCard,
     0, -1, -1, 0, 1, 0},
    {1003, 0, MenuDrawNotEnoughSpace, (MENUFN)Unk_006c07f0, 0, -1, -1, 0, 1, 0},
    {1005, 0, MenuDrawWarningCancel, Unk_006c0800, 0, -1, -1, 0, 1, 0},
    {1006, 0, (MENUFN)Unk_006c0650, Unk_006c0830, 0, -1, -1, 0, 1, 0},
    {1007, 0, MenuDrawFormatting, MenuUpdateFormatting, 0, -1, -1, 0, 0, 0},
    {1008, MenuEnterSaveConfirm, MenuDrawSaveConfirm, MenuUpdateSaveConfirm, 0,
     -1, -1, 0, 1, 1},
    {1009, 0, MenuDrawSaving, MenuUpdateSaving, 0, -1, -1, 0, 0, 0},
    {1010, (MENUFN)Unk_006c0440, MenuDrawWarningOk, FUN_006c0b70, 0, -1, -1, 0,
     1, 0},
    {1011, MenuEnterAutoSaveCancel, MenuDrawAutoSaveCancel, FUN_006c0bc0, 0, -1,
     -1, 0, 1, 0},
    {1012, FUN_006c0480, MenuDrawLoad, FUN_006c0c20, (MENUFN)Unk_006c05d0, -1,
     -1, 0, 1, 0},
    {1013, 0, MenuDrawLoadConfirm, MenuUpdateLoadConfirm, 0, -1, -1, 0, 1, 1},
    {1014, 0, MenuDrawLoading, MenuUpdateLoading, 0, -1, -1, 0, 0, 0},
    {1015, 0, MenuDrawDeleting, MenuUpdateDeleting, 0, -1, -1, 0, 0, 0},
    {1016, (MENUFN)Unk_006c0550, MenuDrawSaveCancel, Unk_006c0df0, 0, -1, -1, 0,
     1, 1},
    {1017, 0, MenuDrawLoadCancel, Unk_006c0e40, 0, -1, -1, 0, 1, 1},
    {1018, 0, MenuDrawFormatCancel, FUN_006c0e90, 0, -1, -1, 0, 1, 1},
    {1019, (MENUFN)Unk_006c0560, (MENUFN)Unk_006c80b0, FUN_006c0f40,
     (MENUFN)Unk_006c05e0, -1, -1, 0, 1, 0},
    {1020, 0, MenuDrawFileCorrupt, FUN_006c0850, 0, -1, -1, 0, 1, 0},
    {1021, (MENUFN)Unk_006c0570, 0, 0, 0, -1, -1, 0, 0, 0},
    {1022, (MENUFN)Unk_006c05a0, 0, 0, 0, -1, -1, 0, 0, 0},
    {1023, 0, MenuDrawDeleteConfirm, MenuUpdateDeleteConfirm, 0, -1, -1, 0, 1,
     1},
    {1024, 0, 0, 0, 0, -1, -1, 0, 0, 0},
    {1025, (MENUFN)Unk_006bf140, MenuPCVideoSettingsDraw, Unk_006c42c0,
     (MENUFN)Unk_006bf150, -1, -1, 0, 1, 1},
    {1026, (MENUFN)Unk_006bf1c0, MenuPCEffectsSettingsDraw, Unk_006c44b0,
     (MENUFN)Unk_006bf1d0, -1, -1, 0, 1, 1},
    {1027, MenuEnterVideoConfirm, MenuPCConfirmSettingsDraw, Unk_006c4710,
     (MENUFN)Unk_006bf210, -1, -1, 0, 0, 0},
    {1028, (MENUFN)Unk_006bf220, FUN_006c8c60, MenuUpdateHiresNotice,
     (MENUFN)Unk_006bf230, -1, -1, 0, 0, 0},
    {1029, (MENUFN)Unk_006bf240, MenuDrawQuit, MenuUpdateQuit,
     (MENUFN)Unk_006bf250, -1, -1, 0, 0, 0},
    {1030, (MENUFN)Unk_006bf260, (MENUFN)Unk_006bf270, (MENUFN)Unk_006bf280,
     (MENUFN)Unk_006bf290, -1, -1, 0, 0, 0},
};
// GLOBAL: LEGOBATMAN 0x0099efd0
i32 SAVESLOTS = 6;
// GLOBAL: LEGOBATMAN 0x0099efd4
f32 memcard_autosavecanceldelay = 1.5f;
// GLOBAL: LEGOBATMAN 0x0099efd8
i32 SAVESIZE = 50;
// GLOBAL: LEGOBATMAN 0x0099efdc
i32 SAVESIZE_ADDITIONAL = 3;
// GLOBAL: LEGOBATMAN 0x0099efe4
f32 TextScaleX = 1.0f;
// GLOBAL: LEGOBATMAN 0x0099efe8
f32 TextScaleY = 1.0f;
// GLOBAL: LEGOBATMAN 0x0099efec
f32 QFONTSCALEX = 1.0f;
// GLOBAL: LEGOBATMAN 0x0099eff0
f32 QFONTSCALEY = 1.0f;
// GLOBAL: LEGOBATMAN 0x0099eff4
f32 SmartTextDefaultWidth = 1.5f;
// GLOBAL: LEGOBATMAN 0x0099eff8
f32 g_unk0099eff8 = 0.004f;
// GLOBAL: LEGOBATMAN 0x0099effc
u8 text_preset_r[12] = {128, 128, 0, 0, 0, 128, 128, 128, 0, 0, 0, 0};
// GLOBAL: LEGOBATMAN 0x0099f008
u8 text_preset_g[12] = {128, 0, 128, 0, 128, 0, 128, 96, 0, 0, 0, 0};
// GLOBAL: LEGOBATMAN 0x0099f014
u8 text_preset_b[12] = {128, 0, 0, 128, 128, 128, 0, 0, 0, 0, 0, 0};
// GLOBAL: LEGOBATMAN 0x0099f020
u32 Unk0099f020 = 0x80808080;
// GLOBAL: LEGOBATMAN 0x0099f024
i32 Unk0099f024 = 1;
// GLOBAL: LEGOBATMAN 0x0099f028
f32 STCOORDSCALE = 1.0f;
// GLOBAL: LEGOBATMAN 0x0099f02c
f32 g_unk0099f02c = 1.0f;
// GLOBAL: LEGOBATMAN 0x0099f030
char *TextInputButtonGlyphs[12] = {
    "\xd4\xb1", "\xd4\xb2", "\xd4\xb3", "\xd4\xb4", "\xd4\xb5", "\xd4\xb6",
    "\xd4\xbd", "\xd4\xbe", "",         "",         "\xd4\xb8", "\xd4\xb7"};
// GLOBAL: LEGOBATMAN 0x0099f060
char *TextInputAxisGlyphs[4] = {"\xd4\xbc", "\xd4\xba", "\xd4\xb9", "\xd4\xbb"};
// GLOBAL: LEGOBATMAN 0x0099f070
i32 Unk0099f070 = -1;
// GLOBAL: LEGOBATMAN 0x0099f074
i32 g_unk0099f074 = -1;
// GLOBAL: LEGOBATMAN 0x0099f078
i32 Unk0099f078 = -1;
// GLOBAL: LEGOBATMAN 0x0099f120
char g_getbutton_buf[80] = "\?\?\?";
// GLOBAL: LEGOBATMAN 0x00ad7358
i32 dme_rgb = 0;
// GLOBAL: LEGOBATMAN 0x00ad735c
i32 dme_align = 0;
// GLOBAL: LEGOBATMAN 0x00ad7368
i32 memcard_slot = 0;
// GLOBAL: LEGOBATMAN 0x00ad7374
i32 memcard_loadneeded = 0;
// GLOBAL: LEGOBATMAN 0x00ad7378
i32 memcard_loadstarted = 0;
// GLOBAL: LEGOBATMAN 0x00ad737c
i32 memcard_loadfailed = 0;
// GLOBAL: LEGOBATMAN 0x00ad7380
i32 memcard_loadcorrupt = 0;
// GLOBAL: LEGOBATMAN 0x00ad7384
i32 memcard_saveneeded = 0;
// GLOBAL: LEGOBATMAN 0x00ad7388
i32 memcard_savestarted = 0;
// GLOBAL: LEGOBATMAN 0x00ad738c
i32 memcard_savefailed = 0;
// GLOBAL: LEGOBATMAN 0x00ad7390
i32 memcard_autosaveneeded = 0;
// GLOBAL: LEGOBATMAN 0x00ad7394
i32 memcard_autosavestarted = 0;
// GLOBAL: LEGOBATMAN 0x00ad7398
f32 memcard_autosavepredelay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad739c
f32 memcard_autosavepostdelay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73a0
i32 memcard_autosaveinprogress = 0;
// GLOBAL: LEGOBATMAN 0x00ad73a4
i32 memcard_autosavedisabled = 0;
// GLOBAL: LEGOBATMAN 0x00ad73a8
i32 memcard_deleteneeded = 0;
// GLOBAL: LEGOBATMAN 0x00ad73ac
i32 memcard_deletestarted = 0;
// GLOBAL: LEGOBATMAN 0x00ad73b0
i32 memcard_deletefailed = 0;
// GLOBAL: LEGOBATMAN 0x00ad73b4
i32 memcard_formatme = 0;
// GLOBAL: LEGOBATMAN 0x00ad73b8
i32 memcard_formatting = 0;
// GLOBAL: LEGOBATMAN 0x00ad73bc
i32 memcard_formatfailed = 0;
// GLOBAL: LEGOBATMAN 0x00ad73c0
i32 memcard_justformatted = 0;
// GLOBAL: LEGOBATMAN 0x00ad73d0
f32 memcard_loadmessage_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73d4
f32 memcard_savemessage_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73d8
f32 memcard_formatmessage_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73dc
f32 memcard_createmessage_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73e0
f32 memcard_deletemessage_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73e4
f32 memcard_loadresult_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73e8
f32 memcard_saveresult_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73ec
f32 memcard_formatresult_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73f0
f32 memcard_createresult_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73f4
f32 memcard_deleteresult_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73f8
f32 memcard_message_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad73fc
f32 memcard_result_delay = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad7400
i32 memcard_autosaveenabled = 0;
// GLOBAL: LEGOBATMAN 0x00ad7404
i32 memcard_cardchanged = 0;
// GLOBAL: LEGOBATMAN 0x00ad7408
void *memcard_savedata = 0;
// GLOBAL: LEGOBATMAN 0x00ad740c
void *memcard_savedatabuffer = 0;
// GLOBAL: LEGOBATMAN 0x00ad7410
i32 memcard_savedatasize = 0;
// GLOBAL: LEGOBATMAN 0x00ad7414
i32 memcard_autosave = 0;
// GLOBAL: LEGOBATMAN 0x00ad7418
SAVE_HASH_FN memcard_hashfn = {0};
// GLOBAL: LEGOBATMAN 0x00ad741c
i32 g_saveUnk00ad741c = 0;
// GLOBAL: LEGOBATMAN 0x00ad7420
void *memcard_headerdata = 0;
// GLOBAL: LEGOBATMAN 0x00ad7424
void *memcard_headerdatabuffer = 0;
// GLOBAL: LEGOBATMAN 0x00ad7428
i32 memcard_headerdatasize = 0;
// GLOBAL: LEGOBATMAN 0x00ad742c
i32 memcard_slotsused = 0;
// GLOBAL: LEGOBATMAN 0x00ad7430
SAVE_VOID_FN savesuccessfn = {0};
// GLOBAL: LEGOBATMAN 0x00ad7434
struct vufnt_s *QFont2D = 0;
// GLOBAL: LEGOBATMAN 0x00ad7438
struct vufnt_s *QFont2DLower = 0;
// GLOBAL: LEGOBATMAN 0x00ad743c
struct vufnt_s *QFont2DZ = 0;
// GLOBAL: LEGOBATMAN 0x00ad7440
struct vufnt_s *QFont3D = 0;
// GLOBAL: LEGOBATMAN 0x00ad7444
struct vufnt_s *QFont3DZ = 0;
// GLOBAL: LEGOBATMAN 0x00ad7448
VUFNT *SmartTextFont = 0;
// GLOBAL: LEGOBATMAN 0x00ad744c
void *g_unk00ad744c = 0;
// GLOBAL: LEGOBATMAN 0x00ad7450
i32 create_qfont2dlower = 0;
// GLOBAL: LEGOBATMAN 0x00ad7454
i32 create_qfont2dz = 0;
// GLOBAL: LEGOBATMAN 0x00ad7458
i32 create_qfont3d = 0;
// GLOBAL: LEGOBATMAN 0x00ad745c
i32 create_qfont3dz = 0;
// GLOBAL: LEGOBATMAN 0x00ad7460
f32 TextCrawlTime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00ad7464
i32 followon_line = 0;
// GLOBAL: LEGOBATMAN 0x00ad7468
i32 TextPrintMode = 0;
// GLOBAL: LEGOBATMAN 0x00ad746c
i32 buttonmapfn = 0;
// GLOBAL: LEGOBATMAN 0x00ad7470
i32 g_unk00ad7470 = 0;
// GLOBAL: LEGOBATMAN 0x00ad7474
i32 MessageMtlInit = 0;
// GLOBAL: LEGOBATMAN 0x00ad7478
i32 MenuMemCardFade = 0;
