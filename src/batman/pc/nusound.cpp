// batman/pc/nusound.cpp (anchors 0x005350f0 and 0x00535950).
#include "../../nu2api/nucore/nuapi_unk.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_api.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numusic/numusic_types.h"
#include "../../nu2api/nusound/nusound_api.h"
#include "../soundqueue_unk.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

struct SoundQueue;

struct UnkNuSoundChannel;
struct UnkNuSoundMgr { // size 0xda8
  char pad[0xd0c];
  UnkNuSoundChannel *channels; // 0xd0c
  char padd10[4];
  unsigned char unk_d14; // 0xd14
  int direct_sound;      // 0xd18
  char padd1c[0xda8 - 0xd1c];
  UnkNuSoundMgr();
  ~UnkNuSoundMgr();
  int Unk00534690(int chan, int flag);
  void Unk005347a0(int i, char b, float f, int v);
  void Unk00534aa0(int i, float *pos, int flag);
  void Unk00535ea0();
  void Unk00535f10();
};
typedef struct nucamera_s NUCAMERA;
extern "C" NUCAMERA global_camera;

// 0x40c-byte per-channel records; only the bytes at +0x404/+0x405 are known.
struct UnkNuSoundChannel {
  unsigned char pad[0x404];
  // Set by the sample worker thread, read by the game thread.
  volatile unsigned char active;
  volatile unsigned char busy;
  unsigned char pad2[0x40c - 0x406];
};
struct Unk009e5db0Record {
  unsigned char pad[8];
  int unk8;
  unsigned char pad2[0x1c - 0xc];
};
struct Unk535dd0If {
  virtual long __stdcall QueryInterface(const void *iid, void **out);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
};

char *g_unk0094daa0 = ".ogg";
char *g_unk0094daa4 = ".wav";
float g_unk0094daa8 = 15.0f;
f32 g_nuSoundFadeStart = 2.0f;
int g_unk0094dab8 = 1;
int g_unk0094dabc = 2;
i32 PCStereoChannel1B = 3;
int g_unk0094dacc = -300;
int g_unk0094dad0 = -300;
static int g_unk0094dad8 = 133;
int g_unk0094dae0 = 1;
int g_nuSoundVolumeScale = 16384;
CRITICAL_SECTION g_unk009d5d78 = {0};
int g_nuSoundInitialised = 0;
float g_nuSoundVolumeTable[0x4000] = {0};
char g_unk009e5d98[24] = {0};
static Unk009e5db0Record *g_nuSoundUnk009e5db0 = 0;
char g_unk009e5db4[24] = {0};
static int g_nuSoundUnk009e5dcc = 0;
int g_nuSoundUnk009e5dd0 = 0;
int g_nuSoundUnk009e5dd8 = 0;
// Wanted-channel bit mask, shared with the loader thread, 0x00534de0.
volatile unsigned short *g_nuSoundUnk009e5ddc = 0;
int g_nuSoundUnk009e5de0 = 0;
int g_nuSoundUnk009e5de4 = 0;
SoundQueue *g_nuSoundObjs[2] = {0};
int g_unk009e5df0 = 0;
int g_nuSoundUnk009e5df4 = 0;
int g_unk009e5df8 = 0;
int g_unk009e5dfc = 0;
// Static: no store through an entry pointer can change them, so VC8 loads them
// early.
static int g_unk009e5e00 = 0;
static int g_unk009e5e04 = 0;
static int g_unk009e5e08 = 0;
HANDLE g_nuSoundThreadEvent = 0;
int g_nuSoundThreadRunning = 0;
volatile unsigned char g_nuSoundThreadQuit = 0;
int g_nuSoundUnk009e5e18 = 0;
Unk535dd0If *g_nuSoundUnk009e5e1c = 0;
void *g_unk009e5e20 = 0;
int g_unk009e5e28 = 0;
UnkNuSoundMgr g_nuSoundMgr;
NUVEC nusound_special_positions[5] = {0};

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

int Unk_00533c70(FILE *file, __int64 offset, int origin) {
  if (!file)
    return -1;
  return fseek(file, (long)offset, origin);
}

void NuSoundSystemResume(void) {
  if (g_nuSoundInitialised) {
    g_nuSoundObjs[0]->Resume();
    g_nuSoundObjs[1]->Resume();
  }
}
struct NuSoundVolVtbl {
  char pad[0x3c];
  void(__stdcall *set_volume)(void *self, int value);
};
struct NuSoundVolIf {
  NuSoundVolVtbl *vt;
};

// Inlined wherever the table is indexed.
__forceinline float NuSoundVolume(int vol) {
  if (vol > 0x3fff)
    vol = 0;
  return g_nuSoundVolumeTable[vol];
}

void NuSoundSetVolumeI(NuSoundVolIf *self, int volume) {
  volume += g_unk0094dad0;
  volume &= (volume > 0) - 1;
  int v = volume;
  if (0) {
  }
  if (v < -10000) {
    v = -10000;
  }
  self->vt->set_volume(self, v);
}

void NuSoundSetVolumeF(NuSoundVolIf *self, float volume) {
  int w = (int)volume;
  w += g_unk0094dad0;
  w &= (w > 0) - 1;
  int v = w;
  if (v < -10000) {
    v = -10000;
  }
  self->vt->set_volume(self, v);
}

struct Unk_00533d40_s {
  u8 unk_00[0xd14];
  u8 value; // 0xd14
  void Set(u8 v);
};

void Unk_00533d40_s::Set(u8 v) { value = v; }

struct Unk_00533d50_s {
  u8 unk_00[0xd18];
  i32 value; // 0xd18
  i32 Get();
};

i32 Unk_00533d50_s::Get() { return value; }

void Unk_00533d60(void *mtx) { g_unk009e5e20 = mtx; }

void *FUN_00533d70(void) {
  return g_unk009e5e20 ? g_unk009e5e20 : ((char *)&global_camera);
}

struct Unk533e20If {
  virtual long __stdcall QueryInterface(const void *iid, void **out);
  virtual unsigned long __stdcall AddRef();
  virtual unsigned long __stdcall Release();
};
struct Unk533e20Slot {
  Unk533e20If *obj;
  char pad4[0x404 - 4];
  unsigned char flag;
  char pad405[0x40c - 0x405];
};
struct Unk533e20Obj {
  char pad0[0xd0c];
  Unk533e20Slot *slots;
  void FreeSlot(int i);
};
void operator delete(void *);

void *SoundQueue::ScalarDelete(u32 flags) {
  Shutdown();
  if (flags & 1)
    operator delete(this);
  return this;
}

struct Unk533de0Obj {
  char pad[0xda8];
  Unk533de0Obj();
};

static __declspec(noinline) int Unk_00533da0(int value, int rate) {
  return ((abs(value) * rate) / 4096) * 48 / (rate / 1000);
}
Unk533de0Obj::Unk533de0Obj() {
  memset(this, 0, 0xda8);
  if (!g_unk009e5df0) {
    InitializeCriticalSection(&g_unk009d5d78);
    g_unk009e5df0 = 1;
  }
}

void Unk533e20Obj::FreeSlot(int i) {
  EnterCriticalSection((CRITICAL_SECTION *)g_unk009e5db4);
  if (slots[i].obj) {
    slots[i].obj->Release();
    slots[i].obj = 0;
  }
  slots[i].obj = 0;
  slots[i].flag = 0;
  LeaveCriticalSection((CRITICAL_SECTION *)g_unk009e5db4);
}

