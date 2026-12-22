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
unsigned char *NuPadUtf8Encode(unsigned char *dst, unsigned short c);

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

// STUB: LEGOBATMAN 0x0059d900
// close: ecx/eax picks for the *buffer stores, NuStrLen result move, and the
// character compare/widening before NuPadUtf8Encode.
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
              out = NuPadUtf8Encode(out, *word++);
            } while (--length > 0);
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
                unsigned short c = *word;
                if (c < 0x80) {
                  *out++ = (u8)c;
                } else {
                  out = NuPadUtf8Encode(out, c);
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
