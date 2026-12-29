// Strings: 8 and 16 bit, UTF-8, string tables and the bad words filter.

#include "nustring.h"
#include "../nufile/nufpar.h"
#include "common.h"
#include "nufile.h"
#include "numem.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x0099f308
int g_nuPadUnk099f308 = 1;

// GLOBAL: LEGOBATMAN 0x00b03924
extern short g_nuPadUnk0b03924; // CurrentStringBank

// TCS layout, from saga-pc nu2api/nucore/nustring.h
typedef u16 NUWCHAR;

typedef unsigned short NUWCHAR;

typedef struct nustring_s {
  char *id;
  NUWCHAR *str_utf16;
} NUSTRING;

typedef struct nustringbank_s {
  NUSTRING *strings;
  int string_count;
  int max_strings;
} NUSTRINGBANK;

// GLOBAL: LEGOBATMAN 0x00b03900
NUSTRINGBANK StringBank[3] = {0};

// GLOBAL: LEGOBATMAN 0x0099f30c
extern NUWCHAR *NuBlankString;

// GLOBAL: LEGOBATMAN 0x00b038fc
int g_nuStrUnk0b038fc = 0;

// GLOBAL: LEGOBATMAN 0x0099f330
extern unsigned short *bad_fluff;

// GLOBAL: LEGOBATMAN 0x0099f30c
NUWCHAR *NuBlankString = (NUWCHAR *)L" ";

// GLOBAL: LEGOBATMAN 0x0099f310
static unsigned short bad_equiv[][2] = {{'a', '@'}, {'a', '4'}, {'e', '3'},
                                        {'i', '1'}, {'l', '1'}, {'o', '0'},
                                        {'t', '7'}, {0, 0}};

// GLOBAL: LEGOBATMAN 0x0099f330
unsigned short *bad_fluff = (unsigned short *)L"!$%^&*()_+-={}[]@~#?<>,. ";

// GLOBAL: LEGOBATMAN 0x00b03924
short g_nuPadUnk0b03924 = 0; // CurrentStringBank

// GLOBAL: LEGOBATMAN 0x00b03928
static NUWCHAR **BadWords = 0;

// GLOBAL: LEGOBATMAN 0x00b0392c
static int NumBadWords = 0;

// NuAsciiToUnicode's body, where the original has it inlined.
#define NuAsciiToUnicodeInl(dst, src)                                          \
  do {                                                                         \
    int n_ = 0;                                                                \
    *(dst) = 0;                                                                \
    if ((src)) {                                                               \
      for (; (src)[n_] != 0; n_++)                                             \
        (dst)[n_] = (unsigned char)(src)[n_];                                  \
      (dst)[n_] = 0;                                                           \
    }                                                                          \
  } while (0)

u16 NuFileReadWChar(int file);
int NuStrLenW(const unsigned short *s);
unsigned char NuToUpper(unsigned char c);
u8 NuToLower(u8 c);
int NuAsciiToUnicode(unsigned short *dst, const char *src);

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d74a0
i32 NuStrCpyWC(char *dst, const char *src, const char *replacement) {
  i32 copied = 0;
  if (src == NULL) {
    *dst = '\0';
  } else {
    do {
      if (*src != '*') {
        *dst = *src;
        ++dst;
        ++copied;
      } else {
        const char *cursor = replacement;
        if (cursor != NULL) {
          while (cursor != NULL && *cursor != '\0') {
            *dst = *cursor;
            ++dst;
            ++cursor;
            ++copied;
          }
        }
      }
    } while (*src++ != '\0');
  }
  return copied;
}

