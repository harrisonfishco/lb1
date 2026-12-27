// batman/cnuconsole_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nu3d/pc/pcframestats.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nufile.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <d3d9.h>
#include <signal.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0052e510
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00ad31c4
extern HWND g_hwnd;
// Declared here so the extern "C" functions below name the C++ objects.
extern u8 PCDeviceStateCacheEnabled;
extern i32 PCDeviceSamplerInvalidation[][2];
i32 PCDeviceLastResult;
extern i32 g_unk009d697c;
extern i32 g_unk009d6b64;
// GLOBAL: LEGOBATMAN 0x009d5970
static char g_error_msg[0x800];
// GLOBAL: LEGOBATMAN 0x009d6170
static char PCNativeDebugFormatBuffer[0x800];

void Unk_0052e500(char *msg);
int NuFileWriteString(int output, char *msg);
extern "C" const char *WINAPI DXGetErrorString9A(HRESULT hr);
extern "C" const char *WINAPI DXGetErrorDescription9A(HRESULT hr);

struct Unk_0052e530_s {
  Unk_0052e530_s *Get();
};

// FUNCTION: LEGOBATMAN 0x0052e530
Unk_0052e530_s *Unk_0052e530_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x0052e540
void CNuConsole::CloseOutputUnk0052e540() {
  if (active) {
    active = 0;
    if (output_enabled) {
      NuFileClose((int)output);
    }
  }
}

struct Unk_0052e560_s {
  u8 unk_00[0x1];
  u8 value; // 0x1
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x0052e560
void Unk_0052e560_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x0052e570
void Unk_0052e570(void) {}

// FUNCTION: LEGOBATMAN 0x0052e6f0
void CNuConsole::SendError(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(PCNativeDebugFormatBuffer, fmt, args);
  }

  sprintf(g_error_msg,
          "Important. Do not ignore!\n\n%s\n\n(Your application has generated "
          "an error message)\n\n",
          PCNativeDebugFormatBuffer);
  Unk_0052e500(g_error_msg);

  switch (MessageBoxA(g_hwnd, g_error_msg, "Nu2Api Runtime Error!",
                      MB_ICONERROR | MB_ABORTRETRYIGNORE)) {
  case IDABORT:
    raise(SIGABRT);
    _exit(3);
  case IDRETRY:
    DebugBreak();
  }

  sprintf(g_error_msg, "NUERROR: %s\r\n", PCNativeDebugFormatBuffer);
  OutputDebugStringA(g_error_msg);

  if (output_enabled && output != NULL) {
    NuFileWriteString((int)output, g_error_msg);
  }
}

// FUNCTION: LEGOBATMAN 0x0052e5f0
void CNuConsole::SendDebugText(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(PCNativeDebugFormatBuffer, fmt, args);
  }
  sprintf(g_error_msg, "NUDEBUG: %s", PCNativeDebugFormatBuffer);
  if (debug_enabled)
    OutputDebugStringA(g_error_msg);
}

// FUNCTION: LEGOBATMAN 0x0052e640
void CNuConsole::ExitNow(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(PCNativeDebugFormatBuffer, fmt, args);
  }
  sprintf(g_error_msg, "\n%s\n", PCNativeDebugFormatBuffer);
  MessageBoxA(g_hwnd, g_error_msg, "Fatal Error!", MB_ICONERROR);
  raise(SIGABRT);
  _exit(3);
}

// CNuConsole::WarningBox: the class in nu2api_types.h does not declare it yet,
// so the this pointer is spelled out (same __cdecl code).
// FUNCTION: LEGOBATMAN 0x0052e6a0
void CNuConsole_WarningBox(CNuConsole *console, char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(PCNativeDebugFormatBuffer, fmt, args);
  }
  sprintf(g_error_msg, "\n%s\n", PCNativeDebugFormatBuffer);
  MessageBoxA(g_hwnd, g_error_msg, "", MB_ICONWARNING);
}

// FUNCTION: LEGOBATMAN 0x0052e7b0
void CNuConsole::SendWarning(char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(PCNativeDebugFormatBuffer, fmt, args);
  }
  sprintf(g_error_msg, "NUWARNING: %s\r\n", PCNativeDebugFormatBuffer);
  OutputDebugStringA(g_error_msg);
  if (output_enabled && output != NULL)
    NuFileWriteString((int)output, g_error_msg);
}

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_VERTEX { // size 0x14
  f32 x;                                // 0x00
  f32 y;                                // 0x04
  f32 z;                                // 0x08
  f32 w;                                // 0x0c
  u32 colour;                           // 0x10
} PC_NATIVE_DEBUG_VERTEX;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_HEADER { // size 0xa4
  i32 first;                            // 0x00
  i32 second;                           // 0x04
  i32 third;                            // 0x08
  i32 font_size;                        // 0x0c
  char label[128];                      // 0x10
  u32 shadow_colour;                    // 0x90
  u32 face_colour;                      // 0x94
  u32 high_colour;                      // 0x98
  u32 low_colour;                       // 0x9c
  u32 inner_colour;                     // 0xa0
} PC_NATIVE_DEBUG_HEADER;

// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_STATE {    // size 0x508
  u8 initialised;                         // 0x000
  u8 enabled;                             // 0x001
  u8 unknown_002[2];                      // 0x002
  i32 cursor_x;                           // 0x004
  i32 cursor_y;                           // 0x008
  i32 line_count;                         // 0x00c
  PC_NATIVE_DEBUG_HEADER header;          // 0x010
  PC_NATIVE_DEBUG_HEADER *current_header; // 0x0b4
  f32 top;                                // 0x0b8
  f32 left;                               // 0x0bc
  f32 right;                              // 0x0c0
  f32 bottom;                             // 0x0c4
  PC_NATIVE_DEBUG_VERTEX vertices[54];    // 0x0c8
  i32 log_file;                           // 0x500
  u8 write_log;                           // 0x504
  u8 unknown_505[3];                      // 0x505
#ifdef __cplusplus
  void InitializeHeader();
  void UpdateGeometry();
  void Initialize();
  void Shutdown();
  PC_NATIVE_DEBUG_STATE *DebugState();
  void SetDebugEnabled(u8 value);
