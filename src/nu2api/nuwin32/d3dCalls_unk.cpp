// nu2api/nuwin32/d3dCalls_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu3d/pc/devicestatecache_unk.h"
#include "../nu3d/pc/pc_types.h"
#include "../nucore/common.h"
#include "../nucore/nufile.h"
#include <d3d9.h>
#include <stddef.h>
#include <stdio.h>
#include <windows.h>

struct CpuVendorWords {
  i32 word0;
  i32 word1;
  i32 word2;
};

CpuVendorWords CpuVendorAmd = {1752462657, 1769238117, 1145913699};
CpuVendorWords CpuVendorCyrix = {1769109827, 1936607608, 1684104564};
CpuVendorWords CpuVendorName = {1061109567, 1061109567, 1061109567};
CpuVendorWords CpuVendorNoCpuid = {1867407199, 1431323487, 1600078921};
CpuVendorWords CpuVendorIntel = {0x756e6547, 0x49656e69, 0x6c65746e};
i32 CpuVendor = 0;
u32 CpuHas3dNow = 0;
i32 CpuHasSse = 0;
u32 CpuHasSse2 = 0;
u32 CpuExtendedLeafMax = 0;
u32 CpuExtendedFeatures = 0;
u32 CpuUnk9d5c78 = 0;
i32 CpuHasCpuid = 0;
i32 CpuBasicLeafMax = 0;
u32 CpuProcessorType = 0;
u32 CpuFamily = 0;
u32 CpuModel = 0;
u32 CpuStepping = 0;
u8 CpuBrandIndex = 0;
u32 CpuUnk9d5c98 = 0;
u32 CpuHasFpu = 0;
u32 CpuHasVme = 0;
u32 CpuHasDe = 0;
u32 CpuHasPse = 0;
u32 CpuHasTsc = 0;
u32 CpuHasMsr = 0;
u32 CpuHasPae = 0;
u32 CpuHasMce = 0;
u32 CpuHasCx8 = 0;
u32 CpuHasApic = 0;
u32 CpuHasMtrr = 0;
u32 CpuHasPge = 0;
u32 CpuHasMca = 0;
u32 CpuHasCmov = 0;
u32 CpuHasMmx = 0;
u32 CpuUnk9d5cd8 = 0;
u32 CpuUnk9d5cdc = 0;
u32 CpuUnk9d5ce0 = 0;
u32 CpuUnk9d5ce4 = 0;
i32 CpuFeaturesDetected = 0;

extern i32 PCDeviceLastResult;
extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemoryEx(
    void *device, const void *data, u32 size, u32 width, u32 height, u32 levels,
    u32 usage, i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource);

extern "C" i32 __stdcall D3DXCreateTextureFromFileInMemory(void *device,
                                                           const void *data,
                                                           u32 size,
                                                           void **texture);

__int64 NuFileSize(char *filepath);
void *NuFileLoad(char *filepath);
extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);
extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);

extern "C" void PCDeviceLoadFileLockedUnk(char *path, u32 c) {
  NudxFw_D3DBeginCriticalSection();
  u32 size = (u32)NuFileSize(path);
  if (size > 0) {
    void *data = NuFileLoad(path);
    if (data != NULL) {
      PCDeviceLastResult = D3DXCreateTextureFromFileInMemory(
          g_d3dCoreGrab.device, data, size, (void **)c);
      NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x41c);
    }
  }
  NudxFw_D3DEndCriticalSection();
}

extern "C" i32 __stdcall D3DXCreateRenderToSurface(void *device, u32 width,
                                                   u32 height, i32 format,
                                                   i32 depth_stencil,
                                                   i32 depth_stencil_format,
                                                   void **render);
extern "C" i32 __stdcall D3DXCreateFontA(void *device, i32 height, u32 width,
                                         u32 weight, u32 mip_levels, i32 italic,
                                         u32 char_set, u32 output_precision,
                                         u32 quality, u32 pitch_and_family,
                                         const char *face_name, void **font);
