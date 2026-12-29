// batman/unk_0059d680.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
// The rest of this TU is saga legoapi/menus/core/text.cpp (Text_LoadFont
// onwards are in text_unk.cpp for now).

#include "../gameapi/gameapi_types.h"
#include "../gameapi/gamefog_unk.h"
#include "../gameapi/menuview_unk.h"
#include "../gameapi/timer_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/nusound/nusound_types.h"
#include "framecounters_unk.h"
#include "optionssave_unk.h"
#include "pcsettings_unk.h"
#include "unk_004f9850.h"
#include "windowoptions_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
extern char *g_unk0099e3e8;
extern char *g_unk0099e3ec;
extern char *g_unk0099e3f0;
extern char *g_unk0099e3f4;
extern char *g_unk0099e3f8;
extern char *g_unk0099e3fc;

extern char *txtpath_ENGLISH;
extern char *txtpath_eb74;
extern char *txtpath_eb78;
extern char *txtpath_eb7c;
extern char *txtpath_eb80;
extern char *txtpath_eb84;
extern char *txtpath_eb88;
extern i32 Text_Language;
extern LANGUAGEDATA *Text_LanguageList;
extern i32 LANGUAGECOUNT;
// The default language list (Text_LanguageList points here).
// GLOBAL: LEGOBATMAN 0x0095ec80
LANGUAGEDATA g_unk0095ec80[] = {{2, g_unk0099e3e8},
                                {5, g_unk0099e3ec},
                                {4, g_unk0099e3f0},
                                {7, g_unk0099e3f4},
                                {6, g_unk0099e3f8},
                                {10, g_unk0099e3fc},
                                {-1, 0}};

// FUNCTION: LEGOBATMAN 0x0059d680
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// from saga legoapi/menus/core/text.cpp
// FUNCTION: LEGOBATMAN 0x0059d6a0
void Text_InitLanguageList(LANGUAGEDATA *language_list) {
  if (language_list != NULL)
    Text_LanguageList = language_list;

  LANGUAGECOUNT = 0;
  while (Text_LanguageList[LANGUAGECOUNT].language != -1)
    ++LANGUAGECOUNT;
}

// GLOBAL: LEGOBATMAN 0x00a95884
extern void (*Text_GameSetLanguageFn)(i32 language);
i32 NuLanguageGet(void);

// Batman's form: the language comes from NuLanguageGet.
// FUNCTION: LEGOBATMAN 0x0059d6e0
void Text_SetLanguage(i32 language, i32 unused) {
  Text_Language = NuLanguageGet();
  if (Text_GameSetLanguageFn != NULL)
    Text_GameSetLanguageFn(Text_Language);
}

// saga legoapi/menus/core/text.cpp; case order from the jump targets
// FUNCTION: LEGOBATMAN 0x0059d700
char *Text_GetLanguagePath(i32 language) {
  switch (language) {
  case 5:
    return txtpath_eb74;
  case 4:
    return txtpath_eb78;
  case 7:
    return txtpath_eb7c;
  case 6:
    return txtpath_eb80;
  case 10:
    return txtpath_eb84;
  case 0:
    return txtpath_eb88;
  default:
    return txtpath_ENGLISH;
  }
}