// DirectSound interfaces, declared by vtable slot (stdcall, self last).
struct NuDSound {
  virtual int __stdcall V0();
  virtual int __stdcall V1();
  virtual int __stdcall V2();
  virtual int __stdcall CreateSoundBuffer(void *desc, void **out, void *outer);
  virtual int __stdcall GetCaps(void *caps);
  virtual int __stdcall V5();
  virtual int __stdcall SetCooperativeLevel(void *hwnd, unsigned level);
  virtual int __stdcall V7();
  virtual int __stdcall GetSpeakerConfig(unsigned *cfg);
};
struct NuDSoundBuffer {
  virtual int __stdcall QueryInterface(const void *iid, void **out);
  virtual int __stdcall V1();
  virtual int __stdcall Release();
  virtual int __stdcall V3();
  virtual int __stdcall V4();
  virtual int __stdcall V5();
  virtual int __stdcall GetVolume(long *volume);
  virtual int __stdcall V7();
  virtual int __stdcall V8();
  virtual int __stdcall GetStatus(unsigned *status);
  virtual int __stdcall V10();
  virtual int __stdcall Lock(unsigned off, unsigned bytes, void **p1,
                             unsigned *b1, void **p2, unsigned *b2,
                             unsigned flags);
  virtual int __stdcall V12();
  virtual int __stdcall V13();
  virtual int __stdcall SetFormat(void *fmt);
  virtual int __stdcall V15();
  virtual int __stdcall V16();
  virtual int __stdcall V17();
  virtual int __stdcall Stop();
  virtual int __stdcall Unlock(void *p1, unsigned b1, void *p2, unsigned b2);
};
struct NuDSound3DListener {
  virtual int __stdcall V0();
  virtual int __stdcall V1();
  virtual int __stdcall V2();
  virtual int __stdcall V3();
  virtual int __stdcall V4();
  virtual int __stdcall V5();
  virtual int __stdcall V6();
  virtual int __stdcall V7();
  virtual int __stdcall V8();
  virtual int __stdcall V9();
  virtual int __stdcall V10();
  virtual int __stdcall V11();
  virtual int __stdcall V12();
  virtual int __stdcall SetOrientation(float fx, float fy, float fz, float tx,
                                       float ty, float tz, unsigned apply);
  virtual int __stdcall SetPosition(float x, float y, float z, unsigned apply);
  virtual int __stdcall SetRolloffFactor(float f, unsigned apply);
  virtual int __stdcall V16();
  virtual int __stdcall CommitDeferredSettings();
};
struct NuSoundBufDesc {
  unsigned size, flags, bytes, reserved;
  void *wfx;
  unsigned guid3d[4];
};
struct NuSoundFormat {
  unsigned short tag, channels;
  unsigned rate, avg;
  unsigned short align, bits, cb;
};
struct Unk535dd0If;
extern "C" int __stdcall DirectSoundCreate(void *guid, NuDSound **ds,
                                           void *outer);
extern HWND g_hwnd;
extern "C" const GUID IID_IDirectSound3DListener;

struct Unk533e90Mgr {
  char pad0[5];
  unsigned char b5;
  unsigned char b6;
  char pad7[0xd18 - 7];
  NuDSound *ds;
  unsigned capsSize;
  char capsRest[0x5c];
  unsigned speaker;
  NuDSoundBuffer *buf;
  NuSoundBufDesc desc;
  void FUN_00533e90(int a, unsigned char b, unsigned char c);
};

void Unk533e90Mgr::FUN_00533e90(int a, unsigned char b, unsigned char c) {
  b5 = b;
  b6 = c;
  int hr = 0;
  hr = DirectSoundCreate(0, &ds, 0);
  if (hr >= 0) {
    ds->SetCooperativeLevel(g_hwnd, 2);
    capsSize = 0x60;
    ds->GetCaps(&capsSize);
    ds->GetSpeakerConfig(&speaker);
    NuSoundBufDesc *p = &desc;
    memset(&p->flags, 0, 0x20);
    desc.size = 0x24;
    desc.bytes = 0;
    desc.wfx = 0;
    desc.flags = 0x11;
    ds->CreateSoundBuffer(&desc, (void **)&buf, 0);
    if (buf) {
      NuSoundFormat fmt;
      fmt.tag = 1;
      fmt.channels = 2;
      fmt.bits = 0x10;
      fmt.rate = 0xac44;
      fmt.align = 4;
      fmt.avg = 0x2b110;
      fmt.cb = 0;
      buf->SetFormat(&fmt);
    }
    buf->QueryInterface((char *)&IID_IDirectSound3DListener,
                        (void **)&g_nuSoundUnk009e5e1c);
    NuDSound3DListener *&l = (NuDSound3DListener *&)g_nuSoundUnk009e5e1c;
    if (l) {
      l->SetPosition(0.0f, 0.0f, 0.0f, 1);
      l->SetOrientation(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1);
      l->SetRolloffFactor(0.0f, 1);
      l->CommitDeferredSettings();
    }
    memset((char *)this + 0xc, 0, 0xd00);
    g_nuSoundObjs[0] = new SoundQueue((SqSound *)g_nuSoundMgr.direct_sound, 6);
    g_nuSoundObjs[1] = new SoundQueue((SqSound *)g_nuSoundMgr.direct_sound, 6);
  }
}

struct Unk534bb0Vtbl {
  char pad0[0x44];
  void(__stdcall *setVol)(void *, int);
};
struct Unk534bb0Obj {
  Unk534bb0Vtbl *vt;
};
struct Unk534bb0Ent {
  char pad0[0xc];
  Unk534bb0Obj *obj;
  char pad10[0xc];
  int slot;
  char pad20[0x14];
};
struct Unk534bb0Slot {
  char pad0[0x408];
  int rate;
};
struct Unk534bb0Mgr {
  Unk534bb0Ent ents[1];
  char padx[0xd0c - 0x34];
  Unk534bb0Slot *slots;
  void FUN_00534bb0(int i, int v);
};

struct Unk5340d0Slot {
  char pad0[4];
  char name[0x400];
  unsigned char flag;
  char pad405[0x40c - 0x405];
};
struct Unk5340d0Obj {
  char pad0[0xd0c];
  Unk5340d0Slot *slots;
  void FUN_005340d0(const char *name, int i);
};

void Unk5340d0Obj::FUN_005340d0(const char *name, int i) {
  slots[i].flag = 1;
  NuStrCpy(slots[i].name, name);
  NuStrLwr(slots[i].name, slots[i].name);
  int len = NuStrLen(name);
  if (len > 2) {
    if (slots[i].name[len - 1] == 'l' && slots[i].name[len - 2] == '_') {
      slots[i].name[len - 2] = 0;
    }
  }
  NuStrCat(slots[i].name, g_unk0094daa0);
}

struct nudathdr_s;
// WavReader (src/batman/unk_0053a490.cpp): only the members used here.
#pragma pack(push, 4)
class WavReader {
public:
  WavReader();
  virtual ~WavReader();
  virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
  virtual HRESULT Close();
  virtual void *GetFormat();
  virtual unsigned GetSize();
  virtual HRESULT ResetFile();
  virtual HRESULT Read(unsigned char *buf, unsigned size, unsigned *read);
  unsigned data[15];
};
#pragma pack(pop)

struct Unk534160Slot {
  NuDSoundBuffer *buffer;
  char name[0x400];
  unsigned char valid;
  unsigned char failed;
  unsigned frequency;
};
struct Unk534160Obj {
  char pad0[0xd0c];
  Unk534160Slot *slots;
  char pad0d10[0xd18 - 0xd10];
  NuDSound *factory;
  int FUN_00534160(char *name, int index);
};
struct Unk534160Guid {
  unsigned long a;
  unsigned short b, c;
  unsigned char d[8];
};
struct Unk534160Desc {
  unsigned size, flags, bytes, reserved;
  void *wfx;
  Unk534160Guid guid;
};
extern "C" const GUID GUID_NULL;
extern "C" void NuFileGetAppDirectory(char *dest);
void Unk_00533c20(void);
void Unk_00533c40(void);