#endif
} PC_NATIVE_DEBUG_STATE;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
// FUNCTION: LEGOBATMAN 0x0052e820
extern "C" void PCNativeDebugPrintAt(PC_NATIVE_DEBUG_STATE *state, i32 x, i32 y,
                                     u32 colour, const char *format, ...) {
  va_list arguments;
  if (format != NULL) {
    va_start(arguments, format);
    vsprintf(PCNativeDebugFormatBuffer, format, arguments);
    va_end(arguments);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nudebug_pc.cpp
// FUNCTION: LEGOBATMAN 0x0052e840
extern "C" void PCNativeDebugFormat(PC_NATIVE_DEBUG_STATE *state,
                                    const char *format, ...) {
  va_list arguments;
  if (format != NULL) {
    va_start(arguments, format);
    vsprintf(PCNativeDebugFormatBuffer, format, arguments);
    va_end(arguments);
  }
}

// FUNCTION: LEGOBATMAN 0x0052e860
void CNuConsole::SendD3DWarning(long hr, char *fmt, ...) {
  if (fmt != NULL) {
    va_list args;
    va_start(args, fmt);
    vsprintf(PCNativeDebugFormatBuffer, fmt, args);
  }
  sprintf(g_error_msg, "NUD3DWARNING: %s, DirectDescription: %s, %s\r\n",
          PCNativeDebugFormatBuffer, DXGetErrorString9A(hr),
          DXGetErrorDescription9A(hr));
  OutputDebugStringA(g_error_msg);
  if (output_enabled && output != NULL)
    NuFileWriteString((int)output, g_error_msg);
}

// FUNCTION: LEGOBATMAN 0x0052e580
void CNuConsole::ResetFontUnk0052e580() {
  i14 = -1;
  i10 = -1;
  i18 = -1;
  font_size = 12;
  strcat(font, "Arial");
  colours[0] = 0xff;
  colours[1] = 0xff4c5844;
  colours[2] = 0xff889180;
  colours[3] = 0xff2d3128;
  colours[4] = 0xff3e4637;
}

i32 NuFileOpen(char *name, i32 mode);

struct PC_NATIVE_DEBUG_POSITION {
  f32 x;
  f32 y;
  f32 z;
  f32 w;
};

static void DebugPoint(PC_NATIVE_DEBUG_VERTEX *vertex, f32 x, f32 y) {
  PC_NATIVE_DEBUG_POSITION *out = (PC_NATIVE_DEBUG_POSITION *)vertex;
  PC_NATIVE_DEBUG_POSITION position;
  position.x = x;
  position.y = y;
  position.z = 0.5f;
  position.w = 1.0f;
  *out = position;
}

#define DEBUG_RECT(vertex, left, top, right, bottom)                           \
  DebugPoint(&(vertex)[0], left, top);                                         \
  DebugPoint(&(vertex)[1], right, top);                                        \
  DebugPoint(&(vertex)[2], right, bottom);                                     \
  DebugPoint(&(vertex)[3], left, top);                                         \
  DebugPoint(&(vertex)[4], right, bottom);                                     \
  DebugPoint(&(vertex)[5], left, bottom)

// FUNCTION: LEGOBATMAN 0x0052e8e0
void CNuConsole::Unk0052e8e0() {
  PC_NATIVE_DEBUG_STATE *self = (PC_NATIVE_DEBUG_STATE *)this;
  PC_NATIVE_DEBUG_VERTEX *vertex = self->vertices;
  DEBUG_RECT(&vertex[0], self->left + 1, self->top + 1, self->right,
             self->bottom);
  DEBUG_RECT(&vertex[6], self->left, self->top, self->right - 1,
             self->bottom - 1);
  DEBUG_RECT(&vertex[12], self->left + 1, self->top + 1, self->right - 1,
             self->bottom - 1);
  for (i32 i = 0; i < 6; i++) {
    self->vertices[i].colour = self->current_header->low_colour;
  }
  for (i32 i = 6; i < 12; i++) {
    self->vertices[i].colour = self->current_header->high_colour;
  }
  for (i32 i = 12; i < 18; i++) {
    self->vertices[i].colour = self->current_header->face_colour;
  }
  DEBUG_RECT(&vertex[18], self->left + 5, self->top + 15, (self->right - 5) - 1,
             (self->bottom - 40) - 1);
  DEBUG_RECT(&vertex[24], (self->left + 5) + 1, (self->top + 15) + 1,
             self->right - 5, self->bottom - 40);
  DEBUG_RECT(&vertex[30], (self->left + 5) + 1, (self->top + 15) + 1,
             (self->right - 5) - 1, (self->bottom - 40) - 1);
  for (i32 i = 18; i < 24; i++) {
    self->vertices[i].colour = self->current_header->low_colour;
  }
  for (i32 i = 24; i < 30; i++) {
    self->vertices[i].colour = self->current_header->high_colour;
  }
  for (i32 i = 30; i < 36; i++) {
    self->vertices[i].colour = self->current_header->inner_colour;
  }
  DEBUG_RECT(&vertex[36], (self->left + 5) + 1, (self->bottom - 35) + 1,
             self->right - 5, self->bottom - 5);
  DEBUG_RECT(&vertex[42], self->left + 5, self->bottom - 35,
             (self->right - 5) - 1, (self->bottom - 5) - 1);
  DEBUG_RECT(&vertex[48], (self->left + 5) + 1, (self->bottom - 35) + 1,
             (self->right - 5) - 1, (self->bottom - 5) - 1);
  for (i32 i = 36; i < 42; i++) {
    self->vertices[i].colour = self->current_header->high_colour;
  }
  for (i32 i = 42; i < 48; i++) {
    self->vertices[i].colour = self->current_header->low_colour;
  }
  for (i32 i = 48; i < 54; i++) {
    self->vertices[i].colour = self->current_header->inner_colour;
  }
}

// GLOBAL: LEGOBATMAN 0x009d0380
CNuConsole g_nuConsole;

// FUNCTION: LEGOBATMAN 0x0052fcd0
CNuConsole::CNuConsole() {
  debug_enabled = 1;
  output_enabled = 0;
  cursor_x = 0;
  cursor_y = 0;
  line_count = 0;
  output = 0;
}

// FUNCTION: LEGOBATMAN 0x0052fcf0
CNuConsole::~CNuConsole() {
  if (active) {
    active = 0;
    if (output_enabled) {
      NuFileClose((int)output);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0052fd10
void CNuConsole::Initialize() {
  char path[0x400];
  fb8 = 100.0f;
  active = 1;
  fbc = 100.0f;
  fc0 = 600.0f;
  fc4 = 500.0f;
  ResetFontUnk0052e580();
  pb4 = &i10;
  Unk0052e8e0();
  if (output_enabled) {
    sprintf(path, "Log.txt");
    output = (void *)NuFileOpen(path, 1);
    if (output != NULL)
      NuFileWriteString((int)output, "-- Log Started --\n\n");
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_cnuconsole_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

struct PC_DEVICE_STATE_CACHE {
  void *vertex_declaration;
  void *index_buffer;
  void *vertex_buffer;
  u32 stream_stride;
  u32 stream_number;
  u32 stream_offset;
  void *textures[5];
  i32 sampler_states[8][14];
  i32 state_key;
  i32 render_states[12];
  PC_DEVICE_STATE_CACHE() { Invalidate(); }
  // noinline: the start-up stub jumps to 0x52fdc0.
  __declspec(noinline) void Invalidate();
};

// FUNCTION: LEGOBATMAN 0x0052fdc0
void PC_DEVICE_STATE_CACHE::Invalidate() {
  vertex_declaration = (void *)-1;
  index_buffer = (void *)-1;
  vertex_buffer = (void *)-1;
  stream_stride = (u32)-1;
  stream_number = (u32)-1;
  stream_offset = (u32)-1;
  for (i32 stage = 0; stage < 5; ++stage) {
    textures[stage] = (void *)-1;
  }
  for (i32 index = 0; index < 8 * 14; ++index) {
    sampler_states[0][index] = -1;
  }
  state_key = -1;
  render_states[0] = -1;
  render_states[1] = -1;
  render_states[2] = -1;
  render_states[3] = -1;
  render_states[4] = -1;
  render_states[5] = -1;
  render_states[6] = -1;
  render_states[7] = -1;
  render_states[8] = -1;
  render_states[9] = -1;
  render_states[10] = -1;
  render_states[11] = -1;
}

// GLOBAL: LEGOBATMAN 0x009d6978
PC_DEVICE_STATE_CACHE g_unk009d6978;

// FUNCTION: LEGOBATMAN 0x0052fe40
static __declspec(noinline) void Unk_0052fe40(f32 *out, f32 x, f32 y, f32 z,
                                              f32 w) {
  out[0] = x;
  out[1] = y;
  out[2] = z;
  out[3] = w;
}

// Keeps Unk_0052fe40 alive and static; its callers are not known.
void Unk_InlineUser_0052fe40(f32 *out, f32 x, f32 y, f32 z, f32 w) {
  Unk_0052fe40(out, x, y, z, w);
}

// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;

class CD3DCore {
public:
  void FUN_0052af60();
  i32 FUN_0052afb0();
  void SetViewport(const D3DVIEWPORT9 *vp);
};

struct Unk_0052fe60_s {
  i32 value; // 0x0
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052fe60
i32 Unk_0052fe60_s::Get() { return value; }

struct Unk_0052fe70_s {
  u8 unk_00[0x178];
  i32 value; // 0x178
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x0052fe70
i32 *Unk_0052fe70_s::Get() { return &value; }

struct Unk_0052fe80_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x0052fe80
i32 Unk_0052fe80_s::Get() { return value; }

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;

// FUNCTION: LEGOBATMAN 0x0052fe90
i32 Unk_0052fe90(void) { return PCDeviceHardwareVertexProcessingPC; }

// FUNCTION: LEGOBATMAN 0x0052fea0
void *Unk_0052fea0(void) { return g_d3dCoreGrab.device; }

// FUNCTION: LEGOBATMAN 0x0052feb0
i32 Unk_0052feb0(void) { return ((i32)g_d3dCoreGrab.d3d); }

// FUNCTION: LEGOBATMAN 0x0052fec0
i32 GetUnk009d08d0() { return (*(i32 *)&g_d3dCoreGrab); }

// FUNCTION: LEGOBATMAN 0x0052fed0
void Unk_0052fed0(void) {}

// FUNCTION: LEGOBATMAN 0x0052fee0
i32 FUN_0052fee0() { return g_d3dCoreGrab.device == 0; }

extern PC_DEVICE_STATE_CACHE g_unk009d6978;

// FUNCTION: LEGOBATMAN 0x0052fef0
void FUN_0052fef0() {
  g_unk009d6978.Invalidate();
  ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052af60();
}

// FUNCTION: LEGOBATMAN 0x0052ff10
void Unk_0052ff10(void) {}

// FUNCTION: LEGOBATMAN 0x0052ff20
extern "C" void PCDeviceClear(u32 count, const RECT *rectangles, u32 flags,
                              u32 colour, f32 depth, u32 stencil) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->Clear(count, (const D3DRECT *)rectangles, flags,
                                     colour, depth, stencil);
}

// FUNCTION: LEGOBATMAN 0x0052ff60
extern "C" void PCDeviceColorFill(IDirect3DSurface9 *surface, const RECT *rect,
                                  u32 colour) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->ColorFill(surface, rect, colour);
}

// FUNCTION: LEGOBATMAN 0x0052ff90
extern "C" void
PCDeviceCreateAdditionalSwapChain(D3DPRESENT_PARAMETERS *parameters,
                                  IDirect3DSwapChain9 **swap_chain) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult =
      device->CreateAdditionalSwapChain(parameters, swap_chain);
}

// FUNCTION: LEGOBATMAN 0x0052ffb0
extern "C" void PCDeviceCreateCubeTexture(u32 edge_length, u32 levels,
                                          u32 usage, i32 format, i32 pool,
                                          void **texture, HANDLE *shared) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->CreateCubeTexture(
      edge_length, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool,
      (IDirect3DCubeTexture9 **)texture, shared);
}

// FUNCTION: LEGOBATMAN 0x0052fff0
// does not compile yet: C2061: syntax error : identifier 'PC_TEXTURE_RESOURCE'
extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format,
                                           i32 multisample, u32 quality,
                                           BOOL discard, void **surface,
                                           HANDLE *shared_handle) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->CreateDepthStencilSurface(
      width, height, (D3DFORMAT)format, (D3DMULTISAMPLE_TYPE)multisample,
      quality, discard, (IDirect3DSurface9 **)surface, shared_handle);
}

// FUNCTION: LEGOBATMAN 0x00530030
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          HANDLE *shared_handle) {
  extern i32 PCDeviceHardwareVertexProcessingPC;
  extern i32 PCDeviceLastResult;
  if (PCDeviceHardwareVertexProcessingPC == 0) {
    usage |= 0x10;
  }
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreateIndexBuffer(
      size, usage, (D3DFORMAT)format, (D3DPOOL)pool,
      (IDirect3DIndexBuffer9 **)resource, shared_handle);
}

// FUNCTION: LEGOBATMAN 0x00530070
extern "C" void PCDeviceCreateOffscreenPlainSurface(u32 width, u32 height,
                                                    i32 format, i32 pool,
                                                    void **surface,
                                                    HANDLE *shared) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->CreateOffscreenPlainSurface(
      width, height, (D3DFORMAT)format, (D3DPOOL)pool,
      (IDirect3DSurface9 **)surface, shared);
}

// FUNCTION: LEGOBATMAN 0x00530110
extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels,
                                      u32 usage, i32 format, i32 pool,
                                      void **texture) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult =
      device->CreateTexture(width, height, levels, usage, (D3DFORMAT)format,
                            (D3DPOOL)pool, (IDirect3DTexture9 **)texture, NULL);
}