extern "C" i32 __stdcall
D3DXCreateEffectFromFileA(void *device, const char *path, const void *defines,
                          void *include, u32 flags, void *pool, void **effect,
                          void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateRenderToSurface(u32 width, u32 height, i32 format,
                                              i32 depth_stencil,
                                              i32 depth_stencil_format,
                                              void **render) {
  PCDeviceLastResult =
      D3DXCreateRenderToSurface(g_d3dCoreGrab.device, width, height, format,
                                depth_stencil, depth_stencil_format, render);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateFont(i32 height, u32 width, u32 weight,
                                   u32 mip_levels, i32 italic, u32 char_set,
                                   u32 output_precision, u32 quality,
                                   u32 pitch_and_family, const char *face_name,
                                   void **font) {
  PCDeviceLastResult = D3DXCreateFontA(
      g_d3dCoreGrab.device, height, width, weight, mip_levels, italic, char_set,
      output_precision, quality, pitch_and_family, face_name, font);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffectFromFile(const char *path,
                                             const void *defines, void *include,
                                             u32 flags, void *pool,
                                             void **effect, void **errors) {
  PCDeviceLastResult =
      D3DXCreateEffectFromFileA(g_d3dCoreGrab.device, path, defines, include,
                                flags, pool, effect, errors);
}

extern "C" void d3dxCreateTextureFromFileInMemory(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = D3DXCreateTextureFromFileInMemory(
      g_d3dCoreGrab.device, (const void *)a, b, (void **)c);
}

extern "C" void PCDeviceUnk00531350(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = D3DXCreateTextureFromFileInMemory(
      g_d3dCoreGrab.device, (const void *)a, b, (void **)c);
}

extern "C" void PCDeviceCreateTextureFromMemoryEx(
    const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage,
    i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource) {
  PCDeviceLastResult = D3DXCreateTextureFromFileInMemoryEx(
      g_d3dCoreGrab.device, data, size, width, height, levels, usage, format,
      pool, filter, mip_filter, colour_key, information, palette, resource);
}

extern "C" i32 __stdcall D3DXCreateCubeTextureFromFileInMemory(void *device,
                                                               const void *data,
                                                               u32 size,
                                                               void **texture);

extern "C" void PCDeviceUnk005313d0(u32 a, u32 b, u32 c) {
  PCDeviceLastResult = D3DXCreateCubeTextureFromFileInMemory(
      g_d3dCoreGrab.device, (const void *)a, b, (void **)c);
}

extern "C" void NuMemFreeFn(void *p, const char *file, i32 line);

extern "C" void PCDeviceLoadFileUnk(char *path, u32 c) {
  u32 size = (u32)NuFileSize(path);
  if (size > 0) {
    void *data = NuFileLoad(path);
    if (data != NULL) {
      PCDeviceLastResult = D3DXCreateCubeTextureFromFileInMemory(
          g_d3dCoreGrab.device, data, size, (void **)c);
      NuMemFreeFn(data, ".\\d3dCalls.cpp", 0x470);
    }
  }
}

extern "C" i32 __stdcall D3DXCreateEffect(void *device, const void *data,
                                          u32 size, const void *defines,
                                          void *include, u32 flags, void *pool,
                                          void **effect, void **errors);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceCreateEffect(const void *data, u32 size,
                                     const void *defines, void *include,
                                     u32 flags, void *pool, void **effect,
                                     void **errors) {
  PCDeviceLastResult =
      D3DXCreateEffect(g_d3dCoreGrab.device, data, size, defines, include,
                       flags, pool, effect, errors);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceReleaseResource(IDirect3DResource9 *resource) {
  PCDeviceLastResult = resource->Release();
}

extern u8 PCDeviceStateCacheEnabled;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
extern "C" void PCDeviceToggleStateCache(void) {
  PCDeviceStateCacheEnabled = PCDeviceStateCacheEnabled == 0;
}

extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);
int NuFileWrite(int file, void *data, int size);

extern "C" void NuPCSaveSurfaceToFile(const char *prefix,
                                      IDirect3DSurface9 *surface) {
  IDirect3DSurface9 *copy;
  IDirect3DTexture9 *texture;
  D3DSURFACE_DESC desc;
  D3DLOCKED_RECT locked;
  BITMAPFILEHEADER file_header;
  BITMAPINFOHEADER info_header;
  char path[256];
  IDirect3DDevice9 *device;
  int file;
  u8 *row;
  i32 width;
  i32 height;
  i32 pitch;
  i32 index;
  i32 y;

  NudxFw_D3DBeginCriticalSection();
  surface->GetDesc(&desc);
  width = desc.Width;
  height = desc.Height;
  device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreateTexture(width, height, 1, 0, desc.Format,
                                             D3DPOOL_SYSTEMMEM, &texture, NULL);
  texture->GetSurfaceLevel(0, &copy);
  index = 0;
  sprintf(path, "%s_pc%03d.bmp", prefix, index++);
  while (NuFileSize(path) > 0) {
    sprintf(path, "%s_pc%03d.bmp", prefix, index++);
  }
  device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  DXGetErrorString9A(device->GetRenderTargetData(surface, copy));
  file_header.bfType = 0x4d42;
  file_header.bfSize = width * height * 4 + 0x36;
  file_header.bfReserved1 = 0;
  file_header.bfReserved2 = 0;
  file_header.bfOffBits = 0x36;
  info_header.biSize = 0x28;
  info_header.biWidth = width;
  info_header.biHeight = height;
  info_header.biPlanes = 1;
  info_header.biBitCount = 0x20;
  info_header.biCompression = 0;
  info_header.biSizeImage = width * height * 4;
  info_header.biXPelsPerMeter = 1;
  info_header.biYPelsPerMeter = 1;
  info_header.biClrUsed = 0;
  info_header.biClrImportant = 0;
  copy->LockRect(&locked, NULL, D3DLOCK_READONLY);
  file = NuFileOpen(path, 1);
  NuFileWrite(file, &file_header, sizeof(file_header));
  NuFileWrite(file, &info_header, sizeof(info_header));
  pitch = locked.Pitch;
  row = (u8 *)locked.pBits + (height - 1) * pitch;
  for (y = 0; y < height; y++) {
    NuFileWrite(file, row, width * 4);
    row -= pitch;
  }
  NuFileClose(file);
  copy->UnlockRect();
  if (texture != NULL) {
    texture->Release();
    texture = NULL;
  }
  if (copy != NULL) {
    copy->Release();
    copy = NULL;
  }
  NudxFw_D3DEndCriticalSection();
}

inline PC_DEVICE_STATE_CACHE::PC_DEVICE_STATE_CACHE() { Invalidate(); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCalls.cpp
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

#define CPU_ENSURE_DETECTED()                                                  \
  if (!CpuFeaturesDetected) {                                                  \
    CpuDetectFeatures();                                                       \
    CpuFeaturesDetected = 1;                                                   \
  }

i32 Unk_00531c10(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasCpuid;
}

u32 Unk_00531c30(void) {
  CPU_ENSURE_DETECTED();
  return CpuFamily;
}

u32 Unk_00531c50(void) {
  CPU_ENSURE_DETECTED();
  return CpuProcessorType;
}

u32 Unk_00531c70(void) {
  CPU_ENSURE_DETECTED();
  return CpuModel;
}

u32 Unk_00531c90(void) {
  CPU_ENSURE_DETECTED();
  return CpuStepping;
}

u32 Unk_00531cb0(void) {
  CPU_ENSURE_DETECTED();
  return CpuUnk9d5c78;
}

i32 Unk_00531cd0(void) {
  CPU_ENSURE_DETECTED();
  return CpuBasicLeafMax;
}

u32 Unk_00531cf0(void) {
  CPU_ENSURE_DETECTED();
  return CpuUnk9d5c98;
}

u32 Unk_00531d10(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasFpu;
}

u32 Unk_00531d30(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasMmx;
}

u32 Unk_00531d50(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasTsc;
}

u32 Unk_00531d70(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasDe;
}

u32 Unk_00531d90(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasApic;
}

u32 Unk_00531db0(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasCmov;
}

u32 Unk_00531dd0(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasVme;
}

u32 Unk_00531df0(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasPse;
}

u32 Unk_00531e10(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasMsr;
}

u32 Unk_00531e30(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasPae;
}

u32 Unk_00531e50(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasMce;
}

u32 Unk_00531e70(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasCx8;
}

u32 Unk_00531e90(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasMtrr;
}

u32 Unk_00531eb0(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasPge;
}

u32 Unk_00531ed0(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasMca;
}

u32 Unk_00531ef0(void) {
  CPU_ENSURE_DETECTED();
  return CpuUnk9d5cd8;
}

u32 Unk_00531f10(void) {
  CPU_ENSURE_DETECTED();
  return CpuUnk9d5cdc;
}

u32 Unk_00531f30(void) {
  CPU_ENSURE_DETECTED();
  return CpuUnk9d5ce0;
}

u32 Unk_00531f50(void) {
  CPU_ENSURE_DETECTED();
  return CpuUnk9d5ce4;
}

u32 Unk_00531f70(void) {
  CPU_ENSURE_DETECTED();
  return CpuHas3dNow;
}

u32 Unk_00531f90(void) {
  CPU_ENSURE_DETECTED();
  return CpuHasSse;
}

u32 Unk_00531fb0(void) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    new PC_DEVICE_STATE_CACHE;
  }
  CPU_ENSURE_DETECTED();
  return CpuHasSse2;
}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
#pragma inline_depth()
