// nu2api/nu3d/unk_00593480.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nucore/common.h"
#include "../nucore/nuthread.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
// ---- NuFmvPlayV (0x593600) ----
#include "../nucore/nuapi_unk.h"
#include <stdarg.h>

struct Unk5934Mtl {
  char pad0[0x40];
  u32 word;
  char pad44[0x70 - 0x44];
  f32 opacity;
};
// The movie's memory block and video stream, and the two movie slots.
struct Unk5936Slot {
  virtual bool Init(void *start, i32 size, i32 flag);
  virtual void Close();
  virtual void *Alloc(i32 size, i32 align);
  virtual void Free(void *p);
  u8 used;
};
struct Unk5936Stream {
  virtual bool Open(const char *name, i32 language, Unk5936Slot *buf, void *mtl,
                    i32 flags);
  virtual bool ReOpen(const char *name);
  virtual void Close();
  virtual void Start();
  virtual void Stop();
  virtual void SetVolume(f32 volume);
  virtual i32 GetState();
  virtual i32 Update(void *mtl, f32 sx, f32 sy, f32 alpha);
  u8 open;
};
struct Unk593ff0 {
  Unk5934Mtl *mtl;
  u8 open;               // 0x4
  Unk5936Slot *buf;      // 0x8
  Unk5936Stream *stream; // 0xc
};

// GLOBAL: LEGOBATMAN 0x0095e610
static i32 g_unk0095e610[3] = {-1};
// GLOBAL: LEGOBATMAN 0x00a94000
Unk5934Mtl *g_unk00a94000 = 0;
// GLOBAL: LEGOBATMAN 0x00a94004
Unk593ff0 g_unk00a94004[2] = {0};

// FUNCTION: LEGOBATMAN 0x00593480
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk_005934a0_s {
  u8 flag; // 0x0
  void Clear();
};

// FUNCTION: LEGOBATMAN 0x005934a0
void Unk_005934a0_s::Clear() { flag = 0; }

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// FUNCTION: LEGOBATMAN 0x005934b0
static void Unk_005934b0(u32 ms) { Sleep(ms); }

struct numtl_s;
numtl_s *NuMtlCreateEx(i32 count, u32 plane);
numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);
struct numtl_s;
void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOBATMAN 0x005934c0
void FUN_005934c0(void) {
  g_unk00a94004[0].open = 0;
  g_unk00a94004[1].open = 0;
  g_unk00a94000 = (Unk5934Mtl *)NuMtlCreateEx(1, 10);
  g_unk00a94004[0].mtl = (Unk5934Mtl *)NuMtlCreateEx3D(1, 10);
  g_unk00a94004[1].mtl = (Unk5934Mtl *)NuMtlCreateEx3D(1, 10);
  for (i32 i = 0; i < 3; i++) {
    Unk5934Mtl *g = g_unk00a94000;
    Unk5934Mtl *m;
    if (i == 2) {
      m = g;
    } else {
      m = g_unk00a94004[i].mtl;
    }
    u32 w = m->word;
    m->opacity = 1.0f;
    w = (w & 0xff9ff5f0) | (u32)(i != 2 ? 1 : 0) & 0xf | 0x14c500;
    m->word = w;
    if (m != g) {
      m->word = w & 0xffff3fff;
    }
    NuMtlUpdate((numtl_s *)m);
  }
}

i32 NuFileExists(char *name);

// FUNCTION: LEGOBATMAN 0x00593560
static bool Unk_00593560(char *name) {
  return NuFileExists(name) ? true : false;
}

// FUNCTION: LEGOBATMAN 0x00593570
void NuFmvCriticalSection(i32 index, i32 lock) {
  if (g_unk0095e610[0] == -1) {
    for (i32 i = 0; i < 3; i++)
      g_unk0095e610[i] = NuThreadCreateCriticalSection();
  }
  if (index == -1) {
    for (i32 i = 0; i < 3; i++) {
      if (lock)
        NuThreadCriticalSectionBegin(g_unk0095e610[i]);
      else
        NuThreadCriticalSectionEnd(g_unk0095e610[i]);
    }
  } else if (lock)
    NuThreadCriticalSectionBegin(g_unk0095e610[index]);
  else
    NuThreadCriticalSectionEnd(g_unk0095e610[index]);
}