// Stand-in for the empty debug hook 0x00533c20: a known body that clobbers
// nothing lets FUN_00534160 keep desc.bytes in eax across the call.
static void FUN_00533c20(...) {}

int Unk534160Obj::FUN_00534160(char *name, int index) {
  WavReader reader;
  WAVEFORMATEX format;
  Unk534160Desc desc;
  void *data[2];
  unsigned data_bytes[2];
  unsigned read_bytes;
  char path[0x104];
  char directory[0x104];
  if (g_unk0094dae0 == 0) {
    return -1;
  }
  if (index > g_nuSoundUnk009e5de4) {
    Unk_00533c20();
  }
  if (factory == 0) {
    slots[index].failed = 1;
    return 0;
  }
  if (g_nuSoundUnk009e5e18 != 0) {
    sprintf(path, "%s", name);
  } else {
    NuFileGetAppDirectory(directory);
    sprintf(path, "%s%s", directory, name);
  }
  if (reader.Open((nudathdr_s *)g_nuSoundUnk009e5e18, path, &format) >= 0) {
    memset(&desc, 0, sizeof(desc));
    desc.size = sizeof(desc);
    desc.flags = 0xb8;
    desc.guid = *(const Unk534160Guid *)&GUID_NULL;
    desc.bytes = reader.GetSize();
    desc.wfx = &format;
    if (desc.bytes > 0x0fffffff) {
      FUN_00533c20(path, 0x0fffffff);
    }
    if (desc.bytes < 4) {
      FUN_00533c20(path, 4);
    }
    slots[index].frequency = format.nSamplesPerSec;
    int result =
        factory->CreateSoundBuffer(&desc, (void **)&slots[index].buffer, 0);
    if (result < 0) {
      ((void (*)(char *))Unk_00533c40)(path);
      reader.Close();
      slots[index].failed = 1;
      return 0;
    }
    result = slots[index].buffer->Lock(0, desc.bytes, &data[0], &data_bytes[0],
                                       &data[1], &data_bytes[1], 0);
    if (result < 0) {
      ((void (*)(char *))Unk_00533c40)(path);
      reader.Close();
      slots[index].failed = 1;
      return 0;
    }
    result = reader.Read((unsigned char *)data[0], data_bytes[0], &read_bytes);
    if (result < 0 || read_bytes != desc.bytes) {
      ((void (*)(char *))Unk_00533c40)(path);
      slots[index].failed = 1;
    }
    slots[index].buffer->Unlock(data[0], data_bytes[0], data[1], data_bytes[1]);
    reader.Close();
    slots[index].valid = 1;
    return 1;
  }
  slots[index].failed = 1;
  return 0;
}

struct Unk5344f0Obj : Unk534160Obj {
  int FUN_005344f0(char *name, int index);
};

int Unk5344f0Obj::FUN_005344f0(char *name, int index) {
  if (NuStrICmp(".wav", g_unk0094daa4) == 0)
    return FUN_00534160(name, index);
  ((void (*)(char *))Unk_00533c20)(g_unk0094daa4);
}

struct Unk534540Slot {
  NuDSoundBuffer *buf;
  char pad4[0x404 - 4];
  // Set by the sample worker thread, read by the game thread.
  volatile unsigned char unk_404;
  volatile unsigned char unk_405;
  char pad406[0x40c - 0x406];
};
struct Unk534540Play {
  virtual int __stdcall V0();
  virtual int __stdcall V1();
  virtual int __stdcall V2();
  virtual int __stdcall V3();
  virtual int __stdcall V4();
  virtual int __stdcall V5();
  virtual int __stdcall V6();
  virtual int __stdcall V7();
  virtual int __stdcall V8();
  virtual int __stdcall V9();
  virtual int __stdcall V10();
  virtual int __stdcall V11();
  virtual int __stdcall Play(unsigned reserved, unsigned priority,
                             unsigned flags);
};
struct Unk534540Obj {
  char pad0[0xd0c];
  Unk534540Slot *slots;
  void FUN_00534540(int i, bool loop);
  unsigned char FUN_00534580(int i);
  unsigned char FUN_005345b0(int i);
};

void Unk534540Obj::FUN_00534540(int i, bool loop) {
  unsigned flags = 0;
  if (loop)
    flags = 1;
  ((Unk534540Play *)slots[i].buf)->Play(0, 0, flags);
}

unsigned char Unk534540Obj::FUN_00534580(int i) {
  if (slots) {
    return slots[i].unk_404;
  }
  return 0;
}

unsigned char Unk534540Obj::FUN_005345b0(int i) {
  if (slots) {
    return slots[i].unk_405;
  }
  return 0;
}

struct Unk5345e0Ent {
  Unk533e20If *obj;
  char pad4[0x34 - 4];
};
struct Unk5345e0Obj {
  int field0;
  char pad4[8];
  Unk5345e0Ent ents[64];
  Unk533e20Slot *slots;
  int field_d10;
  void FUN_005345e0();
};

void Unk5345e0Obj::FUN_005345e0() {
  int i;
  EnterCriticalSection((CRITICAL_SECTION *)g_unk009e5d98);
  for (i = 0; i < 64; i++) {
    if (ents[i].obj != 0) {
      ents[i].obj->Release();
      ents[i].obj = 0;
    }
  }
  for (i = 0; i < g_nuSoundUnk009e5de4; i++) {
    if (slots[i].obj) {
      slots[i].obj->Release();
      slots[i].obj = 0;
    }
    slots[i].flag = 0;
    *(&slots[i].flag + 1) = 0;
  }
  field_d10 = 0;
  field0 = 0;
  LeaveCriticalSection((CRITICAL_SECTION *)g_unk009e5d98);
}

struct Unk534aa0If;
struct Unk534aa0Vt {
  int(__stdcall *query)(void *, const void *, Unk534aa0If **);
  char pad4[0x40 - 4];
  void(__stdcall *f40)(Unk534aa0If *, float, int);
  void(__stdcall *f44)(Unk534aa0If *, float, int);
  void(__stdcall *f48)(Unk534aa0If *, int, int);
  void(__stdcall *f4c)(Unk534aa0If *, float, float, float, int);
};
struct Unk534aa0If {
  Unk534aa0Vt *vt;
};
struct Unk534aa0Ent {
  Unk534aa0If *obj;
  Unk534aa0If *obj3d;
};
struct Unk534aa0Mgr {
  char pad0[0xc];
  Unk534aa0Ent ents[1];
};
extern "C" const GUID IID_IDirectSound3DBuffer;

struct Unk534690If;
struct Unk534690Vt {
  char pad0[0x14];
  int(__stdcall *f14)(Unk534690If *, Unk533e20If *, void *);
};
struct Unk534690If {
  Unk534690Vt *vt;
};
struct Unk534690Ent {
  Unk533e20If *obj;
  char pad4[4];
  void *slot;
  char padc[4];
  int arg;
  char pad14[0x34 - 0x14];
};
struct Unk534690Obj {
  char pad0[0xc];
  Unk534690Ent ents[64];
  Unk533e20Slot *slots;
  int count;
  char pad_d14[4];
  Unk534690If *dev;
};
extern int g_unk0094c3a0;