// FUNCTION: LEGOBATMAN 0x006d7500
void NuStrCat(char *dst, const char *src) {
  while (*dst)
    dst++;
  if (src) {
    do {
      *dst = *src;
      dst++;
    } while (*src++);
  }
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d7540
int NuStrNCat(char *dst, const char *src, int n) {
  int count;

  while (*dst != '\0') {
    dst++;
  }
  count = 0;

  if (src != NULL) {
    do {
      if (n == 0) {
        break;
      }
      *dst = *src;
      dst++;
      count++;
      n--;
    } while (*(src++) != '\0');
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006d7590
int NuStrCpy(char *dst, const char *src) {
  char *start = dst;
  if (src) {
    while (*src)
      *dst++ = *src++;
  }
  *dst = 0;
  return dst - start;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d75c0
int NuStrNCpy(char *dst, const char *src, int n) {
  int count = 0;

  if (src == NULL) {
    *dst = '\0';
    return 0;
  }

  do {
    n--;
    if (n <= 0) {
      *dst = '\0';
      count++;
      break;
    }

    *dst = *src;
    dst++;
    count++;
  } while (*(src++) != '\0');

  return count - 1;
}

// FUNCTION: LEGOBATMAN 0x006d7610
char *NuStrChr(char *s, char c) {
  for (; *s; s++) {
    if (*s == c)
      return s;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7640
char *NuStrRChr(char *s, char c) {
  char *p = s;
  while (*p)
    p++;
  while (p >= s) {
    if (*p == c)
      return p;
    p--;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dc1d0
int NuStrICmpWC(char *pattern, char *text, char *wildcard) {
  int index;
  char a, b;
  int suffix_length, text_length, wildcard_length;
  if (pattern == NULL)
    return -1;
  if (text == NULL)
    return 1;
  while (*pattern != '\0' && *pattern != '*') {
    a = NuToUpper((unsigned char)*pattern);
    b = NuToUpper((unsigned char)*text);
    if (a > b)
      return 1;
    if (a < b)
      return -1;
    ++pattern;
    ++text;
  }
  if (*pattern == '*') {
    ++pattern;
    suffix_length = NuStrLen(pattern);
    text_length = NuStrLen(text);
    wildcard_length = text_length - suffix_length;
    if (wildcard_length < 0)
      return 1;
    if (wildcard != NULL) {
      for (index = 0; index < wildcard_length; ++index)
        wildcard[index] = text[index];
      wildcard[index] = '\0';
    }
    text += text_length - suffix_length;
  } else if (wildcard != NULL) {
    *wildcard = '\0';
  }
  while (*pattern) {
    a = *pattern;
    if ((unsigned char)a >= 'a' && (unsigned char)a <= 'z')
      a -= 0x20;
    else if ((unsigned char)a >= 0xe0)
      a -= 0x20;
    b = *text;
    if ((unsigned char)b >= 'a' && (unsigned char)b <= 'z')
      b -= 0x20;
    else if ((unsigned char)b >= 0xe0)
      b -= 0x20;
    if (a > b)
      return 1;
    if (a < b)
      return -1;
    ++pattern;
    ++text;
  }
  return 0;
}

// from saga-pc src/nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006dc300
char *NuStrIStr(char *text, char *substring) {
  char *start;
  char *candidate;
  char *pattern;
  u8 text_upper;
  u8 pattern_upper;

  while (*text != '\0') {
    start = text;
    candidate = text;
    pattern = substring;
    while (*pattern != '\0') {
      if (*candidate == '\0') {
        break;
      }
      text_upper = NuToUpper(*candidate);
      pattern_upper = NuToUpper(*pattern);
      if (text_upper != pattern_upper) {
        break;
      }
      candidate++;
      pattern++;
    }
    if (*pattern == '\0') {
      return start;
    }
    text++;
  }
  return NULL;
}

// Debug counter of exact string matches (name unknown, no callers).
// FUNCTION: LEGOBATMAN 0x006dc380
void NuStrUnk006dc380(const char *a, const char *b) {
  if (NuStrCmp(a, b) == 0)
    g_nuStrUnk0b038fc++;
}

// FUNCTION: LEGOBATMAN 0x006dc3a0
int NuStrICmp(const char *a, const char *b) {
  if (!a)
    return -1;
  if (!b)
    return 1;
  char ca;
  char cb;
  do {
    ca = NuToUpper(*a);
    cb = NuToUpper(*b);
    if (ca > cb)
      return 1;
    if (ca < cb)
      return -1;
    a++;
    b++;
  } while (ca && cb);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dc410
int NuStrNICmp(const char *a, const char *b, int n) {
  if (!a)
    return -1;
  if (!b)
    return 1;
  char ca;
  char cb;
  if (n) {
    if (n == -1)
      n = NuStrLen(a);
    else if (n == -2)
      n = NuStrLen(b);
    do {
      ca = NuToUpper(*a);
      cb = NuToUpper(*b);
      if (ca > cb)
        return 1;
      if (ca < cb)
        return -1;
      a++;
      b++;
      n--;
    } while (ca && cb && n);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dc4b0
void NuStrUpr(char *dst, const char *src) {
  while (*src != 0)
    *dst++ = NuToUpper(*src++);
  *dst = *src;
}

// FUNCTION: LEGOBATMAN 0x006dc4f0
void NuStrLwr(char *dst, const char *src) {
  while (*src != 0)
    *dst++ = NuToLower(*src++);
  *dst = *src;
}

// FUNCTION: LEGOBATMAN 0x006dc540
int NuHexStringToI(char *string) {
  int value = 0;
  for (; *string != 0; string++) {
    value <<= 4;
    int upper = NuToUpper(*string);
    if (upper <= '9' && upper >= '0')
      value |= upper - 0x30;
    else if (upper <= 'F' && upper >= 'A')
      value |= upper - 0x37;
    else
      return 0;
  }
  return value;
}

// FUNCTION: LEGOBATMAN 0x006dc5a0
int NuSPrintfW(NUWCHAR *dest, NUWCHAR *format, ...) {
  int length = 0;
  va_list args;
  char ascii_format[256];
  char text[256];
  NuUnicodeToAscii(ascii_format, format);
  va_start(args, format);
  vsprintf(text, ascii_format, args);
  va_end(args);
  NuAsciiToUnicode(dest, text);
  return NuStrLenW(dest);
}

// FUNCTION: LEGOBATMAN 0x006dc630
int NuStringTok(char *str, ...) {
  char *token;
  int value;
  va_list args;
  va_start(args, str);
  do {
    token = va_arg(args, char *);
    value = va_arg(args, int);
    if (token != NULL) {
      if (NuStrICmp(str, token) == 0)
        break;
    }
  } while (token != NULL);
  va_end(args);
  return value;
}

// FUNCTION: LEGOBATMAN 0x006dc670
void NuStrToLower(char *str) {
  char *cursor = str;
  while (*cursor != 0) {
    *cursor = NuToLower(*cursor);
    ++cursor;
  }
}

// FUNCTION: LEGOBATMAN 0x006dc6b0
int NuStringTableGetIdByName(char *name) {
  int j;
  int i;

  for (i = 0; i < 3; i++) {
    for (j = 0; j < StringBank[i].string_count; j++) {
      if (StringBank[i].strings[j].id != NULL &&
          StringBank[i].strings[j].str_utf16 != NULL) {
        if (NuStrICmp(StringBank[i].strings[j].id, name) == 0) {
          return j + (i << 24);
        }
      }
    }
  }

  return -1;
}

// FUNCTION: LEGOBATMAN 0x006dc720
NUWCHAR *NuStringTableGetByName(char *name) {
  int j;
  int i;

  for (i = 0; i < 3; i++) {
    for (j = 0; j < StringBank[i].string_count; j++) {
      if (StringBank[i].strings[j].id != 0 &&
          StringBank[i].strings[j].str_utf16 != 0) {
        if (NuStrICmp(StringBank[i].strings[j].id, name) == 0) {
          return StringBank[i].strings[j].str_utf16;
        }
      }
    }
  }

  return NuBlankString;
}

// FUNCTION: LEGOBATMAN 0x006dc7a0
int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size,
                        char *platform_string) {
  char platform_ext[64];
  char *end;
  char *period;
  char *sep;
  char *win_sep;
  int len;
  int ext_len;

  if (dst == NULL || src == NULL || ext == NULL || *src == '\0' ||
      dst_size == 0)
    return 0;
  len = NuStrLen(src);
  end = src + len;
  if (end[-1] == '\\' || end[-1] == '/')
    return 0;
  NuStrCpy(platform_ext, "PC");
  NuStrCat(platform_ext, ".");
  NuStrCat(platform_ext, ext);
  ext_len = NuStrLen(platform_ext);
  if (len > ext_len && NuStrNICmp(end - ext_len, platform_ext, ext_len) == 0) {
    NuStrCpy(dst, src);
    return 1;
  }
  NuStrCpy(dst, src);
  period = NuStrRChr(dst, '.');
  sep = NuStrRChr(dst, '/');
  win_sep = NuStrRChr(dst, '\\');
  if (win_sep > sep)
    sep = win_sep;
  if (sep >= period) {
    NuStrCat(dst, "_");
    if (platform_string != NULL)
      NuStrCat(dst, platform_string);
    else
      NuStrCat(dst, "PC");
    NuStrCat(dst, ".");
    NuStrCat(dst, ext);
  } else {
    *period = '\0';
    NuStrCat(period, "_");
    if (platform_string != NULL)
      NuStrCat(period, platform_string);
    else
      NuStrCat(period, "PC");
    NuStrCat(period, ".");
    NuStrCat(period, ext);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006d7670
int NuStrLen(const char *s) {
  int n = 0;
  while (*s) {
    s++;
    n++;
  }
  return n;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d7690
int NuStrLenU(u8 *str) {
  int offset = 0;
  int characters = 0;

  while (str[offset] != 0) {
    characters++;
    offset++;
    while (str[offset] >= 0x80 && str[offset] <= 0xbf) {
      offset++;
    }
  }
  return characters;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d76d0
int NuStrFindPosU(u8 *text, int character_index) {
  int index = 0;
  int count = 0;
  if (character_index == 0) {
    return 0;
  }
  while (text[index] != 0) {
    index++;
    count++;
    while (text[index] >= 0x80 && text[index] <= 0xbf) {
      index++;
    }
    if (character_index == count) {
      break;
    }
  }
  return index;
}

// FUNCTION: LEGOBATMAN 0x006d7720
char *NuStrStr(char *haystack, const char *needle) {
  while (*haystack) {
    char *h = haystack;
    const char *n = needle;
    while (*n && *h && *h == *n) {
      h++;
      n++;
    }
    if (!*n)
      return haystack;
    haystack++;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7770
int NuStrCmp(const char *a, const char *b) {
  if (!a)
    return -1;
  if (!b)
    return 1;
  char ca;
  char cb;
  do {
    ca = *a;
    cb = *b;
    if (ca > cb)
      return 1;
    if (ca < cb)
      return -1;
    a++;
    b++;
  } while (ca && cb);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d77b0
int NuStrNCmp(const char *a, const char *b, int n) {
  if (!a)
    return -1;
  if (!b)
    return 1;
  char ca;
  char cb;
  if (n) {
    if (n == -1)
      n = NuStrLen(a);
    else if (n == -2)
      n = NuStrLen(b);
    do {
      ca = *a;
      cb = *b;
      if (ca > cb)
        return 1;
      if (ca < cb)
        return -1;
      a++;
      b++;
      n--;
    } while (ca && cb && n);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7820
NUWCHAR NuToUpperW(NUWCHAR c) {
  if (c >= 0x61 && c <= 0x7a) {
    c -= 0x20;
  } else if (c > 0xdf && c < 0x100) {
    c -= 0x20;
  }

  return c;
}

// FUNCTION: LEGOBATMAN 0x006d7840
NUWCHAR NuToLowerW(NUWCHAR c) {
  if (c >= 0x41 && c <= 0x5a) {
    c += 0x20;
  } else if (c > 0xbf && c < 0xe0) {
    c += 0x20;
  }

  return c;
}

// FUNCTION: LEGOBATMAN 0x006d7860
void NuStrCatW(NUWCHAR *str, const NUWCHAR *ext) {
  while (*str != 0)
    ++str;
  if (ext != 0) {
    do {
      *str = *ext;
      ++str;
    } while (*ext++ != 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006d78a0
int NuStrNCatW(NUWCHAR *str, const NUWCHAR *ext, int n) {
  while (*str != 0)
    ++str;
  int copied = 0;
  if (ext != 0) {
    do {
      if (n == 0)
        break;
      *str = *ext;
      ++str;
      ++copied;
      --n;
    } while (*ext++ != 0);
  }
  return copied;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d7900
int NuStrCpyW(unsigned short *dst, const unsigned short *src) {
  int count = 0;
  if (src == NULL) {
    *dst = 0;
  } else {
    do {
      *dst++ = *src;
      ++count;
    } while (*src++ != 0);
  }
  return count;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d7930
i32 NuStrNCpyW(NUWCHAR *dst, const NUWCHAR *src, i32 n) {
  i32 count = 0;

  if (src == NULL) {
    *dst = 0;
    return 0;
  }

  do {
    n--;
    if (n <= 0) {
      *dst = 0;
      count++;
      break;
    }

    *dst = *src;
    dst++;
    count++;
  } while (*src++ != 0);

  return count - 1;
}

// FUNCTION: LEGOBATMAN 0x006d7980
NUWCHAR *NuStrChrW(NUWCHAR *str, NUWCHAR c) {
  while (*str != 0) {
    if (*str == c)
      return str;
    ++str;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d79b0
NUWCHAR *NuStrRChrW(NUWCHAR *str, NUWCHAR c) {
  NUWCHAR *cursor = str;
  while (*cursor != 0)
    ++cursor;
  while (cursor >= str) {
    if (*cursor == c)
      return cursor;
    --cursor;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d79f0
int NuStrLenW(const unsigned short *s) {
  int n = 0;
  while (*s) {
    s++;
    n++;
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x006d7a10
NUWCHAR *NuStrStrW(NUWCHAR *str, const NUWCHAR *sub) {
  while (*str != 0) {
    NUWCHAR *cursor = str;
    const NUWCHAR *match = sub;
    while (*match != 0) {
      if (*cursor == 0)
        break;
      if (*cursor != *match)
        break;
      ++cursor;
      ++match;
    }
    if (*match == 0)
      return str;
    ++str;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7a70
NUWCHAR *NuStrIStrW(NUWCHAR *str, const NUWCHAR *sub) {
  while (*str != 0) {
    NUWCHAR *cursor = str;
    const NUWCHAR *match = sub;
    while (*match != 0) {
      if (*cursor == 0)
        break;
      if (NuToUpperW(*cursor) != NuToUpperW(*match))
        break;
      ++cursor;
      ++match;
    }
    if (*match == 0)
      return str;
    ++str;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7b10
int NuStrCmpW(const NUWCHAR *a, const NUWCHAR *b) {
  NUWCHAR ca;
  NUWCHAR cb;
  if (a == 0)
    return -1;
  if (b == 0)
    return 1;
  do {
    ca = *a;
    cb = *b;
    if (ca > cb)
      return 1;
    if (ca < cb)
      return -1;
    ++a;
    ++b;
  } while (ca != 0 && cb != 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7b60
i32 NuStrICmpW(NUWCHAR *a, NUWCHAR *b) {
  NUWCHAR a_cursor;
  NUWCHAR b_cursor;

  if (a == 0) {
    return -1;
  }

  if (b == 0) {
    return 1;
  }

  do {
    a_cursor = NuToUpperW(*a);
    b_cursor = NuToUpperW(*b);

    if (a_cursor > b_cursor) {
      return 1;
    }

    if (a_cursor < b_cursor) {
      return -1;
    }

    a++;
    b++;
  } while (a_cursor != '\0' && b_cursor != '\0');

  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7bf0
i32 NuStrNCmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
  NUWCHAR ca, cb;
  if (a == 0)
    return -1;
  if (b == 0)
    return 1;
  if (n == 0)
    return 0;
  if (n == -1)
    n = NuStrLenW(a);
  else if (n == -2)
    n = NuStrLenW(b);
  do {
    ca = *a;
    cb = *b;
    if (ca > cb)
      return 1;
    if (ca < cb)
      return -1;
    ++a;
    ++b;
    --n;
  } while (ca != 0 && cb != 0 && n != 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d7c60
i32 NuStrNICmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
  NUWCHAR ca, cb;
  if (a == 0)
    return -1;
  if (b == 0)
    return 1;
  if (n == 0)
    return 0;
  if (n == -1)
    n = NuStrLenW(a);
  else if (n == -2)
    n = NuStrLenW(b);
  do {
    ca = NuToUpperW(*a);
    cb = NuToUpperW(*b);
    if (ca > cb)
      return 1;
    if (ca < cb)
      return -1;
    ++a;
    ++b;
    --n;
  } while (ca != 0 && cb != 0 && n != 0);
  return 0;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d7d10
void NuStrUprW(NUWCHAR *dst, const NUWCHAR *src) {
  while (*src != 0) {
    *dst = NuToUpperW(*src);
    ++dst;
    ++src;
  }
  *dst = *src;
}

// FUNCTION: LEGOBATMAN 0x006d7d60
void NuPadWStrCpyLower(unsigned short *dst, const unsigned short *src) {
  while (*src) {
    unsigned short c = *src;
    if ((unsigned short)(c - 'A') <= 'Z' - 'A' ||
        (unsigned short)(c - 0xc0) <= 0x1f)
      c += 0x20;
    *dst++ = c;
    src++;
  }
  *dst = *src;
}

// FUNCTION: LEGOBATMAN 0x006d7db0
int NuVSPrintf(char *buf, const char *fmt, va_list args) {
  return vsprintf(buf, fmt, args);
}

// FUNCTION: LEGOBATMAN 0x006d7dc0
extern "C" int NuSPrintf(char *buf, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  vsprintf(buf, fmt, args);
  return NuStrLen(buf);
}

// FUNCTION: LEGOBATMAN 0x006d7df0
int NuIsAlNum(char c) {
  switch (c) {
  case '0':
  case '1':
  case '2':
  case '3':
  case '4':
  case '5':
  case '6':
  case '7':
  case '8':
  case '9':
  case 'A':
  case 'B':
  case 'C':
  case 'D':
  case 'E':
  case 'F':
  case 'G':
  case 'H':
  case 'I':
  case 'J':
  case 'K':
  case 'L':
  case 'M':
  case 'N':
  case 'O':
  case 'P':
  case 'Q':
  case 'R':
  case 'S':
  case 'T':
  case 'U':
  case 'V':
  case 'W':
  case 'X':
  case 'Y':
  case 'Z':
  case '_':
  case 'a':
  case 'b':
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case 'g':
  case 'h':
  case 'i':
  case 'j':
  case 'k':
  case 'l':
  case 'm':
  case 'n':
  case 'o':
  case 'p':
  case 'q':
  case 'r':
  case 's':
  case 't':
  case 'u':
  case 'v':
  case 'w':
  case 'x':
  case 'y':
  case 'z':
    return 1;
  default:
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d7e70
int NuIsAl(char c) {
  switch (c) {
  case 'A':
  case 'B':
  case 'C':
  case 'D':
  case 'E':
  case 'F':
  case 'G':
  case 'H':
  case 'I':
  case 'J':
  case 'K':
  case 'L':
  case 'M':
  case 'N':
  case 'O':
  case 'P':
  case 'Q':
  case 'R':
  case 'S':
  case 'T':
  case 'U':
  case 'V':
  case 'W':
  case 'X':
  case 'Y':
  case 'Z':
  case '_':
  case 'a':
  case 'b':
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case 'g':
  case 'h':
  case 'i':
  case 'j':
  case 'k':
  case 'l':
  case 'm':
  case 'n':
  case 'o':
  case 'p':
  case 'q':
  case 'r':
  case 's':
  case 't':
  case 'u':
  case 'v':
  case 'w':
  case 'x':
  case 'y':
  case 'z':
    return 1;
  default:
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d7ee0
char *NuIToA(i32 value, char *buffer, i32 radix) {
  char reversed[33];
  char *digit = reversed;
  char *out = buffer;
  if (value < 0) {
    value = -value;
    *out++ = '-';
  }
  do {
    *digit++ = value % radix + '0';
    value /= radix;
  } while (value != 0);
  while (digit != reversed)
    *out++ = *--digit;
  *out++ = '\0';
  return buffer;
}

// from saga nu2api/nucore/nustring_c.cpp
// FUNCTION: LEGOBATMAN 0x006d7f60
f32 NuAToF(char *string) {
  f32 dividend = 0.0f;
  f32 divisor = 1.0f;

  char c = *string;
  string++;

  if (c == '-') {
    divisor = -1.0f;

    c = *string;
    string++;
  }

  while (c >= '0' && c <= '9') {
    dividend *= 10.0f;
    dividend += (f32)(c - 0x30);

    c = *string;
    string++;
  }

  if (c == '.') {
    c = *string;
    string++;

    while (c >= '0' && c <= '9') {
      divisor *= 10.0f;
      dividend *= 10.0f;
      dividend += (f32)(c - 0x30);

      c = *string;
      string++;
    }
  }

  return dividend / divisor;
}

// FUNCTION: LEGOBATMAN 0x006d8020
int NuAToI(const char *s) {
  int value = 0;
  int sign = 0;
  char c = *s++;
  if (c == '-') {
    c = *s;
    sign = -1;
    s++;
  }
  while (c >= '0' && c <= '9') {
    value = value * 10 + (c - '0');
    c = *s++;
  }
  if (sign)
    return sign * value;
  return value;
}

// FUNCTION: LEGOBATMAN 0x006d8070
i32 NuStrToL(char *str, char **end, i32 radix) {
  i32 value = 0;
  i32 sign = 0;
  char c = *str++;
  while (c == ' ' || c == '\t')
    c = *str++;
  if (c == '-') {
    sign = -1;
    c = *str++;
  } else if (c == '+')
    c = *str++;
  if (radix == 0) {
    radix = 10;
    if (c == '0' && (*str == 'x' || *str == 'X')) {
      radix = 16;
      ++str;
      c = *str;
    }
  }
  while (1) {
    if (c >= '0' && c <= '9')
      c -= '0';
    else if (c >= 'A' && c <= 'Z')
      c -= 'A' - 10;
    else if (c >= 'a' && c <= 'z')
      c -= 'a' - 10;
    else
      break;
    if (c >= radix)
      break;
    value *= radix;
    value += c;
    c = *str++;
  }
  if (end != 0)
    *end = str - 1;
  if (sign)
    return sign * value;
  return value;
}

// FUNCTION: LEGOBATMAN 0x006d8130
int NuIsAlW(NUWCHAR c) {
  switch (c) {
  case 'A':
  case 'B':
  case 'C':
  case 'D':
  case 'E':
  case 'F':
  case 'G':
  case 'H':
  case 'I':
  case 'J':
  case 'K':
  case 'L':
  case 'M':
  case 'N':
  case 'O':
  case 'P':
  case 'Q':
  case 'R':
  case 'S':
  case 'T':
  case 'U':
  case 'V':
  case 'W':
  case 'X':
  case 'Y':
  case 'Z':
  case '_':
  case 'a':
  case 'b':
  case 'c':
  case 'd':
  case 'e':
  case 'f':
  case 'g':
  case 'h':
  case 'i':
  case 'j':
  case 'k':
  case 'l':
  case 'm':
  case 'n':
  case 'o':
  case 'p':
  case 'q':
  case 'r':
  case 's':
  case 't':
  case 'u':
  case 'v':
  case 'w':
  case 'x':
  case 'y':
  case 'z':
    return 1;
  default:
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006d81a0
NUWCHAR *NuIToAW(i32 value, NUWCHAR *buffer, i32 radix) {
  NUWCHAR reversed[33];
  NUWCHAR *digit = reversed;
  NUWCHAR *out = buffer;
  if (value < 0) {
    value = -value;
    *out++ = '-';
  }
  do {
    *digit++ = value % radix + '0';
    value /= radix;
  } while (value != 0);
  while (digit != reversed)
    *out++ = *--digit;
  *out++ = 0;
  return buffer;
}

// FUNCTION: LEGOBATMAN 0x006d8220
f32 NuAToFW(const NUWCHAR *str) {
  f32 value = 0.0f;
  f32 divisor = 1.0f;
  NUWCHAR c = *str++;
  if (c == '-') {
    divisor = -1.0f;
    c = *str++;
  }
  while (c >= '0' && c <= '9') {
    value *= 10.0f;
    value += c - '0';
    c = *str++;
  }
  if (c == '.') {
    c = *str++;
    while (c >= '0' && c <= '9') {
      divisor *= 10.0f;
      value *= 10.0f;
      value += c - '0';
      c = *str++;
    }
  }
  return value / divisor;
}

// FUNCTION: LEGOBATMAN 0x006d82f0
i32 NuAToIW(const NUWCHAR *str) {
  i32 value = 0;
  i32 sign = 0;
  NUWCHAR c = *str++;
  if (c == '-') {
    sign = -1;
    c = *str++;
  }
  while (c >= '0' && c <= '9') {
    value = (value << 3) + (value << 1);
    value = value + c - '0';
    c = *str++;
  }
  if (sign)
    return sign * value;
  return value;
}

// FUNCTION: LEGOBATMAN 0x006d8340
i32 NuStrToLW(NUWCHAR *str, NUWCHAR **end, i32 radix) {
  i32 value = 0;
  i32 sign = 0;
  NUWCHAR c = *str++;
  while (c == ' ' || c == '\t')
    c = *str++;
  if (c == '-') {
    sign = -1;
    c = *str++;
  } else if (c == '+')
    c = *str++;
  if (radix == 0) {
    radix = 10;
    if (c == '0' && (*str == 'x' || *str == 'X')) {
      radix = 16;
      ++str;
      c = *str;
    }
  }
  while (1) {
    if (c >= '0' && c <= '9')
      c -= '0';
    else if (c >= 'A' && c <= 'Z')
      c -= 'A' - 10;
    else if (c >= 'a' && c <= 'z')
      c -= 'a' - 10;
    else
      break;
    if (c >= radix)
      break;
    value *= radix;
    value += c;
    c = *str++;
  }
  if (end != 0)
    *end = str - 1;
  if (sign)
    return sign * value;
  return value;
}

// FUNCTION: LEGOBATMAN 0x006d8400
unsigned char NuToUpper(unsigned char c) {
  if (c >= 'a' && c <= 'z') {
    c -= 0x20;
  } else if (c >= 0xe0) {
    c -= 0x20;
  }

  return c;
}

// FUNCTION: LEGOBATMAN 0x006d8420
u8 NuToLower(u8 c) {
  if (c >= 'A' && c <= 'Z') {
    c += 0x20;
  } else if (c > 0xbf && c < 0xe0) {
    c += 0x20;
  }

  return c;
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006d8440
void NuUnicodeToAscii(char *dst, const unsigned short *src) {
  i32 index = 0;

  if (src == NULL || dst == NULL) {
    return;
  }

  *dst = '\0';
  for (; src[index] != 0; index++) {
    if ((src[index] & 0xff00) != 0) {
      switch (src[index]) {
      case 0x2018:
        dst[index] = (char)0x91;
        break;
      case 0x2019:
        dst[index] = (char)0x92;
        break;
      case 0x2013:
        dst[index] = (char)0x96;
        break;
      case 0x2026:
        dst[index] = (char)0x85;
        break;
      case 0x2122:
        dst[index] = (char)0x99;
        break;
      default:
        dst[index] = '?';
        break;
      }
    } else {
      dst[index] = (char)src[index];
    }
  }
  dst[index] = '\0';
}

// FUNCTION: LEGOBATMAN 0x006d84e0
void NuUnicodeToUTF8(unsigned char *dst, const unsigned short *src) {
  if (!src)
    return;
  if (!dst)
    return;
  *dst = 0;
  while (*src) {
    if (*src < 0x80) {
      *dst++ = (unsigned char)*src;
    } else if (*src < 0x800) {
      *dst++ = ((*src >> 6) & 0x1f) | 0xc0;
      *dst++ = (*src & 0x3f) | 0x80;
    } else {
      *dst++ = ((*src >> 12) & 0xf) | 0xe0;
      *dst++ = ((*src >> 6) & 0x3f) | 0x80;
      *dst++ = (*src & 0x3f) | 0x80;
    }
    src++;
  }
  *dst = 0;
}

#pragma auto_inline(off)
// FUNCTION: LEGOBATMAN 0x006d8560
int NuAsciiToUnicode(unsigned short *dst, const char *src) {
  int n = 0;
  *dst = 0;
  if (src) {
    for (; src[n] != 0; n++)
      dst[n] = (unsigned char)src[n];
    dst[n] = 0;
  }
  return n;
}
#pragma auto_inline(on)

// FUNCTION: LEGOBATMAN 0x006d85a0
void NuUTF8ToUnicode(unsigned short *dst, unsigned char *src) {
  if (src == NULL)
    return;
  if (dst == NULL)
    return;
  *dst = 0;
  while (*src != 0) {
    if (*src < 0x80) {
      *dst = *src;
      ++src;
    } else if (*src < 0xe0) {
      *dst = (*src & 0x1f) << 6;
      ++src;
      *dst |= *src & 0x3f;
      ++src;
    } else if (*src < 0xf0) {
      *dst = (*src & 0x0f) << 12;
      ++src;
      *dst |= (*src & 0x3f) << 6;
      ++src;
      *dst |= *src & 0x3f;
      ++src;
    } else {
      *dst = '?';
      ++src;
    }
    ++dst;
  }
  *dst = 0;
}

// FUNCTION: LEGOBATMAN 0x006d8650
unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src) {
  unsigned short c[3];

  c[0] = *src++;
  if (c[0] < 0x80) {
    *dst = c[0];
  } else if ((c[0] & 0xe0) == 0xc0) {
    c[1] = *src++;
    *dst = ((c[0] & 0x1f) << 6) | (c[1] & 0x3f);
  } else if ((c[0] & 0xf0) == 0xe0) {
    c[1] = *src++;
    c[2] = *src++;
    *dst = (c[0] << 12) | ((c[1] & 0x3f) << 6) | (c[2] & 0x3f);
  }
  return src;
}

// FUNCTION: LEGOBATMAN 0x006d86f0
unsigned char *NuUTF8CharFromUnicode(unsigned char *dst, unsigned short c) {
  if (c < 0x80) {
    *dst++ = (unsigned char)c;
  } else if (c < 0x800) {
    *dst++ = (unsigned char)(c >> 6) | 0xc0;
    *dst++ = (c & 0x3f) | 0x80;
  } else {
    *dst++ = (unsigned char)(c >> 12) | 0xe0;
    *dst++ = ((c >> 6) & 0x3f) | 0x80;
    *dst++ = (c & 0x3f) | 0x80;
  }
  return dst;
}

// FUNCTION: LEGOBATMAN 0x006d8750
void NuStringTableSetFormat(int value) { g_nuPadUnk099f308 = value; }

// FUNCTION: LEGOBATMAN 0x006d8760
int NuStringTableGetFormat(void) { return g_nuPadUnk099f308; }

// FUNCTION: LEGOBATMAN 0x006d8770
void NuStringTableSetBank(unsigned int value) {
  if (value <= 2)
    g_nuPadUnk0b03924 = (short)value;
}

// FUNCTION: LEGOBATMAN 0x006d8780
void NuStringTableUnload(void) {
  StringBank[g_nuPadUnk0b03924].strings = 0;
  StringBank[g_nuPadUnk0b03924].max_strings = 0;
  StringBank[g_nuPadUnk0b03924].string_count = 0;
}

// FUNCTION: LEGOBATMAN 0x006d87b0
NUWCHAR *NuStringTableGetById(int id) {
  unsigned int bank = 0;

  if ((unsigned int)id >= 0x1000000 && id != -1) {
    bank = (unsigned int)id >> 24;
    id &= 0xffffff;
  }
  if (bank >= 3) {
    return 0;
  }
  if (id < 0) {
    return 0;
  }
  if (id >= StringBank[bank].string_count) {
    return 0;
  }
  return StringBank[bank].strings[id].str_utf16;
}

// FUNCTION: LEGOBATMAN 0x006d8800
void NuStrGetFilenameNoExt(char *dst, char *src, int size) {
  char *extension;
  char *separator;
  char *backslash;

  extension = NuStrRChr(src, '.');
  if (extension != NULL)
    *extension = '\0';
  separator = NuStrRChr(src, '/');
  backslash = NuStrRChr(src, '\\');
  if (backslash > separator)
    separator = backslash;
  if (separator != NULL)
    separator++;
  else
    separator = src;
  if (NuStrLen(separator) <= size)
    NuStrCpy(dst, separator);
  if (extension != NULL)
    *extension = '.';
}

// FUNCTION: LEGOBATMAN 0x006d88e0
void NuStrGetPath(char *dst, char *src) {
  char *separator = NuStrRChr(src, '/');
  char *backslash = NuStrRChr(src, '\\');
  if (backslash > separator)
    separator = backslash;
  if (separator == NULL) {
    *dst = 0;
  } else {
    int length = separator - src + 1;
    NuStrNCpy(dst, src, length);
  }
}

// FUNCTION: LEGOBATMAN 0x006d8960
void NuStrGetExt(char *dst, char *src) {
  char *separator;
  char *extension = NuStrRChr(src, '.');
  separator = NuStrRChr(src, '/');
  char *backslash = NuStrRChr(src, '\\');
  if (backslash > separator)
    separator = backslash;
  if (extension == NULL || separator > extension) {
    *dst = 0;
  } else {
    char *end = src + NuStrLen(src);
    int length = end - extension;
    if (length == 0)
      *dst = 0;
    else
      NuStrNCpy(dst, extension + 1, length);
  }
}

// FUNCTION: LEGOBATMAN 0x006d8a30
void NuStrSubstituteString(char *dst, char *src, char *search,
                           char *replacement) {
  int matched = 0;
  while (*src != 0) {
    while (search[matched] != 0) {
      if (NuToLower(src[matched]) != NuToLower(search[matched])) {
        matched = 0;
        break;
      }
      ++matched;
    }
    if (matched != 0) {
      src += matched;
      if (replacement != NULL) {
        matched = 0;
        while (replacement[matched] != 0) {
          *dst = replacement[matched];
          ++dst;
          ++matched;
        }
      }
      matched = 0;
    } else {
      *dst = *src;
      ++dst;
      ++src;
    }
  }
  *dst = 0;
}

// FUNCTION: LEGOBATMAN 0x006d8b10
static int NuStringCharEquiv(unsigned short a, unsigned short b) {
  int i = 0;
  if (a == b) {
    return 1;
  } else {
    while (bad_equiv[i][0] != 0) {
      if (bad_equiv[i][1] == a && bad_equiv[i][0] == b)
        return 1;
      if (bad_equiv[i][1] == b && bad_equiv[i][0] == a)
        return 1;
      i++;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d8b70
static int NuStringIsFluff(unsigned short character) {
  int i = 0;
  while (bad_fluff[i] != 0) {
    if (bad_fluff[i] == character)
      return 1;
    i++;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d8ba0
static unsigned short *NuStringBadSubString(const unsigned short *text,
                                            const unsigned short *word,
                                            int *length, int whole_word) {
  const unsigned short *cursor;
  const unsigned short *match;
  int boundary = 1;
  while (*text != 0) {
    cursor = text;
    match = word;
    if (boundary || !whole_word) {
      while (*match != 0) {
        if (*cursor == 0)
          break;
        if (NuStringCharEquiv(*cursor, *match) == 0)
          break;
        cursor++;
        while (*cursor != 0) {
          if (!NuStringIsFluff(*cursor) && *cursor != *match)
            break;
          cursor++;
        }
        match++;
      }
      if (*match == 0) {
        if (!whole_word || cursor[1] == 0 || NuStringIsFluff(cursor[1])) {
          *length = cursor - text;
          return (unsigned short *)text;
        }
      }
    }
    if (NuStringIsFluff(*text))
      boundary = 1;
    else
      boundary = 0;
    text++;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006d8d00
int NuStringFilterBadWordsW(NUWCHAR *dest, NUWCHAR *source,
                            NUWCHAR *replacement) {
  int i = 0;
  int changed = 0;
  int whole_word;
  NUWCHAR *word;
  NUWCHAR *match;
  int length;
  NUWCHAR lower[256];
  if (source != dest)
    NuStrCpyW(dest, source);
  NuPadWStrCpyLower(lower, dest);
  while (BadWords[i] != NULL) {
    if (BadWords[i][0] == '!') {
      word = BadWords[i] + 1;
      whole_word = 1;
    } else {
      word = BadWords[i];
      whole_word = 0;
    }
    match = NuStringBadSubString(lower, word, &length, whole_word);
    if (match != NULL) {
      NuStrCpyW(dest, replacement);
      changed = 1;
    }
    i++;
  }
  return changed;
}

// FUNCTION: LEGOBATMAN 0x006d8de0
int NuStringFilterBadWords(unsigned char *dest, unsigned char *source,
                           unsigned char *replacement) {
  int changed;
  NUWCHAR text[128];
  NUWCHAR substitute[128];
  NuUTF8ToUnicode(text, source);
  NuUTF8ToUnicode(substitute, replacement);
  changed = NuStringFilterBadWordsW(text, text, substitute);
  NuUnicodeToUTF8(dest, text);
  return changed;
}

// FUNCTION: LEGOBATMAN 0x006dc970
int NuStrFixExt(char *dst, char *src, char *ext, int dst_size) {
  return NuStrFixExtPlatform(dst, src, ext, dst_size, NULL);
}

// FUNCTION: LEGOBATMAN 0x006dde30
void NuStringTableSaveCharacterList(char *filepath, char *scratch,
                                    int report_missing) {
  int i;
  int j;
  int count = 0;
  int overflow = 0;
  int missing_count = 0;
  char *used = NULL;
  NUWCHAR character = 0;
  int bank;
  int file;
  NUWCHAR bom;
  NUWCHAR characters[512];
  NUWCHAR missing[512];
  char message[512];

  used = scratch;
  memset(used, 0, 0x1fff);
  memset(characters, 0, 0x400);
  memset(message, 0, 0x200);
  bank = g_nuPadUnk0b03924;
  for (i = 0; i < StringBank[bank].string_count; i++) {
    if (StringBank[bank].strings[i].str_utf16 != NULL) {
      for (j = 0; StringBank[bank].strings[i].str_utf16[j] != 0; j++) {
        character = StringBank[bank].strings[i].str_utf16[j];
        used[character >> 3] |= 1 << (character & 7);
      }
    }
  }
  for (character = 0; character < 0xffff; character++) {
    if (used[character >> 3] & (1 << (character & 7))) {
      characters[count] = character;
      count++;
      if (count >= 512) {
        Unk_006d24d0();
        overflow = 1;
        break;
      }
    }
  }
  file = NuFileOpen(filepath, 1);
  if (file != 0) {
    bom = 0xfeff;
    NuFileWrite(file, &bom, 2);
    NuFileWrite(file, characters, NuStrLenW(characters) * 2);
    if (overflow) {
      NuAsciiToUnicodeInl(characters, " [over 512 unique chars - too many!]");
      NuFileWrite(file, characters, count * 2);
    } else {
      sprintf(message, " [%d unique chars] ", count);
      NuAsciiToUnicodeInl(characters, message);
      NuFileWrite(file, characters, NuStrLen(message) * 2);
    }
    if (report_missing) {
      if (missing_count == 0) {
        NuStrCpy(message, " [no missing chars]");
      } else {
        NuFileWrite(file, missing, missing_count * 2);
        sprintf(message, " [%d missing chars]", missing_count);
      }
      NuAsciiToUnicodeInl(characters, message);
      NuFileWrite(file, characters, NuStrLen(message) * 2);
    }
    NuFileClose(file);
  }
}

// from saga-pc nu2api/nucore_includes.c
// FUNCTION: LEGOBATMAN 0x006e0650
int GetLineW(u16 *line, int file) {
  int length = 0;
  int end_of_line;
  int has_text = 0;
  int quoted = 0;
  u16 character;

  for (;;) {
    character = NuFileReadWChar(file);
    switch (character) {
    case '\r':
      NuFileReadWChar(file);
      /* fall through */
    case '\n':
      if (length == 0 || has_text == 0) {
        has_text = 0;
        break;
      }
      /* fall through */
    case '\0':
      line[length] = 0;
      return length;
    case '"':
      quoted = 1 - quoted;
      has_text = 1;
      line[length++] = character;
      break;
    case ';':
      if (quoted == 0) {
        if (length == 0 || has_text == 0) {
          end_of_line = 0;
          do {
            character = NuFileReadWChar(file);
            switch (character) {
            case '\r':
              NuFileReadWChar(file);
              /* fall through */
            case '\n':
            case '\0':
              end_of_line = 1;
              break;
            default:
              break;
            }
          } while (end_of_line == 0);
          length = 0;
          has_text = 0;
          break;
        }

        do {
          character = NuFileReadWChar(file);
          switch (character) {
          case '\r':
            NuFileReadWChar(file);
            /* fall through */
          case '\n':
          case '\0':
            line[length] = 0;
            return length;
          default:
            break;
          }
        } while (1);

        return length;
      }
      /* fall through */
    default:
      has_text = 1;
      /* fall through */
    case ' ':
    case '\t':
      if (has_text != 0) {
        line[length++] = character;
      }
      break;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e0e90
int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                         char *label, char *language) {
  int parse_buf_size;
  NUSTRINGBANK *bank;
  NUWCHAR label_utf16[0x40];
  NUWCHAR lang_utf16[0x40];
  void *mem_buf;
  int bytes_read;
  char *word_buf;
  char *line_buf;
  char *tmp_buf;
  int mem_file;
  NUFPAR *parser;
  NUSTRING *strings;
  int column;
  int label_column;
  int lang_column;
  int len;
  int i;
  int max_strings;

  label_column = -1;
  lang_column = -1;
  i = 0;
  max_strings = 0;
  word_buf = NULL;
  line_buf = NULL;
  tmp_buf = NULL;
  parse_buf_size = 0x8000;
  strings = NULL;
  bank = &StringBank[g_nuPadUnk0b03924];

  NuAsciiToUnicode(label_utf16, label);
  NuAsciiToUnicode(lang_utf16, language);

  if (bank->strings != NULL)
    Unk006d24b0();
  bank->strings = NULL;
  bank->max_strings = 0;
  bank->string_count = 0;

  if ((unsigned int)(buf_end.addr - buf->addr) < 0x14b000)
    Unk006d24b0();

  mem_buf = (void *)(buf_end.addr - 0x100000);
  bytes_read = NuFileLoadBuffer(filepath, mem_buf, 0x100000);
  if (0x100000 - bytes_read < 0x18000)
    Unk006d24b0();

  word_buf = (char *)((unsigned int)mem_buf + bytes_read);
  line_buf = word_buf + parse_buf_size;
  tmp_buf = (char *)((unsigned int)mem_buf + bytes_read + parse_buf_size +
                     parse_buf_size);

  mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
  if (mem_file != 0) {
    parser = NuFParOpen(mem_file);
    if (parser != NULL) {
      parser->word_buf = word_buf;
      parser->line_buf = line_buf;
      parser->line_buf_size = parse_buf_size;
      parser->word_buf_size = parse_buf_size;
      while (NuFParGetLine(parser) != 0) {
        max_strings++;
      }
      NuFParClose(parser);
    }
    NuFileClose(mem_file);
  }

  strings = (NUSTRING *)((buf->addr + 3) & ~3);
  buf->addr = (buf->addr + 3) & ~3;
  buf->addr = buf->addr + max_strings * sizeof(NUSTRING);

  mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
  if (mem_file != 0) {
    parser = NuFParOpen(mem_file);
    if (parser != NULL) {
      parser->word_buf = word_buf;
      parser->line_buf = line_buf;
      parser->line_buf_size = parse_buf_size;
      parser->word_buf_size = parse_buf_size;

      while (NuFParGetLine(parser) != 0) {
        column = 0;
        while (NuFParGetWord(parser) != 0) {
          char *word = parser->word_buf;
          if (parser->is_utf16) {
            if (NuStrICmpW((NUWCHAR *)word, label_utf16) == 0)
              label_column = column;
            if (NuStrICmpW((NUWCHAR *)word, lang_utf16) == 0)
              lang_column = column;
          } else {
            if (NuStrICmp(word, label) == 0)
              label_column = column;
            if (NuStrICmp(word, language) == 0)
              lang_column = column;
          }
          column++;
        }
        if (label_column >= 0 && lang_column >= 0)
          break;
      }

      if (label_column >= 0 && lang_column >= 0) {
        while (NuFParGetLine(parser) != 0) {
          column = 0;
          while (NuFParGetWord(parser) != 0) {
            if (column == label_column) {
              if (parser->is_utf16) {
                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                strings[i].id = buf->char_ptr;
                buf->addr += len * sizeof(char);
                NuUnicodeToAscii(strings[i].id, (NUWCHAR *)parser->word_buf);
              } else {
                len = NuStrLen(parser->word_buf) + 1;
                strings[i].id = buf->char_ptr;
                buf->addr += len * sizeof(char);
                // Exact, but this spelling is a guess: the __assume keeps `id`
                // a variable of its own, so `label_column` stays on the stack.
                char *id = strings[i].id;
                __assume(id != NULL);
                NuStrCpy(id, parser->word_buf);
              }
            }
            if (column == lang_column) {
              if (g_nuPadUnk099f308 == 1) {
                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                buf->addr = (buf->addr + 1) & ~1;
                buf->addr += len * 2;
                NuStrCpyW(strings[i].str_utf16, (NUWCHAR *)parser->word_buf);
              } else {
                if (parser->is_utf16) {
                  NuUnicodeToUTF8((unsigned char *)tmp_buf,
                                  (NUWCHAR *)parser->word_buf);
                } else {
                  NuStrCpy(tmp_buf, parser->word_buf);
                }
                len = NuStrLen(tmp_buf) + 1;
                strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                buf->addr = (buf->addr + 1) & ~1;
                buf->addr += len;
                NuStrCpy((char *)strings[i].str_utf16, tmp_buf);
              }
            }
            column++;
            if (column > label_column && column > lang_column) {
              if (strings[i].id != NULL && strings[i].str_utf16 != NULL) {
                i++;
              } else {
                strings[i].id = NULL;
                strings[i].str_utf16 = NULL;
              }
              break;
            }
          }
        }
      }

      NuFParClose(parser);
      bank->strings = strings;
      bank->string_count = i;
      bank->max_strings = max_strings;
    }
    NuFileClose(mem_file);
  }
  return bank->string_count;
}

// FUNCTION: LEGOBATMAN 0x006e1490
int NuStringTableLoadTXT(char *filepath, VARIPTR *buf, VARIPTR buf_end) {
  int i;
  int max_strings;
  NUSTRING *strings = NULL;
  NUSTRINGBANK *bank = &StringBank[g_nuPadUnk0b03924];
  char *tmp_buf = NULL;
  void *mem_buf;
  int bytes_read;
  int mem_file;
  NUFPAR *parser;
  int len;

  if (bank->strings != NULL)
    Unk006d24b0();
  bank->strings = NULL;
  bank->max_strings = 0;
  bank->string_count = 0;
  i = max_strings = 0;
  mem_buf = (void *)(buf_end.addr - 0x100000);
  bytes_read = NuFileLoadBuffer(filepath, mem_buf, 0x100000);
  if (0x100000 - bytes_read < 0x8000)
    Unk006d24b0();
  tmp_buf = (char *)((unsigned int)mem_buf + bytes_read);
  mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
  if (mem_file != 0) {
    parser = NuFParOpen(mem_file);
    if (parser != NULL) {
      while (NuFParGetLine(parser) != 0) {
        max_strings++;
      }
      NuFParClose(parser);
    }
    NuFileClose(mem_file);
  }

  strings = (NUSTRING *)((buf->addr + 3) & ~3);
  buf->addr = (buf->addr + 3) & ~3;
  buf->addr += max_strings * sizeof(NUSTRING);
  mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
  if (mem_file != 0) {
    parser = NuFParOpen(mem_file);
    if (parser != NULL) {
      while (NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        NuFParGetWord(parser);
        len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
        strings[i].id = buf->char_ptr;
        buf->addr += len;
        NuUnicodeToAscii(strings[i].id, (NUWCHAR *)parser->word_buf);
        NuFParGetWord(parser);
        len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
        strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
        buf->addr = (buf->addr + 1) & ~1;
        buf->addr += len * 2;
        NuStrCpyW(strings[i].str_utf16, (NUWCHAR *)parser->word_buf);

        if (g_nuPadUnk099f308 == 1) {
          len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
          strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
          buf->addr = (buf->addr + 1) & ~1;
          buf->addr += len * 2;
          // NuStrCpyW, open-coded: our cl stops inlining it here.
          {
            NUWCHAR *d = strings[i].str_utf16;
            NUWCHAR *src = (NUWCHAR *)parser->word_buf;
            if (src == NULL) {
              *d = 0;
            } else {
              do {
                *d++ = *src;
              } while (*src++);
            }
          }
        } else {
          NuUnicodeToUTF8((unsigned char *)tmp_buf,
                          (NUWCHAR *)parser->word_buf);
          len = NuStrLen(tmp_buf) + 1;
          strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
          buf->addr = (buf->addr + 1) & ~1;
          buf->addr += len;
          NuStrCpy((char *)strings[i].str_utf16, tmp_buf);
        }
        i++;
      }
      NuFParClose(parser);
      bank->strings = strings;
      bank->string_count = i;
      bank->max_strings = max_strings;
    }
    NuFileClose(mem_file);
  }
  return bank->string_count;
}

// FUNCTION: LEGOBATMAN 0x006e1820
int NuStringTableLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end) {
  int is_csv = 0;
  char *extension;
  if ((extension = NuStrRChr(filepath, '.')) != NULL) {
    if (NuStrICmp(extension, ".csv") == 0) {
      is_csv = 1;
    }
  }
  if (is_csv) {
    return NuStringTableLoadCSV(filepath, buf, buf_end, "LABEL", "ENGLISH");
  } else {
    return NuStringTableLoadTXT(filepath, buf, buf_end);
  }
}

// FUNCTION: LEGOBATMAN 0x006e18a0
void NuStringFilterLoad(char *path, VARIPTR *buf, VARIPTR buf_end) {
  int count;
  int i;
  int length;
  int j;
  void *mem_buf;
  int bytes_read;
  int file;
  NUFPAR *parser;
  NUWCHAR word[128];

  if ((unsigned int)(buf_end.addr - buf->addr) < 0x100000)
    Unk006d24b0(path);
  mem_buf = (void *)(buf_end.addr - 0x100000);
  bytes_read = NuFileLoadBuffer(path, mem_buf, 0x100000);
  count = 0;
  file = NuMemFileOpen(mem_buf, bytes_read, 0);
  if (file != 0) {
    parser = NuFParOpen(file);
    if (parser != NULL) {
      do {
        if (NuFParGetWord(parser) > 0)
          count++;
      } while (NuFParGetLine(parser) != 0);
      NuFParClose(parser);
    }
    NuFileClose(file);
  }
  BadWords = (NUWCHAR **)((buf->addr + 3) & ~3);
  buf->addr = (buf->addr + 3) & ~3;
  buf->addr += (count + 1) * sizeof(NUWCHAR *);
  memset(BadWords, 0, (count + 1) * sizeof(NUWCHAR *));
  i = 0;
  file = NuMemFileOpen(mem_buf, bytes_read, 0);
  if (file != 0) {
    parser = NuFParOpen(file);
    if (parser != NULL) {
      do {
        if (NuFParGetWord(parser) > 0) {
          NuUTF8ToUnicode(word, (unsigned char *)parser->word_buf);
          length = NuStrLenW(word);
          if (length < 4) {
            for (j = length; j >= 0; j--)
              word[j + 1] = word[j];
            word[0] = '!';
            length++;
          }
          length++;
          BadWords[i] = (NUWCHAR *)((buf->addr + 1) & ~1);
          buf->addr = (buf->addr + 1) & ~1;
          buf->addr += length * 2;
          NuPadWStrCpyLower(BadWords[i], word);
          i++;
        }
      } while (NuFParGetLine(parser) != 0 && i < count);
      NuFParClose(parser);
    }
    NuFileClose(file);
  }
  NumBadWords = i;
}
