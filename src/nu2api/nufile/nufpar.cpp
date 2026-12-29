// The text file parser: words, lines, numbers and commands.

#include "nufpar.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include "../nucore/nulist.h"
#include "../nucore/numem.h"
#include "../nucore/nustring.h"

#include <stddef.h>
#include <string.h>

typedef void nufpcomfn(struct nufpar_s *parser);

typedef struct nufparpos_s {
  i32 line_num;  // 0x00
  i32 line_pos;  // 0x04
  i32 char_pos;  // 0x08
  i32 buf_start; // 0x0c
  i32 buf_end;   // 0x10
} NUFPARPOS;

// GLOBAL: LEGOBATMAN 0x00afa240
NUFPAR _fpars[4] = {0};

// GLOBAL: LEGOBATMAN 0x00adf740
char _fparbuffers[4 * 0x1000] = {0};

// GLOBAL: LEGOBATMAN 0x00b038b8
NUFPAR *fpars = 0;

// GLOBAL: LEGOBATMAN 0x00b038bc
char *fparbuffers = 0;

// annotated in nufpar_unk.cpp (0x00b038c0)
nufpcomfn *fnInterpreterError;

struct NuPadUnk006dd5b0 {
  int a;
  int b;
};

// Static: NuFParGetWordW keeps line_pos in a register across the store. So
// GLOBAL: LEGOBATMAN 0x00ae4344
static int old_line_pos = 0;

#define CLAMP_WIDE_LINE(pos) pos &((parser->line_buf_size >> 1) - 1)
#define CLAMP_WIDE_WORD(pos) pos &((parser->word_buf_size >> 1) - 1)
#define CLAMP_LINE(pos) pos &(parser->line_buf_size - 1)
#define CLAMP_WORD(pos) pos &(parser->word_buf_size - 1)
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

// GLOBAL: LEGOBATMAN 0x00b038c0
extern nufpcomfn *fnInterpreterError;

__int64 NuFileOpenSize(int id);
void NuFileClose(int file);
int NuFileOpen(char *path, int mode);
int NuMemFileOpen(void *buf, int buf_size, int mode);
u8 NuFileReadUnsignedChar(int file);
float NuRDPF(char *input);
int NuRDPI(char *input);
char *NuStrChr(char *s, char c);
int NuHexStringToI(char *string);
f32 NuAToF(char *string);
int NuAToI(const char *s);
void NuUnicodeToAscii(char *dst, const unsigned short *src);

// FUNCTION: LEGOBATMAN 0x006d3e20
void NuFParUnGetWord(NUFPAR *parser) { parser->line_pos = old_line_pos; }

// FUNCTION: LEGOBATMAN 0x006d3e40
void NuFParGetPos(NUFPAR *parser, NUFPARPOS *position) {
  position->line_num = parser->line_num;
  position->line_pos = parser->line_pos;
  position->char_pos = parser->char_pos;
  position->buf_start = parser->buf_start;
  position->buf_end = parser->buf_end;
}

// FUNCTION: LEGOBATMAN 0x006d3e80
void NuFParSetPos(NUFPAR *parser, NUFPARPOS *position) {
  parser->char_pos = position->char_pos;
  parser->line_pos = position->line_pos;
  if (parser->char_pos < parser->buf_start ||
      parser->char_pos > parser->buf_end)
    parser->buf_end = parser->char_pos - 1;
}

// FUNCTION: LEGOBATMAN 0x006d3ec0
i32 NuFParPushCom(NUFPAR *parser, void *commands) {
  if (parser->command_pos >= 7)
    return -1;
  parser->command_pos++;
  parser->jump[parser->command_pos] = commands;
  parser->jump2[parser->command_pos] = NULL;
  return parser->command_pos;
}

// FUNCTION: LEGOBATMAN 0x006d3f00
i32 NuFParPushComCTX(NUFPAR *parser, void *commands) {
  if (parser->command_pos >= 7)
    return -1;
  parser->command_pos++;
  parser->jump[parser->command_pos] = commands;
  parser->jump2[parser->command_pos] = NULL;
  return parser->command_pos;
}