// The sound manager, g_nuSoundMgr. Its methods read it through per-method
// views.
inline UnkNuSoundMgr::UnkNuSoundMgr() {
  if (!g_unk009e5df0) {
    InitializeCriticalSection(&g_unk009d5d78);
    g_unk009e5df0 = 1;
  }
}

inline unsigned char Unk534690Flag(Unk533e20Slot *s, int i) {
  if (s != 0) {
    return s[i].flag;
  }
  return 0;
}

int UnkNuSoundMgr::Unk00534690(int i, int flag) {
  Unk534690Obj *m = (Unk534690Obj *)this;
  int lo;
  int hi;
  int j;
  int hr;
  Unk533e20If *o;
  if (m->dev == 0) {
    return -1;
  }
  if (g_unk0094c3a0 == 0) {
    return -1;
  }
  if (Unk534690Flag(m->slots, i) == 0) {
    return -1;
  }
  if (flag != 0) {
    lo = 0x20;
    hi = lo + 0x20;
  } else {
    lo = 0;
    hi = 0x20;
  }
  for (j = lo; j < hi; j++) {
    if (m->ents[j].obj == 0) {
      hr = 0x80004005;
      EnterCriticalSection((CRITICAL_SECTION *)g_unk009e5db4);
      o = m->slots[i].obj;
      if (o != 0) {
        hr = m->dev->vt->f14(m->dev, o, &m->ents[j]);
      }
      LeaveCriticalSection((CRITICAL_SECTION *)g_unk009e5db4);
      if (hr >= 0) {
        m->ents[j].arg = i;
        m->ents[j].slot = &m->slots[i];
        m->count++;
        return j;
      }
      Unk_00533c40();
      return -1;
    }
  }
  return -1;
}

struct Unk534960Ent {
  char pad0[0x10];
  int k;
  int arg;
  char pad18;
  char flag;
  char pad1a[0x34 - 0x1a];
};
struct Unk534960Obj : Unk534690Obj {
  bool FUN_00534960(int a, int b, int *out);
};

struct Unk5348b0Vt {
  char pad0[8];
  void(__stdcall *rel)(void *);
  char pad0c[0x48 - 0xc];
  void(__stdcall *stop)(void *);
};
struct Unk5348b0Iface {
  Unk5348b0Vt *vt;
};
struct Unk5348b0Ent {
  Unk5348b0Iface *a;
  Unk5348b0Iface *b;
  char pad8[0x34 - 8];
};
struct Unk5348b0Obj {
  char pad0[0xc];
  Unk5348b0Ent ents[1];
  char pad40[0xd10 - 0x40];
  int count;
  void FUN_005348b0(int i);
};

struct Unk5347a0Vt {
  char pad0[0x24];
  int(__stdcall *getstatus)(void *, unsigned *);
  char pad28[8];
  int(__stdcall *play)(void *, int, int, int);
  char pad34[8];
  int(__stdcall *setvol)(void *, int);
  char pad40[4];
  int(__stdcall *setfreq)(void *, int);
};
struct Unk5347a0If {
  Unk5347a0Vt *vt;
};
struct Unk5347a0Ent {
  char pad0[0xc];
  Unk5347a0If *obj;
  char pad10[8];
  int f18;
  int slot;
  char pad20[0x14];
};
struct Unk5347a0Obj {
  Unk5347a0Ent ents[1];
  char pad34[0xd0c - 0x34];
  char *tab;
};
int FUN_0073c960(float v);

void UnkNuSoundMgr::Unk005347a0(int i, char b, float f, int v) {
  Unk5347a0Obj *m = (Unk5347a0Obj *)this;
  Unk5347a0If *o = m->ents[i].obj;
  if (o == 0) {
    return;
  }
  Unk5347a0Ent *e = &m->ents[i];
  e->f18 = 0;
  if (b) {
    e->f18 = 1;
  }
  int a = (int)f + g_unk0094dad0;
  a &= (a > 0) - 1;
  if (a < -10000) {
    a = -10000;
  }
  int hr = o->vt->setvol(o, a);
  if (hr < 0) {
    ((void (*)(int))Unk_00533c40)(hr);
  }
  *(int *)((char *)e + 0x3c) = v;
  int sv = *(int *)(m->tab + e->slot * 0x40c + 0x408);
  int av = abs(abs(v));
  int r = (av * sv / 4096 * 48) / (sv / 1000);
  o = e->obj;
  o->vt->setfreq(o, r);
  unsigned st;
  o = e->obj;
  o->vt->getstatus(o, &st);
  if (!(st & 1)) {
    o = e->obj;
    o->vt->play(o, 0, 0, e->f18);
    return;
  }
  Unk_00533c20();
}

void Unk5348b0Obj::FUN_005348b0(int i) {
  Unk5348b0Iface **pa = &ents[i].a;
  if (*pa) {
    if (ents[i].b) {
      ents[i].b->vt->rel(ents[i].b);
    }
    (*pa)->vt->stop(*pa);
    (*pa)->vt->rel(*pa);
    *pa = 0;
    ents[i].b = 0;
    count--;
  }
  memset(pa, 0, 0x34);
}

// The voices, entries of 0x34 bytes, start 0x20 bytes into the manager.
struct Unk534920Voice {
  int f0;
  char f4;
  char pad5[3];
  float f8;
  float fc;
  int f10;
  int f14;
  int f18;
  char pad1c[0x34 - 0x1c];
};
struct Unk534920Obj {
  char pad0[0x20];
  Unk534920Voice voices[64];
  void FUN_00534920(int i, int a, int unused, float b, float c, int d);
};

void Unk534920Obj::FUN_00534920(int i, int a, int unused, float b, float c,
                                int d) {
  voices[i].f8 = b;
  voices[i].fc = c;
  voices[i].f0 = a;
  voices[i].f4 = 1;
  voices[i].f10 = d;
  voices[i].f14 = g_unk009e5e00;
  voices[i].f18 = g_unk0094dad8;
}

bool Unk534960Obj::FUN_00534960(int a, int b, int *out) {
  if (g_unk0094c3a0 == 0) {
    *out = -1;
    return false;
  }
  for (int j = 0; j < 64; j++) {
    Unk534960Ent *e = (Unk534960Ent *)((char *)this + 0xc) + j;
    if (e->k == b && e->arg == a && e->flag == 0) {
      *out = j;
      return true;
    }
  }
  *out = ((UnkNuSoundMgr *)this)->Unk00534690(b, 1);
  return false;
}
static int FUN_005349d0(NUVEC *out, NUVEC *v, int n) {
  NUMTX *m = (NUMTX *)g_unk009e5e20;
  if (!m) {
    m = (NUMTX *)((char *)&global_camera);
    g_unk009e5e20 = (void *)m;
  }
  g_unk0094daa8 =
      g_unk0094daa8 <= g_nuSoundFadeStart ? g_nuSoundFadeStart : g_unk0094daa8;
  NuVecInvMtxTransform(out, v, m);
  float d = NuVecMagSqr(out);
  if (d > g_unk0094daa8 * g_unk0094daa8) {
    return 0;
  }
  d = NuFsqrt(d);
  if (d > g_nuSoundFadeStart) {
    d = (g_unk0094daa8 - d) / (g_unk0094daa8 - g_nuSoundFadeStart);
  } else {
    d = 1.0f;
  }
  return (int)((float)n * d);
}

