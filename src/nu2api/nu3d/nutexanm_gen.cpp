// nu2api/nu3d/nutexanm_gen.cpp: certain range 0x00711580..0x00712030.
// Texture-animation script compiler: tokens from a NuParse stream become
// 16-bit opcodes in a program block.

#include "../../batman/pcsettings_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/nufile.h"
#include "../nucore/nustring.h"
#include "../nucore/nuthread.h"
#include "../nufile/nufpar.h"
#include "../numath/nufloat.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/nuvec4.h"
extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in,
                                      struct numtx_s *m);
#include "../numath/nutrig.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nurndrlibscene.h"
#include "nurndrstat.h"
#include "nuspecial.h"
#include "nutexanm.h"
#include <string.h>
// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "../numath/nuvec4.h"
#include "nucamera.h"
#include "nuhgobj_unk.h"

struct NuParse {
  unsigned char pad0[0x910];
  char *token;
  unsigned char pad1[0x91c - 0x914];
  int line;
};
// GLOBAL: LEGOBATMAN 0x009a6de0
typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;
void pftaBtex(NuParse *p);
void pftaEnd(NuParse *p);
void pftaGosub(NuParse *p);
void pftaGoto(NuParse *p);
void pftaLabel(NuParse *p);
void pftaOff(NuParse *p);
void pftaOn(NuParse *p);
void pftaRate(NuParse *p);
void pftaRepeat(NuParse *p);
void pftaRepend(NuParse *p);
void pftaRet(NuParse *p);
void pftaScriptMask(NuParse *p);
void pftaScriptname(NuParse *p);
void pftaTex(NuParse *p);
void pftaTexAdj(NuParse *p);
void pftaTexAdjR(NuParse *p);
void pftaTexR(NuParse *p);
void pftaUntiltex(NuParse *p);
void pftaWait(NuParse *p);
void pftaXDef(NuParse *p);
void pftaXRef(NuParse *p);
struct Unk73a000Material;

// GLOBAL: LEGOBATMAN 0x009a6dd8
u16 script_mask = 65535;
// GLOBAL: LEGOBATMAN 0x009a6ddc
i32 nutexanm_critical_section = -1;
// GLOBAL: LEGOBATMAN 0x009a6de0
NUFPCOMJMP g_texAnmComTab[] = {
    {"scriptmask", (void (*)(NUFPAR *))pftaScriptMask},
    {"tex", (void (*)(NUFPAR *))pftaTex},
    {"texr", (void (*)(NUFPAR *))pftaTexR},
    {"texadj", (void (*)(NUFPAR *))pftaTexAdj},
    {"texadjr", (void (*)(NUFPAR *))pftaTexAdjR},
    {"wait", (void (*)(NUFPAR *))pftaWait},
    {"rate", (void (*)(NUFPAR *))pftaRate},
    {"on", (void (*)(NUFPAR *))pftaOn},
    {"off", (void (*)(NUFPAR *))pftaOff},
    {"label", (void (*)(NUFPAR *))pftaLabel},
    {"goto", (void (*)(NUFPAR *))pftaGoto},
    {"btex", (void (*)(NUFPAR *))pftaBtex},
    {"gosub", (void (*)(NUFPAR *))pftaGosub},
    {"ret", (void (*)(NUFPAR *))pftaRet},
    {"repeat", (void (*)(NUFPAR *))pftaRepeat},
    {"repend", (void (*)(NUFPAR *))pftaRepend},
    {"untiltex", (void (*)(NUFPAR *))pftaUntiltex},
    {"end", (void (*)(NUFPAR *))pftaEnd},
    {"scriptname", (void (*)(NUFPAR *))pftaScriptname},
    {"xdef", (void (*)(NUFPAR *))pftaXDef},
    {"xref", (void (*)(NUFPAR *))pftaXRef},
    {0, 0},
};
// GLOBAL: LEGOBATMAN 0x009a6e90
i32 g_nuTexAnimUsePakFile = 1;
// GLOBAL: LEGOBATMAN 0x009a6e94
f32 global_windscale = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a6e98
f32 global_windspeed = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a6ea0
i32 g_unk009a6ea0 = 13;
// GLOBAL: LEGOBATMAN 0x009a6ea4
i32 g_nuTexAnmUnk009a6ea4 = 1;
// GLOBAL: LEGOBATMAN 0x009a6ea8
i32 g_unk009a6ea8 = 1;
// GLOBAL: LEGOBATMAN 0x009a6eac
i32 g_unk009a6eac = 1;
// GLOBAL: LEGOBATMAN 0x009a6eb0
extern "C" extern "C" i32 dump_state = -1;
// GLOBAL: LEGOBATMAN 0x009a6eb4
i32 OctreeDrawBounds = 1;
// GLOBAL: LEGOBATMAN 0x029f3f54
i32 g_unk029f3f54 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f60
i32 g_unk029f3f60 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f64
void *nurndr_forced_mtl = 0;
// GLOBAL: LEGOBATMAN 0x029f3f68
Unk73a000Material **nurndr_forced_mtl_table = 0;
// GLOBAL: LEGOBATMAN 0x029f3f6c
int nurndr_nforced_mtls = 0;
// GLOBAL: LEGOBATMAN 0x029f3f70
i32 g_unk029f3f70 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f74
i32 PS2_REZ_W = 0;
// GLOBAL: LEGOBATMAN 0x029f3f78
i32 PS2_REZ_H = 0;
// GLOBAL: LEGOBATMAN 0x029f3f7c
f32 g_unk029f3f7c = 0.0f;
// GLOBAL: LEGOBATMAN 0x029f3f80
i32 g_unk029f3f80 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f84
i32 g_unk029f3f84 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f88
i32 g_unk029f3f88 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f8c
i32 g_unk029f3f8c = 0;
// GLOBAL: LEGOBATMAN 0x029f3f90
i32 g_nuRndrUnk029f3f90 = 0;
// GLOBAL: LEGOBATMAN 0x029f3f9c
i32 NuRndrDoingScreenGrab = 0;
// GLOBAL: LEGOBATMAN 0x029f3fa8
i32 do_octree = 0;

// Not yet named (nucore).
extern "C" void *NuMemAllocFn(int size, const char *file, int line);
struct nufpar_s;
i32 NuFParGetWord(nufpar_s *parser);
i32 NuFParGetInt(NUFPAR *parser);
int NuStrICmp(const char *a, const char *b);
int NuStrCpy(char *dst, const char *src);
struct NuTexAnmProg {
  int f0;
  int f4;
  char name[0x20];       // 0x08
  int onSignal[0x20];    // 0x28
  int offSignal[0x20];   // 0xa8
  unsigned int onMask;   // 0x128
  unsigned int offMask;  // 0x12c
  short labelName[0x20]; // 0x130
  short labelOp[0x20];
  int numLabels;
  short numOps;
  short pad1;
  unsigned short mask; // 0x1b8
  short ops[1];
};

struct NuTexAnm {
  int f0;
  int f4;
  unsigned char pad0[0x88 - 8];
  int f88;
  unsigned char pad1[0xcc - 0x8c];
  int fcc;
  int fd0;
  int fd4;
  int fd8;
  int fdc;
  int fe0;
  int fe4;
  int flags;
};

// GLOBAL: LEGOBATMAN 0x029f1888
extern NuTexAnmProg *g_texAnmProg;
// GLOBAL: LEGOBATMAN 0x029edc70
extern int g_texAnmNumNames;
// GLOBAL: LEGOBATMAN 0x029f2e50
extern char g_texAnmNames[0x40][0x15];
// GLOBAL: LEGOBATMAN 0x029e3adc
extern int g_texAnmNumVars;
// GLOBAL: LEGOBATMAN 0x029de428
extern char g_texAnmVars[0x100][0x15];
// GLOBAL: LEGOBATMAN 0x029e3b20
extern int g_texAnmNameOp[0x40];

// Line number of the allocation in TT's file is 564; it is an immediate.
// from saga-pc nu2api/nu3d_includes.cpp
// GLOBAL: LEGOBATMAN 0x029f2b30
extern NURNDRLIBSCENE currentScene;

