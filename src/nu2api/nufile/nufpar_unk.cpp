// nu2api/nufile/nufpar_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "nufpar.h"

typedef u16 NUWCHAR16;

i32 NuFParGetWord(NUFPAR *parser);
void NuUnicodeToAscii(char *dst, NUWCHAR16 *src);

// NuFParGetWord (0x006da8d0) is in nucore/nupad_gen.cpp.

// FUNCTION: LEGOBATMAN 0x006daa40
f32 NuFParGetFloat(NUFPAR *parser) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16) {
    NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
  } else {
    char *dst = buf;
    char *src = parser->word_buf;
    if (src != 0) {
      while (*src != '\0') {
        *dst++ = *src++;
      }
    }
    *dst = '\0';
  }

  if (buf[0] != '\0') {
    return NuAToF(buf);
  } else {
    return 0.0f;
  }
}

// Annotated (static) in nucore/nupad_gen.cpp, the real TU of this file.
extern i32 old_line_pos;

// FUNCTION: LEGOBATMAN 0x006daae0
void NuFParGetOptionalFloat(NUFPAR *parser, f32 *value) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16) {
    NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
  } else {
    char *dst = buf;
    char *src = parser->word_buf;
    if (src != 0) {
      while (*src != '\0') {
        *dst++ = *src++;
      }
    }
    *dst = '\0';
  }
  if (value != 0 && buf[0] != '\0') {
    *value = NuAToF(buf);
    if (*value == 0.0f)
      parser->line_pos = old_line_pos;
  }
}

// FUNCTION: LEGOBATMAN 0x006daba0
void NuFParGetOptionalFloat2(NUFPAR *parser, f32 *value) {
  NuFParGetWord(parser);
  if (value != 0 && parser->word_buf[0] >= '0' && parser->word_buf[0] <= '9')
    *value = NuAToF(parser->word_buf);
  else
    parser->line_pos = old_line_pos;
}

// FUNCTION: LEGOBATMAN 0x006dabf0
void NuFParGetOptionalInt(NUFPAR *parser, i32 *value) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16) {
    NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
  } else {
    char *dst = buf;
    char *src = parser->word_buf;
    if (src != 0) {
      while (*src != '\0') {
        *dst++ = *src++;
      }
    }
    *dst = '\0';
  }
  if (value != 0 && buf[0] != '\0') {
    *value = NuAToI(buf);
    if (*value == 0)
      parser->line_pos = old_line_pos;
  }
}

typedef i32 NUFILE;

struct numemfile_s {
  char *buffer;
  char *end;
  char *ptr;
  i32 mode;
  i32 used;
};

// GLOBAL: LEGOBATMAN 0x00afa0a8
extern numemfile_s memfiles[20];

NUFPAR *NuFParOpen(NUFILE file_handle);

static inline NUFILE NuMemFileOpen(void *buf, i32 buf_size, i32 mode) {
  i32 i;

  if (buf_size > 0 && (mode == 0 || mode == 1)) {
    for (i = 0; i < 20; i++) {
      if (!memfiles[i].used) {
        memfiles[i].buffer = (char *)buf;
        memfiles[i].end = (char *)buf + buf_size - 1;
        memfiles[i].ptr = memfiles[i].buffer;
        memfiles[i].mode = mode;
        memfiles[i].used = 1;

        return i + 0x400;
      }
    }
  }

  return 0;
}

i32 NuHexStringToI(char *string);

// FUNCTION: LEGOBATMAN 0x006dd060
i32 NuFParGetInt(NUFPAR *parser) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16) {
    NuUnicodeToAscii(buf, (NUWCHAR16 *)parser->word_buf);
  } else {
    char *dst = buf;
    char *src = parser->word_buf;
    if (src != 0) {
      while (*src != '\0') {
        *dst++ = *src++;
      }
    }
    *dst = '\0';
  }

  if (buf[0] != '\0') {
    if (buf[0] == '$') {
      return NuHexStringToI(buf + 1);
    } else if (buf[0] == '0' && (buf[1] == 'x' || buf[1] == 'X')) {
      return NuHexStringToI(buf + 2);
    } else {
      return NuAToI(buf);
    }
  } else {
    return 0;
  }
}

typedef void nufpcomfn(NUFPAR *parser);
typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

typedef struct nufpcomjump_s {
  char *fn_name;
  nufpcomctxfn *fn;
} NUFPCOMJUMP;