// FUNCTION: LEGOBATMAN 0x00530150
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource) {
  extern i32 PCDeviceHardwareVertexProcessingPC;
  extern i32 PCDeviceLastResult;
  if (PCDeviceHardwareVertexProcessingPC == 0) {
    usage |= 0x10;
  }
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult =
      device->CreateVertexBuffer(size, usage, vertex_format, (D3DPOOL)pool,
                                 (IDirect3DVertexBuffer9 **)resource, NULL);
}

// FUNCTION: LEGOBATMAN 0x00530210
void Unk_00530210(void) {}

// FUNCTION: LEGOBATMAN 0x00530220
extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex,
                                             u32 minimum_vertex,
                                             u32 vertex_count, u32 start_index,
                                             u32 primitive_count) {
  IDirect3DDevice9 *device;
  extern i32 PCDeviceLastResult;
  device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  ++PcFrameStats.indexed_primitive_calls;
  PCDeviceLastResult = device->DrawIndexedPrimitive(
      (D3DPRIMITIVETYPE)type, base_vertex, minimum_vertex, vertex_count,
      start_index, primitive_count);
}

// FUNCTION: LEGOBATMAN 0x00530260
extern "C" void PCDeviceDrawIndexedPrimitiveUPPc(
    i32 type, u32 minimum_vertex, u32 vertex_count, u32 primitive_count,
    const void *indices, i32 index_format, const void *vertices, u32 stride) {
  extern i32 g_unk009d697c;
  extern void *g_unk009d6980;
  extern i32 PCDeviceLastResult;
  ++PcFrameStats.indexed_primitive_up_calls;
  g_unk009d6980 = NULL;
  g_unk009d697c = 0;
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->DrawIndexedPrimitiveUP(
      (D3DPRIMITIVETYPE)type, minimum_vertex, vertex_count, primitive_count,
      indices, (D3DFORMAT)index_format, vertices, stride);
}

