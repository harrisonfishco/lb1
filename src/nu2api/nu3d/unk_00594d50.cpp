// nu2api/nu3d/unk_00594d50.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

static i32 g_unk00a936a0 = 0;
f32 g_unk00a936a4 = 0.0f;
static f32 *g_unk00a936a8 = 0;
f32 *g_unk00a936ac = 0;
i32 g_unk00a936b0 = 0;

int NuStrCpy(char *dst, const char *src);
int NuStrLen(const char *s);

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

static char *Unk_00594d70(char **pos, const char *s) {
  int len = NuStrLen(s);
  char *dst = *pos;
  *pos = dst + len + 1;
  NuStrCpy(dst, s);
  return dst;
}

void Unk_00711060(i32 a);

struct SubParser00594da0 {
  char pad0[0x90c];
  char *line;
  char *word;
};
struct SubEntry00594da0 {
  f32 time;
  char *text;
};
struct SubPos00594da0 {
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

void _NuFmvInitSubtitles(char *filename, VARIPTR *mem, VARIPTR mem_end,
                         u32 arg) {
  SubPos00594da0 pos;
  i32 from_strings;
  g_unk00a936a4 = 0.0f;
  from_strings = 0;
  g_unk00a936b0 = arg;
  g_unk00a936a0 = 0;
  if (filename != 0) {
    SubParser00594da0 *p = (SubParser00594da0 *)NuFParCreate(filename);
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
      SubEntry00594da0 *e = (SubEntry00594da0 *)mem_end.void_ptr - 1;
      NuFParGetLine((nufpar_s *)p);
      while (*p->line != 0) {
        e->time = NuFParGetFloatRDP((nufpar_s *)p);
        NuFParGetWord((nufpar_s *)p);
        if (from_strings != 0) {
          e->text = (char *)NuStringTableGetByName(p->word);
        } else {
          e->text = Unk_00594d70(&mem->char_ptr, p->word);
        }
        NuFParGetLine((nufpar_s *)p);
        g_unk00a936a0++;
        e--;
      }
      NuFParDestroy((nufpar_s *)p);
      i32 n = g_unk00a936a0;
      if (n != 0) {
        g_unk00a936a8 = (f32 *)((mem->addr + 3) & ~3u);
        mem->addr = ((mem->addr + 3) & ~3) + n * 8;
        SubEntry00594da0 *dst = (SubEntry00594da0 *)g_unk00a936a8;
        SubEntry00594da0 *s = (SubEntry00594da0 *)mem_end.void_ptr;
        for (i32 i = 0; i < n; i++) {
          s--;
          dst[i] = *s;
        }
        g_unk00a936ac = g_unk00a936a8;
      }
    }
  }
}

void FUN_00594f30(f32 dt) {
  if (g_unk00a936a0 == 0) {
    return;
  }
  Unk_00711060(g_unk00a936b0);
  if (dt <= 0.0f) {
    switch ((i32)nuapi.fps) {
    case 25:
    case 50:
      g_unk00a936a4 = (f32)(g_unk00a936a4 + (f64)0.04f);
      break;
    case 29:
    case 30:
    case 60:
      g_unk00a936a4 = (1.0f / 30.0f);
      break;
    }
  } else {
    g_unk00a936a4 += dt;
  }
  f32 *p = g_unk00a936ac;
  if (*p < g_unk00a936a4) {
    f32 v = *p;
    i32 cnt = g_unk00a936a0;
    f32 *base = g_unk00a936a8;
    i32 n = 0;
    while (*p == v) {
      p += 2;
      n++;
      if (p >= base + cnt * 2) {
        break;
      }
    }
    if (p < base + cnt * 2 && *p <= g_unk00a936a4) {
      // Both arms are p: the dead count of skipped entries stays only this way.
      g_unk00a936ac = n > 0 ? p : p;
    }
  }
}

void Unk_00595050(void) {}