// The same table as the context-less parser reads it.
typedef struct nufpcomjmp_noctx_s {
  char *fn_name;
  nufpcomfn *fn;
} NUFPCOMJMP;

// NuStrICmp (0x006dc3a0, nucore/nupad_gen.cpp). The original's two interpreters
// were compiled with its body in sight: VC8 then knows it writes no memory and
// keeps the keyword and table loads across the call. Inline, so this copy adds
// no second strong symbol.
__declspec(noinline) inline int NuStrICmp(const char *a, const char *b) {
  if (!a)
    return -1;
  if (!b)
    return 1;
  char ca;
  char cb;
  do {
    ca = *a;
    if ((unsigned char)(ca - 'a') <= 'z' - 'a' || (unsigned char)ca >= 0xe0)
      ca -= 0x20;
    cb = *b;
    if ((unsigned char)(cb - 'a') <= 'z' - 'a' || (unsigned char)cb >= 0xe0)
      cb -= 0x20;
    if (ca > cb)
      return 1;
    if (ca < cb)
      return -1;
    a++;
    b++;
  } while (ca && cb);
  return 0;
}

// NuStrCpy (nucore/nupad_gen.cpp), which the original inlines here.
static __forceinline i32 NuStrCpyInline(char *dst, const char *src) {
  char *dst_start = dst;

  if (src != 0) {
    while (*src != '\0') {
      *dst = *src;
      dst++;
      src++;
    }
  }

  *dst = '\0';
  return dst - dst_start;
}

// GLOBAL: LEGOBATMAN 0x00b038c0
extern nufpcomfn *fnInterpreterError;

// FUNCTION: LEGOBATMAN 0x006dd2d0
i32 NuFParInterpretWord(NUFPAR *parser) {
  char buffer[64];
  i32 index;
  NUFPCOMJMP *commands;

  if (parser->is_utf16 != 0) {
    NuUnicodeToAscii(buffer, (NUWCHAR16 *)parser->word_buf);
  } else {
    NuStrCpyInline(buffer, parser->word_buf);
  }
  if (buffer[0] == '\0') {
    return 0;
  }
  if (buffer[0] == ';') {
    return 0;
  }

  if (parser->command_pos >= 0) {
    commands = (NUFPCOMJMP *)parser->jump_ctx[parser->command_pos];
    for (index = 0; commands[index].fn_name != 0; index++) {
      if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
        commands[index].fn(parser);
        return 1;
      }
    }
    if (parser->jump_ctx2[parser->command_pos] != 0) {
      commands = (NUFPCOMJMP *)parser->jump_ctx2[parser->command_pos];
      for (index = 0; commands[index].fn_name != 0; index++) {
        if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
          commands[index].fn(parser);
          return 1;
        }
      }
    }
  }

  if (fnInterpreterError != 0) {
    fnInterpreterError(parser);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dd430
i32 NuFParInterpretWordCTX(NUFPAR *parser, void *ctx) {
  char buffer[64];
  i32 index;
  NUFPCOMJUMP *commands;

  if (parser->is_utf16 != 0) {
    NuUnicodeToAscii(buffer, (NUWCHAR16 *)parser->word_buf);
  } else {
    NuStrCpyInline(buffer, parser->word_buf);
  }
  if (buffer[0] == '\0') {
    return 0;
  }
  if (buffer[0] == ';') {
    return 0;
  }

  if (parser->command_pos >= 0) {
    commands = parser->jump_ctx[parser->command_pos];
    for (index = 0; commands[index].fn_name != 0; index++) {
      if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
        commands[index].fn(parser, ctx);
        return 1;
      }
    }
    if (parser->jump_ctx2[parser->command_pos] != 0) {
      commands = parser->jump_ctx2[parser->command_pos];
      for (index = 0; commands[index].fn_name != 0; index++) {
        if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
          commands[index].fn(parser, ctx);
          return 1;
        }
      }
    }
  }

  if (fnInterpreterError != 0) {
    fnInterpreterError(parser);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dfc60
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize) {
  if (bufferSize != 0 && buffer != 0) {
    NUFILE file_handle = NuMemFileOpen(buffer, bufferSize, 0);
    if (file_handle != 0) {
      NUFPAR *parser = NuFParOpen(file_handle);
      if (parser != 0) {
        NuStrCpy(parser->file_name, name);
        return parser;
      }

      NuFileClose(file_handle);
    }
  }

  return 0;
}