// FUNCTION: LEGOBATMAN 0x00711580
NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4) {
  NuTexAnm *anm;
  if (heap != NULL) {
    *heap = (*heap + 3) & ~3u;
    anm = (NuTexAnm *)*heap;
    *heap += sizeof(NuTexAnm);
  } else {
    anm = (NuTexAnm *)NuMemAllocFn(
        sizeof(NuTexAnm), SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 564);
  }
  if (anm != NULL) {
    anm->f0 = p4;
    anm->f4 = 0;
    anm->f88 = 0;
    anm->fcc = 0;
    anm->fd0 = 0;
    anm->fd4 = 0;
    anm->fd8 = 0;
    anm->fdc = p2;
    anm->fe0 = p3;
    anm->fe4 = 0;
    if (heap != NULL) {
      anm->flags &= ~1u;
    } else {
      anm->flags |= 1;
    }
  }
  return anm;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00711620
void NuTexAnimEnvReset(NuTexAnm *anm) {
  if (anm != NULL) {
    anm->f4 = 0;
    anm->f88 = 0;
    anm->fcc = 0;
    anm->fd0 = 0;
    anm->fd4 = 0;
    anm->fd8 = 0;
    anm->fe4 = 0;
  }
}

// The condition is the operator index ParGetCC returns.
// FUNCTION: LEGOBATMAN 0x00711660
static i32 EvalVars(i32 condition, i32 texture, i32 value) {
  switch (condition) {
  case 0:
    if (texture == value) {
      return 1;
    }
    break;
  case 1:
    if (texture < value) {
      return 1;
    }
    break;
  case 2:
    if (texture > value) {
      return 1;
    }
    break;
  case 3:
    if (texture <= value) {
      return 1;
    }
    break;
  case 4:
    if (texture >= value) {
      return 1;
    }
    break;
  case 5:
    if (texture != value) {
      return 1;
    }
    break;
  }
  return 0;
}

// 0 '=', 1 '<', 2 '>', 3 '<=', 4 '>=', 5 '!=' or '<>'.
// FUNCTION: LEGOBATMAN 0x007116d0
static int ParGetCC(NuParse *p) {
  char *t;
  NuFParGetWord((nufpar_s *)p);
  t = p->token;
  switch (t[0]) {
  case '<':
    switch (t[1]) {
    case '=':
      return 3;
    case '>':
      goto not_equal;
    }
    return 1;
  case '>':
    return t[1] == '=' ? 4 : 2;
  case '!':
  not_equal:
    return 5;
  case '=':
    return 0;
  default:
    NuErrorUnk006fceb0(t, p->line);
    return 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00711770
int LabTabFind(char *name) {
  int i;
  if (strlen(name) >= 0x15)
    name[0x14] = 0;
  for (i = 0; i < g_texAnmNumNames; i++) {
    if (NuStrICmp(g_texAnmNames[i], name) == 0)
      return i;
  }
  if (g_texAnmNumNames >= 0x40)
    NuErrorUnk006fceb0();
  NuStrCpy(g_texAnmNames[g_texAnmNumNames++], name);
  return g_texAnmNumNames - 1;
}

// FUNCTION: LEGOBATMAN 0x00711800
int XDefLabTabFind(char *name) {
  int i;
  if (strlen(name) >= 0x15)
    name[0x14] = 0;
  for (i = 0; i < g_texAnmNumVars; i++) {
    if (NuStrICmp(g_texAnmVars[i], name) == 0)
      return i;
  }
  if (g_texAnmNumVars >= 0x100)
    NuErrorUnk006fceb0();
  NuStrCpy(g_texAnmVars[g_texAnmNumVars++], name);
  return g_texAnmNumVars - 1;
}

// FUNCTION: LEGOBATMAN 0x00711890
void pftaScriptMask(NuParse *p) {
  g_texAnmProg->mask = (unsigned short)NuFParGetInt((nufpar_s *)p);
}

// FUNCTION: LEGOBATMAN 0x007118b0
void pftaTex(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0;
  prog->ops[prog->numOps++] = (short)a;
}

// FUNCTION: LEGOBATMAN 0x00711900
void pftaTexR(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 1;
  prog->ops[prog->numOps++] = (short)a;
}

// FUNCTION: LEGOBATMAN 0x00711950
void pftaTexAdj(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  int c = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 2;
  prog->ops[prog->numOps++] = (short)a;
  prog->ops[prog->numOps++] = (short)b;
  prog->ops[prog->numOps++] = (short)c;
}

// FUNCTION: LEGOBATMAN 0x007119f0
void pftaTexAdjR(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  int c = NuFParGetInt((nufpar_s *)p);
  int d = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 3;
  prog->ops[prog->numOps++] = (short)a;
  prog->ops[prog->numOps++] = (short)b;
  prog->ops[prog->numOps++] = (short)c;
  prog->ops[prog->numOps++] = (short)d;
}

// FUNCTION: LEGOBATMAN 0x00711ab0
void pftaWait(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 4;
  prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
  prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOBATMAN 0x00711b50
void pftaRate(NuParse *p) {
  int a = NuFParGetInt((nufpar_s *)p);
  int b = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 7;
  prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
  prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOBATMAN 0x00711bf0
void pftaOn(NuParse *p) {
  int signal = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->onSignal[signal] = prog->numOps;
  prog->onMask |= 1 << signal;
}

// FUNCTION: LEGOBATMAN 0x00711c20
void pftaOff(NuParse *p) {
  int signal = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->offSignal[signal] = prog->numOps;
  prog->offMask |= 1 << signal;
}

// FUNCTION: LEGOBATMAN 0x00711c60
void pftaLabel(NuParse *p) {
  int name;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  g_texAnmNameOp[name] = g_texAnmProg->numOps;
}

// FUNCTION: LEGOBATMAN 0x00711c90
void pftaXDef(NuParse *p) {
  int var;
  NuTexAnmProg *prog;
  NuFParGetWord((nufpar_s *)p);
  var = XDefLabTabFind(p->token);
  prog = g_texAnmProg;
  prog->labelName[prog->numLabels] = (short)var;
  prog->labelOp[prog->numLabels] = prog->numOps;
  prog->numLabels++;
}

// FUNCTION: LEGOBATMAN 0x00711ce0
void pftaGoto(NuParse *p) {
  int name;
  NuTexAnmProg *prog;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 9;
  prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711d40
void pftaXRef(NuParse *p) {
  int var;
  NuTexAnmProg *prog;
  NuFParGetWord((nufpar_s *)p);
  var = XDefLabTabFind(p->token);
  prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0x11;
  prog->ops[prog->numOps++] = (short)var;
}

// FUNCTION: LEGOBATMAN 0x00711da0
void pftaBtex(NuParse *p) {
  int op = ParGetCC(p);
  int value = NuFParGetInt((nufpar_s *)p);
  int name;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xb;
  prog->ops[prog->numOps++] = (short)op;
  prog->ops[prog->numOps++] = (short)value;
  prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711e40
void pftaGosub(NuParse *p) {
  int name;
  NuTexAnmProg *prog;
  NuFParGetWord((nufpar_s *)p);
  name = LabTabFind(p->token);
  prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xa;
  prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOBATMAN 0x00711ea0
void pftaRet(NuParse *p) {
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xc;
}

// FUNCTION: LEGOBATMAN 0x00711ec0
void pftaRepeat(NuParse *p) {
  int count = NuFParGetInt((nufpar_s *)p);
  if (count == 0)
    count = 0x7fffffff;
  int b = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xd;
  prog->ops[prog->numOps++] = (short)count;
  prog->ops[prog->numOps++] = (short)b;
}

// FUNCTION: LEGOBATMAN 0x00711f40
void pftaRepend(NuParse *p) {
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xe;
}

// FUNCTION: LEGOBATMAN 0x00711f60
void pftaUntiltex(NuParse *p) {
  int op = ParGetCC(p);
  int value = NuFParGetInt((nufpar_s *)p);
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0xf;
  prog->ops[prog->numOps++] = (short)op;
  prog->ops[prog->numOps++] = (short)value;
}

// FUNCTION: LEGOBATMAN 0x00711fd0
void pftaEnd(NuParse *p) {
  NuTexAnmProg *prog = g_texAnmProg;
  prog->ops[prog->numOps++] = 0x10;
}

// FUNCTION: LEGOBATMAN 0x00711ff0
void pftaScriptname(NuParse *p) {
  char *dst;
  NuFParGetWord((nufpar_s *)p);
  dst = g_texAnmProg->name;
  p->token[0x20] = 0;
  strcpy(dst, p->token);
}

// Not yet named (nufpar / numemblk ranges); saga names in comments.
NUFPAR *NuFParOpen(int file_handle);               // NuFParOpen
i32 NuFParPushCom(NUFPAR *parser, void *commands); // NuFParPushCom
int NuFParGetLine(NUFPAR *parser);                 // NuFParGetLine
i32 NuFParInterpretWord(NUFPAR *parser);           // NuFParInterpretWord
void NuFParClose(NUFPAR *parser);                  // NuFParClose
void NuTexAnimProgInit(struct TEXTURE_ANIM_PROGRAM *program);
void NuTexAnimProgAssembleEnd(struct TEXTURE_ANIM_PROGRAM *program);
// FUNCTION: LEGOBATMAN 0x00712030
NuTexAnmProg *NuTexAnimProgParseFile(int file, VARIPTR *buffer, VARIPTR end,
                                     int p4) {
  NuTexAnmProg *prog;
  NuTexAnmProg *head;
  NuParse *p;
  i32 len;
  NuTexAnmProg *result;
  if (buffer != NULL) {
    prog = (NuTexAnmProg *)((buffer->addr + 3) & ~3u);
  } else {
    prog = (NuTexAnmProg *)NuMemAllocFn(
        1024, SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 978);
    end.addr = (u32)prog + 1023;
  }
  memset(g_texAnmNames, 0, sizeof(g_texAnmNames));
  g_texAnmNumNames = 0;
  result = NULL;
  p = (NuParse *)NuFParOpen(file);
  if (p != NULL) {
    NuFParPushCom((nufpar_s *)p, g_texAnmComTab);
    if ((u32)(prog + 1) >= end.addr) {
      NuErrorUnk006fceb0();
    }
    NuTexAnimProgInit((struct TEXTURE_ANIM_PROGRAM *)prog);
    g_texAnmProg = prog;
    while (NuFParGetLine((nufpar_s *)p) != 0) {
      len = NuFParGetWord((nufpar_s *)p);
      if (len != 0 && NuFParInterpretWord((nufpar_s *)p) == 0 &&
          p->token[0] != 0 && p->token[len - 1] == ':') {
        i32 label;
        p->token[len - 1] = 0;
        label = LabTabFind(p->token);
        g_texAnmNameOp[label] = g_texAnmProg->numOps;
      }
      if ((u32)(prog->ops + prog->numOps) >= end.addr) {
        NuErrorUnk006fceb0();
      }
    }
    if (buffer != NULL) {
      buffer->addr = (u32)(prog->ops + prog->numOps);
    }
    NuFParClose((nufpar_s *)p);
    NuTexAnimProgAssembleEnd((struct TEXTURE_ANIM_PROGRAM *)prog);
    head = g_texAnmProgs;
    prog->f0 = (int)head;
    if (head != NULL) {
      head->f4 = (int)prog;
    }
    prog->f4 = 0;
    g_texAnmProgs = prog;
    result = prog;
  }
  return result;
}

void RndrStateSetReflection(i32 reflection);

// GLOBAL: LEGOBATMAN 0x029f3f20
extern i32 g_unk029f3f20;

// GLOBAL: LEGOBATMAN 0x029f3d1c
extern "C" u16 nta_script_mask;

// GLOBAL: LEGOBATMAN 0x029e3c20
extern "C" i32 nta_iframetime;

// FUNCTION: LEGOBATMAN 0x007121a0
NuTexAnmProg *NuTexAnimProgReadScript(char *path, VARIPTR *buffer, VARIPTR end,
                                      i32 fps) {
  NuTexAnmProg *program = 0;
  int file = NuFileOpen(path, 0);
  if (file != 0) {
    program = NuTexAnimProgParseFile(file, buffer, end, fps);
    NuFileClose(file);
  }
  return program;
}

__int64 NuFileSize(char *filepath);
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                    i32 alignment);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr,
                         i32 *size);
int NuMemFileOpen(void *buf, int buf_size, int mode);
char *NuStrRChr(char *s, char c);
nufpar_s *NuFParOpen(i32 file_handle);
NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(nufpar_s *parser);
i32 NuFParGetWord(nufpar_s *parser);
void NuFParClose(nufpar_s *parser);
struct NuPadUnk006dd5b0;
void NuFParDestroy(nufpar_s *p); // NuFParDestroy
// FUNCTION: LEGOBATMAN 0x007121e0
// from saga-pc nu2api/nu3d_includes.cpp (NuTexAnimProgReadCFG)
i32 NuTexAnimProgReadCFG(char *path, VARIPTR *buffer, VARIPTR end) {
  VARIPTR cursor;
  if (g_nuTexAnimUsePakFile != 0) {
    char filename[128];
    NuStrCpy(filename, path);
    char *extension = NuStrRChr(filename, '.');
    if (extension != NULL) {
      *extension = '\0';
    }
    NuStrCat(filename, ".pak");
    i32 size = (i32)NuFileSize(filename);
    if (size == -1 || size == 0) {
      return -1;
    }
    VARIPTR list;
    list.addr = (end.addr - size) & ~15;
    cursor = list;
    void *pak = NuFilePakLoad(filename, &cursor, end, 16);
    if (pak != NULL) {
      char *name = NuStrRChr(path, '/');
      if (name == NULL) {
        name = NuStrRChr(path, '\\');
      }
      name = name == NULL ? path : name + 1;
      NuStrCpy(filename, name);
      extension = NuStrRChr(filename, '.');
      if (extension != NULL) {
        *extension = '\0';
      }
      NuStrCat(filename, ".cfg");

      i32 item = NuFilePakGetItem(pak, filename);
      if (item == 0) {
        extension = NuStrRChr(filename, '.');
        if (extension != NULL) {
          *extension = '\0';
        }
        NuStrCat(filename, ".txt");
        item = NuFilePakGetItem(pak, filename);
        if (item == 0) {
          NuErrorUnk006fceb0(filename);
        }
      }
      void *data;
      NuFilePakGetItemInfo(pak, item, &data, &size);
      int file = NuMemFileOpen(data, size, 0);
      if (file != 0) {
        NUFPAR *parser = NuFParOpen(file);
        if (parser != NULL) {
          *--list.char_ptr = '\0';
          while (NuFParGetLine(parser)) {
            NuFParGetWord(parser);
            if (*parser->word_buf == '\0') {
              NuErrorUnk006fceb0(parser->line_num);
            }
            name = NuStrRChr(parser->word_buf, '/');
            if (name == NULL) {
              name = NuStrRChr(parser->word_buf, '\\');
            }
            name = name == NULL ? parser->word_buf : name + 1;
            list.char_ptr -= NuStrLen(name) + 1;
            NuStrCpy(list.char_ptr, name);
          }
          NuFParClose(parser);
        }
        NuFileClose(file);
      }
      for (cursor = list; *cursor.char_ptr != '\0';
           cursor.char_ptr += NuStrLen(cursor.char_ptr) + 1) {
        item = NuFilePakGetItem(pak, cursor.char_ptr);
        if (item != 0) {
          NuFilePakGetItemInfo(pak, item, &data, &size);
          file = NuMemFileOpen(data, size, 0);
          if (file != 0) {
            if (NuTexAnimProgParseFile(file, buffer, list, 0) == 0) {
              NuDebugUnk006fced0(cursor.char_ptr);
            }
            NuFileClose(file);
          }
        } else {
          NuDebugUnk006fced0(cursor.char_ptr);
        }
      }
      return 0;
    }
    if (g_unk029f3f54 != 0) {
      NuErrorUnk006fceb0(path);
    } else {
      NuDebugUnk006fced0(path);
    }
    buffer->addr = (buffer->addr + 15) & ~15;
  }

  VARIPTR list;
  list.char_ptr = end.char_ptr - 1;
  NUFPAR *parser = NuFParCreate(path);
  if (parser != NULL) {
    *list.char_ptr = '\0';
    while (NuFParGetLine(parser)) {
      NuFParGetWord(parser);
      if (*parser->word_buf == '\0') {
        NuErrorUnk006fceb0(parser->line_num);
      }
      list.char_ptr -= NuStrLen(parser->word_buf) + 1;
      NuStrCpy(list.char_ptr, parser->word_buf);
    }
    NuFParDestroy((nufpar_s *)((struct NuPadUnk006dd5b0 *)parser));
  }
  for (cursor = list; *cursor.char_ptr != '\0';
       cursor.char_ptr += NuStrLen(cursor.char_ptr) + 1) {
    if (NuTexAnimProgReadScript(cursor.char_ptr, buffer, list, 0) == 0) {
      NuDebugUnk006fced0(cursor.char_ptr);
    }
  }
  buffer->addr = (buffer->addr + 15) & ~15;
  return 0;
}

struct TexAnmDataB712620 {
  char pad0[0x130];
  i16 ids[0x20];
  i16 vals[0x20];
  i32 count;
};

struct TexAnmObj712620 {
  TexAnmDataB712620 *data;
  i32 f4;
  char pad8[0x80];
  i32 f88;
  char pad8c[0x40];
  i32 fcc;
  char padd0[8];
  i32 fd8;
};

struct TexAnmNode712620 {
  TexAnmNode712620 *next;
  char pad4[0x10];
  TexAnmObj712620 *obj;
};

struct TexAnmList712620 {
  TexAnmNode712620 *head;
  TexAnmList712620 *next;
};

struct PC_TEXTURE_ANIM_LIST;

// FUNCTION: LEGOBATMAN 0x00712620
void TexAnmResetByID_712620(i32 id, TexAnmObj712620 *skip) {
  for (TexAnmList712620 *l = (TexAnmList712620 *)ntal_first; l; l = l->next) {
    for (TexAnmNode712620 *n = l->head; n; n = n->next) {
      TexAnmObj712620 *o = n->obj;
      if (o && o != skip) {
        TexAnmDataB712620 *d = o->data;
        if (d && d->count > 0) {
          for (i32 i = 0; i < d->count; i++) {
            if (d->ids[i] == id) {
              o->f4 = d->vals[i];
              o->fd8 = 0;
              o->fcc = 0;
              o->f88 = 0;
              break;
            }
          }
        }
      }
    }
  }
}

struct NURAND;
i32 NuRand(NURAND *rand);
// GLOBAL: LEGOBATMAN 0x029ee874
extern NURAND texanim_rand;

struct Unk007126c0Material {
  u8 pad00[0x74];
  u16 tex_id; // 0x74
  u8 pad76[0xb8 - 0x76];
  i32 diffuse_map_tex_id; // 0xb8
};

#define UNK_007126C0_MAX(a, b) ((a) > (b) ? (a) : (b))
#define UNK_007126C0_MIN(a, b) ((a) < (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x007126c0
// from saga-pc nu2api/nu3d_includes.cpp (NuTexAnimEnvProc)
void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *env) {
  NuTexAnmProg *program = (NuTexAnmProg *)env->program;
  if (program == NULL || (program->mask & nta_script_mask) == 0) {
    return;
  }
  Unk007126c0Material *material = (Unk007126c0Material *)env->material;
  if ((nta_sig_off & program->offMask) != 0) {
    for (i32 i = 0; i < 32; ++i) {
      if ((nta_sig_off & program->offMask & (1 << i)) != 0) {
        env->instruction_index = program->offSignal[i];
        env->wait_remaining = 0;
        env->call_depth = 0;
        env->loop_depth = 0;
        break;
      }
    }
  }
  if ((nta_sig_on & program->onMask) != 0) {
    for (i32 i = 0; i < 32; ++i) {
      if ((nta_sig_on & program->onMask & (1 << i)) != 0) {
        env->instruction_index = program->onSignal[i];
        env->wait_remaining = 0;
        env->call_depth = 0;
        env->loop_depth = 0;
        break;
      }
    }
  }
  if (env->wait_remaining != 0) {
    env->wait_remaining -= nta_iframetime;
  }
  if (env->wait_remaining <= 0) {
    i32 done = 0;
    do {
      switch (program->ops[env->instruction_index]) {
      case 7:
        env->wait_base = program->ops[env->instruction_index + 1];
        env->wait_random = program->ops[env->instruction_index + 2];
        env->instruction_index += 3;
        break;
      case 9:
        env->instruction_index = program->ops[env->instruction_index + 1];
        break;
      case 11:
        if (EvalVars(program->ops[env->instruction_index + 1],
                     env->texture_index,
                     program->ops[env->instruction_index + 2])) {
          env->instruction_index = program->ops[env->instruction_index + 3];
        } else {
          env->instruction_index += 4;
        }
        break;
      case 10:
        if (env->call_depth >= 16) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        env->return_stack[env->call_depth] = env->instruction_index + 2;
        ++env->call_depth;
        env->instruction_index = program->ops[env->instruction_index + 1];
        break;
      case 12:
        if (env->call_depth == 0) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        --env->call_depth;
        env->instruction_index = env->return_stack[env->call_depth];
        break;
      case 13:
        if (env->loop_depth >= 16) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        env->loop_counts[env->loop_depth] =
            program->ops[env->instruction_index + 1];
        if (program->ops[env->instruction_index + 2] != 0) {
          env->loop_counts[env->loop_depth] +=
              NuRand(&texanim_rand) % program->ops[env->instruction_index + 2];
        }
        env->instruction_index += 3;
        env->loop_starts[env->loop_depth] = env->instruction_index;
        ++env->loop_depth;
        break;
      case 14:
        if (env->loop_depth == 0) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        if (env->loop_counts[env->loop_depth - 1] == 0) {
          --env->loop_depth;
          ++env->instruction_index;
        } else {
          env->instruction_index = env->loop_starts[env->loop_depth - 1];
          --env->loop_counts[env->loop_depth - 1];
        }
        break;
      case 15:
        if (env->loop_depth == 0) {
          NuErrorUnk006fceb0(env->instruction_index);
        }
        if (!EvalVars(program->ops[env->instruction_index + 1],
                      env->texture_index,
                      program->ops[env->instruction_index + 2]) &&
            env->loop_counts[env->loop_depth - 1] != 0) {
          env->instruction_index = env->loop_starts[env->loop_depth - 1];
          --env->loop_counts[env->loop_depth - 1];
        } else {
          env->instruction_index += 3;
          --env->loop_depth;
        }
        break;
      case 17:
        TexAnmResetByID_712620(program->ops[env->instruction_index + 1],
                               (TexAnmObj712620 *)env);
        env->instruction_index += 2;
        break;
      case 0:
        env->texture_index = program->ops[env->instruction_index + 1];
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 2;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      case 1:
        env->texture_index =
            NuRand(&texanim_rand) % program->ops[env->instruction_index + 1];
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 2;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      case 2:
        env->texture_index = UNK_007126C0_MIN(
            program->ops[env->instruction_index + 3],
            UNK_007126C0_MAX(program->ops[env->instruction_index + 2],
                             env->texture_index +
                                 program->ops[env->instruction_index + 1]));
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 4;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      case 3: {
        i32 range = program->ops[env->instruction_index + 2] -
                    program->ops[env->instruction_index + 1] + 1;
        i32 texture = program->ops[env->instruction_index + 1] +
                      NuRand(&texanim_rand) % range;
        env->texture_index = UNK_007126C0_MIN(
            program->ops[env->instruction_index + 4],
            UNK_007126C0_MAX(program->ops[env->instruction_index + 3],
                             env->texture_index + texture));
        material->tex_id = env->texture_ids[env->texture_index];
        material->diffuse_map_tex_id =
            env->texture_ids[env->texture_index] & 0x7fff;
        env->instruction_index += 5;
        env->wait_remaining += env->wait_base;
        if (env->wait_random != 0) {
          env->wait_remaining += NuRand(&texanim_rand) % env->wait_random;
        }
        done = 1;
        break;
      }
      case 4:
        env->wait_remaining += program->ops[env->instruction_index + 1];
        if (program->ops[env->instruction_index + 2] != 0) {
          env->wait_remaining +=
              NuRand(&texanim_rand) % program->ops[env->instruction_index + 2];
        }
        env->instruction_index += 3;
        done = 1;
        break;
      case 16:
        done = 1;
        break;
      default:
        break;
      }
    } while (!done);
  }
  if (env->wait_remaining < 0) {
    env->wait_remaining = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712c70
void NuTexAnimSetSignals(u32 signals) {
  u32 changed = nta_sig_old ^ signals;
  nta_sig_on = changed & signals;
  nta_sig_off = changed & ~signals;
  nta_sig_old = signals;
}

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712ca0
void NuTexAnimProcessList(TEXTURE_ANIMATION *animation) {
  while (animation != NULL) {
    if (animation->environment != NULL) {
      NuTexAnimEnvProc(animation->environment);
    }
    animation = animation->next;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712cd0
void NuTexAnimResetList(TEXTURE_ANIMATION *animation) {
  while (animation != NULL) {
    PC_TEXTURE_ANIM_ENV *environment = animation->environment;
    if (environment != NULL) {
      environment->instruction_index = 0;
      environment->loop_depth = 0;
      environment->call_depth = 0;
      environment->wait_base = 0;
      environment->wait_random = 0;
      environment->wait_remaining = 0;
      environment->texture_index = 0;
    }
    animation = animation->next;
  }
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h

struct NuTexAnmNode {
  i32 key;
  NuTexAnmNode *next;
  NuTexAnmNode *prev;
};
// GLOBAL: LEGOBATMAN 0x029f3f4c
struct PC_TEXTURE_ANIM_LIST;
// GLOBAL: LEGOBATMAN 0x029f3f50
extern NuTexAnmNode *g_nta_free;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712d20
void NuTexAnimAddList(void *animation) {
  if (animation == NULL) {
    return;
  }
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  if (g_nta_free != NULL) {
    NuTexAnmNode *node = g_nta_free;
    if (g_nta_free->next == NULL) {
    }
    g_nta_free = g_nta_free->next;
    node->next = (NuTexAnmNode *)ntal_first;
    node->prev = NULL;
    node->key = (i32)animation;
    if (node->next != NULL) {
      node->next->prev = node;
    }
    ntal_first = (PC_TEXTURE_ANIM_LIST *)(node);
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}
// FUNCTION: LEGOBATMAN 0x00712d80
void FUN_00712d80(i32 key) {
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  NuTexAnmNode *n = (NuTexAnmNode *)ntal_first;
  while (n != 0) {
    if (n->key == key) {
      if (n->next != 0) {
        n->next->prev = n->prev;
      }
      if (n->prev != 0) {
        n->prev->next = n->next;
      } else {
        ntal_first = (PC_TEXTURE_ANIM_LIST *)(n->next);
      }
      n->next = g_nta_free;
      g_nta_free = n;
      NuThreadCriticalSectionEnd(nutexanm_critical_section);
      return;
    }
    n = n->next;
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// FUNCTION: LEGOBATMAN 0x00712e00
void SetUnk009a6dd8(u16 v) { script_mask = v; }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712e10
void NuTexAnimProcess(f32 frame_time) {
  PC_TEXTURE_ANIM_LIST *list;
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  nta_iframetime = (i32)(frame_time * 4096.0);
  nta_script_mask = script_mask;
  for (list = ntal_first; list != NULL; list = list->next) {
    TEXTURE_ANIMATION *animation = (TEXTURE_ANIMATION *)list->first;
    while (animation != NULL) {
      if (animation->environment != NULL) {
        NuTexAnimEnvProc(animation->environment);
      }
      animation = animation->next;
    }
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CHUNK { // size 0xc
  i32 node_count;                    // 0x0
  u32 unknown_04;                    // 0x4
  NUANIM_LEGACY_SET **curve_sets;    // 0x8
} NUANIM_LEGACY_CHUNK;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *, NUANIM_TIME2 *,
                                      NUANIM_LEGACY_SET *, NUANIM_TIME2 *, f32,
                                      NUHGOBJ_EVAL_JOINT *, NUVEC *, NUVEC *,
                                      NUMTX *, NUHGOBJ_JOINT_OVERRIDE *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712e90
void NuTexAnimRestart(void) {
  PC_TEXTURE_ANIM_LIST *list;
  for (list = ntal_first; list != NULL; list = list->next) {
    NuTexAnimResetList((TEXTURE_ANIMATION *)list->first);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712ec0
TEXTURE_ANIMATION *NuTexAnimFind(TEXTURE_ANIMATION *animation,
                                 const char *name) {
  while (animation != NULL) {
    if (NuStrICmp(animation->name, name) == 0) {
      return animation;
    }
    animation = animation->next;
  }
  return NULL;
}

extern "C" void NuMemFreeFn(void *addr, const char *file, int line);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712f00
void NuTexAnimDestroy(TEXTURE_ANIMATION *animation) {
  if (animation->environment != NULL && (animation->environment->flags & 1)) {
    NuMemFreeFn(animation->environment,
                SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 0x218);
  }
  if (animation->flags != 0) {
    NuMemFreeFn(animation, SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp",
                0x6ca);
  }
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00712f50
TEXTURE_ANIMATION *NuTexAnimCreate(VARIPTR *buffer, void *program,
                                   struct numtl_s *material, u16 *texture_ids,
                                   i32 texture_count) {
  TEXTURE_ANIMATION *animation;
  if (buffer != NULL) {
    animation = (TEXTURE_ANIMATION *)((buffer->addr + 3) & ~3u);
    buffer->addr = (u32)(animation + 1) + texture_count * 2;
  } else {
    animation = (TEXTURE_ANIMATION *)NuMemAllocFn(
        sizeof(*animation) + texture_count * 2,
        SOURCE_DIR "\\nu2api\\nu3d\\nutexanm_gen.cpp", 0x6e8);
  }
  animation->previous = NULL;
  animation->next = NULL;
  animation->texture_ids = (u16 *)(animation + 1);
  animation->texture_count = (i16)texture_count;
  animation->material = material;
  animation->name = NULL;
  memcpy(animation->texture_ids, texture_ids, texture_count * 2);
  animation->environment = (PC_TEXTURE_ANIM_ENV *)NuTexAnimEnvCreate(
      (int *)buffer, (int)material, (int)animation->texture_ids, (int)program);
  return animation;
}

// As NuTexAnimProcess, with the script mask passed in.
// FUNCTION: LEGOBATMAN 0x00712fe0
void NuTexAnimProcessMask(f32 frame_time, u16 mask) {
  PC_TEXTURE_ANIM_LIST *list;
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  nta_iframetime = (i32)(frame_time * 4096.0);
  nta_script_mask = mask;
  for (list = ntal_first; list != NULL; list = list->next) {
    TEXTURE_ANIMATION *animation = (TEXTURE_ANIMATION *)list->first;
    while (animation != NULL) {
      if (animation->environment != NULL) {
        NuTexAnimEnvProc(animation->environment);
      }
      animation = animation->next;
    }
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

void NuMtxSetRotateXYZVU0(NUMTX *m, NUANGVEC *angles);
// FUNCTION: LEGOBATMAN 0x00713060
// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjEval)
void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count, void *override_data,
                 NUMTX *matrices) {
  NUHGOBJ_JOINT_OVERRIDE *overrides = (NUHGOBJ_JOINT_OVERRIDE *)override_data;
  NUHGOBJ_JOINT_OVERRIDE *override_by_joint[256];
  u8 i;
  if (override_count != 0) {
    memset(override_by_joint, 0,
           object->joint_count * sizeof(override_by_joint[0]));
    for (i = 0; i < override_count; ++i) {
      if (overrides[i].joint_index < object->joint_override_map_count) {
        u8 joint = object->joint_override_map[overrides[i].joint_index];
        if (joint != 0xff) {
          override_by_joint[joint] = &overrides[i];
        }
      }
    }
  }
  for (i = 0; i < object->joint_count; ++i) {
    NUMTX *output = &matrices[i];
    NUMTX *local;
    NUMTX transformed;
    NUMTX rotation;
    NUHGOBJ_JOINT_OVERRIDE *item =
        override_count != 0 ? override_by_joint[i] : NULL;
    if (item != NULL) {
      NUANGVEC angles;
      f64 angle = item->rotation.x * 10430.3779296875;
      transformed = object->bind_matrices[i];
      local = &transformed;
      angles.x = (i32)angle;
      angle = item->rotation.y * 10430.3779296875;
      angles.y = (i32)angle;
      angle = item->rotation.z * 10430.3779296875;
      angles.z = (i32)angle;
      NuMtxSetRotateXYZVU0(&rotation, &angles);
      NuMtxTranslate(&rotation, &item->translation);
      NuMtxMulVU0(local, &rotation, local);
    } else {
      local = &object->bind_matrices[i];
    }
    if (object->joints[i].parent_index == 0xff) {
      *output = *local;
    } else {
      NuMtxMulVU0(output, local, &matrices[object->joints[i].parent_index]);
    }
  }
  NuAnimBuffEvaluateCallback(NULL, NULL, NULL);
}

struct DwaTime {
  i32 a, b, c, d, e, f;
};
union DwaCell {
  f32 constant;
  void *encoded;
};
struct DwaAnim {
  char pad0[6];
  i16 curve_count;
  char pad1[4];
  DwaCell *curves;
  signed char *types;
};
struct DwaAnimHeader {
  u32 magic;
  u16 node_count;
};
struct DwaWeightBlock {
  u32 unknown_00[2];
  f32 values[128];
};
void NuAnimData2CalcTime(struct NUANIMDATA2 *anim, f32 frame,
                         NUANIM_TIME2 *time);
f32 NuAnimCurve2CalcValEx(union DWA_CURVE_CELL *curve, NUANIM_TIME2 *time,
                          u32 format);
extern void *NuRndrAllocDWABlock(i32 count);
extern void **NuRndrCreateBlendShapeDWAPointers(i32 count);
f32 NuFloorF(f32 x);

void AnimationDiagnosticNoOp(void);

// FUNCTION: LEGOBATMAN 0x00713240
void Unk_00713240(void) { AnimationDiagnosticNoOp(); }

// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjEvalDwa)
// FUNCTION: LEGOBATMAN 0x00713250
void **NuHGobjEvalDwa(i32 render_count, i16 *render_indices,
                      NUANIM_LEGACY_HEADER *animation, f32 frame) {
  NUANIM_TIME2 time;
  void **weights_by_render = NULL;
  i32 render;
  if (animation != NULL && render_count != 0) {
    NuAnimDataCalcTime(animation, frame, &time);
    if (render_indices == NULL) {
      render_count = 1;
    }
    weights_by_render = NuRndrCreateBlendShapeDWAPointers(render_count);
    memset(weights_by_render, 0,
           ((u32)render_count * sizeof(void *) + 15) >> 4);
    if (weights_by_render != NULL) {
      for (render = 0; render < render_count; ++render) {
        i32 node;
        DwaWeightBlock *weights;
        i32 curve_count;
        i32 curve;
        if (render_indices != NULL) {
          node = render_indices[render];
          if (node < 0) {
            continue;
          }
          if (node >= animation->chunks[time.chunk]->node_count) {
            weights_by_render[render] = NuRndrAllocDWABlock(0);
            continue;
          }
        } else {
          node = 0;
        }
        if (animation->chunks[time.chunk]->curve_sets[node] != NULL) {
          curve_count =
              animation->chunks[time.chunk]->curve_sets[node]->curve_count;
        } else {
          weights_by_render[render] = NuRndrAllocDWABlock(0);
          continue;
        }
        weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curve_count);
        weights_by_render[render] = weights;
        if (weights == NULL) {
          continue;
        }
        for (curve = 0; curve < curve_count; ++curve) {
          NUANIM_LEGACY_SET *set =
              animation->chunks[time.chunk]->curve_sets[node];
          if (set->curves[curve] != NULL) {
            weights->values[curve] =
                NuAnimCurveCalcVal2(set->curves[curve], &time);
          } else {
            weights->values[curve] = set->constants[curve];
          }
        }
      }
    }
  }
  return weights_by_render;
}
// FUNCTION: LEGOBATMAN 0x007133c0
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, DwaAnim *animation,
                           f32 frame) {
  DwaTime time;
  void **result = NULL;
  i32 render;
  if (animation != NULL && count != 0) {
    NuAnimData2CalcTime((struct NUANIMDATA2 *)animation, frame,
                        (NUANIM_TIME2 *)&time);
    if (indices == NULL) {
      count = 1;
    }
    result = NuRndrCreateBlendShapeDWAPointers(count);
    if (result != NULL) {
      memset(result, 0, ((u32)count * 4 + 15u) >> 4);
      for (render = 0; render < count; ++render) {
        i32 node;
        i32 curve_count;
        i32 curve;
        DwaWeightBlock *weights;
        DwaCell *cells;
        signed char *types;
        if (indices != NULL) {
          node = indices[render];
          if (node < 0) {
            continue;
          }
          if (node >= NuAnimNumNodes(animation)) {
            result[render] = NuRndrAllocDWABlock(0);
            continue;
          }
        } else {
          node = 0;
        }
        curve_count = animation->curve_count;
        weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curve_count);
        result[render] = weights;
        cells = &animation->curves[animation->curve_count * node];
        types = &animation->types[animation->curve_count * node];
        if (weights == NULL) {
          continue;
        }
        for (curve = 0; curve < curve_count; ++curve) {
          f32 value =
              types[curve] == 0
                  ? cells[curve].constant
                  : NuAnimCurve2CalcValEx((union DWA_CURVE_CELL *)&cells[curve],
                                          (NUANIM_TIME2 *)&time, types[curve]);
          weights->values[curve] = value;
        }
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00713520
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, DwaAnim *animation_a,
                            f32 frame_a, DwaAnim *animation_b, f32 frame_b,
                            f32 blend) {
  DwaTime time_a;
  DwaTime time_b;
  DwaWeightBlock **result = NULL;
  DwaCell *cells_a = NULL;
  DwaCell *cells_b = NULL;
  signed char *types_a = NULL;
  signed char *types_b = NULL;
  i32 render;
  if ((animation_a != NULL || animation_b != NULL) && count != 0) {
    if (animation_a != NULL) {
      NuAnimData2CalcTime((struct NUANIMDATA2 *)animation_a, frame_a,
                          (NUANIM_TIME2 *)&time_a);
    }
    if (animation_b != NULL) {
      NuAnimData2CalcTime((struct NUANIMDATA2 *)animation_b, frame_b,
                          (NUANIM_TIME2 *)&time_b);
    }
    if (indices == NULL) {
      count = 1;
    }
    result = (DwaWeightBlock **)NuRndrCreateBlendShapeDWAPointers(count);
    memset(result, 0, ((u32)count * 4 + 15u) >> 4);
    if (result != NULL) {
      for (render = 0; render < count; ++render) {
        i32 node;
        i32 count_a;
        i32 count_b;
        i32 curves;
        i32 curve;
        DwaWeightBlock *weights;
        if (indices != NULL) {
          node = indices[render];
          if (node < 0) {
            continue;
          }
        } else {
          node = 0;
        }
        if (animation_a != NULL && node < NuAnimNumNodes(animation_a)) {
          count_a = animation_a->curve_count;
          cells_a = &animation_a->curves[count_a * node];
          types_a = &animation_a->types[count_a * node];
        } else {
          count_a = 0;
        }
        if (animation_b != NULL && node < NuAnimNumNodes(animation_b)) {
          count_b = animation_b->curve_count;
          cells_b = &animation_b->curves[count_b * node];
          types_b = &animation_b->types[count_b * node];
        } else {
          count_b = 0;
        }
        curves = count_a > count_b ? count_a : count_b;
        weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curves);
        result[render] = weights;
        if (weights == NULL) {
          continue;
        }
        for (curve = 0; curve < curves; ++curve) {
          f32 value_a;
          f32 value_b;
          if (curve < count_a) {
            value_a = types_a[curve] == 0
                          ? cells_a[curve].constant
                          : NuAnimCurve2CalcValEx(
                                (union DWA_CURVE_CELL *)&cells_a[curve],
                                (NUANIM_TIME2 *)&time_a, types_a[curve]);
          } else {
            value_a = 0.0f;
          }
          if (curve < count_b) {
            value_b = types_b[curve] == 0
                          ? cells_b[curve].constant
                          : NuAnimCurve2CalcValEx(
                                (union DWA_CURVE_CELL *)&cells_b[curve],
                                (NUANIM_TIME2 *)&time_b, types_b[curve]);
          } else {
            value_b = 0.0f;
          }
          weights->values[curve] = value_b * blend + value_a * (1.0f - blend);
        }
      }
    }
  }
  return (void **)result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007137c0
void NuHGobjEvalAnimBlend(NUHGOBJ_EVAL *object,
                          NUANIM_LEGACY_HEADER *animation_a, f32 frame_a,
                          NUANIM_LEGACY_HEADER *animation_b, f32 frame_b,
                          f32 blend, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices) {
  NUVEC scales[256];
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
  NUMTX local_matrix;
  NUANIM_TIME2 time_a;
  NUANIM_TIME2 time_b;
  NUANIM_LEGACY_CHUNK *chunk_a;
  NUANIM_LEGACY_CHUNK *chunk_b;
  u8 index;
  if (object->joint_count > ddmaxjoints) {
    ddmaxjoints = object->joint_count;
  }
  scales[255].x = 1.0f;
  scales[255].y = 1.0f;
  scales[255].z = 1.0f;
  NuAnimDataCalcTime(animation_a, frame_a, &time_a);
  chunk_a = animation_a->chunks[time_a.chunk];
  NuAnimDataCalcTime(animation_b, frame_b, &time_b);
  chunk_b = animation_b->chunks[time_b.chunk];
  if (override_count != 0) {
    memset(joint_overrides, 0,
           object->joint_count * sizeof(joint_overrides[0]));
    for (index = 0; index < override_count; ++index) {
      u8 override_index = overrides[index].joint_index;
      if (override_index < object->joint_override_map_count) {
        u8 joint_index = object->joint_override_map[override_index];
        if (joint_index != 0xff) {
          joint_overrides[joint_index] = &overrides[index];
        }
      }
    }
  }
  for (index = 0; index < object->joint_count; ++index) {
    NUMTX *output = &matrices[index];
    NUHGOBJ_JOINT_OVERRIDE *joint_override =
        override_count != 0 ? joint_overrides[index] : NULL;
    NUMTX *local;
    if (chunk_a->curve_sets[index] != NULL &&
        chunk_b->curve_sets[index] != NULL) {
      NuAnimCurveSetApplyBlendToJoint2(
          chunk_a->curve_sets[index], &time_a, chunk_b->curve_sets[index],
          &time_b, blend, &object->joints[index], &scales[index],
          &scales[object->joints[index].parent_index], &local_matrix,
          joint_override);
      local = &local_matrix;
    } else {
      local = &object->bind_matrices[index];
    }
    if (object->joints[index].parent_index == 0xff) {
      *output = *local;
    } else {
      NuMtxMulVU0(output, local, &matrices[object->joints[index].parent_index]);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x029f188c
extern NUVEC NuRndrDebRangeInv;

// GLOBAL: LEGOBATMAN 0x029f1aa0
extern NUVEC NuRndrDebRange;

// GLOBAL: LEGOBATMAN 0x029edc78
extern NUVEC NuRndrDebBase;

// GLOBAL: LEGOBATMAN 0x009a76f0
extern NUVEC debris_box_corners[8];

extern "C" NUCAMERA global_camera;

// GLOBAL: LEGOBATMAN 0x02a10a20
extern NUMTX debris_box_camera_cache;

// GLOBAL: LEGOBATMAN 0x029ee860
extern i32 NuRndrStopUpdate;

// Joints to play from first_joint on: its subtree, or all of them for 0
// (as FUN_0072d530 counts them).
static __forceinline i32 JointRangeCount(Unk0072e970Obj *obj, i32 first_joint) {
  i32 count;
  if (first_joint != 0) {
    count = findrange((NUHGOBJ_EVAL *)obj, first_joint) + 1;
  } else {
    count = obj->f168;
  }
  count -= first_joint;
  return count;
}
struct Unk0072e970Anim {
  char pad0[4];
  u16 count;
};
struct Unk0072e970Glob {
  char pad0[4];
  i16 count;
};

// FUNCTION: LEGOBATMAN 0x0072e970
void FUN_0072e970(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                  void *a4, void *a5, void *a6, void *a7, void *a8) {
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  f32 adjusted_time;
  root_translation.x = root_translation.y = root_translation.z = 0.0f;
  buffer.max_joints = ((Unk0072e970Glob *)globalbuffer)->count;
  buffer.joint_count = 0;
  buffer.joints =
      (void *)(((u32)NuScratchAlloc32((buffer.max_joints + 1) * 48) + 15u) &
               ~15u);
  buffer.joint_flags = (u8 *)NuScratchAlloc32(buffer.max_joints);
  buffer.joint_count = anim->count;
  adjusted_time = time - 1.0;
  i32 first_joint = 0;
  i32 count = JointRangeCount(obj, first_joint);
  FUN_0070c860((struct ani3_playheader_s *)anim, adjusted_time,
               (ANI3_BUFFER *)&buffer, count, first_joint, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buffer, obj, a4, a5);
  }
  FUN_0072d000(
      (ANI3_BUFFER *)&buffer, (NUHGOBJ_EVAL *)obj, (numtx_s *)a6,
      (void (*)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *, float))a7,
      (nuvec_s *)&root_translation.x, a8);
  NuScratchRelease();
  NuScratchRelease();
}

// FUNCTION: LEGOBATMAN 0x0072ea60
i32 FUN_0072ea60(Unk0072e970Obj *obj, Unk0072e970Anim *anim, f32 time,
                 void *matrices, i32 count) {
  i32 joint_count = obj->f168;
  if (joint_count < count) {
    return 0;
  }
  if (anim == NULL) {
    obj->f168 = count;
    NuHGobjEval((NUHGOBJ_EVAL *)obj, 0, anim, (numtx_s *)matrices);
    obj->f168 = joint_count;
    return 1;
  }
  if (anim->count != joint_count) {
    return 0;
  }
  if (anim->count < count) {
    return 0;
  }
  Unk0072e970Buf buffer;
  NUVEC root_translation;
  anim->count = count;
  obj->f168 = count;
  NuAnimBuffCreateScratch((nuanimbuff_s *)&buffer);
  buffer.joint_count = anim->count;
  f32 adjusted_time = time - 1.0;
  i32 first_joint = 0;
  i32 joints = JointRangeCount(obj, first_joint);
  FUN_0070c860((struct ani3_playheader_s *)anim, adjusted_time,
               (ANI3_BUFFER *)&buffer, joints, first_joint, obj);
  FUN_0072d000((ANI3_BUFFER *)&buffer, (NUHGOBJ_EVAL *)obj, (numtx_s *)matrices,
               NULL, (nuvec_s *)&root_translation.x, NULL);
  NuAnimBuffDestroyScratch((nuanimbuff_s *)&buffer);
  anim->count = joint_count;
  obj->f168 = joint_count;
  return 1;
}
struct Unk0072eb50Anim {
  u32 magic;              // 0x00
  i16 node_count;         // 0x04
  i16 curve_count;        // 0x06
  u32 pad8;               // 0x08
  DWA_CURVE_CELL *curves; // 0x0c
  i8 *curve_types;        // 0x10
  i8 *node_flags;         // 0x14
};

struct Unk0072eb50Obj {
  char pad0[0x168];
  i32 joint_count;            // 0x168
  NUHGOBJ_EVAL_JOINT *joints; // 0x16c
  char pad170[0x178 - 0x170];
  i32 override_map_count; // 0x178
  u8 *override_map;       // 0x17c
};

// FUNCTION: LEGOBATMAN 0x0072eb50
void NuHGobjEvalAnim2Root(NUHGOBJ_EVAL *object_, struct ANI3_HEADER *animation_,
                          f32 time, i32 override_count,
                          NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices,
                          Unk0072eb50RootFn root_fn, void *root_data) {
  Unk0072eb50Obj *object = (Unk0072eb50Obj *)object_;
  Unk0072eb50Anim *animation = (Unk0072eb50Anim *)animation_;
  NUVEC scales[256];
  NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
  NUANIM_TIME2 anim_time;
  NUMTX local_matrix;
  NUVEC translation;
  NUVEC locator_translation;
  u8 i;
  if ((animation->magic & 0xffffff00) == 0x414e4900) {
    FUN_0072e970((Unk0072e970Obj *)object, (Unk0072e970Anim *)animation, time,
                 (void *)override_count, overrides, matrices, (void *)root_fn,
                 root_data);
    return;
  }
  if (object->joint_count > ddmaxjoints) {
    ddmaxjoints = object->joint_count;
  }
  scales[255].x = 1.0f;
  scales[255].y = 1.0f;
  scales[255].z = 1.0f;
  NuAnimData2CalcTime((struct NUANIMDATA2 *)animation, time, &anim_time);
  if (override_count != 0) {
    memset(joint_overrides, 0, object->joint_count * 4);
    for (i = 0; (i32)i < override_count; ++i) {
      if ((i32)overrides[i].joint_index < object->override_map_count) {
        u8 index = object->override_map[overrides[i].joint_index];
        if (index != 255) {
          joint_overrides[index] = &overrides[i];
        }
      }
    }
  }
  for (i = 0; (i32)i < object->joint_count; ++i) {
    NUMTX *output = &matrices[i];
    NUHGOBJ_JOINT_OVERRIDE *override_anim;
    DWA_CURVE_CELL *curves;
    i8 *types;
    i32 flags;
    if ((i32)i >= animation->node_count) {
      *output = numtx_identity;
      continue;
    }
    override_anim = override_count != 0 ? joint_overrides[i] : NULL;
    curves = (DWA_CURVE_CELL *)((u32)animation->curves +
                                i * animation->curve_count * 4);
    types = &animation->curve_types[i * animation->curve_count];
    flags = animation->node_flags[i];
    if (i == 0) {
      PCBuildLegacySkeletalJoint(
          curves, types, flags, &anim_time, &object->joints[i], &scales[i],
          &scales[object->joints[i].parent_index], &local_matrix, override_anim,
          &translation, &locator_translation);
    } else {
      PCBuildLegacySkeletalJoint(curves, types, flags, &anim_time,
                                 &object->joints[i], &scales[i],
                                 &scales[object->joints[i].parent_index],
                                 &local_matrix, override_anim, NULL, NULL);
    }
    if (i == 0 && root_fn != NULL) {
      root_fn(&local_matrix, root_data, &translation, NULL,
              &locator_translation, 0.0f);
    }
    u8 parent = object->joints[i].parent_index;
    if (parent == 255) {
      if (flags & 0x40) {
        scales[i].x = 1.0f;
        scales[i].y = 1.0f;
        scales[i].z = 1.0f;
      }
      *output = local_matrix;
    } else {
      NuMtxMulVU0(output, &local_matrix, &matrices[parent]);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0072ee60
void FUN_0072ee60(Unk0072e970Obj *obj, Unk0072ee60Anim *a1, f32 t1,
                  Unk0072ee60Anim *a2, f32 t2, f32 w, void *a4, void *a5,
                  void *a6, void *a7, void *a8) {
  Unk0072e970Buf buf;
  NUVEC root;
  __declspec(align(16)) f32 blend[12];
  buf.max_joints = ((Unk0072e970Glob *)globalbuffer)->count;
  buf.joint_count = 0;
  void *p = NuScratchAlloc32((buf.max_joints + 1) * 0x30);
  buf.joints = (void *)(((u32)p + 0xf) & ~0xf);
  buf.joint_flags = (u8 *)NuScratchAlloc32(buf.max_joints);
  root.x = root.y = root.z = 0.0f;
  unsigned char prev = ForceEulerToQuat;
  unsigned char nv = (a1->flag | a2->flag) & 1 | prev;
  if (NumQuatPushes < 4) {
    QuatPushes[NumQuatPushes++] = ForceEulerToQuat;
    ForceEulerToQuat = nv;
  } else {
    NuErrorUnk006fceb0();
  }
  i32 first_joint = 0;
  FUN_0072d530((ANI3_BUFFER *)&buf, (struct ani3_playheader_s *)a1, t1, 1, 0.0f,
               first_joint, obj, (ANI3_JOINT *)blend);
  buf.joint_count = a2->count;
  i32 joints = JointRangeCount(obj, first_joint);
  FUN_0070d900((struct ani3_playheader_s *)a2, t2 - 1.0f, (ANI3_BUFFER *)&buf,
               w, joints, first_joint, blend, obj);
  if (a4 != NULL && JointProcAnimFn != NULL) {
    JointProcAnimFn(&buf, obj, a4, a5);
  }
  FUN_0072d000(
      (ANI3_BUFFER *)&buf, (NUHGOBJ_EVAL *)obj, (numtx_s *)a6,
      (void (*)(numtx_s *, void *, nuvec_s *, nuvec_s *, nuvec_s *, float))a7,
      (nuvec_s *)&root.x, a8);
  NuScratchRelease();
  NuScratchRelease();
  if (NumQuatPushes != 0) {
    ForceEulerToQuat = QuatPushes[--NumQuatPushes];
  } else {
    AnimationDiagnosticNoOp();
  }
}

// FUNCTION: LEGOBATMAN 0x007139f0
void SetUnk009a6ea4(i32 v) { g_nuTexAnmUnk009a6ea4 = v; }

// FUNCTION: LEGOBATMAN 0x00713a00
i32 NuTexAnm_GetUnk009a6ea4(void) { return g_nuTexAnmUnk009a6ea4; }

// FUNCTION: LEGOBATMAN 0x00713a10
i32 FUN_00713a10(void) {
  currentScene.clear_flags_08 = 0;
  currentScene.shadow_coefficients[0] = 0.0f;
  currentScene.clear_flags = 0;
  currentScene.render_frame_flags = 0;
  currentScene.burnout_enabled = 0;
  currentScene.burnout_parameters.enabled = 0;
  currentScene.dyn_light_count = 0;
  currentScene.unknown_3c = 0;
  currentScene.unknown_4c = 0;
  currentScene.unknown_50 = 0;
  currentScene.unknown_54 = 0;
  currentScene.dof.enabled = 0;
  currentScene.texture_blend_enabled = 0;
  currentScene.motion_effect_set = 0;
  currentScene.motion_params_set = 0;
  currentScene.accumulation_effect_set = 0;
  currentScene.accumulation_params_set = 0;
  currentScene.speed_blur.enabled = 0;
  currentScene.unknown_218.enabled = 0;
  currentScene.unknown_23c.enabled = 0;
  currentScene.backbuffer_copy_texture = 0;
  currentScene.scene_id = -1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00713a90
i32 NuRndrBeginScene(i32) { return FUN_00713a10(); }

// FUNCTION: LEGOBATMAN 0x00713aa0
i32 FUN_00713aa0(i32, i32, i32) { return FUN_00713a10(); }

// FUNCTION: LEGOBATMAN 0x00713ab0
void Unk_00713ab0(void) { currentScene.render_frame_flags = 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00713ac0
void NuRndrSetDebrisRange(NUVEC *base, NUVEC *range) {
  NuRndrDebBase = *base;
  NuRndrDebRange = *range;
  NuRndrDebRangeInv.x = 1.0f / NuRndrDebRange.x;
  NuRndrDebRangeInv.y = 1.0f / NuRndrDebRange.y;
  NuRndrDebRangeInv.z = 1.0f / NuRndrDebRange.z;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00713b30
void NuRndrSetDebBox(NUVEC *range) {
  NUVEC size;
  NUVEC corners[8];
  NUVEC minimum;
  NUVEC maximum;
  NUVEC base;
  i32 i;
  if (NuRndrStopUpdate == 0) {
    debris_box_camera_cache = global_camera.mtx;
  }
  size = *range;
  minimum.x = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m00) +
                      debris_box_camera_cache.m30) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m10)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m20));
  maximum.x = minimum.x;
  minimum.y = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m01) +
                      debris_box_camera_cache.m31) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m11)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m21));
  maximum.y = minimum.y;
  minimum.z = (f32)(((debris_box_corners[0].x *
                          ((f64)size.x * debris_box_camera_cache.m02) +
                      debris_box_camera_cache.m32) +
                     debris_box_corners[0].y *
                         ((f64)size.y * debris_box_camera_cache.m12)) +
                    debris_box_corners[0].z *
                        ((f64)size.z * debris_box_camera_cache.m22));
  maximum.z = minimum.z;
  for (i = 1; i < 8; ++i) {
    corners[i].x = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m00) +
                           debris_box_camera_cache.m30) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m10)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m20));
    corners[i].y = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m01) +
                           debris_box_camera_cache.m31) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m11)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m21));
    corners[i].z = (f32)(((debris_box_corners[i].x *
                               ((f64)size.x * debris_box_camera_cache.m02) +
                           debris_box_camera_cache.m32) +
                          debris_box_corners[i].y *
                              ((f64)size.y * debris_box_camera_cache.m12)) +
                         debris_box_corners[i].z *
                             ((f64)size.z * debris_box_camera_cache.m22));
    if (corners[i].x < minimum.x) {
      minimum.x = corners[i].x;
    }
    if (corners[i].y < minimum.y) {
      minimum.y = corners[i].y;
    }
    if (corners[i].z < minimum.z) {
      minimum.z = corners[i].z;
    }
    if (corners[i].x > maximum.x) {
      maximum.x = corners[i].x;
    }
    if (corners[i].y > maximum.y) {
      maximum.y = corners[i].y;
    }
    if (corners[i].z > maximum.z) {
      maximum.z = corners[i].z;
    }
  }
  base.x = (f32)((maximum.x + minimum.x) * 0.5 - size.x * 0.5);
  base.y = (f32)((maximum.y + minimum.y) * 0.5 - size.y * 0.5);
  base.z = (f32)((maximum.z + minimum.z) * 0.5 - size.z * 0.5);
  NuRndrDebBase = base;
  NuRndrDebRange = size;
  NuRndrDebRangeInv.x = 1.0f / size.x;
  NuRndrDebRangeInv.y = 1.0f / size.y;
  NuRndrDebRangeInv.z = 1.0f / size.z;
}

// FUNCTION: LEGOBATMAN 0x00713e40
extern "C" void NuRndrStartReflectionRender(i32 value) {
  g_nuRndrUnk029f3f90 = value;
  g_unk029f3f20 = 1;
  RndrStateSetReflection(1);
}

// name is a Mac pairing hint (gapfill): verify
// from saga nu2api/nu3d/nurndr_plain.cpp
// FUNCTION: LEGOBATMAN 0x00713e60
extern "C" void NuRndrEndReflectionRender(void) {
  g_unk029f3f20 = 0;
  RndrStateSetReflection(0);
}

float NuRandFloatSeeded(unsigned int *seed);
extern "C" int qrand(void); // 0x0068b5b0, nu2api's own
f32 NuSinApprox(i32 angle);

static __inline f32 Unk00713f50Phase(u32 seed) {
  return NuRandFloatSeeded(&seed) * 3.142f * 2.0;
}

// FUNCTION: LEGOBATMAN 0x00713e80
i32 Unk_00713e80(void) { return g_unk029f3f88; }

// FUNCTION: LEGOBATMAN 0x00713e90
i32 Unk_00713e90(void) { return g_nuRndrUnk029f3f90; }

// FUNCTION: LEGOBATMAN 0x00713ea0
void Unk_00713ea0(void) { g_unk029f3f8c = 1; }

// FUNCTION: LEGOBATMAN 0x00713eb0
void Unk_00713eb0(void) { g_unk029f3f8c = 0; }

// FUNCTION: LEGOBATMAN 0x00713ec0
i32 Unk_00713ec0(void) { return g_unk029f3f8c; }

struct Blk8 {
  i32 v[8];
};
extern Blk8 g_unk029f1920;
// GLOBAL: LEGOBATMAN 0x029f2b18
extern i32 g_unk029f2b18;

// FUNCTION: LEGOBATMAN 0x00713ed0
i32 SetRndrBlock(Blk8 *src, i32 value) {
  g_unk029f1920 = *src;
  g_unk029f2b18 = value;
  render_state.global_id += 1;
  render_state.unknown_020 += 1;
  render_state.unknown_298 = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00713f10
void Unk_00713f10(void) {}

// FUNCTION: LEGOBATMAN 0x00713f20
i32 Unk_00713f20(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00713f30
void Unk_00713f30(f32 wind_speed, f32 wind_scale) {
  global_windspeed = wind_speed;
  global_windscale = wind_scale;
}

// A scale of one in retail: without it each halved term is stored only once.
static const f32 kWindShearScale = 1.0f;

// FUNCTION: LEGOBATMAN 0x00713f50
static void WindShearComponentsPC(f32 *shear_x, f32 *shear_z, i32 wind_scale,
                                  i32 wind_speed) {
  f32 amplitude = (f32)(((f64)wind_scale / 65535.0) * global_windscale);
  f32 speed = (f32)(((f64)wind_speed / 65535.0) * global_windspeed);
  f32 random_phase = Unk00713f50Phase(wind_speed);
  f32 phase = (f32)(nuapi.unk4c * 30.0) * speed + random_phase;
  f32 sin_half = (f32)((f32)(NuSinApprox((i32)(((f32)(phase * (f64)2.1f)) *
                                               10430.3779296875)) *
                             0.5) *
                       kWindShearScale);
  f64 sin_sum = sin_half + NuSinApprox((i32)(phase * 10430.3779296875));
  *shear_x =
      (f32)((sin_sum + (f32)(NuSinApprox((i32)(((f32)(phase * (f64)4.2f)) *
                                               10430.3779296875)) *
                             0.25)) *
            amplitude);
  f32 cos_half =
      (f32)((f32)(NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)2.3f)) *
                                             -10430.3779296875)) *
                  0.5) *
            kWindShearScale);
  f64 cos_sum = NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)1.1f)) *
                                           -10430.3779296875)) +
                cos_half;
  *shear_z =
      (f32)((cos_sum +
             (f32)(NuSinApprox(0x4000 - (i32)(((f32)(phase * (f64)4.4f)) *
                                              -10430.3779296875)) *
                   0.25)) *
            amplitude);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714110
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed) {
  f32 shear_x;
  f32 shear_z;
  WindShearComponentsPC(&shear_x, &shear_z, wind_scale, wind_speed);
  *output = *input;
  output->m10 = input->m00 * shear_x + input->m10 + input->m20 * shear_z;
  output->m11 = input->m01 * shear_x + input->m11 + input->m21 * shear_z;
  output->m12 = input->m02 * shear_x + input->m12 + input->m22 * shear_z;
  output->m13 = shear_x * input->m03 + input->m13 + shear_z * input->m23;
}