// FUNCTION: LEGOBATMAN 0x005302f0
extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count,
                                          const void *vertices, u32 stride) {
  extern i32 g_unk009d697c;
  extern void *g_unk009d6980;
  extern i32 PCDeviceLastResult;
  ++PcFrameStats.primitive_up_calls;
  g_unk009d6980 = NULL;
  g_unk009d697c = 0;
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult =
      device->DrawPrimitiveUP((D3DPRIMITIVETYPE)type, count, vertices, stride);
}

// FUNCTION: LEGOBATMAN 0x00530330
void Unk_00530330(void) {}

// FUNCTION: LEGOBATMAN 0x00530340
void Unk_00530340(void) {}

// FUNCTION: LEGOBATMAN 0x00530350
void FUN_00530350() { ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052afb0(); }

// FUNCTION: LEGOBATMAN 0x00530360
extern "C" void PCDeviceEndStateBlock(IDirect3DStateBlock9 **block) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->EndStateBlock(block);
}

// FUNCTION: LEGOBATMAN 0x00530380
extern "C" void PCDeviceEvictManagedResources() {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->EvictManagedResources();
}

// FUNCTION: LEGOBATMAN 0x005303a0
extern "C" i32 PCDeviceGetAvailableTextureMem() {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetAvailableTextureMem();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005303c0
extern "C" void PCDeviceGetClipPlane(u32 index, f32 *plane) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetClipPlane(index, plane);
}

// FUNCTION: LEGOBATMAN 0x005303e0
extern "C" void PCDeviceGetClipStatus(D3DCLIPSTATUS9 *status) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetClipStatus(status);
}

// FUNCTION: LEGOBATMAN 0x00530400
extern "C" void
PCDeviceGetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *parameters) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetCreationParameters(parameters);
}

// FUNCTION: LEGOBATMAN 0x00530420
extern "C" void PCDeviceGetCurrentTexturePalette(u32 *palette) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetCurrentTexturePalette((UINT *)palette);
}

// FUNCTION: LEGOBATMAN 0x00530440
extern "C" void PCDeviceGetDepthStencilSurface(IDirect3DSurface9 **surface) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetDepthStencilSurface(surface);
}

// FUNCTION: LEGOBATMAN 0x00530460
extern "C" HRESULT PCDeviceCheckFormat(i32 format, i32 resource_type,
                                       u32 usage) {
  D3DCAPS9 caps;
  D3DDISPLAYMODE mode;
  ((IDirect3DDevice9 *)g_d3dCoreGrab.device)->GetDeviceCaps(&caps);
  ((IDirect3D9 *)((i32)g_d3dCoreGrab.d3d))
      ->GetAdapterDisplayMode(caps.AdapterOrdinal, &mode);
  return ((IDirect3D9 *)((i32)g_d3dCoreGrab.d3d))
      ->CheckDeviceFormat(caps.AdapterOrdinal, caps.DeviceType, mode.Format,
                          usage, (D3DRESOURCETYPE)resource_type,
                          (D3DFORMAT)format);
}

// FUNCTION: LEGOBATMAN 0x005304d0
extern "C" void PCDeviceGetDisplayMode(u32 swap_chain, D3DDISPLAYMODE *mode) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetDisplayMode(swap_chain, mode);
}