void UnkNuSoundMgr::Unk00534aa0(int i, float *pos, int flag) {
  Unk534aa0Ent *e =
      (Unk534aa0Ent *)((char *)&((Unk534aa0Mgr *)this)->ents[0] + i * 0x34);
  int imm = (flag == 0);
  if (e->obj3d == 0) {
    if (e->obj->vt->query(e->obj, (const char *)&IID_IDirectSound3DBuffer,
                          &e->obj3d) < 0) {
      return;
    }
    e->obj3d->vt->f40(e->obj3d, 1e9f, imm);
    e->obj3d->vt->f44(e->obj3d, 1e9f, imm);
    e->obj3d->vt->f48(e->obj3d, 1, imm);
  }
  e->obj3d->vt->f4c(e->obj3d, pos[0], pos[1], pos[2], imm);
}
struct Unk534b40Vt {
  char pad[0x3c];
  int(__stdcall *set_volume)(void *self, int value);
};
struct Unk534b40If {
  Unk534b40Vt *vt;
};
struct Unk534b40Ent {
  char pad0[0xc];
  Unk534b40If *obj;
  char pad1[0x30 - 0x10];
  int vol;
};
struct Unk534b40Mgr {
  void FUN_00534b40(int i, int v);
};

void Unk534b40Mgr::FUN_00534b40(int i, int v) {
  Unk534b40Ent *e = (Unk534b40Ent *)((char *)this + i * 0x34);
  Unk534b40If *o = e->obj;
  e->vol = v;
  if (o) {
    int idx = v;
    if (idx > 0x3fff)
      idx = 0;
    int w = (int)g_nuSoundVolumeTable[idx];
    w += g_unk0094dad0;
    w &= (w > 0) - 1;
    if (w < -10000)
      w = -10000;
    int r = o->vt->set_volume(o, w);
    if (r < 0)
      ((void (*)(int))Unk_00533c40)(r);
  }
}

void Unk534bb0Mgr::FUN_00534bb0(int i, int v) {
  Unk534bb0Ent *e;
  if (ents[i].obj) {
    e = &ents[i];
    int &val = *(int *)((char *)e + 0x3c);
    if (v < 0 && val < 0)
      return;
    if (val != v) {
      val = v;
      int r = slots[e->slot].rate;
      int a = abs(abs(v));
      e->obj->vt->setVol(e->obj, ((a * r) / 4096) * 48 / (r / 1000));
    }
  }
}

int NuSoundGetUnk009e6b48(void) { return g_nuSoundMgr.direct_sound; }

int NuSound3SetReverb(int v) {
  int old = g_nuSoundMgr.unk_d14;
  g_nuSoundMgr.unk_d14 = v != 0;
  return old;
}
static void PCSoundFailure(...);
struct Unk534c70Rec {
  char *name;
  char pad4[8];
  int f0c;
  char pad10[0x1c - 0x10];
};
struct UnkNuSoundInitParam {
  unsigned int *mem;
  unsigned int limit;
  int pad8;
  int f0c;
  int count;
};
struct UnkNuSoundChannel;

void FUN_00534c70(int a, int b, int c);
void FUN_00534c70(int a, int b, int c);

DWORD WINAPI FUN_00534de0(LPVOID p);
DWORD WINAPI FUN_00534de0(LPVOID p);

// The sound error report (0x00533c40), as in saga-pc: its print is compiled out
// and what is left emits nothing but keeps every call.
static void PCSoundFailure(...) {
  int length;
  int *out = &length;
  *out = 0;
}

void FUN_00534c70(int a, int b, int c) {
  char appdir[0x800];
  char path[0x800];
  int i;
  float f;
  if (g_nuSoundUnk009e5db0 == 0)
    ((Unk533e90Mgr *)&g_nuSoundMgr)->FUN_00533e90(0, 0, 1);
  else
    ((Unk5345e0Obj *)&g_nuSoundMgr)->FUN_005345e0();
  g_nuSoundUnk009e5db0 = (Unk009e5db0Record *)a;
  for (g_nuSoundUnk009e5dcc = 0;
       ((Unk534c70Rec *)a)[g_nuSoundUnk009e5dcc].f0c != -1;
       g_nuSoundUnk009e5dcc++) {
    if (g_nuSoundUnk009e5dcc >= g_nuSoundUnk009e5de4) {
      PCSoundFailure();
      break;
    }
  }
  for (i = 0; i <= 0x3fff; i++) {
    if (i == 0) {
      g_nuSoundVolumeTable[i] = -10000.0f;
    } else {
      f = (float)(i / 16383.0);
      f = (float)log10(f);
      g_nuSoundVolumeTable[i] = f * 2000.0;
    }
  }
  for (i = 0; i < g_nuSoundUnk009e5dcc; i++) {
    NuStrLen(((Unk534c70Rec *)g_nuSoundUnk009e5db0)[i].name);
    NuFileGetAppDirectory(appdir);
    sprintf(path, "%s%s", appdir,
            ((Unk534c70Rec *)g_nuSoundUnk009e5db0)[i].name);
    if (((Unk534c70Rec *)g_nuSoundUnk009e5db0)[i].f0c < 0x1000)
      ((Unk5340d0Obj *)&g_nuSoundMgr)->FUN_005340d0(path, i);
  }
}

// Sound loader thread: brings the channels in line with the wanted bit mask.
DWORD WINAPI FUN_00534de0(LPVOID p) {
  do {
    WaitForSingleObject(g_nuSoundThreadEvent, INFINITE);
    if (g_nuSoundThreadQuit)
      break;
    if (g_nuSoundUnk009e5ddc) {
      EnterCriticalSection((CRITICAL_SECTION *)g_unk009e5d98);
      for (int i = 0; i < g_nuSoundUnk009e5dcc && !g_nuSoundThreadQuit; i++) {
        unsigned char want = (g_nuSoundUnk009e5ddc[i / 16] &
                              (unsigned short)(1 << (i & 15))) != 0;
        unsigned char have = ((Unk534540Obj *)&g_nuSoundMgr)->FUN_00534580(i);
        if (want != have) {
          if (want) {
            if (!((Unk534540Obj *)&g_nuSoundMgr)->FUN_005345b0(i)) {
              char directory[0x104];
              char path[0x104];
              NuFileGetAppDirectory(directory);
              sprintf(path, "%s%s", directory,
                      ((Unk534c70Rec *)g_nuSoundUnk009e5db0)[i].name);
              Unk534c70Rec *recs = (Unk534c70Rec *)g_nuSoundUnk009e5db0;
              if (recs[i].f0c >= 0x1000) {
                PCSoundFailure(recs[i].name);
                ((Unk5344f0Obj *)&g_nuSoundMgr)->FUN_005344f0(recs[i].name, i);
                if (((Unk534540Obj *)&g_nuSoundMgr)->FUN_005345b0(i))
                  PCSoundFailure(i);
              }
            }
          } else if (((Unk534c70Rec *)g_nuSoundUnk009e5db0)[i].f0c >= 0x1000) {
            PCSoundFailure(((Unk534c70Rec *)g_nuSoundUnk009e5db0)[i].name);
            ((Unk533e20Obj *)&g_nuSoundMgr)->FreeSlot(i);
          }
        }
      }
      LeaveCriticalSection((CRITICAL_SECTION *)g_unk009e5d98);
    }
  } while (!g_nuSoundThreadQuit);
  g_nuSoundThreadRunning = 0;
  return 0;
}

