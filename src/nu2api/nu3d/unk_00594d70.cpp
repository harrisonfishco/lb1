// nu2api/nu3d/unk_00594d70.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

// GLOBAL: LEGOBATMAN 0x00a946a0
static i32 g_unk00a946a0 = 0;
// GLOBAL: LEGOBATMAN 0x00a946a4
f32 g_unk00a946a4 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a946a8
static f32 *g_unk00a946a8 = 0;
// GLOBAL: LEGOBATMAN 0x00a946ac
f32 *g_unk00a946ac = 0;
// GLOBAL: LEGOBATMAN 0x00a946b0
i32 g_unk00a946b0 = 0;

int NuStrCpy(char *dst, const char *src);
int NuStrLen(const char *s);

// FUNCTION: LEGOBATMAN 0x00594d70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00594d70(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x00594d90
static __declspec(noinline) char *Unk_00594d90(char **pos, const char *s) {
  int len = NuStrLen(s);
  char *dst = *pos;
  *pos = dst + len + 1;
  NuStrCpy(dst, s);
  return dst;
}

// Keeps Unk_00594d90 alive and static until its caller is in this file.
void Unk_InlineUser_00594d90(char **pos, const char *a, const char *b,
                             char **out) {
  out[0] = Unk_00594d90(pos, a);
  out[1] = Unk_00594d90(pos, b);
}
void Unk_00711090(i32 a);

struct SubParser00594dc0 {
  char pad0[0x90c];
  char *line;
  char *word;
};
struct SubEntry00594dc0 {
  f32 time;
  char *text;
};
struct SubPos00594dc0 {
  i32 v[5];
};
struct nufpar_s *NuFParCreate(char *filename);
void NuFParGetPos(struct nufpar_s *parser, struct nufparpos_s *position);
void NuFParSetPos(struct nufpar_s *parser, struct nufparpos_s *position);
int NuFParGetLine(struct nufpar_s *parser);
int NuFParGetWord(struct nufpar_s *parser);
float NuFParGetFloatRDP(struct nufpar_s *parser);
struct nufpar_s;
void NuFParDestroy(nufpar_s *p);
int NuStrICmp(const char *a, const char *b);
int NuStrLen(const char *s);
int NuStrCpy(char *dst, const char *src);
u16 *NuStringTableGetByName(char *name);

// FUNCTION: LEGOBATMAN 0x00594dc0
void _NuFmvInitSubtitles(char *filename, VARIPTR *mem, VARIPTR mem_end,
                         u32 arg) {
  SubPos00594dc0 pos;
  i32 from_strings;
  g_unk00a946a4 = 0.0f;
  from_strings = 0;
  g_unk00a946b0 = arg;
  g_unk00a946a0 = 0;
  if (filename != 0) {
    SubParser00594dc0 *p = (SubParser00594dc0 *)NuFParCreate(filename);
    if (p != 0) {
      NuFParGetPos((nufpar_s *)p, (struct nufparpos_s *)&pos);
      NuFParGetLine((nufpar_s *)p);
      if (*p->line != 0) {
        NuFParGetWord((nufpar_s *)p);
        if (NuStrICmp("FROMSTRINGS", p->word) == 0) {
          from_strings = 1;
        } else {
          NuFParSetPos((nufpar_s *)p, (struct nufparpos_s *)&pos);
        }
      }
      SubEntry00594dc0 *e = (SubEntry00594dc0 *)mem_end.void_ptr - 1;
      NuFParGetLine((nufpar_s *)p);
      while (*p->line != 0) {
        e->time = NuFParGetFloatRDP((nufpar_s *)p);
        NuFParGetWord((nufpar_s *)p);
        if (from_strings != 0) {
          e->text = (char *)NuStringTableGetByName(p->word);
        } else {
          char *src = p->word;
          int len = NuStrLen(src);
          char *dst = mem->char_ptr;
          mem->char_ptr = dst + len + 1;
          NuStrCpy(dst, src);
          e->text = dst;
        }
        NuFParGetLine((nufpar_s *)p);
        g_unk00a946a0++;
        e--;
      }
      NuFParDestroy((nufpar_s *)p);
      i32 n = g_unk00a946a0;
      if (n != 0) {
        g_unk00a946a8 = (f32 *)((mem->addr + 3) & ~3u);
        mem->addr = ((mem->addr + 3) & ~3) + n * 8;
        SubEntry00594dc0 *dst = (SubEntry00594dc0 *)g_unk00a946a8;
        SubEntry00594dc0 *s = (SubEntry00594dc0 *)mem_end.void_ptr;
        for (i32 i = 0; i < n; i++) {
          s--;
          dst[i] = *s;
        }
        g_unk00a946ac = g_unk00a946a8;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00594f50
void FUN_00594f50(f32 dt) {
  if (g_unk00a946a0 == 0) {
    return;
  }
  Unk_00711090(g_unk00a946b0);
  if (dt <= 0.0f) {
    switch ((i32)nuapi.fps) {
    case 25:
    case 50:
      g_unk00a946a4 = (f32)(g_unk00a946a4 + (f64)0.04f);
      break;
    case 29:
    case 30:
    case 60:
      g_unk00a946a4 = (1.0f / 30.0f);
      break;
    }
  } else {
    g_unk00a946a4 += dt;
  }
  f32 *p = g_unk00a946ac;
  if (*p < g_unk00a946a4) {
    f32 v = *p;
    i32 cnt = g_unk00a946a0;
    f32 *base = g_unk00a946a8;
    i32 n = 0;
    while (*p == v) {
      p += 2;
      n++;
      if (p >= base + cnt * 2) {
        break;
      }
    }
    if (p < base + cnt * 2 && *p <= g_unk00a946a4) {
      // Both arms are p: the dead count of skipped entries stays only this way.
      g_unk00a946ac = n > 0 ? p : p;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00595070
void Unk_00595070(void) {}