// FUNCTION: LEGOBATMAN 0x005304f0
extern "C" void PCDeviceGetFrontBufferData(u32 swap_chain,
                                           IDirect3DSurface9 *surface) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetFrontBufferData(swap_chain, surface);
}

// FUNCTION: LEGOBATMAN 0x00530510
extern "C" void PCDeviceGetFVFPc(u32 *fvf) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetFVF((DWORD *)fvf);
}

// FUNCTION: LEGOBATMAN 0x00530530
extern "C" void PCDeviceGetIndices(IDirect3DIndexBuffer9 **indices) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetIndices(indices);
}

// FUNCTION: LEGOBATMAN 0x00530550
extern "C" void PCDeviceGetLight(u32 index, D3DLIGHT9 *light) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetLight(index, light);
}

// FUNCTION: LEGOBATMAN 0x00530570
extern "C" void PCDeviceGetLightEnable(u32 index, BOOL *enable) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetLightEnable(index, enable);
}

// FUNCTION: LEGOBATMAN 0x00530590
extern "C" void PCDeviceGetMaterial(D3DMATERIAL9 *material) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetMaterial(material);
}

// FUNCTION: LEGOBATMAN 0x005305b0
f32 FUN_005305b0(void) { return 0.0f; }

// FUNCTION: LEGOBATMAN 0x005305c0
extern "C" i32 PCDeviceGetNumberOfSwapChains() {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetNumberOfSwapChains();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005305e0
extern "C" void PCDeviceGetPaletteEntries(u32 palette, PALETTEENTRY *entries) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetPaletteEntries(palette, entries);
}

// FUNCTION: LEGOBATMAN 0x00530600
extern "C" void PCDeviceGetPixelShader(IDirect3DPixelShader9 **shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetPixelShader(shader);
}

// FUNCTION: LEGOBATMAN 0x00530620
extern "C" void PCDeviceGetPixelShaderConstantBPc(u32 start, BOOL *data,
                                                  u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetPixelShaderConstantB(start, data, count);
}

// FUNCTION: LEGOBATMAN 0x00530650
extern "C" void PCDeviceGetPixelShaderConstantFPc(u32 start, f32 *data,
                                                  u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetPixelShaderConstantF(start, data, count);
}

// FUNCTION: LEGOBATMAN 0x00530680
extern "C" void PCDeviceGetPixelShaderConstantIPc(u32 start, i32 *data,
                                                  u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult =
      device->GetPixelShaderConstantI(start, (int *)data, count);
}

// FUNCTION: LEGOBATMAN 0x005306b0
extern "C" void PCDeviceGetRasterStatus(u32 swap_chain,
                                        D3DRASTER_STATUS *status) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetRasterStatus(swap_chain, status);
}

// FUNCTION: LEGOBATMAN 0x005306d0
extern "C" void PCDeviceGetRenderState(u32 state, u32 *value) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult =
      device->GetRenderState((D3DRENDERSTATETYPE)state, (DWORD *)value);
}

// FUNCTION: LEGOBATMAN 0x005306f0
extern "C" void PCDeviceGetRenderTarget(u32 index,
                                        IDirect3DSurface9 **surface) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetRenderTarget(index, surface);
}

// FUNCTION: LEGOBATMAN 0x00530710
extern "C" void PCDeviceGetRenderTargetData(IDirect3DSurface9 *target,
                                            IDirect3DSurface9 *dest) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetRenderTargetData(target, dest);
}

// FUNCTION: LEGOBATMAN 0x00530730
extern "C" void PCDeviceGetSamplerState(u32 stage, i32 state, u32 *value) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetSamplerState(
      stage, (D3DSAMPLERSTATETYPE)state, (DWORD *)value);
}

// FUNCTION: LEGOBATMAN 0x00530760
extern "C" void PCDeviceGetScissorRect(RECT *rect) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetScissorRect(rect);
}

// FUNCTION: LEGOBATMAN 0x00530780
extern "C" i32 PCDeviceGetSoftwareVertexProcessing() {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetSoftwareVertexProcessing();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005307a0
extern "C" void PCDeviceGetStreamSource(u32 stream, void **buffer, u32 *offset,
                                        u32 *stride) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetStreamSource(
      stream, (IDirect3DVertexBuffer9 **)buffer, offset, stride);
}

// FUNCTION: LEGOBATMAN 0x005307d0
extern "C" void PCDeviceGetStreamSourceFreq(u32 stream, u32 *setting) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetStreamSourceFreq(stream, (UINT *)setting);
}

// FUNCTION: LEGOBATMAN 0x005307f0
extern "C" void PCDeviceGetSwapChain(u32 index,
                                     IDirect3DSwapChain9 **swap_chain) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetSwapChain(index, swap_chain);
}

// FUNCTION: LEGOBATMAN 0x00530810
extern "C" void PCDeviceGetTexture(u32 stage, IDirect3DBaseTexture9 **texture) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetTexture(stage, texture);
}

// FUNCTION: LEGOBATMAN 0x00530830
extern "C" void PCDeviceGetTextureStageState(u32 stage, i32 state, u32 *value) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetTextureStageState(
      stage, (D3DTEXTURESTAGESTATETYPE)state, (DWORD *)value);
}

// FUNCTION: LEGOBATMAN 0x00530860
extern "C" void PCDeviceGetTransform(D3DTRANSFORMSTATETYPE state,
                                     D3DMATRIX *matrix) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetTransform(state, matrix);
}

// FUNCTION: LEGOBATMAN 0x00530880
extern "C" void
PCDeviceGetVertexDeclaration(IDirect3DVertexDeclaration9 **declaration) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetVertexDeclaration(declaration);
}

// FUNCTION: LEGOBATMAN 0x005308a0
extern "C" void PCDeviceGetVertexShader(IDirect3DVertexShader9 **shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetVertexShader(shader);
}

// FUNCTION: LEGOBATMAN 0x005308c0
extern "C" void PCDeviceGetVertexShaderConstantBPc(u32 start, BOOL *data,
                                                   u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetVertexShaderConstantB(start, data, count);
}

// FUNCTION: LEGOBATMAN 0x005308f0
extern "C" void PCDeviceGetVertexShaderConstantFPc(u32 start, f32 *data,
                                                   u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->GetVertexShaderConstantF(start, data, count);
}