int NuSoundInitPS(UnkNuSoundInitParam *p) {
  g_nuSoundMgr.channels = (UnkNuSoundChannel *)((*p->mem + 3) & ~3);
  *p->mem = (*p->mem + 3) & ~3;
  *p->mem += p->count * 0x40c;
  if (*p->mem > p->limit)
    Unk_00533c20();
  memset(g_nuSoundMgr.channels, 0, p->count * 0x40c);
  g_nuSoundUnk009e5de4 = p->count;
  int args[2];
  memset(args, 0, sizeof args);
  if (p->f0c)
    FUN_00534c70(p->f0c, args[0], args[1]);
  InitializeCriticalSection((CRITICAL_SECTION *)g_unk009e5db4);
  InitializeCriticalSection((CRITICAL_SECTION *)g_unk009e5d98);
  g_nuSoundThreadEvent = CreateEventA(0, 0, 0, "SpotManager Event");
  if (g_nuSoundThreadEvent) {
    g_nuSoundThreadRunning = (int)CreateThread(0, 0, FUN_00534de0, 0, 4, 0);
    if (!g_nuSoundThreadRunning) {
      Unk_00533c40();
      DeleteObject(g_nuSoundThreadEvent);
      g_nuSoundThreadEvent = 0;
    }
    SetThreadPriority((HANDLE)g_nuSoundThreadRunning, -2);
    ResumeThread((HANDLE)g_nuSoundThreadRunning);
  } else {
    Unk_00533c40();
  }
  g_nuSoundInitialised = 1;
  return 1;
}

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

void NuSoundShutdown() {
  if (g_nuSoundInitialised) {
    if (g_nuSoundObjs[1])
      delete g_nuSoundObjs[1];
    if (g_nuSoundObjs[0])
      delete g_nuSoundObjs[0];
    g_nuSoundObjs[1] = 0;
    g_nuSoundObjs[0] = 0;
    if (g_nuSoundThreadEvent && g_nuSoundThreadRunning) {
      g_nuSoundThreadQuit = 1;
      SetEvent(g_nuSoundThreadEvent);
      while (g_nuSoundThreadRunning)
        Sleep(10);
      DeleteObject(g_nuSoundThreadEvent);
      g_nuSoundThreadEvent = 0;
      g_nuSoundThreadRunning = 0;
    }
    if (g_nuSoundUnk009e5ddc)
      NuMemFreeFn((void *)g_nuSoundUnk009e5ddc, ".\\pc\\nusound.cpp", 0x72f);
    g_nuSoundUnk009e5ddc = 0;
    g_nuSoundInitialised = 0;
  }
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void NuSoundUnk005351c0(float volume) {
  volume = MAX(0.0f, MIN(1.0f, volume));
  g_nuSoundVolumeScale = (int)(volume * 16384.0);
}

static __declspec(noinline) void NuSoundUnk00535250(int *a, int *b) {
  int scale = g_nuSoundVolumeScale;
  if (scale != 0x4000) {
    int volume = g_nuSoundVolumeScale;
    if (a)
      *a = *a * volume >> 15;
    if (b)
      *b = *b * volume >> 15;
  }
}

// Only the first two parameters are used; the rest match the callers.
void NuSoundUnk00535280(int chan, int vol, int p3, int p4, float p5, int p6,
                        float p7, float p8, int p9) {
  if (!((Unk534540Obj *)&g_nuSoundMgr)->FUN_00534580(chan))
    return;
  if (g_nuSoundVolumeScale != 0x4000)
    vol = g_nuSoundVolumeScale * vol >> 15;
  int handle = g_nuSoundMgr.Unk00534690(chan, 0);
  if (handle > -1)
    g_nuSoundMgr.Unk005347a0(handle, 0, NuSoundVolume(vol), 0);
}

void NuSoundUnk00535300(int p1, int p2, int p3, int p4, float p5, int p6,
                        float p7, float p8) {
  NuSoundUnk00535280(p1, p2, p3, p4, p5, p6, p7, p8, 0);
}

void NuSoundUnk00535340(const float *pos, int chan, int vol, int p4, int p5,
                        float p6, int p7, float p8, float p9, int p10) {
  NUVEC local;
  if (((Unk534540Obj *)&g_nuSoundMgr)->FUN_00534580(chan) &&
      (pos < (const float *)&nusound_special_positions[1] ||
       pos > (const float *)&nusound_special_positions[1] + 9 ||
       pos[0] != ((float *)nusound_special_positions)[0] ||
       pos[1] != ((float *)nusound_special_positions)[1] ||
       pos[2] != ((float *)nusound_special_positions)[2])) {
    if (g_nuSoundVolumeScale != 0x4000)
      vol = g_nuSoundVolumeScale * vol >> 15;
    int v = FUN_005349d0(&local, (NUVEC *)pos, vol);
    if (v) {
      int handle = g_nuSoundMgr.Unk00534690(chan, 0);
      if (handle > -1) {
        g_nuSoundMgr.Unk00534aa0(handle, (float *)&local, 1);
        g_nuSoundMgr.Unk005347a0(handle, 0, NuSoundVolume(v), p5);
        g_nuSoundUnk009e5df4++;
      }
    }
  }
}

void NuSoundUnk00535450(int p1, int p2, int p3, int p4, int p5, float p6,
                        int p7, float p8, float p9) {
  NuSoundUnk00535340((const f32 *)p1, p2, p3, p4, p5, p6, p7, p8, p9, 0);
}
static inline unsigned char Unk_00534de0Active(int i);

static inline unsigned char Unk_00534de0Active(int i) {
  if (g_nuSoundMgr.channels != 0)
    return g_nuSoundMgr.channels[i].active;
  return 0;
}

void NuSoundPlay3dLoopSfx(const float *pos, int chan, int vol, int p4, int p5,
                          float p6, int p7, float p8, float p9) {
  NUVEC local;
  int scaled_volume;
  int v;
  int table_index;
  int h;
  bool r;
  if (!Unk_00534de0Active(chan))
    return;
  if (pos >= (const float *)&nusound_special_positions[1] &&
      pos <= (const float *)&nusound_special_positions[1] + 9 &&
      pos[0] == ((float *)nusound_special_positions)[0] &&
      pos[1] == ((float *)nusound_special_positions)[1] &&
      pos[2] == ((float *)nusound_special_positions)[2])
    return;
  if (g_nuSoundVolumeScale != 0x4000)
    scaled_volume = g_nuSoundVolumeScale * vol >> 15;
  else
    scaled_volume = vol;
  v = FUN_005349d0(&local, (NUVEC *)pos, scaled_volume);
  if (v == 0)
    return;
  r = ((Unk534960Obj *)&g_nuSoundMgr)->FUN_00534960((int)pos, chan, &h);
  if (h <= -1)
    return;
  ((Unk534920Obj *)&g_nuSoundMgr)
      ->FUN_00534920(h, (int)pos, chan, g_nuSoundFadeStart, g_unk0094daa8,
                     scaled_volume);
  if (!r) {
    g_nuSoundMgr.Unk00534aa0(h, (float *)&local, 1);
    table_index = v;
    if (table_index > 0x3fff)
      table_index = 0;
    g_nuSoundMgr.Unk005347a0(h, 1, g_nuSoundVolumeTable[table_index], p5);
    g_unk009e5df8++;
  } else {
    g_nuSoundMgr.Unk00534aa0(h, (float *)&local, 0);
    ((Unk534b40Mgr *)&g_nuSoundMgr)->FUN_00534b40(h, v);
    ((Unk534bb0Mgr *)&g_nuSoundMgr)->FUN_00534bb0(h, p5);
    g_unk009e5dfc++;
  }
}

int NuSound3StopStereoStream(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Stop();
}

int NuSound3ResumeStereoStream(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Unpause();
}

int NuSound3PauseStereoStream(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->Pause();
}

void NuSound3SetStreamVolume(int which, int vol) {
  if (which)
    which = 1;
  int value = (int)NuSoundVolume(vol) + g_unk0094dacc;
  if (value < -10000)
    value = -10000;
  g_nuSoundObjs[which]->SetVolume(value);
}

void Unk_005356f0(void) {}

int NuSoundGetStateUnk(int which) {
  if (which)
    which = 1;
  return g_nuSoundObjs[which]->GetStatus();
}

// Both calls are NuSoundGetStateUnk inlined.
int NuSoundGetStereoStreamStatus(int flag) {
  if (flag == 0)
    return NuSoundGetStateUnk(g_nuSoundUnk009e5de0);
  return NuSoundGetStateUnk(g_unk0094dabc);
}

struct UnkNuSoundRequest {
  unsigned char pad[8];
  int which;
  int chan;
  int unk10;
  unsigned char pad2[0x1c - 0x14];
  int unk1c;
  float unk20;
};

void NuSoundUnk00535760(UnkNuSoundRequest *req) {
  int a, b;
  if (req->which) {
    a = g_unk0094dabc;
    b = PCStereoChannel1B;
  } else {
    a = g_nuSoundUnk009e5de0;
    b = g_unk0094dab8;
  }
  if (req->unk10 == -1)
    req->unk10 = req->chan + 1;
  if (a != -1 && b != -1) {
    unsigned int flags = 0;
    if (req->unk1c == 0)
      flags = 2;
    if (g_nuSoundUnk009e5db0 && g_nuSoundUnk009e5db0[req->chan].unk8 == 0)
      flags |= 1;
    g_nuSoundObjs[req->which]->Stop();
    g_nuSoundObjs[req->which]->Load(
        (const char *)&g_nuSoundMgr.channels[req->chan].pad[4], req->unk20);
    g_nuSoundObjs[req->which]->Play(flags);
  }
}

void Unk_00535820(void) { Unk_00533c20(); }

void Unk_00535830(void) { Unk_00533c20(); }

i32 Unk_00535840(void) { return 1; }

i32 Unk_00535850(void) {
  Unk_00533c20();
  return 0;
}

void Unk_00535860(void) {}

i32 Unk_00535870(void) { return 0; }

i32 Unk_00535880(void) { return 0; }

i32 Unk_00535890(void) { return 0; }

i32 Unk_005358a0(void) { return 1; }

i32 Unk_005358b0(void) { return 1; }

void Unk_005358c0(void) {}

void Unk_005358d0(void) {}

i32 Unk_005358e0(void) { return 1; }

i32 Unk_005358f0(void) { return 1; }

i32 Unk_00535900(void) { return 1; }

void NuSoundSetUnk009e5e18(int value) { g_nuSoundUnk009e5e18 = value; }
static __declspec(noinline) void NuSoundUnk00535250(int *a, int *b);

void NuSoundUnk00535340(const float *pos, int chan, int vol, int p4, int p5,
                        float p6, int p7, float p8, float p9, int p10);

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
void Unk_00533c20();

void Unk_00535920(void) {}

void Unk_00535930(void) {}

void Unk_00535940(void) {}

void NuSoundUnk00535950(int value, int count) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    Unk_00533da0(0, 0);
    NuSoundUnk00535250(0, 0);
  }
  if (g_nuSoundUnk009e5dd8 != count) {
    if (g_nuSoundUnk009e5ddc)
      Unk_00533c20();
    g_nuSoundUnk009e5ddc = (volatile unsigned short *)NuMemAllocFn(
        count * 2, ".\\pc\\nusound.cpp", 0x8c4);
    memset((void *)g_nuSoundUnk009e5ddc, 0, count * 2);
  }
  g_nuSoundUnk009e5dd8 = count;
  g_nuSoundUnk009e5dd0 = value;
}