// FUNCTION: LEGOBATMAN 0x007141a0
i32 Unk_007141a0(void) { return g_unk029f3f80; }

// FUNCTION: LEGOBATMAN 0x007141b0
void SetUnk029f3f84(i32 v) { g_unk029f3f84 = v; }

struct Unk7142e0Mtx {
  f32 t[3];
  f32 r[3][3];
};

// FUNCTION: LEGOBATMAN 0x007141c0
void FUN_007141c0(f32 *out, void *vu0m, Unk7142e0Mtx *m) {
  f32 v[3];
  f32 len;
  f32 inv;
  v[0] = (f32)(qrand() - 32768.0);
  v[1] = (f32)(qrand() - 32768.0);
  v[2] = (f32)(qrand() - 32768.0);
  len = v[1] * v[1] + v[0] * v[0] + v[2] * v[2];
  inv = 1.0f / NuFsqrt(len);
  v[0] *= inv;
  v[1] *= inv;
  v[2] *= inv;
  out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
  out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
  out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
  out[3] = 1.0f;
  NuVec4MtxTransformVU0((nuvec4_s *)out, (nuvec4_s *)out, (numtx_s *)vu0m);
}

// FUNCTION: LEGOBATMAN 0x007142e0
void FUN_007142e0(f32 *out, void *vu0m, Unk7142e0Mtx *m) {
  f32 v[3];
  f32 len;
  f32 inv;
  v[0] = (f32)((qrand() - 0x8000) * 3.0517578125e-05);
  v[1] = (f32)(qrand() - 32768.0);
  v[2] = (f32)(qrand() - 32768.0);
  len = v[1] * v[1] + v[2] * v[2];
  inv = 1.0f / NuFsqrt(len);
  v[1] *= inv;
  v[2] *= inv;
  out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
  out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
  out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
  out[3] = 1.0f;
  NuVec4MtxTransformVU0((nuvec4_s *)out, (nuvec4_s *)out, (numtx_s *)vu0m);
}