// FUNCTION: LEGOBATMAN 0x00530920
extern "C" void PCDeviceGetVertexShaderConstantIPc(u32 start, i32 *data,
                                                   u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult =
      device->GetVertexShaderConstantI(start, (int *)data, count);
}

// FUNCTION: LEGOBATMAN 0x00530950
extern "C" void NuPs2GetViewport(PC_VIEWPORT *viewport) {
  if (viewport != NULL) {
    viewport->x = g_d3dCoreGrab.viewport.x;
    viewport->y = g_d3dCoreGrab.viewport.y;
    viewport->width = g_d3dCoreGrab.viewport.width;
    viewport->height = g_d3dCoreGrab.viewport.height;
    memcpy(&viewport->min_z, &g_d3dCoreGrab.viewport.min_z,
           sizeof(viewport->min_z));
    memcpy(&viewport->max_z, &g_d3dCoreGrab.viewport.max_z,
           sizeof(viewport->max_z));
  }
}

// FUNCTION: LEGOBATMAN 0x00530990
extern "C" void PCDeviceLightEnable(u32 index, i32 enable) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->LightEnable(index, enable);
}

// FUNCTION: LEGOBATMAN 0x005309b0
extern "C" void PCDeviceMultiplyTransform(D3DTRANSFORMSTATETYPE state,
                                          const D3DMATRIX *matrix) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->MultiplyTransform(state, matrix);
}

// FUNCTION: LEGOBATMAN 0x005309d0
extern "C" void PCDeviceProcessVertices(u32 source_start, u32 destination_index,
                                        u32 vertex_count, void *destination,
                                        void *declaration, u32 flags) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->ProcessVertices(
      source_start, destination_index, vertex_count,
      (IDirect3DVertexBuffer9 *)destination,
      (IDirect3DVertexDeclaration9 *)declaration, flags);
}

// FUNCTION: LEGOBATMAN 0x00530a10
extern "C" void PCDeviceSetClipPlane(u32 index, const f32 *plane) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetClipPlane(index, plane);
}

// FUNCTION: LEGOBATMAN 0x00530a30
extern "C" void PCDeviceSetClipStatus(const D3DCLIPSTATUS9 *status) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetClipStatus(status);
}

// FUNCTION: LEGOBATMAN 0x00530a50
extern "C" void PCDeviceSetCurrentTexturePalette(u32 palette) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetCurrentTexturePalette(palette);
}

// FUNCTION: LEGOBATMAN 0x00530a70
extern "C" void PCDeviceSetCursorPositionEx(i32 x, i32 y, u32 flags) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  device->SetCursorPosition(x, y, flags);
}

// FUNCTION: LEGOBATMAN 0x00530a90
extern "C" void PCDeviceSetCursorProperties(u32 x_hot_spot, u32 y_hot_spot,
                                            IDirect3DSurface9 *bitmap) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult =
      device->SetCursorProperties(x_hot_spot, y_hot_spot, bitmap);
}

// FUNCTION: LEGOBATMAN 0x00530ac0
extern "C" void PCDeviceSetDepthStencilSurface(IDirect3DSurface9 *surface) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetDepthStencilSurface(surface);
}

// FUNCTION: LEGOBATMAN 0x00530ae0
extern "C" void PCDeviceSetDialogBoxMode(i32 enable) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetDialogBoxMode(enable);
}

// FUNCTION: LEGOBATMAN 0x00530b70
extern "C" void PCDeviceSetLight(u32 index, const D3DLIGHT9 *light) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetLight(index, light);
}

// FUNCTION: LEGOBATMAN 0x00530b90
extern "C" void PCDeviceSetMaterial(const D3DMATERIAL9 *material) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetMaterial(material);
}

// FUNCTION: LEGOBATMAN 0x00530ca0
// does not compile yet: C2065: 'PCDeviceStateCacheEnabled' : undeclared
// identifier
extern "C" void PCDeviceSetRenderState(i32 state, u32 value) {
  extern u8 PCDeviceStateCacheEnabled;
  extern i32 g_unk009d6b64;
  extern i32 g_unk009d6b68[];
  extern i32 PCDeviceLastResult;
  i16 cache_index;

  if (PCDeviceStateCacheEnabled != 0) {
    switch (state) {
    case D3DRS_COLORWRITEENABLE:
      cache_index = 0;
      break;
    case D3DRS_COLORWRITEENABLE1:
      cache_index = 1;
      break;
    case D3DRS_COLORWRITEENABLE2:
      cache_index = 2;
      break;
    case D3DRS_COLORWRITEENABLE3:
      cache_index = 3;
      break;
    case D3DRS_ZENABLE:
      cache_index = 4;
      break;
    case D3DRS_ZWRITEENABLE:
      cache_index = 5;
      break;
    case D3DRS_ZFUNC:
      cache_index = 6;
      break;
    case D3DRS_CULLMODE:
      cache_index = 7;
      break;
    case D3DRS_ALPHATESTENABLE:
      cache_index = 8;
      break;
    case D3DRS_ALPHABLENDENABLE:
      cache_index = 9;
      break;
    case D3DRS_SRCBLEND:
      cache_index = 10;
      break;
    case D3DRS_DESTBLEND:
      cache_index = 11;
      break;
    default:
      goto submit;
    }
    if ((u32)g_unk009d6b68[cache_index] == value) {
      return;
    }
    g_unk009d6b68[cache_index] = (i32)value;
  }

submit:
  g_unk009d6b64 = -1;
  PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)
                           ->SetRenderState((D3DRENDERSTATETYPE)state, value);
}

// FUNCTION: LEGOBATMAN 0x00530e40
// does not compile yet: C2065: 'PCDeviceSamplerInvalidation' : undeclared
// identifier
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value) {
  // GLOBAL: LEGOBATMAN 0x00b09808
  extern i32 PCDeviceSamplerInvalidation[][2];
  extern u8 PCDeviceStateCacheEnabled;
  extern i32 g_unk009d69a4[8][14];
  extern i32 PCDeviceLastResult;
  PCDeviceSamplerInvalidation[stage][0] = -1;
  PCDeviceSamplerInvalidation[stage][1] = -1;
  if (PCDeviceStateCacheEnabled != 0 && stage < 8 && state < 14 && state != 4) {
    if ((u32)g_unk009d69a4[stage][state] == value) {
      return;
    }
    g_unk009d69a4[stage][state] = (i32)value;
  }
  PCDeviceLastResult =
      ((IDirect3DDevice9 *)g_d3dCoreGrab.device)
          ->SetSamplerState(stage, (D3DSAMPLERSTATETYPE)state, value);
}

