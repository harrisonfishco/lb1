// batman/pc/unk_00531ff0.cpp: TU of unknown name, the graphics memory query
// (D3DKMTEscape on Vista and later, ExtEscape before), right after d3dCalls.cpp
// in the exe. Its own TU without common.h: the static FUN_00532060 takes vidpn
// in ebx, which <xmmintrin.h> rules out.

#include <string.h>

typedef unsigned int u32;
typedef int i32;

struct Unk00531ff0VersionInfo {
  u32 size;
  u32 major;
  char rest[0x8c];
};
typedef i32(__stdcall *Unk00531ff0GetVersionFn)(Unk00531ff0VersionInfo *);
extern Unk00531ff0GetVersionFn g_unk_02a1791c;

// FUNCTION: LEGOBATMAN 0x00531ff0
i32 FUN_00531ff0(void) {
  Unk00531ff0VersionInfo info;
  i32 result = 0;
  info.size = 0x94;
  if (g_unk_02a1791c(&info)) {
    result = info.major >= 6;
  }
  return result;
}

static i32 FUN_00532160(u32 *out);
static i32 FUN_00532210(u32 *out);

typedef void *(__stdcall *Unk532160CreateDCFn)(const char *, void *, void *,
                                               void *);
typedef i32(__stdcall *Unk532160ExtEscapeFn)(void *, i32, i32, void *, i32,
                                             void *);
typedef i32(__stdcall *Unk532160DeleteDCFn)(void *);
extern Unk532160CreateDCFn g_unk_02a17818;
extern Unk532160ExtEscapeFn g_unk_02a17814;
extern Unk532160DeleteDCFn g_unk_02a1781c;

struct Unk532160Buf {
  u32 in[0x14];
  u32 out[0x50];
};

// STUB: LEGOBATMAN 0x00532160
static i32 FUN_00532160(u32 *out) {
  Unk532160Buf b;
  b.in[0] = 0x10;
  b.in[1] = 0x400134;
  b.in[2] = 0;
  b.in[3] = 0;
  b.in[4] = 0x40;
  b.in[5] = 1;
  // one dword short of b.out
  memset(&b.in[0x13], 0, 0x140);
  void *dc = g_unk_02a17818("DISPLAY", 0, 0, 0);
  i32 r = g_unk_02a17814(dc, 0x7306, 0x50, b.in, 0x140, b.out);
  g_unk_02a1781c(dc);
  if (r == 0) {
    *out = b.out[1];
    return 1;
  }
  return 0;
}

extern "C" __declspec(dllimport) void *__stdcall LoadLibraryA(const char *name);
extern "C" __declspec(dllimport) void *__stdcall
GetProcAddress(void *module, const char *name);
extern "C" __declspec(dllimport) i32 __stdcall FreeLibrary(void *module);
extern "C" int printf(const char *fmt, ...);
struct Unk532060Dev {
  u32 cb;
  char name[32];
  char desc[128];
  u32 state;
  char id[128];
  char key[128];
};

struct Unk532060Open {
  void *hdc;
  u32 adapter;
  u32 luid[2];
  u32 vidpn;
};

typedef i32(__stdcall *Unk532060EnumFn)(void *, u32, Unk532060Dev *, u32);
typedef i32(__stdcall *Unk532060OpenFn)(Unk532060Open *);

static i32 FUN_00532060(u32 *adapter, Unk532060OpenFn open, u32 *vidpn,
                        Unk532060EnumFn enumDevices);

struct Unk532210Escape {
  void *adapter;
  u32 device;
  u32 type;
  u32 flags;
  void *data;
  u32 size;
  u32 context;
};

struct Unk532210Buf {
  u32 w[0x86];
};

typedef i32(__stdcall *Unk532210EscapeFn)(Unk532210Escape *);