struct Unk5ctlEnt {
  const float *pos;
  bool active;
  char pad5[3];
  float f8;
  float fc;
  int vol;
  int f14;
  int f18;
  char pad1c[0x34 - 0x1c];
};
extern Unk5ctlEnt g_unk009e5e50[];

void Unk_005359c0(void) {}

void NuSound3SetSFXPitch(i32 pitch) {}

void NuSound3FlushLoops(void) {}

void Unk_005359f0(void) { Unk_00533c20(); }

void Unk_00535a00(void) { Unk_00533c20(); }

void Unk_00535a10(void) {}

void Unk_00535a20(void) {}

void Unk_00535a30(void) { Unk_00533c20(); }

void Unk_00535a40(void) {}

void Unk_00535a50(void) {}

void Unk_00535a60(i32 unused0, i32 unused1) {}

void Unk_00535a70(void) { Unk_00533c20(); }

void Unk_00535a80(void) { Unk_00533c20(); }

void Unk_00535a90(void) {}

void Unk_00535aa0(void) {}

void Unk_00535ab0(void) {}

void Unk_00535ac0(void) {}

void Unk_00535ad0(void) {}

void Unk_00535ae0(void) {}

void Unk_00535af0(void) {}

void Unk_00535b00(void) { Unk_00533c20(); }

i32 Unk_00535b10(void) {
  Unk_00533c20();
  return 0;
}

i32 Unk_00535b20(void) {
  Unk_00533c20();
  return 0;
}

void Unk_00535b30(void) {}

void NuSoundAddRumble(nupad_s *pad, f32 duration, i32 amount, f32 unk,
                      f32 strength) {}

void Unk_00533c40();

void NuSound3StopRumble(void) {}

void Unk_00535b60(f32 unused) {}

void Unk_00535b70(void *unused0, void *unused1) {}

i32 Unk_00535b80(void) { return 1; }

i32 Unk_00535b90(void) { return 1; }

i32 Unk_00535ba0(void) { return 1; }

i32 Unk_00535bb0(void) { return 0; }

i32 Unk_00535bc0(void) { return 0; }

bool FUN_00535bd0(void) { return g_unk009e5e28 != 0; }

void NuSound3CancelCheckStereo(void) {}

extern "C" void NuSoundStopStereo(int id) {
  char text[0x40];
  sprintf(text, ">>> NuSoundStopStereo %d", id);
  Unk_00533c40();
  (id == g_nuSoundUnk009e5de0 ? g_nuSoundObjs[0] : g_nuSoundObjs[1])->Stop();
}

void NuSoundSetScaledValue(f32 v) { g_unk0094dad8 = (i32)(v * 1000.0); }

void Unk_00535c70(void) {}

void Unk_00535c80(void) {}

void NuSound3GetStreamInfo(void) {}

extern "C" int NuSoundDiagGetVoiceInfo(int voice, int stereo, char *text,
                                       int size) {
  if (stereo)
    voice += 0x18;
  if (voice)
    voice = 1;
  int status = g_nuSoundObjs[voice]->GetStatus();
  if (status == 0) {
    NuStrNCpy(text, "Free", size);
    return 1;
  }
  if (status == 1) {
    NuStrNCpy(text, "Playing", size);
    return 2;
  }
  if (status == 2) {
    NuStrNCpy(text, "Busy", size);
    return 2;
  }
  NuStrNCpy(text, "unknown status", size);
  return 2;
}

i32 Unk_00535d50(void) { return 0; }

int NuSoundCreateReverbEffect(void *buffer, void *ptr) { return 0; }

i32 Unk_00535d70(void) { return 0; }

i32 Unk_00535d80(void) { return 0; }

int NuSoundParseReverbEffect(struct nufpar_s *parser, void *buffer, void *ptr) {
  return 0;
}
struct Unk535dd0Ent {
  Unk535dd0If *obj;
  char pad4[0x40c - 4];
};
extern "C" void NuFileGetAppDirectory(char *dest);