typedef i32 (*Unk5936Input)(void);
typedef void (*Unk5936Draw)(void);
class NuFmvStreamPCBink;
struct FmvSlot18;
bool NuFmvAllocSlots(i32 unused, NuFmvStreamPCBink **stream, FmvSlot18 **slot);

void NuSoundMgrStopAllWait(i32 wait);
char *NuStrIStr(char *text, char *substring);
i32 NuStrCpy(char *dst, const char *src);
char *NuStrRChr(char *s, char c);
i32 NuStrICmp(const char *a, const char *b);
extern "C" i32 NuFileExtConvert(char *dest, char *path, i32 size);
i32 NuFileExists(char *name);
i32 NuVideoGetAspect(void);
i32 NuVideoSetSwapMode(i32 mode);
i32 NuRndrBeginScene(i32 flags);
void NuRndrEndScene(void);
void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
i32 NuRndrSwapScreen(i32 mode);
void NuTimeGet(NUTIME *t);
void NuTimeSub(NUTIME *t, NUTIME *a, NUTIME *b);
f32 NuTimeSeconds(NUTIME *t);
i32 NuLanguageGet(void);
void NuPadUpdatePads(void);
void FUN_00594f50(f32 dt);
void _NuFmvInitSubtitles(char *filename, VARIPTR *mem, VARIPTR mem_end,
                         u32 arg);

// GLOBAL: LEGOBATMAN 0x00a94000
extern void *g_unk00a94000_mtl;

static __forceinline void Unk_FmvLockAll(void) {
  if (g_unk0095e610[0] == -1) {
    for (i32 i = 0; i < 3; i++)
      g_unk0095e610[i] = NuThreadCreateCriticalSection();
  }
  for (i32 i = 0; i < 3; i++)
    NuThreadCriticalSectionBegin(g_unk0095e610[i]);
}

static __forceinline void Unk_FmvUnlockAll(void) {
  if (g_unk0095e610[0] == -1) {
    for (i32 i = 0; i < 3; i++)
      g_unk0095e610[i] = NuThreadCreateCriticalSection();
  }
  for (i32 i = 0; i < 3; i++)
    NuThreadCriticalSectionEnd(g_unk0095e610[i]);
}

#define Unk_FmvClearScreen()                                                   \
  do {                                                                         \
    i32 old = NuVideoSetSwapMode(1);                                           \
    i32 i = 2;                                                                 \
    do {                                                                       \
      NuRndrBeginScene(1);                                                     \
      NuRndrClear(0xb00, 0, 1.0f);                                             \
      NuRndrEndScene();                                                        \
      NuRndrSwapScreen(0);                                                     \
      i--;                                                                     \
    } while (i != 0);                                                          \
    NuVideoSetSwapMode(old);                                                   \
  } while (0)