// FUNCTION: LEGOBATMAN 0x006d3f40
i32 NuFParPushCom2(NUFPAR *parser, void *commands, void *commands2) {
  if (parser->command_pos >= 7)
    return -1;
  parser->command_pos++;
  parser->jump[parser->command_pos] = commands;
  parser->jump2[parser->command_pos] = commands2;
  return parser->command_pos;
}

// FUNCTION: LEGOBATMAN 0x006d3f80
i32 NuFParPushComCTX2(NUFPAR *parser, void *commands, void *commands2) {
  if (parser->command_pos >= 7)
    return -1;
  parser->command_pos++;
  parser->jump[parser->command_pos] = commands;
  parser->jump2[parser->command_pos] = commands2;
  return parser->command_pos;
}

// FUNCTION: LEGOBATMAN 0x006d3fc0
void NuFParPopCom(NUFPAR *parser) {
  if (parser->command_pos >= 0)
    parser->command_pos--;
}

// FUNCTION: LEGOBATMAN 0x006d3fe0
nufpcomfn *NuFParSetInterpreterErrorHandler(nufpcomfn *fn) {
  nufpcomfn *old = fnInterpreterError;
  fnInterpreterError = fn;
  return old;
}

// FUNCTION: LEGOBATMAN 0x006d3ff0
void NuFParInit(i32 max_count, i32 buffer_size) {
  fpars = _fpars;
  memset(fpars, 0, sizeof(_fpars));
  fparbuffers = _fparbuffers;
}