struct Unk535dd0Mgr {
  char pad0[0xc];
  struct {
    Unk535dd0If *obj;
    char pad4[0x34 - 4];
  } a[0x40];
  Unk535dd0Ent *ents;
  char pad_d10[0xd18 - 0xd10];
  Unk535dd0If *d18;
  char pad_d1c[0xd80 - 0xd1c];
  Unk535dd0If *d80;
  void Shutdown();
  void FUN_00536220();
};

inline UnkNuSoundMgr::~UnkNuSoundMgr() { ((Unk535dd0Mgr *)this)->Shutdown(); }

i32 Unk_00535da0(void) { return 0; }

void Unk_00535db0(void) {
  g_nuSoundObjs[0]->Shutdown();
  g_nuSoundObjs[1]->Shutdown();
}

void Unk535dd0Mgr::Shutdown() {
  NuSoundShutdown();
  for (int i = 0; i < 0x40; i++) {
    if (a[i].obj) {
      a[i].obj->Release();
      a[i].obj = 0;
    }
  }
  for (int i = 0; i < g_nuSoundUnk009e5de4; i++) {
    if (ents[i].obj) {
      ents[i].obj->Release();
      ents[i].obj = 0;
    }
  }
  if (g_nuSoundUnk009e5e1c) {
    g_nuSoundUnk009e5e1c->Release();
    g_nuSoundUnk009e5e1c = 0;
  }
  if (d80) {
    d80->Release();
    d80 = 0;
  }
  if (d18) {
    d18->Release();
    d18 = 0;
  }
}

struct Unk5360c0Vt {
  char pad[0x44];
  void(__stdcall *fn44)(void *self);
};
struct Unk5360c0If {
  Unk5360c0Vt *vt;
};

struct Unk535ea0Vt {
  void *pad0[2];
  void(__stdcall *fn8)(void *self);
  char pad1[0x3c];
  void(__stdcall *fn48)(void *self);
};
struct Unk535ea0Obj {
  Unk535ea0Vt *vt;
};
struct Unk535ea0Entry {
  Unk535ea0Obj *a;
  Unk535ea0Obj *b;
  char pad[0x2c];
};
struct Unk535ea0Mgr {
  char pad0[0xc];
  Unk535ea0Entry e[0x40];
  char pad1[0xd10 - 0xc - 0x40 * 0x34];
  int count;
};

void UnkNuSoundMgr::Unk00535ea0() {
  Unk535ea0Mgr *m = (Unk535ea0Mgr *)this;
  Unk535ea0Entry *p = m->e;
  int i = 0x40;
  do {
    if (p->a) {
      if (p->b)
        p->b->vt->fn8(p->b);
      p->a->vt->fn48(p->a);
      p->a->vt->fn8(p->a);
      p->a = 0;
      p->b = 0;
      m->count--;
    }
    memset(p, 0, 0x34);
    p++;
  } while (--i != 0);
}

struct Unk535f10Ent {
  NuDSoundBuffer *a;
  NuDSoundBuffer *b;
  char pad8[0x14 - 8];
  int f14;
  char f18;
  char f19;
  char pad1a[0x28 - 0x1a];
  int f28;
  int f2c;
  char pad30[4];
};
struct Unk535f10Mgr {
  char pad0[0xc];
  Unk535f10Ent e[0x40];
  char pad1[0xd10 - 0xc - 0x40 * 0x34];
  int count;
  __forceinline void Update();
};
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

void Unk535f10Mgr::Update() {
  int i;
  unsigned status;
  g_unk009e5e04 = 0;
  g_unk009e5e08 = 0;
  g_unk009e5e00 = (int)(timeGetTime() & 0x7fffffff);
  for (i = 32; i < 64; ++i) {
    if (e[i].a != NULL) {
      ++g_unk009e5e04;
      e[i].a->GetStatus(&status);
      if (e[i].f14 != 0 && (status & 4) != 0) {
        int elapsed = (int)((u32)g_unk009e5e00 - (u32)e[i].f28);
        if (elapsed < 0) {
          elapsed = (int)((u32)elapsed - 0x80000000u);
        }
        if (elapsed > e[i].f2c) {
          e[i].f19 = 1;
        } else {
          e[i].f19 = 0;
        }
        if (e[i].f19 != 0) {
          long volume = 0;
          e[i].a->GetVolume(&volume);
          volume += (i32)(nuapi.frametime * -3500.0);
          if (volume < -7000) {
            ((Unk5348b0Obj *)this)->FUN_005348b0(i);
          } else {
            NuSoundSetVolumeI((NuSoundVolIf *)e[i].a, volume);
          }
        }
        e[i].f18 = 0;
      }
    }
  }
  for (i = 0; i < 32; ++i) {
    if (e[i].a != NULL) {
      ++g_unk009e5e08;
      e[i].a->GetStatus(&status);
      if ((status & 1) == 0) {
        ((Unk5348b0Obj *)this)->FUN_005348b0(i);
      }
    }
  }
}

void UnkNuSoundMgr::Unk00535f10() { ((Unk535f10Mgr *)this)->Update(); }

void FUN_00536060(int signal) {
  if (g_nuSoundUnk009e5ddc) {
    if (g_nuSoundUnk009e5dd0 && g_nuSoundUnk009e5dd8)
      memcpy((void *)g_nuSoundUnk009e5ddc, (void *)g_nuSoundUnk009e5dd0,
             g_nuSoundUnk009e5dd8 * 2);
    if (g_nuSoundThreadEvent && signal)
      SetEvent(g_nuSoundThreadEvent);
    Unk5360c0If *g = (Unk5360c0If *)g_nuSoundUnk009e5e1c;
    if (g)
      g->vt->fn44(g);
    g_nuSoundMgr.Unk00535f10();
  }
}

void NuSound3Update() {
  if (g_nuSoundUnk009e5ddc) {
    if (g_nuSoundUnk009e5dd0 && g_nuSoundUnk009e5dd8)
      memcpy((void *)g_nuSoundUnk009e5ddc, (void *)g_nuSoundUnk009e5dd0,
             g_nuSoundUnk009e5dd8 * 2);
    if (g_nuSoundThreadEvent)
      SetEvent(g_nuSoundThreadEvent);
    Unk5360c0If *g = (Unk5360c0If *)g_nuSoundUnk009e5e1c;
    if (g)
      g->vt->fn44(g);
    g_nuSoundMgr.Unk00535f10();
  }
}

void NuSoundMgrUnk00536120() {
  g_nuSoundObjs[0]->Stop();
  g_nuSoundObjs[1]->Stop();
  g_nuSoundMgr.Unk00535ea0();
}

void NuSoundMgrUnk00536140() {
  g_nuSoundObjs[0]->Stop();
  g_nuSoundObjs[1]->Stop();
  g_nuSoundMgr.Unk00535ea0();
}

void NuSound3StopSFX() { g_nuSoundMgr.Unk00535ea0(); }

void NuSoundMgrStopAllWait(int wait) {
  g_nuSoundMgr.Unk00535ea0();
  if (wait) {
    NuSoundStopStereo(g_nuSoundUnk009e5de0);
    NuSoundStopStereo(g_unk0094dabc);
    while (NuSoundGetStateUnk(g_nuSoundUnk009e5de0) ||
           NuSoundGetStateUnk(g_unk0094dabc)) {
      Sleep(10);
    }
  }
}

void NuSoundSystemSuspend() {
  if (g_nuSoundInitialised) {
    g_nuSoundMgr.Unk00535ea0();
    g_nuSoundObjs[0]->Suspend();
    g_nuSoundObjs[1]->Suspend();
  }
}

void Unk535dd0Mgr::FUN_00536220() { Shutdown(); }