// FUNCTION: LEGOBATMAN 0x00530eb0
extern "C" void PCDeviceSetScissorRect(const RECT *rect) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetScissorRect(rect);
}

// FUNCTION: LEGOBATMAN 0x00530ef0
// does not compile yet: C2061: syntax error : identifier 'PC_BUFFER_RESOURCE'
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride) {
  extern u8 PCDeviceStateCacheEnabled;
  extern void *g_unk009d6980;
  extern u32 g_unk009d6984;
  extern u32 g_unk009d6988;
  extern u32 g_unk009d698c;
  extern i32 PCDeviceLastResult;
  if (PCDeviceStateCacheEnabled != 0) {
    if (g_unk009d6980 == buffer && g_unk009d6984 == stride &&
        g_unk009d6988 == stream && g_unk009d698c == offset) {
      return;
    }
    g_unk009d6980 = buffer;
    g_unk009d6988 = stream;
    g_unk009d6984 = stride;
    g_unk009d698c = offset;
  }
  PCDeviceLastResult =
      ((IDirect3DDevice9 *)g_d3dCoreGrab.device)
          ->SetStreamSource(stream, (IDirect3DVertexBuffer9 *)buffer, offset,
                            stride);
}

// FUNCTION: LEGOBATMAN 0x00530f90
extern "C" void PCDeviceSetTexture(u32 stage, void *texture) {
  extern u8 PCDeviceStateCacheEnabled;
  extern void *g_unk009d6990[];
  extern i32 PCDeviceLastResult;
  if (PCDeviceStateCacheEnabled != 0 && stage < 5) {
    if (g_unk009d6990[stage] == texture) {
      return;
    }
    g_unk009d6990[stage] = texture;
  }
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult =
      device->SetTexture(stage, (IDirect3DBaseTexture9 *)texture);
}

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);

// FUNCTION: LEGOBATMAN 0x00531110
extern "C" void NuVpSubmit(const void *viewport) {
  if (viewport != NULL) {
    ((CD3DCore *)&g_d3dCoreGrab)->SetViewport((const D3DVIEWPORT9 *)viewport);
  }
}

// FUNCTION: LEGOBATMAN 0x00531130
extern "C" i32 PCDeviceShowCursor(i32 show) {
  extern i32 PCDeviceLastResult;
  if (g_d3dCoreGrab.device != NULL) {
    NudxFw_D3DBeginCriticalSection();
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
    PCDeviceLastResult = device->ShowCursor(show);
    NudxFw_D3DEndCriticalSection();
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005311b0
extern "C" i32 PCDeviceTestCooperativeLevel() {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  return device->TestCooperativeLevel();
}

// FUNCTION: LEGOBATMAN 0x005311c0
extern "C" void PCDeviceUpdateSurface(IDirect3DSurface9 *src,
                                      const RECT *src_rect,
                                      IDirect3DSurface9 *dst,
                                      const POINT *dst_point) {
  extern i32 PCDeviceLastResult;
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->UpdateSurface(src, src_rect, dst, dst_point);
}

// FUNCTION: LEGOBATMAN 0x005311f0
extern "C" void PCDeviceUpdateTexture(IDirect3DBaseTexture9 *src,
                                      IDirect3DBaseTexture9 *dst) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->UpdateTexture(src, dst);
}

// FUNCTION: LEGOBATMAN 0x00531210
extern "C" void PCDeviceValidateDevice(DWORD *passes) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->ValidateDevice(passes);
}

struct Unk_VtObj {
  struct Unk_Vt *vt;
};
struct Unk_Vt {
  char pad[0x30];
  i32(__stdcall *fn)(Unk_VtObj *);
};

struct Unk_Vt2 {
  char pad[0x2c];
  i32(__stdcall *fn)(void *, i32, i32, i32, i32);
};
struct Unk_VtObj2 {
  struct Unk_Vt2 *vt;
};
extern i32 PCDeviceLastResult;

// FUNCTION: LEGOBATMAN 0x005314f0
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
  PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
}

// FUNCTION: LEGOBATMAN 0x00531520
i32 FUN_00531520(Unk_VtObj *o) { return o->vt->fn(o); }

// FUNCTION: LEGOBATMAN 0x00531530
void FUN_00531530(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o) {
  PCDeviceLastResult = o->vt->fn(o, a, b, c, d);
}

// FUNCTION: LEGOBATMAN 0x00531560
i32 FUN_00531560(Unk_VtObj *o) { return o->vt->fn(o); }

// FUNCTION: LEGOBATMAN 0x00531570
void Unk_00531570(void) {}

// FUNCTION: LEGOBATMAN 0x00531580
extern "C" void PCDeviceSetVertexShaderMatrix(u32 start, const f32 *matrix) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = device->SetVertexShaderConstantF(start, matrix, 4);
}

// FUNCTION: LEGOBATMAN 0x005315b0
extern "C" void PCDeviceSetVertexShaderRows(u32 start, const f32 *rows) {
  extern i32 PCDeviceLastResult;
  PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)
                           ->SetVertexShaderConstantF(start, rows, 1);
  PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)
                           ->SetVertexShaderConstantF(start + 1, rows + 3, 1);
  PCDeviceLastResult = ((IDirect3DDevice9 *)g_d3dCoreGrab.device)
                           ->SetVertexShaderConstantF(start + 2, rows + 6, 1);
}

// FUNCTION: LEGOBATMAN 0x00531620
extern "C" void PCDeviceSetGammaRamp(const D3DGAMMARAMP *ramp) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  device->SetGammaRamp(0, D3DSGR_CALIBRATE, ramp);
}

// FUNCTION: LEGOBATMAN 0x00531640
extern "C" void PCDeviceGetGammaRamp(D3DGAMMARAMP *ramp) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  device->GetGammaRamp(0, ramp);
}

extern i32 g_unk009d697c;
extern u8 PCDeviceStateCacheEnabled;