// FUNCTION: LEGOBATMAN 0x00532060
static i32 FUN_00532060(u32 *adapter, Unk532060OpenFn open, u32 *vidpn,
                        Unk532060EnumFn enumDevices) {
  Unk532060Dev dd;
  Unk532060Open oa;
  u32 i;
  i32 r;
  void *dc;

  *adapter = 0;
  *vidpn = 0;
  memset(&dd, 0, sizeof(dd));
  i = 0;
  dd.cb = sizeof(dd);
  r = enumDevices(0, i, &dd, 0);
  while (r != 0 && (dd.state & 4) == 0) {
    i++;
    r = enumDevices(0, i, &dd, 0);
  }
  dc = g_unk_02a17818(0, dd.name, 0, 0);
  if (dc != 0) {
    oa.hdc = dc;
    if (open(&oa) >= 0) {
      g_unk_02a1781c(dc);
      *adapter = oa.adapter;
      *vidpn = oa.vidpn;
      return 0;
    }
    g_unk_02a1781c(dc);
  }
  return 0x80004005;
}

// FUNCTION: LEGOBATMAN 0x00532210
static i32 FUN_00532210(u32 *out) {
  u32 adapter = 0;
  u32 vidpn = 0;
  i32 ok = 0;
  void *user32 = LoadLibraryA("user32.dll");
  if (user32 == 0) {
    printf("ERROR: Could Not Load user32.dll\n");
    return 0;
  }
  Unk532060EnumFn enumDevices =
      (Unk532060EnumFn)GetProcAddress(user32, "EnumDisplayDevicesA");
  if (enumDevices == 0) {
    FreeLibrary(user32);
    printf("ERROR: Could Not Find Required procs in user32.dll\n");
    return 0;
  }
  void *gdi32 = LoadLibraryA("gdi32.dll");
  if (gdi32 == 0) {
    printf("ERROR: Could Not Load gdi32.dll\n");
    return 0;
  }
  Unk532210EscapeFn escape =
      (Unk532210EscapeFn)GetProcAddress(gdi32, "D3DKMTEscape");
  Unk532060OpenFn open =
      (Unk532060OpenFn)GetProcAddress(gdi32, "D3DKMTOpenAdapterFromHdc");
  if (escape == 0 || open == 0) {
    printf("ERROR: \n");
    if (escape == 0) {
      printf("\tCould Not Find D3DKMTEscape in gdi32.dll\n");
    }
    if (open == 0) {
      printf("\tCould Not Find D3DKMTOpenAdapterFromHdc in gdi32.dll\n");
    }
    return 0x80004005;
  }
  if (FUN_00532060(&adapter, open, &vidpn, enumDevices) != 0) {
    FreeLibrary(user32);
    FreeLibrary(gdi32);
    printf("ERROR: Could Not Get Primary Adapter Handle\n");
    return 0;
  }
  Unk532210Buf buf;
  memset(&buf, 0, sizeof(buf));
  buf.w[0x35] = 0x140;
  buf.w[0x36] = 0x140;
  Unk532210Escape esc;
  memset(&esc, 0, sizeof(esc));
  buf.w[0] = 0x80;
  buf.w[1] = 0x10000;
  buf.w[2] = 0x3000003;
  buf.w[0x20] = 0x50;
  buf.w[0x21] = 0x10;
  buf.w[0x22] = 0x400134;
  buf.w[0x23] = 0;
  buf.w[0x24] = 0;
  buf.w[0x25] = 0x40;
  buf.w[0x26] = 1;
  esc.adapter = (void *)adapter;
  esc.data = &buf;
  esc.size = sizeof(buf);
  esc.type = 0;
  if (escape(&esc) >= 0) {
    *out = buf.w[0x37];
    ok = 1;
  }
  FreeLibrary(user32);
  FreeLibrary(gdi32);
  return ok;
}

// FUNCTION: LEGOBATMAN 0x00532460
u32 FUN_00532460(void) {
  u32 v;
  i32 ok;
  if (FUN_00531ff0() == 1) {
    ok = FUN_00532210(&v);
  } else {
    ok = FUN_00532160(&v);
  }
  if (!ok || v == 0)
    v = 1;
  return v;
}