struct PC_HG_SHADOW_ELLIPSE { // size 0x30
  u8 pad00[4];
  i32 flags; // 0x04
  u8 pad08[0x30 - 8];
};
struct PC_HG_SHADOW_CYLINDER { // size 0x40
  u8 pad00[4];
  i32 flags; // 0x04
  u8 pad08[0x40 - 8];
};
struct PC_HG_SHADOW_GROUP { // size 0x10
  PC_HG_SHADOW_ELLIPSE *ellipses;
  PC_HG_SHADOW_CYLINDER *cylinders;
  u8 pad08[4];
  u8 ellipse_count;
  u8 cylinder_count;
  u8 pad0e;
  u8 joint_index;
};
// GLOBAL: LEGOBATMAN 0x009a7750
extern i32 g_unk009a7750;
i32 NuCameraClipTestExtents(NUVEC *mins, NUVEC *maxs, NUMTX *mtx, f32 r, i32 z);

// FUNCTION: LEGOBATMAN 0x007143f0
// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjRndrRandShadowSurfacePoints)
i32 FUN_007143f0(NUHGOBJ_EVAL *object, NUMTX *world, NUMTX *joints, i32 count,
                 NUVEC *positions, i32 exclusion_mask) {
  i32 i;
  i32 total;
  PC_HG_SHADOW_GROUP *group;
  i16 counts[256];
  i32 index;
  NUMTX combined;
  f32 point[4];

  if (g_unk009a7750 == 0) {
    return 0;
  }
  if (NuCameraClipTestExtents(&object->bounds_min, &object->bounds_max, world,
                              0.0f, 0) == 0) {
    return 0;
  }
  group = object->shadow_groups;
  if (group != NULL && object->suppress_shadow_points == 0) {
    total = 0;
    for (; group->joint_index != 255; ++group) {
      for (i = 0; i < group->ellipse_count; ++i) {
        if ((group->ellipses[i].flags & 1) == 0) {
          ++total;
        }
      }
      for (i = 0; i < group->cylinder_count; ++i) {
        if ((group->cylinders[i].flags & 1) == 0) {
          ++total;
        }
      }
    }
    if (total == 0) {
      return 1;
    }
    for (i = 0; i < total; ++i) {
      counts[i] = 0;
    }
    for (i = 0; i < count; ++i) {
      ++counts[(qrand() >> 8) % total];
    }
    index = 0;
    for (group = object->shadow_groups; group->joint_index != 255; ++group) {
      i32 matrix_ready;

      if (count == 0) {
        continue;
      }
      matrix_ready = 0;
      for (i = 0; i < group->ellipse_count; ++i) {
        i32 j;

        if (exclusion_mask != 0 &&
            (group->ellipses[i].flags & exclusion_mask) != 0) {
          continue;
        }
        if (counts[index] != 0) {
          if (matrix_ready == 0) {
            NuMtxMulVU0(&combined, &joints[group->joint_index], world);
            matrix_ready = 1;
          }
          for (j = 0; j < counts[index]; ++j) {
            FUN_007141c0(point, &combined, (Unk7142e0Mtx *)&group->ellipses[i]);
            --count;
            positions[count] = *(NUVEC *)point;
          }
        }
        ++index;
      }
      for (i = 0; i < group->cylinder_count; ++i) {
        i32 j;

        if (exclusion_mask != 0 &&
            (group->ellipses[i].flags & exclusion_mask) != 0) {
          continue;
        }
        if (counts[index] != 0) {
          if (matrix_ready == 0) {
            NuMtxMulVU0(&combined, &joints[group->joint_index], world);
            matrix_ready = 1;
          }
          for (j = 0; j < counts[index]; ++j) {
            FUN_007142e0(point, &combined,
                         (Unk7142e0Mtx *)&group->cylinders[i]);
            --count;
            positions[count] = *(NUVEC *)point;
          }
        }
        ++index;
      }
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714770
void NuRndrAnglesZX(NUVEC *direction, NUVEC *angles) {
  NUVEC rotated;
  angles->x = NuAtan2D(direction->z, direction->y);
  NuVecRotateX(&rotated, direction, -(i32)angles->x);
  angles->z = -(f32)NuAtan2D(rotated.x, rotated.y);
}

// FUNCTION: LEGOBATMAN 0x007147f0
void Unk_007147f0(void) {
  if (currentScene.burnout_parameters.intensity == 0.0f ||
      currentScene.burnout_parameters.max_intensity == 0.0f ||
      currentScene.burnout_parameters.threshold == 1.0f) {
    currentScene.burnout_parameters.enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00714840
void Unk_00714840(void) {
  if ((f32)currentScene.dof.mode == 0.0f || currentScene.dof.strength == 0.0f ||
      currentScene.dof.near_distance == 0.0f) {
    currentScene.dof.enabled = 0;
  }
}

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h

// name is a pairing hint (saga-pc twin)
// FUNCTION: LEGOBATMAN 0x00714890
extern "C" void NuLightBurnoutEffect(i32 unused, f32 threshold, f32 intensity,
                                     f32 flare) {
  currentScene.burnout_enabled = 1;
  currentScene.burnout_intensity =
      intensity <= 2.0f ? (u8)(127.0 * intensity) : 255;
  currentScene.burnout_flare = flare;
  currentScene.burnout_threshold = threshold;
  currentScene.burnout_parameters.enabled = 1;
  currentScene.burnout_parameters.intensity_mode = 0;
  currentScene.burnout_parameters.source_available = 0;
  currentScene.burnout_parameters.start_angle = 0.0f;
  currentScene.burnout_parameters.min_intensity = 0.0f;
  currentScene.burnout_parameters.end_angle = 180.0f;
  currentScene.burnout_parameters.max_intensity = intensity;
  currentScene.burnout_parameters.intensity = 1.0f;
  currentScene.burnout_parameters.dispersion = flare;
  currentScene.burnout_parameters.fragment_glow = 0.0f;
  currentScene.burnout_parameters.threshold = threshold;
  if (intensity == 0.0f || threshold == 1.0f) {
    currentScene.burnout_parameters.enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00714980
void Unk_SetPostBlock(void *unused, BURN_PARAMETERS *src) {
  currentScene.burnout_parameters = *src;
  if (currentScene.burnout_parameters.intensity == 0.0f ||
      currentScene.burnout_parameters.max_intensity == 0.0f ||
      currentScene.burnout_parameters.threshold == 1.0f) {
    currentScene.burnout_parameters.enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007149e0
void Unk_007149e0(NU_POST_DOF_PARAMETERS *src) {
  currentScene.dof = *src;
  if ((f32)currentScene.dof.mode == 0.0f || currentScene.dof.strength == 0.0f ||
      currentScene.dof.near_distance == 0.0f) {
    currentScene.dof.enabled = 0;
  }
  if (NuRndrDoingScreenGrab != 0) {
    currentScene.dof.enabled = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00714a70
void Unk_SetFogParams(f32 a, f32 b, f32 c) {
  currentScene.dof.strength = a;
  currentScene.dof.enabled = 1;
  currentScene.dof.bias = 0;
  currentScene.dof.near_distance = b;
  currentScene.dof.mode = 3;
  currentScene.dof.far_distance = c;
  if (a == 0.0f || b == 0.0f) {
    currentScene.dof.enabled = 0;
  }
  if (NuRndrDoingScreenGrab != 0) {
    currentScene.dof.enabled = 0;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ae0
void Unk_00714ae0(f32 near_distance, f32 far_distance) {
  f32 ratio = near_distance / (near_distance + far_distance);
  near_distance = (far_distance - near_distance) * ratio + near_distance;
  Unk_SetFogParams(1.0f,
                   (far_distance * near_distance) /
                       ((far_distance - near_distance) + far_distance),
                   near_distance);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714b40
void Unk_00714b40(f32 near_distance, f32 far_distance, f32 strength) {
  f32 ratio = near_distance / (near_distance + far_distance);
  near_distance = (far_distance - near_distance) * ratio + near_distance;
  Unk_SetFogParams(strength,
                   (far_distance * near_distance) /
                       ((far_distance - near_distance) + far_distance),
                   near_distance);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ba0
extern "C" void NuTextureBlendEffect(i32 arg0, i32 arg1, NUVEC4 *parameters) {
  currentScene.texture_blend_arg0 = arg0;
  currentScene.texture_blend_enabled = 1;
  currentScene.texture_blend_arg1 = arg1;
  *(NUVEC4 *)currentScene.texture_blend_parameters = *parameters;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714bf0
extern "C" void NuCameraMotionBlurParams(const NUMTX *current) {
  currentScene.motion_params_set = 1;
  currentScene.motion_current = *current;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c10
extern "C" void NuCameraMotionBlurEffect(const NUMTX *previous,
                                         const NUMTX *current, f32 scale,
                                         f32 maximum, f32 falloff) {
  currentScene.motion_effect_set = 1;
  currentScene.motion_previous = *previous;
  currentScene.motion_current = *current;
  currentScene.motion_scale = scale;
  currentScene.motion_maximum = maximum;
  currentScene.motion_falloff = falloff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c60
extern "C" void NuAccumulationMotionBlurParams(i32 frames, f32 blend,
                                               f32 mode) {
  currentScene.accumulation_blend = blend;
  currentScene.accumulation_params_set = 1;
  currentScene.accumulation_frames = frames;
  currentScene.accumulation_mode = mode;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714c90
extern "C" void NuAccumulationMotionBlurEffect(i32 frames, f32 blend, f32 mode,
                                               i32 speed_enabled) {
  currentScene.accumulation_blend = blend;
  currentScene.accumulation_params_set = 1;
  currentScene.accumulation_effect_set = 1;
  currentScene.accumulation_frames = frames;
  currentScene.accumulation_mode = mode;
  currentScene.accumulation_speed_enabled = speed_enabled;
  motionBlurAccumActiveThisFrame = 1;
}

// FUNCTION: LEGOBATMAN 0x00714cd0
void UpdateShadowFlag(void) {
  if ((g_PCSettings.f45c == 2 && g_PCSettings.shadows_enabled) ||
      g_PCSettings.f468 == 2) {
    currentScene.unknown_3c = 1;
  } else {
    currentScene.unknown_3c = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714d10
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value) {
  switch (index) {
  case 0:
    currentScene.shadow_coefficients[0] = value;
    break;
  case 1:
    currentScene.shadow_coefficients[1] = value;
    break;
  case 2:
    currentScene.shadow_coefficients[2] = value;
    break;
  default:
    AnimationDiagnosticNoOp();
    break;
  }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714d50
extern "C" void NuDynamicLightingGetParameterfv(i32 parameter, f32 *out) {
  switch (parameter) {
  case 0:
    *out = currentScene.shadow_coefficients[0];
    break;
  case 1:
    *out = currentScene.shadow_coefficients[1];
    break;
  case 2:
    *out = currentScene.shadow_coefficients[2];
    break;
  default:
    AnimationDiagnosticNoOp();
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00714d90
void Unk_00714d90(Unk714d90Params *p) {
  if (g_unk009a6eac) {
    bool neutral = false;
    if (p->enabled && p->v[0] == 1.0f && p->v[1] == 1.0f && p->v[2] == 1.0f &&
        p->v[3] == 1.0f && p->v[4] == 0.5f && p->v[5] == 0.5f &&
        p->v[6] == 0.5f) {
      neutral = true;
    }
    currentScene.unknown_218 = *p;
    if (neutral) {
      currentScene.unknown_218.enabled = 0;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714e20
void NuLightSpeedBlurOldCameraPos(NUMTX *camera) {
  NU_POST_SPEED_PARAMETERS *parameters = &currentScene.speed_blur;
  parameters->current = *camera;
  NuMtxInv(&parameters->current, &parameters->current);
}

// FUNCTION: LEGOBATMAN 0x00714e50
void SetUnk029f2d6c(Unk714e50Params *p) {
  currentScene.unknown_23c = *p;
  currentScene.unknown_23c.enabled = 1;
}

// FUNCTION: LEGOBATMAN 0x00714e70
void SetUnk029f2d88(i32 v) { currentScene.backbuffer_copy_texture = v; }

// FUNCTION: LEGOBATMAN 0x00714e80
void Unk_00714e80(i32 value) { g_unk009a6ea0 = value; }

// FUNCTION: LEGOBATMAN 0x00714e90
void Unk_00714e90(f32 value) { g_unk029f3f7c = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ea0
extern "C" f32 NuCeilf(f32 value) {
  f32 result = (i32)value;
  if (result < value) {
    result += 1.0f;
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00714ee0
extern "C" f32 NuRndrClampf(f32 value, f32 minimum, f32 maximum) {
  return value < minimum ? minimum : (value > maximum ? maximum : value);
}

struct Unk714f20Cam {
  char pad0[0x40];
  u32 flags;
  char pad44[0x268 - 0x44];
  u8 lightBits;
};

struct Unk714f20Col {
  u32 r, g, b;
  f32 a;
};

struct Unk714f20Light {
  i32 type;
  u8 active;
  char pad5[0x1b];
  Unk714f20Col col;
  char pad30[0x10];
  f32 nearDist;
  f32 farDist;
  char pad48[0x9c - 0x48];
  f32 pos[3];
  f32 spot;
  char padac[0xe4 - 0xac];
  numtx_s mtx;
};

struct NuPostFilterGen;

// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
struct Unk714f20Vec {
  f32 x, y, z, w;
};
struct Unk714f20Spot {
  Unk714f20Vec pos;
  Unk714f20Col col;
  f32 extra[4];
  numtx_s mtx;
};
struct Unk714f20Buf {
  Unk714f20Vec pointPos[4];
  Unk714f20Col pointCol[4];
  f32 pointExtra[4];
  Unk714f20Spot spot;
};
// GLOBAL: LEGOBATMAN 0x02a10a60
extern Unk714f20Buf g_unk02a10a60;

// FUNCTION: LEGOBATMAN 0x00714f20
void FUN_00714f20(i32 a, f32 *v) {
  Unk714f20Cam *cam = (Unk714f20Cam *)a;
  if (cam != 0 && g_unk029dcc24 == 1 && (cam->flags & 0xf) != 0) {
    u32 mode = (cam->flags >> 14) & 3;
    if (mode != 0 && mode != 2) {
      i32 count = Unk_006ff520();
      Unk714f20Light **lights = (Unk714f20Light **)Unk_006ff530();
      i32 nPoint = 0;
      i32 nSpot = 0;
      i32 maxPoint = (cam->lightBits >> 4) & 7;
      u8 spotBit = cam->lightBits & 0x80;
      i32 maxSpot = 0 < spotBit;
      memset(&g_unk02a10a60, 0, sizeof(g_unk02a10a60));
      for (i32 i = 0; i != count; i++) {
        Unk714f20Light *l = lights[i];
        if (l != 0 && l->active != 0) {
          if (l->type == 1) {
            if (nPoint < maxPoint) {
              g_unk02a10a60.pointPos[nPoint].x = l->pos[0];
              g_unk02a10a60.pointPos[nPoint].y = l->pos[1];
              g_unk02a10a60.pointPos[nPoint].z = l->pos[2];
              g_unk02a10a60.pointPos[nPoint].w = l->nearDist;
              g_unk02a10a60.pointCol[nPoint] = l->col;
              g_unk02a10a60.pointCol[nPoint].a =
                  1.0f / (l->farDist - l->nearDist);
              g_unk02a10a60.pointExtra[nPoint] = l->spot;
              nPoint++;
            }
          } else if (l->type == 2 && nSpot < maxSpot) {
            g_unk02a10a60.spot.pos.x = l->pos[0];
            g_unk02a10a60.spot.pos.y = l->pos[1];
            g_unk02a10a60.spot.pos.z = l->pos[2];
            g_unk02a10a60.spot.pos.w = l->nearDist;
            g_unk02a10a60.spot.col = l->col;
            g_unk02a10a60.spot.col.a = 1.0f / (l->farDist - l->nearDist);
            g_unk02a10a60.spot.extra[0] = l->spot;
            g_unk02a10a60.spot.mtx = l->mtx;
            nSpot++;
          }
        }
      }
      if (nPoint != 0)
        FUN_00692d10(0x65, &g_unk02a10a60);
      if (nSpot != 0)
        FUN_00692d10(0x69, &g_unk02a10a60.spot);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00715140
static void OctreeSetClipResults(u8 *results, i32 *instances, i32 clip,
                                 i32 count) {
  i32 i;
  for (i = 0; i < count; ++i) {
    i32 instance = instances[i];
    results[instance >> 2] |= (u8)(clip << ((instance & 3) * 2));
  }
}
