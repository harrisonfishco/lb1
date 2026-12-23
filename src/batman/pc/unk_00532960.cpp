// batman/pc/unk_00532960.cpp: TU of unknown name, the game-side OpenAutomate
// glue (OpenAutomate::SetOptions 0x532ee0 is in it), found by its
// header-static copy. The oa* SDK client after it (openautomate_unk.cpp) is a
// separate TU: it passes an argument in ebx, impossible with common.h.

#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"

extern u8 PCDeviceStateCacheEnabled;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOBATMAN 0x00531660
extern "C" void PCDeviceToggleStateCache(void) {
  PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

struct PC_DEVICE_STATE_CACHE {
  PC_DEVICE_STATE_CACHE();
  void Invalidate();
};
// FUNCTION: LEGOBATMAN 0x005318b0
PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() { Invalidate(); }

extern i32 g_unk0094e494;

struct CpuVendorWords {
  i32 word0;
  i32 word1;
  i32 word2;
};

// GLOBAL: LEGOBATMAN 0x009d6c60
extern i32 CpuVendor;
// GLOBAL: LEGOBATMAN 0x009d6c64
extern u32 CpuHas3dNow;
// GLOBAL: LEGOBATMAN 0x009d6c68
extern u32 CpuHasSse;
// GLOBAL: LEGOBATMAN 0x009d6c6c
extern u32 CpuHasSse2;
// GLOBAL: LEGOBATMAN 0x009d6c70
extern u32 CpuExtendedLeafMax;
// GLOBAL: LEGOBATMAN 0x009d6c74
extern u32 CpuExtendedFeatures;
// GLOBAL: LEGOBATMAN 0x009d6c7c
extern i32 CpuHasCpuid;
// GLOBAL: LEGOBATMAN 0x009d6c80
extern i32 CpuBasicLeafMax;
// GLOBAL: LEGOBATMAN 0x009d6c84
extern u32 CpuProcessorType;
// GLOBAL: LEGOBATMAN 0x009d6c88
extern u32 CpuFamily;
// GLOBAL: LEGOBATMAN 0x009d6c8c
extern u32 CpuModel;
// GLOBAL: LEGOBATMAN 0x009d6c90
extern u32 CpuStepping;
// GLOBAL: LEGOBATMAN 0x009d6c94
extern u8 CpuBrandIndex;
// GLOBAL: LEGOBATMAN 0x009d6c9c
extern u32 CpuHasFpu;
// GLOBAL: LEGOBATMAN 0x009d6ca0
extern u32 CpuHasVme;
// GLOBAL: LEGOBATMAN 0x009d6ca4
extern u32 CpuHasDe;
// GLOBAL: LEGOBATMAN 0x009d6ca8
extern u32 CpuHasPse;
// GLOBAL: LEGOBATMAN 0x009d6cac
extern u32 CpuHasTsc;
// GLOBAL: LEGOBATMAN 0x009d6cb0
extern u32 CpuHasMsr;
// GLOBAL: LEGOBATMAN 0x009d6cb4
extern u32 CpuHasPae;
// GLOBAL: LEGOBATMAN 0x009d6cb8
extern u32 CpuHasMce;
// GLOBAL: LEGOBATMAN 0x009d6cbc
extern u32 CpuHasCx8;
// GLOBAL: LEGOBATMAN 0x009d6cc0
extern u32 CpuHasApic;
// GLOBAL: LEGOBATMAN 0x009d6cc4
extern u32 CpuHasMtrr;
// GLOBAL: LEGOBATMAN 0x009d6cc8
extern u32 CpuHasPge;
// GLOBAL: LEGOBATMAN 0x009d6ccc
extern u32 CpuHasMca;
// GLOBAL: LEGOBATMAN 0x009d6cd0
extern u32 CpuHasCmov;
// GLOBAL: LEGOBATMAN 0x009d6cd4
extern u32 CpuHasMmx;
// GLOBAL: LEGOBATMAN 0x009d6d08
extern i32 CpuFeaturesDetected;
// GLOBAL: LEGOBATMAN 0x0094e440
extern CpuVendorWords CpuVendorAmd;
// GLOBAL: LEGOBATMAN 0x0094e450
extern CpuVendorWords CpuVendorCyrix;
// GLOBAL: LEGOBATMAN 0x0094e460
extern CpuVendorWords CpuVendorName;
// GLOBAL: LEGOBATMAN 0x0094e470
extern CpuVendorWords CpuVendorNoCpuid;
// GLOBAL: LEGOBATMAN 0x0094e480
extern CpuVendorWords CpuVendorIntel;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
// FUNCTION: LEGOBATMAN 0x005318c0
extern "C" void CpuDetectFeatures(void) {
  __asm {
    pushfd
    pop eax
    mov ecx, eax
    xor eax, 0x200000
    push eax
    popfd
    pushfd
    pop eax
    xor eax, ecx
    jne has_cpuid
    mov CpuHasCpuid, 0
    mov CpuBasicLeafMax, 0
    mov ebx, CpuVendorNoCpuid.word0
    mov edx, CpuVendorNoCpuid.word1
    mov ecx, CpuVendorNoCpuid.word2
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    jmp done
  has_cpuid:
    mov CpuHasCpuid, 1
    mov eax, 0
    cpuid
    mov CpuBasicLeafMax, eax
    mov CpuVendorName.word0, ebx
    mov CpuVendorName.word1, edx
    mov CpuVendorName.word2, ecx
    cmp ebx, CpuVendorIntel.word0
    jne not_intel
    cmp edx, CpuVendorIntel.word1
    jne not_intel
    cmp ecx, CpuVendorIntel.word2
    jne not_intel
    mov CpuVendor, 1
    jmp vendor_known
  not_intel:
    cmp ebx, CpuVendorAmd.word0
    jne not_amd
    cmp edx, CpuVendorAmd.word1
    jne not_amd
    cmp ecx, CpuVendorAmd.word2
    jne not_amd
    mov CpuVendor, 2
    jmp vendor_known
  not_amd:
    cmp ebx, CpuVendorCyrix.word0
    jne not_cyrix
    cmp edx, CpuVendorCyrix.word1
    jne not_cyrix
    cmp ecx, CpuVendorCyrix.word2
    jne not_cyrix
    mov CpuVendor, 3
    jmp vendor_known
  not_cyrix:
    mov CpuVendor, 0
  vendor_known:
    cmp eax, 0
    je done
    mov eax, 1
    cpuid
    mov edi, eax
    and edi, 0x3000
    shr edi, 12
    mov CpuProcessorType, edi
    mov edi, eax
    and edi, 0xf00
    shr edi, 8
    mov CpuFamily, edi
    mov edi, eax
    and edi, 0xf0
    shr edi, 4
    mov CpuModel, edi
    mov edi, eax
    and edi, 0xf
    shr edi, 0
    mov CpuStepping, edi
    mov CpuBrandIndex, bl
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x2
    shr edi, 1
    mov CpuHasVme, edi
    mov edi, edx
    and edi, 0x1
    shr edi, 0
    mov CpuHasFpu, edi
    mov edi, edx
    and edi, 0x4
    shr edi, 2
    mov CpuHasDe, edi
    mov edi, edx
    and edi, 0x8
    shr edi, 3
    mov CpuHasPse, edi
    mov edi, edx
    and edi, 0x10
    shr edi, 4
    mov CpuHasTsc, edi
    mov edi, edx
    and edi, 0x20
    shr edi, 5
    mov CpuHasMsr, edi
    mov edi, edx
    and edi, 0x40
    shr edi, 6
    mov CpuHasPae, edi
    mov edi, edx
    and edi, 0x80
    shr edi, 7
    mov CpuHasMce, edi
    mov edi, edx
    and edi, 0x100
    shr edi, 8
    mov CpuHasCx8, edi
    mov edi, edx
    and edi, 0x200
    shr edi, 9
    mov CpuHasApic, edi
    mov edi, edx
    and edi, 0x1000
    shr edi, 12
    mov CpuHasMtrr, edi
    mov edi, edx
    and edi, 0x2000
    shr edi, 13
    mov CpuHasPge, edi
    mov edi, edx
    and edi, 0x4000
    shr edi, 14
    mov CpuHasMca, edi
    mov edi, edx
    and edi, 0x8000
    shr edi, 15
    mov CpuHasCmov, edi
    mov edi, edx
    and edi, 0x800000
    shr edi, 23
    mov CpuHasMmx, edi
    mov eax, CpuVendor
    cmp eax, 1
    je intel_features
    cmp eax, 2
    je amd_features
    cmp eax, 3
    je cyrix_features
    jmp done
  intel_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov edi, edx
    and edi, 0x4000000
    shr edi, 26
    mov CpuHasSse2, edi
    jmp done
  amd_features:
    mov edi, edx
    and edi, 0x2000000
    shr edi, 25
    mov CpuHasSse, edi
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    test eax, eax
    je done
    mov eax, 0x80000001
    cpuid
    mov CpuExtendedFeatures, edx
    mov edi, edx
    and edi, 0x80000000
    shr edi, 31
    mov CpuHas3dNow, edi
    jmp done
  cyrix_features:
    mov eax, 0x80000000
    cpuid
    mov CpuExtendedLeafMax, eax
    cmp eax, 0x80000000
    jl done
    mov eax, 0x80000001
    cmp eax, CpuExtendedLeafMax
    ja done
    cpuid
    mov CpuExtendedFeatures, edx
    jmp done
  done:
  }
  // The OS must also save the SSE registers: probe with an SSE instruction that
  // faults without that support.
  if (CpuVendor == 2 && CpuHasSse != 0) {
    __try {
      __asm orps xmm0, xmm0
    } __except (1) { // EXCEPTION_EXECUTE_HANDLER
      CpuHasSse = 0;
    }
  }
  CpuFeaturesDetected = 1;
}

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
i32 FUN_00532210(u32 *out);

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

static i32 FUN_00532060(u32 *adapter, Unk532060OpenFn open,
                        Unk532060EnumFn enumDevices, u32 *vidpn);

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

// STUB: LEGOBATMAN 0x00532060
static i32 FUN_00532060(u32 *adapter, Unk532060OpenFn open,
                        Unk532060EnumFn enumDevices, u32 *vidpn) {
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

// STUB: LEGOBATMAN 0x00532210
i32 FUN_00532210(u32 *out) {
  u32 adapter = 0;
  u32 vidpn = 0;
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
  if (open == 0 || escape == 0) {
    printf("ERROR: \n");
    if (escape == 0) {
      printf("\tCould Not Find D3DKMTEscape in gdi32.dll\n");
    }
    if (open == 0) {
      printf("\tCould Not Find D3DKMTOpenAdapterFromHdc in gdi32.dll\n");
    }
    return 0x80004005;
  }
  if (FUN_00532060(&adapter, open, enumDevices, &vidpn) != 0) {
    FreeLibrary(user32);
    FreeLibrary(gdi32);
    printf("ERROR: Could Not Get Primary Adapter Handle\n");
    return 0;
  }
  Unk532210Buf buf;
  memset(&buf, 0, sizeof(buf));
  buf.w[0x35] = 0x140;
  buf.w[0x36] = 0x140;
  Unk532210Escape esc = {0};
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
  i32 ok = 1;
  if (escape(&esc) >= 0) {
    *out = buf.w[0x36];
  } else {
    ok = 0;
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

// FUNCTION: LEGOBATMAN 0x00532494
i32 GetUnk0094e494() { return g_unk0094e494; }

typedef void *(__stdcall *Unk0053249aLoadLibraryFn)(const char *);
typedef void *(__stdcall *Unk0053249aGetProcFn)(void *, const char *);
typedef i32 (*Unk0053249aInitFn)(void);
typedef void *(*Unk0053249aLookupFn)(const char *);
struct Unk0053249aImport {
  void *fn;
  const char *name;
};
extern Unk0053249aLoadLibraryFn g_unk_02a17928;
extern Unk0053249aGetProcFn g_unk_02a17924;
// GLOBAL: LEGOBATMAN 0x02a1b000
extern char g_unk02a1b000[];
// GLOBAL: LEGOBATMAN 0x02a1b00a
extern char g_unk02a1b00a[];
// GLOBAL: LEGOBATMAN 0x0150e828
extern char g_unk0150e828[];
// GLOBAL: LEGOBATMAN 0x0094e490
extern i32 g_unk0094e490;
// GLOBAL: LEGOBATMAN 0x0094e498
extern Unk0053249aImport g_unk0094e498[];

// STUB: LEGOBATMAN 0x0053249a
i32 FUN_0053249a(void) {
  g_unk0094e490 = -2;
  void *library = g_unk_02a17928(g_unk02a1b000);
  if (library != 0) {
    Unk0053249aLookupFn lookup =
        (Unk0053249aLookupFn)g_unk_02a17924(library, g_unk02a1b00a);
    if (lookup != 0) {
      Unk0053249aInitFn init = (Unk0053249aInitFn)lookup(g_unk0150e828);
      if (init != 0 && init() >= 0) {
        g_unk0094e490 = 0;
        g_unk0094e494 = -3;
        for (Unk0053249aImport *entry = g_unk0094e498; entry->name != 0;
             entry++) {
          void *fn = lookup(entry->name);
          if (fn != 0) {
            entry->fn = fn;
          }
        }
      } else {
        g_unk0094e490 = -1;
      }
    }
  }
  return g_unk0094e490;
}

// FUNCTION: LEGOBATMAN 0x00532840
int Unk00532840(void) { return -3; }

// FUNCTION: LEGOBATMAN 0x00532960
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copy above alive until its real callers are
// matched.
void Unk_InlineUser_00532960(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk_005329c0 {
  i32 FUN_005329c0();
  char pad[0x475];
  u8 a;
  u8 b;
};
// FUNCTION: LEGOBATMAN 0x005329c0
i32 Unk_005329c0::FUN_005329c0() {
  if (b && a)
    return 1;
  return 0;
}

struct Unk532a90Option {
  u32 type;
  const char *name;
  const char *value;
  u32 pad0c[7];
  const char *dep_name;
  u32 dep_a;
  u32 dep_b;
  u32 tail;
};
extern "C" void oaInitOption(Unk532a90Option *option);
extern "C" void oaAddOption(const Unk532a90Option *option);

// FUNCTION: LEGOBATMAN 0x00532a90
void FUN_00532a90(void) {
  Unk532a90Option opt;
  oaInitOption(&opt);
  opt.name = "Resolution";
  opt.type = 4;
  opt.value = "800x600";
  oaAddOption(&opt);
  opt.value = "1024x768";
  oaAddOption(&opt);
  opt.value = "1280x1024";
  oaAddOption(&opt);
  opt.value = "1600x1200";
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "VSync";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Widescreen";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "HiresTextures";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "EnhancedGraphics";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "FSAA";
  opt.type = 4;
  opt.dep_name = "EnhancedGraphics";
  opt.dep_a = 1;
  opt.dep_b = 0;
  opt.value = "OFF";
  oaAddOption(&opt);
  opt.value = "2x";
  oaAddOption(&opt);
  opt.value = "4x";
  oaAddOption(&opt);
  opt.value = "8x";
  oaAddOption(&opt);
  opt.value = "16x";
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "EdgeAA";
  opt.type = 5;
  opt.dep_name = "EnhancedGraphics";
  opt.dep_a = 1;
  opt.dep_b = 0;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Shadows";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Bloom";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "DoF";
  opt.type = 5;
  oaAddOption(&opt);
}

static i32 Unk532cb0Both(u8 x, u8 y) {
  if (x == 0 || y == 0) {
    return 0;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x0094c04c
extern i32 g_unk0094c04c;
// GLOBAL: LEGOBATMAN 0x0094c050
extern i32 g_unk0094c050;
// GLOBAL: LEGOBATMAN 0x0094c068
extern u8 g_unk0094c068;
// GLOBAL: LEGOBATMAN 0x0094c06c
extern i32 g_unk0094c06c;
// GLOBAL: LEGOBATMAN 0x0094c070
extern i32 g_unk0094c070;
// GLOBAL: LEGOBATMAN 0x0094c074
extern i32 g_unk0094c074;
// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;
// GLOBAL: LEGOBATMAN 0x0094c0b6
extern u8 g_unk0094c0b6;
// GLOBAL: LEGOBATMAN 0x0094c0b5
extern u8 g_unk0094c0b5;
// GLOBAL: LEGOBATMAN 0x0094c0a4
extern u8 g_unk0094c0a4;
// GLOBAL: LEGOBATMAN 0x0094c097
extern u8 g_unk0094c097;
// GLOBAL: LEGOBATMAN 0x0094c096
extern u8 g_unk0094c096;
// GLOBAL: LEGOBATMAN 0x0094c09a
extern u8 g_unk0094c09a;
// GLOBAL: LEGOBATMAN 0x0094c099
extern u8 g_unk0094c099;
extern "C" void oaAddOptionValue(const char *name, i32 type, const void *value);

// FUNCTION: LEGOBATMAN 0x00532cb0
void FUN_00532cb0(void) {
  union {
    const char *s;
    u32 v;
    u32 pad[2];
  } val;
  if (g_unk0094c04c == 800) {
    if (g_unk0094c050 == 600) {
      val.s = "800x600";
      goto add_resolution;
    }
  } else if (g_unk0094c04c != 0x400) {
    if (g_unk0094c04c == 0x500) {
      if (g_unk0094c050 == 0x400) {
        val.s = "1280x1024";
        goto add_resolution;
      }
    } else if (g_unk0094c04c == 0x640) {
      val.s = "1600x1200";
      if (g_unk0094c050 == 0x4b0) {
        goto add_resolution;
      }
    }
  }
  val.s = "1024x768";
add_resolution:
  oaAddOptionValue("Resolution", 4, &val);
  val.v = g_unk0094c068 != 0;
  oaAddOptionValue("VSync", 5, &val);
  val.v = g_unk0094c070 != 0;
  oaAddOptionValue("Widescreen", 5, &val);
  val.v = g_unk0094c074 == 1;
  oaAddOptionValue("HiresTextures", 5, &val);
  val.v = g_unk0094c0bb != 0;
  oaAddOptionValue("EnhancedGraphics", 5, &val);
  if (g_unk0094c06c == 0) {
    val.s = "OFF";
  } else if (g_unk0094c06c == 1) {
    val.s = "2x";
  } else if (g_unk0094c06c == 2) {
    val.s = "4x";
  } else if (g_unk0094c06c == 3) {
    val.s = "8x";
  } else if (g_unk0094c06c == 4) {
    val.s = "16x";
  }
  oaAddOptionValue("FSAA", 4, &val);
  val.v = (u8)Unk532cb0Both(g_unk0094c0b6, g_unk0094c0b5) != 0;
  oaAddOptionValue("EdgeAA", 5, &val);
  val.v = g_unk0094c0a4 != 0;
  oaAddOptionValue("Shadows", 5, &val);
  val.v = (u8)Unk532cb0Both(g_unk0094c097, g_unk0094c096) != 0;
  oaAddOptionValue("Bloom", 5, &val);
  val.v = (u8)Unk532cb0Both(g_unk0094c09a, g_unk0094c099) != 0;
  oaAddOptionValue("DoF", 5, &val);
}

struct Unk532ee0Option {
  u32 type;
  const char *name;
  union {
    const char *s;
    i32 i;
  } value;
};
struct Unk532ee0Message {
  i32 type;
  const char *text;
};
struct Unk532ee0Core {
  void SetNextDisplayMode(u32 width, u32 height, u32 depth);
  char FUN_0052be50();
  void BuildDeviceFromResolution(i32 flag);
};
struct Unk532ee0Settings {
  void SetV(i32 v);
  void FUN_00524330();
};
extern "C" const Unk532ee0Option *oaGetNextOption();
extern "C" void oaInitMessage(Unk532ee0Message *message);
extern "C" i32 oaSendSignal(i32 signal, Unk532ee0Message *message);
extern "C" void PcQuitToWindows(void);
// GLOBAL: LEGOBATMAN 0x009d08d0
extern Unk532ee0Core g_unk009d08d0;
// GLOBAL: LEGOBATMAN 0x0094bc40
extern Unk532ee0Settings g_unk0094bc40;
// GLOBAL: LEGOBATMAN 0x0094c064
extern u32 g_unk0094c064;
// GLOBAL: LEGOBATMAN 0x009d0f3c
extern u8 g_unk009d0f3c;
// GLOBAL: LEGOBATMAN 0x009d0efc
extern i32 g_unk009d0efc;
// GLOBAL: LEGOBATMAN 0x00adf658
extern i32 g_unk00adf658;
// GLOBAL: LEGOBATMAN 0x0094c0bc
extern u8 g_unk0094c0bc;
// GLOBAL: LEGOBATMAN 0x009d0f40
extern i32 g_unk009d0f40;

// FUNCTION: LEGOBATMAN 0x00532ee0
namespace OpenAutomate {
void SetOptions() {
  const Unk532ee0Option *opt;
  while ((opt = oaGetNextOption()) != 0) {
    if (NuStrICmp(opt->name, "Resolution") == 0) {
      if (NuStrICmp(opt->value.s, "800x600") == 0) {
        g_unk009d08d0.SetNextDisplayMode(800, 600, g_unk0094c064);
      } else if (NuStrICmp(opt->value.s, "1024x768") == 0) {
        g_unk009d08d0.SetNextDisplayMode(1024, 768, g_unk0094c064);
      } else if (NuStrICmp(opt->value.s, "1280x1024") == 0) {
        g_unk009d08d0.SetNextDisplayMode(1280, 1024, g_unk0094c064);
      } else if (NuStrICmp(opt->value.s, "1600x1200") == 0) {
        g_unk009d08d0.SetNextDisplayMode(1600, 1200, g_unk0094c064);
      } else {
        g_unk009d08d0.SetNextDisplayMode(1024, 768, g_unk0094c064);
      }
    } else if (NuStrICmp(opt->name, "VSync") == 0) {
      g_unk009d0f3c = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Widescreen") == 0) {
      g_unk0094bc40.SetV(opt->value.i == 1);
      g_unk0094bc40.FUN_00524330();
      i32 t = g_unk0094c070;
      if (t == 3) {
        t = g_unk009d0efc;
      }
      g_unk00adf658 = t;
    } else if (NuStrICmp(opt->name, "HiresTextures") == 0) {
      g_unk0094c074 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "EnhancedGraphics") == 0) {
      g_unk0094c0bc = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "FSAA") == 0) {
      if (NuStrICmp(opt->value.s, "OFF") == 0) {
        g_unk009d0f40 = 0;
      } else if (NuStrICmp(opt->value.s, "2x") == 0) {
        g_unk009d0f40 = 1;
      } else if (NuStrICmp(opt->value.s, "4x") == 0) {
        g_unk009d0f40 = 2;
      } else if (NuStrICmp(opt->value.s, "8x") == 0) {
        g_unk009d0f40 = 3;
      } else {
        g_unk009d0f40 = NuStrICmp(opt->value.s, "16x") == 0 ? 4 : 0;
      }
    } else if (NuStrICmp(opt->name, "EdgeAA") == 0) {
      g_unk0094c0b6 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Shadows") == 0) {
      g_unk0094c0a4 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Bloom") == 0) {
      g_unk0094c097 = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "DoF") == 0) {
      g_unk0094c09a = opt->value.i == 1;
    }
  }
  if (g_unk009d08d0.FUN_0052be50()) {
    Unk532ee0Message msg;
    oaInitMessage(&msg);
    msg.type = 2;
    msg.text = "Rebuilding D3D device due to options changes!";
    oaSendSignal(1, &msg);
    g_unk009d08d0.BuildDeviceFromResolution(0);
  }
  if (g_unk0094c0bc == g_unk0094c0bb) {
    return;
  }
  {
    Unk532ee0Message msg;
    oaInitMessage(&msg);
    msg.type = 2;
    msg.text = "Need to restart the game for some of the changes (probably "
               "hires/lowres assets switch) to take effect.";
    oaSendSignal(1, &msg);
    oaSendSignal(0xf, 0);
  }
  PcQuitToWindows();
}
} // namespace OpenAutomate

struct NUTIME_ {
  u32 low;
  i32 high;
};
extern NUTIME_ g_unk009d6d0c;
void NuTimeGet(NUTIME_ *t);
void NuTimeSub(NUTIME_ *t, NUTIME_ *a, NUTIME_ *b);
f32 NuTimeSeconds(NUTIME_ *t);
extern "C" void oaDisplayFrame(double t);
// FUNCTION: LEGOBATMAN 0x00533400
void FUN_00533400() {
  NUTIME_ now;
  NUTIME_ diff;
  NuTimeGet(&now);
  NuTimeSub(&diff, &now, &g_unk009d6d0c);
  oaDisplayFrame(NuTimeSeconds(&diff));
}