// saga nu2api/nufile/nufpar.cpp with NuFParInit written in; not static here
// (NuFParCreate in the next TU calls it).
// FUNCTION: LEGOBATMAN 0x006d4020
NUFPAR *NuAllocFPar() {
  NUFPAR *list = fpars;
  if (list == NULL) {
    list = _fpars;
    fpars = list;
    memset(list, 0, 4 * sizeof(NUFPAR));
    fparbuffers = _fparbuffers;
  }

  for (i32 i = 0; i < 4; i++) {
    if (list[i].file_buf == NULL) {
      list += i;
      memset(list, 0, sizeof(NUFPAR));
      list->file_buf = &fparbuffers[i * 0x1000];
      memset(list->file_buf, 0, 0x1000);
      return list;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006d40b0
static void NuFreeFPar(NUFPAR *parser) { parser->file_buf = NULL; }

// from saga nu2api/nufile/nufpar.cpp
// FUNCTION: LEGOBATMAN 0x006d40c0
void NuFParClose(NUFPAR *parser) { NuFreeFPar(parser); }

// FUNCTION: LEGOBATMAN 0x006da710
int NuFParGetWordW(NUFPAR *parser) {
  unsigned short *line = (unsigned short *)parser->line_buf;
  unsigned short *word = (unsigned short *)parser->word_buf;
  int len = 0;
  int in_quoted_text = 0;
  unsigned short c;

  old_line_pos = parser->line_pos;
  while (line[CLAMP_WIDE_LINE(parser->line_pos)] != 0) {
    c = line[parser->line_pos];
    if (parser->separator_tokens != NULL && !in_quoted_text) {
      if (NuStrChr((char *)parser->separator_tokens, c) != NULL) {
        if (len == 0) {
          word[len] = c;
          len++;
          parser->line_pos++;
        }
        word[CLAMP_WIDE_WORD(len)] = '\0';
        return len;
      }
    }
    if (parser->separator_list != NULL && !in_quoted_text) {
      if (NuStrChr((char *)parser->separator_list, c) != NULL)
        c = ' ';
    }
    switch (c & 0xff) {
    case ' ':
    case ',':
    case '\t':
      if (!in_quoted_text) {
        if (len != 0) {
          word[CLAMP_WIDE_WORD(len)] = '\0';
          return len;
        }
        break;
      }
    default:
      if (c == '"') {
        if (in_quoted_text && line[parser->line_pos + 1] == '"') {
          word[CLAMP_WIDE_WORD(len)] = c;
          len++;
          parser->line_pos++;
        } else {
          in_quoted_text = 1 - in_quoted_text;
        }
      } else {
        word[CLAMP_WIDE_WORD(len)] = c;
        len++;
      }
      break;
    }
    parser->line_pos++;
  }
  word[CLAMP_WIDE_WORD(len)] = '\0';
  return len;
}

// FUNCTION: LEGOBATMAN 0x006da8d0
int NuFParGetWord(NUFPAR *parser) {
  int len;
  int in_quoted_text;
  int found_quotes = 0;

  if (parser->is_utf16)
    return NuFParGetWordW(parser);
  len = 0;
  in_quoted_text = 0;
  old_line_pos = parser->line_pos;
  while (parser->line_buf[CLAMP_LINE(parser->line_pos)] != 0) {
    char c = parser->line_buf[parser->line_pos];

    if (parser->separator_tokens != NULL && !in_quoted_text) {
      if (NuStrChr((char *)parser->separator_tokens, c) != NULL) {
        if (len == 0) {
          parser->word_buf[len] = c;
          len++;
          parser->line_pos++;
        }
        parser->word_buf[CLAMP_WORD(len)] = '\0';
        return len;
      }
    }
    if (parser->separator_list != NULL && !in_quoted_text) {
      if (NuStrChr((char *)parser->separator_list, c) != NULL)
        c = ' ';
    }
    switch (c) {
    case ' ':
    case ',':
    case '\t':
      if (!in_quoted_text) {
        if (len != 0) {
          parser->word_buf[CLAMP_WORD(len)] = '\0';
          return len;
        }
        break;
      }
    default:
      if (c == '"') {
        if (in_quoted_text && len == 0) {
          parser->word_buf[0] = ' ';
          len = 1;
        }
        in_quoted_text = 1 - in_quoted_text;
        found_quotes = 1;
      } else {
        parser->word_buf[CLAMP_WORD(len)] = c;
        len++;
      }
      break;
    }
    parser->line_pos++;
    if (found_quotes && in_quoted_text == 0 && len == 0)
      break;
  }
  parser->word_buf[CLAMP_WORD(len)] = '\0';
  return len;
}

// FUNCTION: LEGOBATMAN 0x006daa40
f32 NuFParGetFloat(NUFPAR *parser) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16) {
    NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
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

// FUNCTION: LEGOBATMAN 0x006daae0
void NuFParGetOptionalFloat(NUFPAR *parser, f32 *value) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16) {
    NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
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
    NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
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

// FUNCTION: LEGOBATMAN 0x006dd060
i32 NuFParGetInt(NUFPAR *parser) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16) {
    NuUnicodeToAscii(buf, (u16 *)parser->word_buf);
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

// FUNCTION: LEGOBATMAN 0x006dd150
int NuFParGetIntRDP(NUFPAR *parser) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16)
    NuUnicodeToAscii(buf, (unsigned short *)parser->word_buf);
  else
    NuStrCpy(buf, parser->word_buf);
  if (buf[0] != '\0')
    return NuRDPI(buf);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dd210
float NuFParGetFloatRDP(NUFPAR *parser) {
  char buf[64];

  NuFParGetWord(parser);
  if (parser->is_utf16)
    NuUnicodeToAscii(buf, (unsigned short *)parser->word_buf);
  else
    NuStrCpy(buf, parser->word_buf);
  if (buf[0] != '\0')
    return NuRDPF(buf);
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x006dd2d0
i32 NuFParInterpretWord(NUFPAR *parser) {
  char buffer[64];
  i32 index;
  NUFPCOMJMP *commands;

  if (parser->is_utf16 != 0) {
    NuUnicodeToAscii(buffer, (u16 *)parser->word_buf);
  } else {
    NuStrCpy(buffer, parser->word_buf);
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
    NuUnicodeToAscii(buffer, (u16 *)parser->word_buf);
  } else {
    NuStrCpy(buffer, parser->word_buf);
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

// FUNCTION: LEGOBATMAN 0x006dd570
void NuFParSuspend(NUFPAR *parser) {
  if (parser->file_handle >= 0x400 && parser->file_handle < 0x800)
    return;
  if (parser->file_name[0] == '\0' || parser->file_handle == 0)
    Unk006d24b0();
  NuFileClose(parser->file_handle);
  parser->file_handle = 0;
}

// FUNCTION: LEGOBATMAN 0x006dd5b0
void NuFParDestroy(nufpar_s *p_) {
  NuPadUnk006dd5b0 *p = (NuPadUnk006dd5b0 *)p_;
  p->a = 0;
  NuFileClose(p->b);
}

// FUNCTION: LEGOBATMAN 0x006ddb90
void NuFParResume(NUFPAR *parser) {
  if (parser->file_handle >= 0x400 && parser->file_handle < 0x800)
    return;
  if (parser->file_name[0] == '\0')
    Unk006d24b0();
  parser->file_handle = NuFileOpen(parser->file_name, 0);
  if (parser->file_handle == 0)
    Unk006d24b0();
  NuFileSeek(parser->file_handle, parser->char_pos, 0);
  parser->buf_end = parser->char_pos - 1;
}

// FUNCTION: LEGOBATMAN 0x006df630
char NuGetChar(NUFPAR *parser) {
  char c;
  int len;
  int read_to = parser->buf_end >= 0 ? parser->buf_end : 0;

  if (parser->char_pos > parser->buf_end) {
    if (parser->buf_end < parser->size) {
      len = NuFileRead(parser->file_handle, parser->file_buf,
                       parser->size - read_to <= 0x1000 ? parser->size - read_to
                                                        : 0x1000);
      parser->buf_start = parser->buf_end + 1;
      parser->buf_end += len;
    } else {
      return '\0';
    }
    if (len == 0)
      return '\0';
  }
  c = parser->file_buf[parser->char_pos - parser->buf_start];
  parser->char_pos++;
  return c;
}

// FUNCTION: LEGOBATMAN 0x006df6c0
unsigned short NuGetWChar(NUFPAR *parser) {
  unsigned char lo;
  unsigned char hi;
  unsigned short c;

  lo = NuGetChar(parser);
  hi = NuGetChar(parser);
  c = lo + (hi << 8);
  return c;
}

// FUNCTION: LEGOBATMAN 0x006df6f0
int NuFParGetLineW(NUFPAR *parser) {
  unsigned short c;
  int len;
  unsigned short *line;
  int at_end_of_line;
  int is_done;
  int in_quoted_text;

  in_quoted_text = 0;
  line = (unsigned short *)parser->line_buf;
  len = 0;
  parser->line_pos = 0;
  parser->line_num++;
  is_done = 0;

  do {
    c = NuGetWChar(parser);
    switch (c) {
    case '\r':
      NuGetWChar(parser);
    case '\n':
      if (len == 0 || !is_done) {
        parser->line_num++;
        is_done = 0;
        break;
      }
    case '\0':
      line[len] = '\0';
      return len;
    case '"':
      in_quoted_text = 1 - in_quoted_text;
      is_done = 1;
      line[len & ((parser->word_buf_size >> 1) - 1)] = c;
      len++;
      break;
    case ';':
      if (!in_quoted_text) {
        if (len == 0 || !is_done) {
          at_end_of_line = 0;
          do {
            c = NuGetWChar(parser);
            switch (c) {
            case '\r':
              NuGetWChar(parser);
            case '\n':
            case '\0':
              at_end_of_line = 1;
              break;
            default:
              break;
            }
          } while (!at_end_of_line);
          len = 0;
          parser->line_pos = 0;
          parser->line_num++;
          is_done = 0;
        } else {
          do {
            c = NuGetWChar(parser);
            switch (c) {
            case '\r':
              NuGetWChar(parser);
            case '\n':
            case '\0':
              line[len] = '\0';
              return len;
            default:
              break;
            }
          } while (1);
          return len;
        }
        break;
      }
    default:
      is_done = 1;
    case '\t':
    case ' ':
      line[len & ((parser->word_buf_size >> 1) - 1)] = c;
      len++;
      break;
    }
  } while (1);
}

// FUNCTION: LEGOBATMAN 0x006df910
int NuFParGetLine(NUFPAR *parser) {
  char c;
  int len;
  int at_end_of_line;
  int is_done;
  int in_quoted_text;

  in_quoted_text = 0;
  if (parser->is_utf16)
    return NuFParGetLineW(parser);
  len = 0;
  parser->line_pos = 0;
  parser->line_num++;
  is_done = 0;

  do {
    c = NuGetChar(parser);
    switch (c) {
    case '\r':
      NuGetChar(parser);
    case '\n':
      if (len == 0 || !is_done) {
        parser->line_num++;
        is_done = 0;
        break;
      }
    case '\0':
      parser->line_buf[len] = '\0';
      return len;
    case '"':
      in_quoted_text = 1 - in_quoted_text;
      is_done = 1;
      parser->line_buf[len & (parser->line_buf_size - 1)] = c;
      len++;
      break;
    case ';':
      if (!in_quoted_text) {
        if (len == 0 || !is_done) {
          at_end_of_line = 0;
          do {
            c = NuGetChar(parser);
            switch (c) {
            case '\r':
              NuGetChar(parser);
            case '\n':
            case '\0':
              at_end_of_line = 1;
              break;
            default:
              break;
            }
          } while (!at_end_of_line);
          len = 0;
          parser->line_pos = 0;
          parser->line_num++;
          is_done = 0;
        } else {
          do {
            c = NuGetChar(parser);
            switch (c) {
            case '\r':
              NuGetChar(parser);
            case '\n':
            case '\0':
              parser->line_buf[len] = '\0';
              return len;
            default:
              break;
            }
          } while (1);
          return len;
        }
        break;
      }
    default:
      is_done = 1;
    case '\t':
    case ' ':
      parser->line_buf[len & (parser->line_buf_size - 1)] = c;
      len++;
      break;
    }
  } while (1);
}

// FUNCTION: LEGOBATMAN 0x006dfab0
NUFPAR *NuFParOpen(int file_handle) {
  NUFPAR *parser = NuAllocFPar();
  if (parser != 0) {
    parser->file_handle = file_handle;
    parser->buf_end = -1;
    parser->line_num = -1;
    parser->command_pos = -1;
    parser->separator_list = 0;
    parser->separator_tokens = 0;
    parser->line_buf = parser->line_buf_store;
    parser->word_buf = parser->word_buf_store;
    parser->line_buf_size = 0x400;
    parser->word_buf_size = 0x400;

    unsigned short first = 0;
    NuFileRead(file_handle, &first, 2);
    parser->is_utf16 = 0;
    parser->is_utf8 = 0;

    unsigned char next;
    if (first == 0xfffe) {
      parser->is_utf16 = 2;
    } else if (first == 0xfeff) {
      parser->is_utf16 = 1;
    } else if (first == 0xbbef) {
      next = NuFileReadUnsignedChar(file_handle);
      if (next == 0xbf)
        parser->is_utf8 = 1;
    } else if (first == 0xefbb) {
      next = NuFileReadUnsignedChar(file_handle);
      if (next == 0xbf)
        parser->is_utf8 = 2;
    }
    if (parser->is_utf16 == 0 && parser->is_utf8 == 0)
      NuFileSeek(file_handle, 0, 0);
    parser->size = (int)NuFileOpenSize(file_handle);
  }
  return parser;
}

// FUNCTION: LEGOBATMAN 0x006dfbc0
NUFPAR *NuFParCreate(char *filename) {
  int file_handle;

  if (NuFileExists(filename)) {
    file_handle = NuFileOpen(filename, 0);
    if (file_handle != 0) {
      NUFPAR *parser = NuFParOpen(file_handle);
      if (parser != 0) {
        NuStrCpy(parser->file_name, filename);
        return parser;
      }
      NuFileClose(file_handle);
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dfc20
NUFPAR *NuFParCreateGivenFH(char *filename, int file_handle) {
  if (file_handle != 0) {
    NUFPAR *parser = NuFParOpen(file_handle);
    if (parser != 0) {
      NuStrCpy(parser->file_name, filename);
      return parser;
    }
    NuFileClose(file_handle);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dfc60
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize) {
  if (bufferSize != 0 && buffer != 0) {
    i32 file_handle = NuMemFileOpen(buffer, bufferSize, 0);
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