// batman/, file unknown: text string loader (0x0059d850..). Kept apart from
// text_unk.cpp: defining Text_LoadAndFixUpStrings next to its caller
// Text_LoadStrings changes the caller's register allocation, so they are
// separate TUs in the original.

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetLineW(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetWordW(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
int NuStrLenW(const unsigned short *s);
unsigned char *NuUTF8CharFromUnicode(unsigned char *dst, unsigned short c);

// FUNCTION: LEGOBATMAN 0x0059d850
static i32 Text_PlatformSpecificIgnore(NUFPAR *parser) {
  if (NuStrICmp(parser->word_buf, "360") == 0)
    return 1;
  if (NuStrICmp(parser->word_buf, "ps2") == 0)
    return 1;
  if (NuStrICmp(parser->word_buf, "ps3") == 0)
    return 1;
  if (NuStrICmp(parser->word_buf, "psp") == 0)
    return 1;
  if (NuStrICmp(parser->word_buf, "pc") == 0) {
    NuFParGetWord(parser);
  } else if (NuStrICmp(parser->word_buf, "wii") == 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059d900
void Text_LoadAndFixUpStrings(unsigned char *filename, unsigned char **buffer,
                              char **table, i32 count) {
  unsigned char *out = *buffer;
  NUFPAR *parser = NuFParCreate((char *)filename);
  i32 index;
  i32 length;

  if (parser != 0) {
    if (parser->is_utf16 != 0) {
      while (NuFParGetLineW(parser) != 0) {
        index = NuFParGetInt(parser);
        if (index > 0 && index < count) {
          unsigned short *word;
          NuFParGetWordW(parser);
          word = (unsigned short *)parser->word_buf;
          length = NuStrLenW(word);
          if (length > 0) {
            table[index] = (char *)out;
            do {
              out = NuUTF8CharFromUnicode(out, *word);
              word++;
              length--;
            } while (length > 0);
            *out++ = '\0';
          }
        }
      }
    } else if (parser->is_utf8 != 0) {
      while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (parser->word_buf[0] != '\0') {
          index = NuAToI(parser->word_buf);
          if (index > 0 && index < count) {
            NuFParGetWord(parser);
            if (Text_PlatformSpecificIgnore(parser) == 0) {
              length = NuStrLen(parser->word_buf);
              table[index] = (char *)out;
              NuStrCpy((char *)out, parser->word_buf);
              out += length + 1;
            }
          }
        }
      }
    } else {
      while (NuFParGetLine(parser) != 0) {
        index = NuFParGetInt(parser);
        if (index > 0 && index < count) {
          NuFParGetWord(parser);
          if (Text_PlatformSpecificIgnore(parser) == 0) {
            u8 *word = (u8 *)parser->word_buf;
            length = NuStrLen((char *)word);
            if (length > 0) {
              table[index] = (char *)out;
              do {
                if (*word < 0x80) {
                  *out++ = *word;
                } else {
                  unsigned short c = *word;
                  out = NuUTF8CharFromUnicode(out, c);
                }
                ++word;
              } while (--length > 0);
              *out++ = '\0';
            }
          }
        }
      }
    }
    NuFParDestroy(parser);
  }
  *buffer = out;
}

// TCS layout, from saga-pc legoapi/menus/core/text.h
typedef struct textcrawl_s { // size 0x10
  i16 *heading_text;         // 0x0
  i16 *vehicle_bonus_text;   // 0x4
  i16 *character_bonus_text; // 0x8
  u8 paragraph_count;        // 0xc
  i8 area;                   // 0xd
  u8 unknown_0e[2];          // 0xe
} TEXTCRAWL;
// GLOBAL: LEGOBATMAN 0x0095eb64
extern char *Text_ErrString;
// GLOBAL: LEGOBATMAN 0x0095eb98
extern i32 INTROTEXT_ID;
// GLOBAL: LEGOBATMAN 0x0095eb9c
extern f32 INTROTEXT_SCALE;
// GLOBAL: LEGOBATMAN 0x0095eba0
extern f32 INTROTEXT_Y;
// GLOBAL: LEGOBATMAN 0x0095eba4
extern f32 TextCrawlScaleX;
// GLOBAL: LEGOBATMAN 0x0095eba8
extern f32 TextCrawlScaleY;
// GLOBAL: LEGOBATMAN 0x0095ebac
extern f32 TextCrawlLineWidth;
// GLOBAL: LEGOBATMAN 0x0095ebb0
extern f32 TextCrawlLineSpacing;
// GLOBAL: LEGOBATMAN 0x0095ebc0
extern u32 TextCrawlBlue;
// GLOBAL: LEGOBATMAN 0x0095ebc4
extern u32 TextCrawlGreen;
// GLOBAL: LEGOBATMAN 0x0095ebc8
extern u16 TextCrawlRotateX;
// GLOBAL: LEGOBATMAN 0x0095ebcc
extern f32 g_unk0095ebcc;
// GLOBAL: LEGOBATMAN 0x0095ebd0
extern f32 g_unk0095ebd0;
// GLOBAL: LEGOBATMAN 0x0095ebd4
extern f32 g_unk0095ebd4;
// GLOBAL: LEGOBATMAN 0x0095ebd8
extern f32 g_unk0095ebd8;
// GLOBAL: LEGOBATMAN 0x00a957f0
extern VUFNT *app_fnt;
// GLOBAL: LEGOBATMAN 0x00a957f8
extern char **TTab;
// GLOBAL: LEGOBATMAN 0x00a95814
extern u32 *Text_StringBits;
// GLOBAL: LEGOBATMAN 0x00a9588c
extern u16 TextCrawlRotateY;
// GLOBAL: LEGOBATMAN 0x00a95890
extern u16 TextCrawlRotateZ;
// GLOBAL: LEGOBATMAN 0x00a95894
extern u32 TextCrawlRed;
i32 Text_ExpandButtonString(char *input, char *output);
// GLOBAL: LEGOBATMAN 0x0095f778
extern u32 g_unk0095f778;
// GLOBAL: LEGOBATMAN 0x0095ebb4
static NUVEC TextCrawlOffset = {0.0f, -1.0f, 10.0f};
// GLOBAL: LEGOBATMAN 0x00a957b0
static NUMTX TextCrawlMatrix = {0};
// GLOBAL: LEGOBATMAN 0x00a957f4
static char **TTab_Original = NULL;
// GLOBAL: LEGOBATMAN 0x00a95810
static i32 Text_MaxStrings_Overall = 0;
// GLOBAL: LEGOBATMAN 0x00a95888
static TEXTCRAWL *TextCrawlCurrent = 0;

// GLOBAL: LEGOBATMAN 0x00ad745c
extern i32 create_qfont3dz;

VUFNT *LoadGameFont(char *path, char *name, variptr_u *buf, variptr_u *buf_end,
                    i32 render_plane);
VUFNT *LoadButtonFont(char *path, char *name, variptr_u *buf,
                      variptr_u *buf_end, i32 render_plane);

// FUNCTION: LEGOBATMAN 0x0059d770
void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end) {
  create_qfont3dz = 1;
  app_fnt = LoadGameFont(path, path, buf, buf_end, 1);
  LoadButtonFont("stuff\\text\\buttons_PC", 0, buf, buf_end, 0);
}

// FUNCTION: LEGOBATMAN 0x0059d7b0
VUFNT *Text_IsFontLoaded(void) { return app_fnt; }

// FUNCTION: LEGOBATMAN 0x0059d7c0
void Text_InitStringTable(i32 count, variptr_u *buf, variptr_u *) {
  buf->addr = (buf->addr + 3) & ~3U;
  u32 table_size = (count + 1) * sizeof(char *);
  TTab_Original = (char **)buf->void_ptr;
  buf->addr = (buf->addr + table_size + 3) & ~3U;
  char **table = TTab_Original;
  memset(table, 0, table_size);
  table[0] = Text_ErrString;
  TTab = table + 1;
  Text_MaxStrings_Overall = count;
  Text_StringBits = (u32 *)buf->void_ptr;
  memset(Text_StringBits, 0, ((count + 31) / 32) * sizeof(u32));
  buf->addr += ((count + 31) / 32) * sizeof(u32);
}

// FUNCTION: LEGOBATMAN 0x0059d840
i32 Text_GetMaxOverallStrings(void) { return Text_MaxStrings_Overall; }

void Text_InsertCommasIntoNumber(char *number, char *text, i32 length);

// FUNCTION: LEGOBATMAN 0x0059db20
void Text_InitTable(TEXTENTRY *entry, i32 first, i32 last) {
  i32 index = 0;
  if (entry == 0)
    return;

  u32 *bits = Text_StringBits;
  do {
    if (entry->text_id != 0 && entry->value != -1) {
      index = entry->value;
      if (index >= first && index <= last) {
        entry->value = index;
        *entry->text_id = index;
      }
      index++;
      entry++;
    }
    while (entry->text_id != 0 && entry->value == -1) {
      if (index >= first && index <= last) {
        entry->value = index;
        *entry->text_id = index;
        bits[index / 32] |= 1 << (index & 0x1f);
      } else {
        entry->value = 0;
        *entry->text_id = 0;
      }
      entry++;
      index++;
    }
  } while (entry->text_id != 0);
}

// FUNCTION: LEGOBATMAN 0x0059dbd0
void Text_InsertCommasIntoNumber(char *number, char *text, i32 length) {
  char separator = ',';
  if (Text_Language == 5 || (Text_Language != 2 && Text_Language != 3)) {
    separator = '.';
  }

  i32 count = length < 0 ? NuStrLen(number) : length;

  i32 output = 0;
  for (i32 digit = 0; digit < count; ++digit) {
    text[output++] = number[digit];
    const i32 remaining = count - digit - 1;
    if (remaining != 0 && remaining % 3 == 0) {
      text[output++] = separator;
    }
  }
  text[output] = '\0';
}

// from saga legoapi/menus/core/text.cpp
// FUNCTION: LEGOBATMAN 0x0059dc80
void Text_MakeScore(u32 score, char *text) {
  char digits[64];
  char *end = &digits[63];
  char *first = end - 1;
  *end = '\0';
  *first = static_cast<char>('0' + score % 10);
  score /= 10;
  while (score != 0) {
    *--first = static_cast<char>('0' + score % 10);
    score /= 10;
  }

  Text_InsertCommasIntoNumber(first, text, static_cast<i32>(end - first));
}

// FUNCTION: LEGOBATMAN 0x0059dd10
void Text_MakeTime(float time, i32 show_hours, i32 show_minutes,
                   i32 show_centiseconds, char *text) {
  if (time < 0.0f)
    time = 0.0f;

  i32 hours;
  i32 minutes;
  if (show_hours != 0) {
    hours = static_cast<i32>(time / 3600.0f);
    minutes = static_cast<i32>(NuFmod(time / 60.0f, 60.0f));
  } else {
    hours = 0;
    minutes = static_cast<i32>(time / 60.0f);
  }

  i32 seconds;
  if (show_hours != 0 || show_minutes != 0) {
    seconds = static_cast<i32>(NuFmod(time, 60.0f));
  } else {
    seconds = static_cast<i32>(time);
  }
  const i32 centiseconds = static_cast<i32>(NuFmod(time, 1.0f) * 100.0f);

  if (text == 0) {
    return;
  }

  if (show_hours != 0) {
    if (show_centiseconds != 0) {
      sprintf(text, "%i:%.2i:%.2i.%.2i", hours, minutes, seconds, centiseconds);
    } else {
      sprintf(text, "%i:%.2i:%.2i", hours, minutes, seconds);
    }
  } else if (show_minutes != 0) {
    if (show_centiseconds != 0) {
      sprintf(text, "%i:%.2i.%.2i", minutes, seconds, centiseconds);
    } else {
      sprintf(text, "%i:%.2i", minutes, seconds);
    }
  } else if (show_centiseconds != 0) {
    sprintf(text, "%i.%.2i", seconds, centiseconds);
  } else {
    sprintf(text, "%i", seconds);
  }
}

// The library's copy, which reads its own tables, is in
// gameapi/unk_005d4570.cpp.
// FUNCTION: LEGOBATMAN 0x0059dea0
void Batman_Text_ExpandAllButtonStrings(char *src, char *dst) {
  char button[0x40];
  char name[0x100];
  i32 n;
  i32 len;
  *dst = 0;
  while (*src) {
    if (*src == '[') {
      name[0] = *src;
      for (n = 1; src[n] && src[n] != ']'; n++) {
        name[n] = src[n];
      }
      if (src[n]) {
        name[n] = ']';
        name[++n] = 0;
        len = NuStrLen(name);
        if (len > 0 && Text_ExpandButtonString(name, button)) {
          char *b = button;
          while (*b) {
            *dst = *b;
            dst[1] = 0;
            dst++;
            b++;
          }
          NuStrCat(dst, button);
          src += len;
          continue;
        }
      }
      *dst = *src;
      dst[1] = 0;
      dst++;
      src++;
    } else {
      *dst = *src;
      dst[1] = 0;
      dst++;
      src++;
    }
  }
  *dst = 0;
}

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059dfc0
i32 Text_StripComments(char *text, char *dest, i32 separators) {
  i32 count = 0;
  char *end = text + NuStrLen(text);

  while (text <= end) {
    char character = *text;
    if (character == ';' || character == '#' ||
        (character == '/' && *++text == '/')) {
      ++text;
      while ((character = *text) != '\r' && character != '\n' &&
             character != '\0') {
        ++text;
      }
    }
    character = *text++;
    if (separators != 0 && (character == '=' || character == ',')) {
      character = ' ';
    }
    *dest++ = character;
    ++count;
  }
  *dest = '\0';
  return count;
}

f32 NuQFntPrintJustifiedW(VUFNT *, u16 *, f32, f32, f32, f32, f32, f32, f32,
                          u32, struct numtx_s *);

void NuQFntSetJustifiedTolerances(f32 squash, f32 stretch);

void Text3DStringEncode(char *source, u16 *destination);

void NuQFntSetSpaceWidth(VUFNT *, f32);

void SetQFont2D(void);

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e050
void IntroText_SetTextID(i32 id) {
  if (id > 0 && TTab[id] != NULL) {
    INTROTEXT_ID = id;
  }
}

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e070
void IntroText_Draw(f32 alpha) {
  u16 encoded[128];
  u32 colour;
  if (INTROTEXT_ID == -1) {
    return;
  }
  SetQFont2D();
  NuQFntSetSpaceWidth(QFont2D, 8.0f);
  Text3DStringEncode(TTab[INTROTEXT_ID], encoded);
  NuQFntSetJustifiedTolerances(1.0f, 1.0f);
  colour = ((u32)((f64)alpha * 128.0) << 24) | 0x7f5f00;
  NuQFntPrintJustifiedW(QFont2D, encoded, -0.85f, INTROTEXT_Y, 1.0f,
                        INTROTEXT_SCALE, INTROTEXT_SCALE, 1.7f, 1.0f, colour,
                        NULL);
}

// GLOBAL: LEGOBATMAN 0x00ad7460
extern f32 TextCrawlTime;

extern i32 AREACOUNT;

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e180
void TextCrawl_Init(TEXTCRAWL *crawl, i32 id, i32 reset) {
  if (crawl == NULL || QFont3DZ == NULL) {
    return;
  }
  TextCrawlCurrent = crawl;
  crawl->area = (i8)(id >= 0 && id < AREACOUNT ? id : -1);
  NuMtxSetRotationX(&TextCrawlMatrix, TextCrawlRotateX);
  NuMtxRotateY(&TextCrawlMatrix, TextCrawlRotateY);
  NuMtxRotateZ(&TextCrawlMatrix, TextCrawlRotateZ);
  NuMtxTranslate(&TextCrawlMatrix, &TextCrawlOffset);
  if (reset != 0) {
    TextCrawlTime = 0.0f;
  }
}

struct TextCrawlArea { // size 0xbc
  char pad0[0x78];
  i16 name_id; // 0x78
  char pad7a[2];
  i32 flags; // 0x7c
  char pad80[0x8e - 0x80];
  i8 episode_index; // 0x8e
  i8 area_index;    // 0x8f
  char pad90[0xa0 - 0x90];
  i16 text_id;        // 0xa0
  u8 paragraph_count; // 0xa2
  char pada3[0xbc - 0xa3];
};
struct TextCrawlEpisode { // size 0x20
  i16 name_id;            // 0x0
  i16 text_id;            // 0x2
  char pad4[0x20 - 4];
};
struct TextCrawlMission {
  char pad0[4];
  i16 name_id; // 0x4
  i16 text_id; // 0x6
};
struct MISSIONSYS_s;

struct MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
NUMTX *NuCameraGetMtx(void);
void NuQFntSet(VUFNT *font);
void NuQFntSetMtx(VUFNT *font, NUMTX *mtx);
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
i32 NuQFntSetCoordinateSystem(i32 mode);
void NuQFntSetColour(VUFNT *font, u32 colour);
void NuQFntSetScale(VUFNT *font, f32 x_scale, f32 y_scale);
f32 NuQFntPrintLenW(VUFNT *font, u16 *str);
void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);
void NuQFntPrintW(VUFNT *font, u16 *text);
f32 NuQFntHeight(VUFNT *font);

// GLOBAL: LEGOBATMAN 0x00aca554
struct AREADATA_s;
extern AREADATA_s *ADataList;
struct EDATA_s;
// GLOBAL: LEGOBATMAN 0x00ad11c0
extern EDATA_s *EDataList;
// GLOBAL: LEGOBATMAN 0x00ad1178
extern i32 Arcade;
// GLOBAL: LEGOBATMAN 0x0093f57c
extern i32 Arcade_TextCrawlID;
// GLOBAL: LEGOBATMAN 0x0093f580
extern i32 Arcade_TextCrawlParagraphs;

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059e210
void TextCrawl_Draw(f32 dt, i32 paragraphs, f32 alpha, char *text) {
  TextCrawlArea *area;
  TextCrawlMission *mission;
  i32 body_text_id;
  i32 episode_index;
  i32 area_index;
  i32 paragraph_count;
  char *lines[4];
  char chapter_buffer[0x40];
  NUMTX matrix;
  f32 colour_scale;
  f32 alpha_scale;
  f32 y;
  i32 red;
  i32 green;
  u32 colour;
  u16 encoded[1024];
  i32 i;

  if (TextCrawlCurrent == NULL || QFont3DZ == NULL) {
    return;
  }
  NuQFntSetJustifiedTolerances(1.2f, 1.2f);
  if (paragraphs == 0 && TextCrawlTime >= 60.0) {
    return;
  }
  if (TextCrawlCurrent->area != -1) {
    area = &((TextCrawlArea *)ADataList)[TextCrawlCurrent->area];
    body_text_id = area->text_id;
    episode_index = area->episode_index;
    area_index = area->area_index;
  } else {
    area = NULL;
    body_text_id = -1;
    area_index = -1;
    episode_index = -1;
  }
  lines[0] = NULL;
  lines[1] = NULL;
  lines[2] = NULL;
  lines[3] = NULL;
  paragraph_count = 0;
  if (text != NULL) {
    lines[0] = text;
    body_text_id = -1;
  } else {
    mission = (TextCrawlMission *)Mission_Active(NULL);
    if (mission != NULL) {
      i32 name_id = mission->name_id;
      if (name_id != -1 && TTab[name_id] != NULL) {
        lines[3] = TTab[name_id];
      }
      body_text_id = mission->text_id;
      paragraph_count = 3;
    } else if (Arcade != 0) {
      if (area != NULL && area->name_id != -1) {
        lines[3] = TTab[area->name_id];
      }
      body_text_id = Arcade_TextCrawlID;
      paragraph_count = Arcade_TextCrawlParagraphs;
    } else {
      if (episode_index != -1) {
        if (((TextCrawlEpisode *)EDataList)[episode_index].name_id != -1) {
          lines[0] =
              TTab[((TextCrawlEpisode *)EDataList)[episode_index].name_id];
        }
        if (((TextCrawlEpisode *)EDataList)[episode_index].text_id != -1) {
          lines[1] =
              TTab[((TextCrawlEpisode *)EDataList)[episode_index].text_id];
        }
      } else {
        if (area != NULL && area->name_id != -1) {
          lines[3] = TTab[area->name_id];
        }
      }
      if (episode_index != -1 && area_index != -1) {
        if (area->flags & 4) {
          if (area->flags & 1) {
            if (TextCrawlCurrent->vehicle_bonus_text != NULL) {
              lines[2] = TTab[*TextCrawlCurrent->vehicle_bonus_text];
            }
          } else {
            if (TextCrawlCurrent->character_bonus_text != NULL) {
              lines[2] = TTab[*TextCrawlCurrent->character_bonus_text];
            }
          }
        } else {
          if (TextCrawlCurrent->heading_text != NULL) {
            sprintf(chapter_buffer, "%s %i",
                    TTab[*TextCrawlCurrent->heading_text], area_index + 1);
            lines[2] = chapter_buffer;
          }
        }
        if (area->name_id != -1) {
          lines[3] = TTab[area->name_id];
        }
      }
    }
  }
  TextCrawlTime += dt;
  if (TextCrawlTime >= 60.0) {
    if (paragraphs == 0) {
      return;
    }
    TextCrawlTime = 0.0f;
  }
  NuMtxMul(&matrix, &TextCrawlMatrix, NuCameraGetMtx());
  NuQFntSet(QFont3DZ);
  NuQFntSetMtx(QFont3DZ, &matrix);
  NuQFntPushPrintMode(4);
  NuQFntSetCoordinateSystem(4);
  alpha_scale = 128.0f;
  red = TextCrawlRed;
  green = TextCrawlGreen;
  if (paragraphs == 0 && TextCrawlTime >= 55.0) {
    colour_scale = (f32)(1.0 - (TextCrawlTime - 55.0) / 5.0);
    alpha_scale = (f32)(128.0 * colour_scale);
    green = (i32)(TextCrawlGreen * colour_scale);
    red = (i32)(TextCrawlRed * colour_scale);
  }
  colour = ((((((u32)(alpha_scale * alpha) << 8) | (u8)red) << 8) | (u8)green)
            << 8) |
           (u8)TextCrawlBlue;
  NuQFntSetColour(QFont3DZ, colour);
  y = (f32)(TextCrawlTime * (f64)0.4f - 4.5);
  if (lines[0] != NULL) {
    if (text != NULL && NuStrCmp(text, "?") == 0) {
      NuQFntSetScale(QFont3DZ, (f32)(TextCrawlScaleX * 2.0),
                     (f32)(TextCrawlScaleY * 3.0));
    } else {
      NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
    }
    Text3DStringEncode(lines[0], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (lines[1] != NULL) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, (f32)(TextCrawlScaleY * 2.0));
    Text3DStringEncode(lines[1], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (lines[2] != NULL) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
    Text3DStringEncode(lines[2], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (lines[3] != NULL) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, (f32)(TextCrawlScaleY * 2.0));
    Text3DStringEncode(lines[3], encoded);
    NuQFntMove(QFont3DZ, (f32)(-NuQFntPrintLenW(QFont3DZ, encoded) * 0.5), y,
               0.0f);
    NuQFntPrintW(QFont3DZ, encoded);
    y = (f32)(y + NuQFntHeight(QFont3DZ) * 1.5);
  }
  if (body_text_id != -1) {
    NuQFntSetScale(QFont3DZ, TextCrawlScaleX, TextCrawlScaleY);
    if (paragraph_count == 0) {
      if (area != NULL) {
        paragraph_count = area->paragraph_count;
      } else {
        paragraph_count = TextCrawlCurrent->paragraph_count;
      }
    }
    for (i = 0; i < paragraph_count; i++) {
      if (TTab[body_text_id + i] == NULL || *TTab[body_text_id + i] == '\0') {
        break;
      }
      Text3DStringEncode(TTab[body_text_id + i], encoded);
      y += NuQFntPrintJustifiedW(
          QFont3DZ, encoded, (f32)(-TextCrawlLineWidth * 0.5), y, 0.0f,
          TextCrawlScaleX, TextCrawlScaleY, TextCrawlLineWidth,
          TextCrawlLineSpacing, colour, &matrix);
      y += NuQFntHeight(QFont3DZ);
    }
  }
  NuQFntPopPrintMode();
}

struct TextViewPad {
  u32 pad0;
  u32 buttons_held; // 0x04
};

struct TextViewPlayer {
  u8 pad0[0x112c];
  TextViewPad *pad; // 0x112c
};

struct GameObject_s;
extern GameObject_s *Player[8];
void BackupMenu(void);

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059ea40
void MenuUpdateViewTextStrings(MENU_s *menu) {
  if (menu->cancel_pressed != 0) {
    BackupMenu();
    return;
  }
  if ((Player[0] == NULL || (((TextViewPlayer *)Player[0])->pad->buttons_held &
                             g_unk0095f778) == 0) &&
      (Player[1] == NULL || (((TextViewPlayer *)Player[1])->pad->buttons_held &
                             g_unk0095f778) == 0)) {
    return;
  }
  if (menu->up_held != 0) {
    menu->selected_row -= 5;
    if (menu->selected_row < menu->first_row) {
      menu->selected_row = menu->last_row;
    }
    menu->selected_item = menu->selected_row - menu->first_row;
  } else if (menu->down_held != 0) {
    menu->selected_row += 5;
    if (menu->selected_row > menu->last_row) {
      menu->selected_row = menu->first_row;
    }
    menu->selected_item = menu->selected_row - menu->first_row;
  }
}

// GLOBAL: LEGOBATMAN 0x0099e3cc
extern f32 MENUDY;
// GLOBAL: LEGOBATMAN 0x0099e3dc
extern f32 dme_sx;
// GLOBAL: LEGOBATMAN 0x0099e3e0
extern f32 dme_sy;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad72c8
extern i32 MenuStopDraw;
// GLOBAL: LEGOBATMAN 0x00ad6974
extern i32 menu_flash;
// GLOBAL: LEGOBATMAN 0x00ad7314
extern f32 menu_pulsate;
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
// GLOBAL: LEGOBATMAN 0x00ad7351
extern u8 MENUENTRYR;
// GLOBAL: LEGOBATMAN 0x0099e3d2
extern u8 MENUENTRYG;
// GLOBAL: LEGOBATMAN 0x0099e3d3
extern u8 MENUENTRYB;
// GLOBAL: LEGOBATMAN 0x00ad6971
extern u8 dme_r;
// GLOBAL: LEGOBATMAN 0x00ad6972
extern u8 dme_g;
// GLOBAL: LEGOBATMAN 0x00ad6970
extern u8 dme_b;
// GLOBAL: LEGOBATMAN 0x00ad7358
extern i32 dme_rgb;
// GLOBAL: LEGOBATMAN 0x0099e3c4
extern f32 MenuTextScale;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;

void GameDrawMenuEntry(struct menu_s *menu_, char *text);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                            f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                            u8 green, u8 blue, f32 max_width, i32 max_lines,
                            void *message_box, i32 suppress_draw, i32 alpha);

// from saga-pc legoapi/text.cpp
// FUNCTION: LEGOBATMAN 0x0059eae0
void MenuDrawViewTextStrings(MENU_s *menu) {
  char text[2048];
  i32 i;
  menu->item_scale = 2.0f;
  menu->centre_offset = MENUDY * 2.0f;
  menu->draw_x = -0.75f;
  menu->draw_y = (f32)-menu->selected_row * menu->centre_offset;
  for (i = 0; i < Text_MaxStrings_Overall; ++i) {
    f32 y;
    i32 red;
    i32 green;
    i32 blue;
    dme_sx = 0.6f;
    dme_sy = menu->item_scale;
    dme_align = 0;
    GameDrawMenuEntry((struct menu_s *)menu, " ");
    y = menu->draw_y - menu->centre_offset;
    if (MenuStopDraw != 0) {
      continue;
    }
    if (!(y >= -1.25f && y < 1.25f)) {
      continue;
    }
    if ((Text_StringBits[i / 32] & (1U << (i & 31))) != 0) {
      if (i == menu->selected_item) {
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
    } else {
      if (i == menu->selected_item) {
        if (menu_flash != 0) {
          red = green = blue = 255;
        } else {
          red = 255;
          green = 191;
          blue = 0;
        }
      } else {
        red = 255;
        green = blue = 0;
      }
    }
    dme_r = (u8)red;
    dme_g = (u8)green;
    dme_b = (u8)blue;
    dme_rgb = 1;
    sprintf(text, "%i", i);
    SmartTextEx(text, -0.76f, y, 1.0f, MenuTextScale, MenuTextScale,
                MenuTextScale, 8, red, green, blue, 0.09000003f, 1, NULL, 0,
                MenuA);
    if (TTab[i] != NULL) {
      dme_rgb = 1;
      Batman_Text_ExpandAllButtonStrings(TTab[i], text);
      SmartTextEx(text, -0.74f, y, 1.0f, MenuTextScale, MenuTextScale,
                  MenuTextScale, 2, red, green, blue, 1.59f, 2, NULL, 0, MenuA);
    }
  }
}

struct TextResetView {
  char pad0[0x53ac];
  i32 enabled;
};
// GLOBAL: LEGOBATMAN 0x00ad7434
extern struct vufnt_s *QFont2D;
// GLOBAL: LEGOBATMAN 0x0099efe4
extern f32 TextScaleX;
// GLOBAL: LEGOBATMAN 0x0099efe8
extern f32 TextScaleY;
extern i32 Unk0099f070;
extern i32 g_unk0099f074;
extern i32 Unk0099f078;
void SetUnk00ad7448(i32 v);

struct TextFontView {
  char pad0[0x53ac];
  VUFNT *font;
};
void NuQFntSet(VUFNT *font);

// FUNCTION: LEGOBATMAN 0x0059ee70
i32 Text_SelectFont(TextFontView *t) {
  if (t->font) {
    NuQFntSet(t->font);
    SetUnk00ad7448((i32)t->font);
    NuQFntSetSpaceWidth(t->font, 24.0f);
    g_unk0095ebcc = TextScaleX;
    g_unk0095ebd0 = TextScaleY;
    Unk0099f070 = 0xff;
    g_unk0099f074 = 0xff;
    Unk0099f078 = 0xff;
    TextScaleX = TextScaleX * g_unk0095ebd4;
    TextScaleY = TextScaleY * g_unk0095ebd8;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0059ef00
void TextResetState_0059ef00(TextResetView *view) {
  if (view->enabled != 0) {
    SetUnk00ad7448((i32)QFont2D);
    SetQFont2D();
    TextScaleX = g_unk0095ebcc;
    Unk0099f070 = -1;
    TextScaleY = g_unk0095ebd0;
    g_unk0099f074 = -1;
    Unk0099f078 = -1;
  }
}