// FUNCTION: LEGOBATMAN 0x00593600
i32 NuFmvPlayV(i32 option, ...) {
  va_list ap;
  char path[0x200];
  char subname[0x200];
  char *name = 0;
  i32 mode = 1;
  char *subs = 0;
  u32 sub_arg = 0;
  f32 *volume = 0;
  i32 (*callback)(void) = 0;
  void (*draw)(void) = 0;
  void *start = 0;
  void *end = 0;
  i32 stop = 1;
  Unk5936Stream *stream;
  Unk5936Slot *slot;
  NUTIME now, last, dt;
  void *sub_mem;
  VARIPTR mem, mem_end;
  struct {
    f32 x, y;
  } scale;
  f32 fade;
  i32 st, skip, stopped;

  va_start(ap, option);
  while (option != 1) {
    switch (option) {
    case 2:
      name = va_arg(ap, char *);
      break;
    case 4:
      mode = va_arg(ap, i32);
      break;
    case 5:
      subs = va_arg(ap, char *);
      break;
    case 6:
      sub_arg = va_arg(ap, u32);
      break;
    case 14:
      volume = va_arg(ap, f32 *);
      break;
    case 7:
      callback = va_arg(ap, Unk5936Input);
      break;
    case 15:
      draw = va_arg(ap, Unk5936Draw);
      break;
    case 8:
      start = va_arg(ap, void *);
      end = va_arg(ap, void *);
      break;
    case 13:
      stop = 0;
      break;
    case 10:
      (void)va_arg(ap, i32);
      break;
    case 11:
      (void)va_arg(ap, i32);
      break;
    case 12:
      (void)va_arg(ap, i32);
      break;
    case 17:
      (void)va_arg(ap, i32);
      break;
    }
    option = va_arg(ap, i32);
  }

  if (name == 0)
    return 0;
  NuFmvCriticalSection(-1, 1);
  NuSoundMgrStopAllWait(stop);
  if (NuStrIStr(name, ".bik") != 0)
    NuStrCpy(path, name);
  else
    NuFileExtConvert(path, name, 0x200);
  i32 aspect = NuVideoGetAspect();
  scale.x = 1.0f;
  scale.y = 1.0f;
  switch (mode) {
  case 0:
    if (aspect == 1) {
      scale.x = 0.75f;
      scale.y = 1.0f;
    }
    break;
  case 1:
    scale.x = 1.0f;
    scale.y = 1.0f;
    break;
  case 2:
    if (aspect == 0) {
      scale.x = 1.0f;
      scale.y = 0.75f;
    }
    break;
  case 3:
    if (aspect == 0) {
      scale.x = 1.3333334f;
      scale.y = 1.3333334f;
    }
    break;
  case 4:
  case 5:
  case 6:
    NuFmvCriticalSection(-1, 0);
    return 0;
  }
  if (NuStrICmp(path, "FMVLEGAL.BIK") != 0 && !Unk_00593560(path)) {
    NuFmvCriticalSection(-1, 0);
    return 0;
  }
  Unk_FmvClearScreen();
  if (!NuFmvAllocSlots((i32)path, (NuFmvStreamPCBink **)&stream,
                       (FmvSlot18 **)&slot)) {
    NuFmvCriticalSection(-1, 0);
    return 0;
  }
  if (!slot->Init(start, (i32)end, 1)) {
    NuFmvCriticalSection(-1, 0);
    stream->open = 0;
    slot->used = 0;
    return 0;
  }
  sub_mem = 0;
  if (subs != 0) {
    NuStrCpy(subname, subs);
    char *ext = NuStrRChr(subname, '.');
    NuStrCpy(ext, ".sub");

    mem.void_ptr = slot->Alloc(0x19000, 0x10);
    sub_mem = mem.void_ptr;
    mem_end.u8_ptr = mem.u8_ptr + 0x19000;
    _NuFmvInitSubtitles(subname, &mem, mem_end, sub_arg);
  }
  i32 lang = NuLanguageGet();
  if (lang == 3)
    lang = 2;
  if (!stream->Open(path, lang, slot, g_unk00a94000, 6)) {
    NuFmvCriticalSection(-1, 0);
    if (sub_mem != 0)
      slot->Free(sub_mem);
    slot->Close();
    stream->open = 0;
    slot->used = 0;
    return 0;
  }
  nuapi.unkb4 = 1;
  fade = 1.0f;
  stopped = 0;
  skip = 0;
  stream->Start();
  NuPadUpdatePads();
  NuTimeGet(&last);
  do {
    st = 0;
    if (callback != 0)
      st = callback();
    if (skip == 0 && st == 2)
      skip = 1;
    if (skip != 0) {
      if (fade > 0.0f) {
        fade -= 0.03333333507180214;
        if (fade < 0.0f) {
          stream->Stop();
          fade = 0.0f;
        }
      }
    }
    if (stopped == 0) {
      if (st == 1 || fade == 0.0f) {
        stream->Stop();
        stopped = 1;
      }
    }
    if (volume != 0)
      stream->SetVolume(fade * *volume);
    else
      stream->SetVolume(fade);
    st = stream->Update(g_unk00a94000, scale.x, scale.y, fade);
    NuTimeGet(&now);
    NuTimeSub(&dt, &now, &last);
    last = now;
    f32 elapsed = NuTimeSeconds(&dt);
    if (st == 1) {
      NuRndrBeginScene(1);
      if (draw != 0)
        draw();
      if (subs != 0)
        FUN_00594f50(elapsed);
      NuRndrEndScene();
    }
    NuPadUpdatePads();
    NuRndrSwapScreen(0);
  } while (st != 3);
  if (sub_mem != 0)
    slot->Free(sub_mem);
  nuapi.unkb4 = 0;
  stream->Close();
  stream->open = 0;
  slot->Close();
  slot->used = 0;
  Unk_FmvClearScreen();
  NuFmvCriticalSection(-1, 0);
  NuPadUpdatePads();
  return 1;
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// FUNCTION: LEGOBATMAN 0x00593da0
Unk593ff0 *Unk_00593da0(char *name, void *start, i32 end) {
  char path[0x200];
  if (name == 0)
    return 0;
  if (NuStrIStr(name, ".bik") != 0 && Unk_00593560(name))
    NuStrCpy(path, name);
  else
    NuFileExtConvert(path, name, 0x200);
  if (!Unk_00593560(path))
    return 0;
  Unk593ff0 *movie =
      g_unk00a94004[0].open ? &g_unk00a94004[1] : &g_unk00a94004[0];
  movie->open = 1;
  if (!NuFmvAllocSlots((i32)path, (NuFmvStreamPCBink **)&movie->stream,
                       (FmvSlot18 **)&movie->buf)) {
    movie->open = 0;
    return 0;
  }
  movie->buf->Init(start, end, 0);
  i32 lang = NuLanguageGet();
  if (lang == 3)
    lang = 2;
  if (!movie->stream->Open(path, lang, movie->buf, movie->mtl, 9)) {
    movie->stream->open = 0;
    movie->buf->Close();
    movie->buf->used = 0;
    movie->open = 0;
    return 0;
  }
  movie->stream->Start();
  return movie;
}

// FUNCTION: LEGOBATMAN 0x00593ef0
void Unk_00593ef0(Unk593ff0 *movie, char *name) {
  char path[0x200];
  if (NuStrIStr(name, ".bik") != 0 && Unk_00593560(name))
    NuStrCpy(path, name);
  else
    NuFileExtConvert(path, name, 0x200);
  if (!movie->stream->ReOpen(path)) {
    movie->stream->Stop();
    while (movie->stream->GetState() != 3)
      Unk_005934b0(1);
    movie->stream->Close();
    i32 lang = NuLanguageGet();
    if (lang == 3)
      lang = 2;
    movie->stream->Open(path, lang, movie->buf, movie->mtl, 0x19);
    movie->stream->Start();
  }
}

// FUNCTION: LEGOBATMAN 0x00593ff0
void Unk_00593ff0(Unk593ff0 *movie) {
  movie->stream->Stop();
  while (movie->stream->GetState() != 3)
    Unk_005934b0(1);
  movie->stream->Close();
  movie->stream->open = 0;
  movie->buf->Close();
  movie->buf->used = 0;
  movie->open = 0;
}

// FUNCTION: LEGOBATMAN 0x00594060
void Unk_00594060(void) {}

// FUNCTION: LEGOBATMAN 0x00594070
i32 Unk_00594070(Unk593ff0 *movie) {
  i32 state = movie->stream->GetState();
  if (state == 3)
    return 1;
  return state == 2 ? 3 : 0;
}

// FUNCTION: LEGOBATMAN 0x005940a0
void Unk_005940a0(void) {}