// FUNCTION: LEGOBATMAN 0x00530bb0
extern "C" void PCDeviceSetNPatchMode(f32 segments) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetNPatchMode(segments);
}

// FUNCTION: LEGOBATMAN 0x00530bd0
extern "C" void PCDeviceSetPaletteEntries(u32 palette,
                                          const PALETTEENTRY *entries) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetPaletteEntries(palette, entries);
}

// FUNCTION: LEGOBATMAN 0x00530bf0
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetPixelShader(shader);
}

// FUNCTION: LEGOBATMAN 0x00530c10
extern "C" void PCDeviceSetPixelShaderConstantBPc(u32 start, const BOOL *data,
                                                  u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetPixelShaderConstantB(start, data, count);
}

// FUNCTION: LEGOBATMAN 0x00530ed0
extern "C" void PCDeviceSetSoftwareVertexProcessing(BOOL software) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetSoftwareVertexProcessing(software);
}

// FUNCTION: LEGOBATMAN 0x00531060
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetVertexShader(shader);
}

// FUNCTION: LEGOBATMAN 0x00531080
extern "C" void PCDeviceSetVertexShaderConstantBPc(u32 start, const BOOL *data,
                                                   u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetVertexShaderConstantB(start, data, count);
}

// FUNCTION: LEGOBATMAN 0x005314d0
extern "C" void PCDeviceReleaseTexture(IDirect3DBaseTexture9 **texture) {
  if (*texture != NULL) {
    (*texture)->Release();
    *texture = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00531160
extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  device->SetCursorPosition(x, y, 0);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005300b0
extern "C" void PCDeviceCreatePixelShader(const DWORD *function,
                                          IDirect3DPixelShader9 **shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreatePixelShader(function, shader);
}

// FUNCTION: LEGOBATMAN 0x005300d0
extern "C" void PCDeviceCreateQuery(D3DQUERYTYPE type,
                                    IDirect3DQuery9 **query) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreateQuery(type, query);
}

// FUNCTION: LEGOBATMAN 0x005300f0
extern "C" void PCDeviceCreateStateBlock(D3DSTATEBLOCKTYPE type,
                                         IDirect3DStateBlock9 **block) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreateStateBlock(type, block);
}

// FUNCTION: LEGOBATMAN 0x00530190
extern "C" void
PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements,
                                IDirect3DVertexDeclaration9 **decl) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreateVertexDeclaration(elements, decl);
}

// FUNCTION: LEGOBATMAN 0x005301b0
extern "C" void PCDeviceCreateVertexShader(const DWORD *function,
                                           IDirect3DVertexShader9 **shader) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreateVertexShader(function, shader);
}

// FUNCTION: LEGOBATMAN 0x005301d0
extern "C" void PCDeviceCreateVolumeTexture(u32 width, u32 height, u32 depth,
                                            u32 levels, u32 usage, i32 format,
                                            i32 pool, void **texture) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->CreateVolumeTexture(
      width, height, depth, levels, usage, (D3DFORMAT)format, (D3DPOOL)pool,
      (IDirect3DVolumeTexture9 **)texture, NULL);
}

// FUNCTION: LEGOBATMAN 0x00530f70
extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetStreamSourceFreq(stream, setting);
}

// FUNCTION: LEGOBATMAN 0x00531000
extern "C" void PCDeviceSetTransform(D3DTRANSFORMSTATETYPE state,
                                     const D3DMATRIX *matrix) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetTransform(state, matrix);
}

// FUNCTION: LEGOBATMAN 0x00530b00
extern "C" void PCDeviceSetFVFPc(DWORD fvf) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  (*(i32 *)&g_unk009d6978) = 0;
  PCDeviceLastResult = device->SetFVF(fvf);
}

// FUNCTION: LEGOBATMAN 0x00530c40
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetPixelShaderConstantF(reg, data, count);
}

// FUNCTION: LEGOBATMAN 0x00530c70
extern "C" void PCDeviceSetPixelShaderConstantIPc(u32 start, const i32 *data,
                                                  u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult =
      device->SetPixelShaderConstantI(start, (const int *)data, count);
}

// FUNCTION: LEGOBATMAN 0x00530fd0
extern "C" void PCDeviceSetTextureStageState(DWORD stage,
                                             D3DTEXTURESTAGESTATETYPE type,
                                             DWORD value) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetTextureStageState(stage, type, value);
}

// FUNCTION: LEGOBATMAN 0x005310b0
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetVertexShaderConstantF(reg, data, count);
}

// FUNCTION: LEGOBATMAN 0x005310e0
extern "C" void PCDeviceSetVertexShaderConstantI(u32 reg, const i32 *data,
                                                 u32 count) {
  extern i32 PCDeviceLastResult;
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetVertexShaderConstantI(reg, data, count);
}

// FUNCTION: LEGOBATMAN 0x005302c0
extern "C" void PCDeviceDrawPrimitive(D3DPRIMITIVETYPE type, u32 start,
                                      u32 count) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PcFrameStats.primitive_calls++;
  PCDeviceLastResult = device->DrawPrimitive(type, start, count);
}

// FUNCTION: LEGOBATMAN 0x00531180
extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src,
                                    const RECT *src_rect,
                                    IDirect3DSurface9 *dst,
                                    const RECT *dst_rect,
                                    D3DTEXTUREFILTERTYPE filter) {
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult =
      device->StretchRect(src, src_rect, dst, dst_rect, filter);
}

// FUNCTION: LEGOBATMAN 0x00530b30
extern "C" void PCDeviceSetIndices(IDirect3DIndexBuffer9 *indices) {
  if (PCDeviceStateCacheEnabled) {
    if ((IDirect3DIndexBuffer9 *)g_unk009d697c == indices)
      return;
    g_unk009d697c = (i32)indices;
  }
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetIndices(indices);
}

// FUNCTION: LEGOBATMAN 0x00531020
extern "C" void
PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl) {
  if (PCDeviceStateCacheEnabled) {
    if ((IDirect3DVertexDeclaration9 *)(*(i32 *)&g_unk009d6978) == decl)
      return;
    (*(i32 *)&g_unk009d6978) = (i32)decl;
  }
  IDirect3DDevice9 *device = (IDirect3DDevice9 *)g_d3dCoreGrab.device;
  PCDeviceLastResult = device->SetVertexDeclaration(decl);
}
