// nu2api/nu3d/nurndrstat_android_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../../batman/pcsettings_unk.h"
#include "../nucore/common.h"
#include "../nucore/nustub.h"
#include "../numath/nufloat.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec4.h"
#include "../numath/nuvec4_state.h"
#include "nu3d_types.h"
#include "nurndrlibscene.h"
#include "nurndrstat.h"
#include "pc/devicestatecache_unk.h"
#include "pc/pc_types.h"
#include "pc/pcdevice_pc_unk.h"
#include <stddef.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x00b102c8
extern NUGLOBALRNDRSTATE render_state;

// FUNCTION: LEGOBATMAN 0x006ebae0
void RndrStateSetReflection(i32 reflection) {
  render_state.reflection_state = reflection;
  render_state.global_id++;
  render_state.reflection_id++;
  render_state.reflection_packet_cache = NULL;
}

void NuRndrClear(i32 clear_flags, i32 bg_colour, f32 alpha);

// FUNCTION: LEGOBATMAN 0x006ebb10
void Unk_006ebb10(f32 a, f32 b, f32 c) {
  render_state.fog_far = a;
  render_state.unknown_28c = b;
  render_state.global_id++;
  render_state.reflection_id++;
  render_state.reflection_packet_cache = NULL;
  render_state.unknown_290 = c;
}

struct PC_DL_FACEON_DRAW_PACKET {
  int pad0;
  u32 primitive_count;
  void *vertex_buffer;
  u32 first_vertex;
};

// FUNCTION: LEGOBATMAN 0x006ebb50
void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c) {
  f32 v = render_state.fog_far <= 0.0f ? 30000.0f : render_state.fog_far;
  *a = v;
  *b = render_state.unknown_28c;
  *c = render_state.unknown_290;
}

struct RndrMatView {
  char pad0[0x26c];
  u32 flags_26c;
  u32 flags_270;
};
extern RndrMatView *g_rndr_mat_b1ba7c;
// GLOBAL: LEGOBATMAN 0x029de330
extern f32 g_rndr_f_29de330[4];
extern i32 g_unk009a1960;
struct RndrSizePacket;

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
void NuRndrResetStreamBuffer(void);
// GLOBAL: LEGOBATMAN 0x00b1bf68
extern VARIPTR g_stream_b1bf68;
// GLOBAL: LEGOBATMAN 0x029d1074
static VARIPTR g_stream_29d1074 = {0};
// GLOBAL: LEGOBATMAN 0x029dcc54
extern i32 g_stream_29dcc54;
// GLOBAL: LEGOBATMAN 0x029dcc58
extern i32 g_stream_29dcc58;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[4];
// GLOBAL: LEGOBATMAN 0x02993f78
extern u32 g_stream_used_2993f78;
// GLOBAL: LEGOBATMAN 0x029d1060
extern u32 g_stream_max_used_29d1060;
extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);
// GLOBAL: LEGOBATMAN 0x029dcac4
extern int g_unk029dcac4;

// FUNCTION: LEGOBATMAN 0x006ebba0
void NuRndrResetStreamBuffer(void) {
  switch (g_stream_29dcc58) {
  case 0:
    *(u32 *)g_unk00b05ffc = g_stream_b1bf68.addr;
    g_unk029dcac4 = g_stream_b1bf68.addr + g_stream_29dcc54;
    break;
  case 1:
    *(u32 *)g_unk00b05ffc = g_stream_29d1074.addr;
    g_unk029dcac4 = g_stream_29d1074.addr + g_stream_29dcc54;
    break;
  }
  if (*(u32 *)g_unk00b05ffc & 15) {
    *(u32 *)g_unk00b05ffc = (*(u32 *)g_unk00b05ffc + 15) & ~15u;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ebc00
void NuRndrSwapStreamBuffers(void) {
  switch (g_stream_29dcc58) {
  case 0:
    g_stream_used_2993f78 = *(u32 *)g_unk00b05ffc - g_stream_b1bf68.addr;
    break;
  case 1:
    g_stream_used_2993f78 = *(u32 *)g_unk00b05ffc - g_stream_29d1074.addr;
    break;
  }
  if (g_stream_used_2993f78 > g_stream_max_used_29d1060) {
    g_stream_max_used_29d1060 = g_stream_used_2993f78;
  }
  if (g_stream_used_2993f78 > (u32)g_stream_29dcc54) {
    Unk_006e40d0();
    DebugBreak();
  }
  g_stream_29dcc58 = (g_stream_29dcc58 + 1) % 2;
  NuRndrResetStreamBuffer();
}

// FUNCTION: LEGOBATMAN 0x006ebc80
void NuRndrStreamInit(i32 size, VARIPTR *buffer) {
  if (buffer == NULL) {
    g_stream_b1bf68.void_ptr =
        NuMemAllocFn(size, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nustream.cpp", 0x78);
    g_stream_29d1074.void_ptr =
        NuMemAllocFn(size, SOURCE_DIR "\\nu2api\\nu3d\\pc\\nustream.cpp", 0x79);
  } else {
    g_stream_b1bf68.addr = (buffer->addr + 31) & ~31u;
    buffer->addr = (g_stream_b1bf68.addr + size + 31) & ~31u;
    g_stream_29d1074.addr = buffer->addr;
    buffer->addr += size;
  }
  g_stream_29dcc54 = size;
  g_stream_29dcc58 = 0;
  memset(g_stream_b1bf68.void_ptr, 0, size);
  memset(g_stream_29d1074.void_ptr, 0, size);
  NuRndrResetStreamBuffer();
}

struct RndrQ4 {
  u32 a, b, c, d;
};
// GLOBAL: LEGOBATMAN 0x00b109c0
extern nuvec4_s g_rndr_b109c0;
struct Unk006effa0Dev;
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006effa0Dev *g_rndr_29dcbf4;
void FUN_006ebe80(f32 a, RndrQ4 q);
extern i32 g_rndr_29dcc5c;
extern i32 g_unk009a1a7c;

// GLOBAL: LEGOBATMAN 0x0094e324
extern u8 PCDeviceStateCacheEnabled;
// GLOBAL: LEGOBATMAN 0x009a195c
extern f32 g_unk009a195c;

struct Unk6ebe80Mat {
  char pad0[0x40];
  u32 attribs;
};

struct Unk006ebd10Prim {
  i32 type;
  char pad4[0x14 - 4];
  u32 start;
  u32 count;
};

// FUNCTION: LEGOBATMAN 0x006ebd10
void Unk_006ebd10(Unk006ebd10Prim *p) {
  if (p != NULL && (u8 *)g_rndr_29dcbf4 != NULL &&
      (FUN_006930a0() != 0 || ((u8 *)g_rndr_29dcbf4)[0x99] == 0xa8 ||
       ((u8 *)g_rndr_29dcbf4)[0x99] == 0xab) &&
      p->count != 0) {
    PCDeviceSetStreamSource(0, g_unk029d106c, 0, 0x18);
    switch (p->type) {
    case 16:
      if (p->count > 2) {
        PCDeviceDrawPrimitive(4, p->start, p->count / 3);
      }
      break;
    case 15:
      if (p->count > 1) {
        PCDeviceDrawPrimitive(3, p->start, p->count - 1);
      }
      break;
    case 13:
      if (p->count > 2) {
        PCDeviceDrawPrimitive(5, p->start, p->count - 2);
      }
      break;
    case 14:
      if (p->count > 1) {
        PCDeviceDrawPrimitive(2, p->start, p->count >> 1);
      }
      break;
    case 12:
      if (p->count > 2) {
        PCDeviceDrawPrimitive(4, p->start, p->count / 3);
      }
      break;
    case 18: {
      f32 size = 32.0f;
      PCDeviceSetRenderState(0x9a, *(u32 *)&size);
      PCDeviceDrawPrimitive(1, p->start, p->count);
      size = 1.0f;
      PCDeviceSetRenderState(0x9a, *(u32 *)&size);
      break;
    }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ebe80
void FUN_006ebe80(f32 a, RndrQ4 q) {
  Unk6ebe80Mat *m = (Unk6ebe80Mat *)(i32)g_rndr_29dcbf4;
  f32 *alpha = (f32 *)&q.d;
  if ((m->attribs & 0xf) == 0xf) {
    *alpha = (f32)(0.5 + a * 0.5);
    if (NuFabs(g_unk009a195c - *alpha) > 0.001f) {
      FUN_00692d10(0x37, &q);
      g_unk009a195c = *alpha;
    }
    FUN_006e5bb0(0, 0);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 0x80);
    PCDeviceSetRenderState(0x19, 5);
    return;
  }
  if (a < 1.0f) {
    *alpha = a * *alpha;
    SetDepthMode(1);
    u32 attribs = m->attribs;
    u32 mode = attribs & 0xf;
    if (mode == 0 || mode == 10) {
      FUN_006e5bb0(1, 0);
    }
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 0);
    PCDeviceSetRenderState(0x19, 5);
  } else {
    if (!(*alpha < 1.0f) || g_rndr_29dcc5c != 1) {
      SetDepthMode((m->attribs >> 14) & 3);
      FUN_006e5bb0(m->attribs & 0xf, (m->attribs >> 23) & 0xff);
    } else {
      SetDepthMode(1);
      u32 mode = m->attribs & 0xf;
      if (mode == 0 || mode == 10) {
        FUN_006e5bb0(1, 0);
      }
    }
  }
  if (NuFabs(g_unk009a195c - *alpha) > 0.001f) {
    g_unk009a195c = *alpha;
    FUN_00692d10(0x37, &q);
  }
}

void FUN_00714f20(i32 a, f32 *v);
void FUN_00692d70(i32 a, i32 b, i32 c, i32 d);
extern i32 PCDeviceHardwareVertexProcessingPC;

// FUNCTION: LEGOBATMAN 0x006ec120
void NuRndrSetState006ec120(i32 value) {
  RndrMatView *m;
  g_rndr_f_29de330[0] = 1.0f;
  m = g_rndr_mat_b1ba7c;
  if (m == NULL || !(m->flags_26c & 0x4000000)) {
    u32 f = m->flags_270;
    if (!(f & 0x10000) && !(f & 4) && !(m->flags_26c & 0x80001000)) {
      goto skip;
    }
  }
  g_rndr_f_29de330[0] = 0.0f;
skip:
  FUN_00692d10(0x62, g_rndr_f_29de330);
  g_unk009a1960 = value;
}

// FUNCTION: LEGOBATMAN 0x006ec180
void Unk_006ec180(f32 *p) {
  f32 a = p[0x3c / 4];
  f32 b = p[0x2c / 4];
  RndrQ4 q;
  q.a = *(u32 *)&g_rndr_b109c0;
  q.b = ((u32 *)&g_rndr_b109c0)[1];
  q.c = ((u32 *)&g_rndr_b109c0)[2];
  q.d = ((u32 *)&g_rndr_b109c0)[3];
  FUN_006ebe80(a, q);
  NuRndrSetState006ec120((i32)b != 1);
  FUN_00714f20((i32)g_rndr_29dcbf4, &p[0x30 / 4]);
  p[0x3c / 4] = 1.0f;
  p[0x2c / 4] = 0.0f;
  // Exact, but this spelling is a guess: the branch with two equal arms keeps
  // this call's argument pops apart from the calls before it, then folds away.
  // The condition is borrowed from 0x006ec540.
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    FUN_006e54c0((i32)p);
  } else {
    FUN_006e54c0((i32)p);
  }
  p[0x3c / 4] = a;
  p[0x2c / 4] = b;
}

// FUNCTION: LEGOBATMAN 0x006ec220
void NuRndrSetFaceOnState(f32 *p) {
  f32 a = p[0x3c / 4];
  f32 b = p[0x38 / 4];
  RndrQ4 q;
  q.a = *(u32 *)&g_rndr_b109c0;
  q.b = ((u32 *)&g_rndr_b109c0)[1];
  q.c = ((u32 *)&g_rndr_b109c0)[2];
  q.d = ((u32 *)&g_rndr_b109c0)[3];
  FUN_006ebe80(a, q);
  NuRndrSetState006ec120((int)b != 1);
  f32 v[3];
  v[0] = p[0xc / 4];
  v[1] = p[0x1c / 4];
  v[2] = p[0x2c / 4];
  FUN_00714f20((i32)g_rndr_29dcbf4, v);
  p[0x3c / 4] = 1.0f;
  p[0x38 / 4] = 0.0f;
  FUN_006e54d0((i32)p);
  p[0x3c / 4] = a;
  p[0x38 / 4] = b;
}

// FUNCTION: LEGOBATMAN 0x006ec2e0
void NuDisplayListShadowTransform(void *data) {
  f32 *m = (f32 *)data;
  f32 saved33 = m[15];
  f32 saved23 = m[11];
  m[15] = 1.0f;
  m[11] = 0.0f;
  FUN_006e54c0((i32)m);
  m[15] = saved33;
  m[11] = saved23;
}

// FUNCTION: LEGOBATMAN 0x006ec320
void NuDisplayListShadowTransformTranspose(void *data) {
  f32 *m = (f32 *)data;
  f32 saved33 = m[15];
  f32 saved32 = m[14];
  m[15] = 1.0f;
  m[14] = 0.0f;
  FUN_006e54d0((i32)m);
  m[15] = saved33;
  m[14] = saved32;
}

struct ShaderParamTableView;
void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index,
                                 i32 first_element, i32 count,
                                 const f32 *values);

// FUNCTION: LEGOBATMAN 0x006ec360
void NuDisplayListSkinPalette(void *arg) {
  i32 count = *(i32 *)arg;
  f32 *elements = (f32 *)((char *)arg + 4);
  ShaderParamTableView *shader = (ShaderParamTableView *)FUN_006930a0();
  if (shader != NULL) {
    if (count > 8) {
      Unk_006e40e0();
    }
    ShaderParamSetValuesByIndex(shader, 0x18, 0, count, elements);
  }
}

// FUNCTION: LEGOBATMAN 0x006ec390
void NuDisplayListDrawFaceOn(void *arg) {
  PC_DL_FACEON_DRAW_PACKET *packet = (PC_DL_FACEON_DRAW_PACKET *)arg;
  if (packet == NULL) {
    return;
  }
  PCDeviceSetStreamSource(0, packet->vertex_buffer, 0, 32);
  PCDeviceDrawPrimitive(4, packet->first_vertex, packet->primitive_count * 2u);
}

struct RndrVec5View {
  i32 w0;
  f32 w4;
  f32 w8;
  f32 wc;
  f32 w10;
};
extern i32 g_rndr_29dcc5c;

struct RndrFaceMtx {
  f32 m[16];
};
struct RndrFaceVec4 {
  f32 x, y, z, w;
};
struct RndrFaceMat {
  char pad0[0x40];
  u32 attribs;
};
void NuMtxTranspose(numtx_s *m, numtx_s *m0);

// FUNCTION: LEGOBATMAN 0x006ec3c0
void NuDisplayListFaceOnTransform(void *arg) {
  RndrFaceMtx mtx = *(RndrFaceMtx *)arg;
  RndrFaceVec4 values;
  RndrFaceVec4 tint;
  f32 opacity;
  f32 *cursor = (f32 *)arg;
  values.x = mtx.m[12];
  values.y = mtx.m[13];
  values.z = mtx.m[14];
  values.w = 1.0f;
  mtx.m[12] = 0.0f;
  mtx.m[13] = 0.0f;
  mtx.m[14] = 0.0f;
  opacity = mtx.m[15];
  mtx.m[15] = 1.0f;
  NuMtxTranspose((numtx_s *)&mtx, (numtx_s *)&mtx);
  Unk_006e6fe0(0x50, 16, mtx.m);
  cursor += 16;
  Unk_006e6fe0(0x59, 4, &values.x);
  values.x = *cursor;
  cursor += 1;
  values.y = 1.0f;
  values.z = values.w = 0.0f;
  Unk_006e6fe0(0x54, 4, &values.x);
  mtx = *(RndrFaceMtx *)cursor;
  NuMtxTranspose((numtx_s *)&mtx, (numtx_s *)&mtx);
  Unk_006e6fe0(0x55, 16, mtx.m);
  *(u32 *)&tint.x = *(u32 *)&g_rndr_b109c0;
  *(u32 *)&tint.y = ((u32 *)&g_rndr_b109c0)[1];
  *(u32 *)&tint.z = ((u32 *)&g_rndr_b109c0)[2];
  *(u32 *)&tint.w = ((u32 *)&g_rndr_b109c0)[3];
  if (opacity < 1.0f) {
    tint.w *= opacity;
    SetDepthMode(1);
    Unk_006e6fe0(0x28, 16, &tint.x);
  } else {
    SetDepthMode((((RndrFaceMat *)(i32)g_rndr_29dcbf4)->attribs >> 14) & 3);
    Unk_006e6fe0(0x28, 16, &tint.x);
  }
}

struct nuvec_s;
struct nuvec4_s;
extern "C" f32 NuVecNorm(nuvec_s *out, nuvec_s *v);
void NuVec4Add(nuvec4_s *out, nuvec4_s *a, nuvec4_s *b);
// GLOBAL: LEGOBATMAN 0x00b10a18
extern i32 dat_00b10a18[4][12];

i32 NuTexAnm_GetUnk009a6ea4(void);

struct Unk6ec540Lights {
  f32 v[7][4];
};

struct Unk6ec540Mat {
  char pad0[0x26c];
  u32 flags;
};

#define RNDR_MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x006ec540
void FUN_006ec540(f32 *p) {
  f32 col[4];
  f32 vec[4];
  f32 *light = 0;
  FUN_006e5520((i32 *)(p + 0x10));
  FUN_006e5590((i32 *)(p + 4));
  FUN_006e5600((i32 *)(p + 0x28));
  FUN_006e5670((i32 *)(p + 0x1c));
  if ((((Unk6ec540Mat *)(i32)g_rndr_29dcbf4)->flags & 0x1000) > 0) {
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, (*(Unk6ec540Lights *)dat_00b10a18).v[6]);
    }
  } else {
    light = (*(Unk6ec540Lights *)dat_00b10a18).v[3];
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x23, (*(Unk6ec540Lights *)dat_00b10a18).v[0]);
    } else {
      FUN_00692d10(3, (*(Unk6ec540Lights *)dat_00b10a18).v[0]);
      FUN_00692d10(4, (*(Unk6ec540Lights *)dat_00b10a18).v[1]);
      FUN_00692d10(5, (*(Unk6ec540Lights *)dat_00b10a18).v[2]);
      FUN_00692d10(6, (*(Unk6ec540Lights *)dat_00b10a18).v[3]);
      FUN_00692d10(7, (*(Unk6ec540Lights *)dat_00b10a18).v[4]);
      FUN_00692d10(8, (*(Unk6ec540Lights *)dat_00b10a18).v[5]);
    }
    f32 *extra = NuTexAnm_GetUnk009a6ea4() != 0
                     ? (*(Unk6ec540Lights *)dat_00b10a18).v[6]
                     : (*(Unk6ec540Lights *)dat_00b10a18).v[0];
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, extra);
    }
  }
  if (light != 0) {
    col[0] = RNDR_MAX((*(Unk6ec540Lights *)dat_00b10a18).v[0][0],
                      RNDR_MAX((*(Unk6ec540Lights *)dat_00b10a18).v[1][0],
                               (*(Unk6ec540Lights *)dat_00b10a18).v[2][0]));
    col[1] = RNDR_MAX((*(Unk6ec540Lights *)dat_00b10a18).v[0][1],
                      RNDR_MAX((*(Unk6ec540Lights *)dat_00b10a18).v[1][1],
                               (*(Unk6ec540Lights *)dat_00b10a18).v[2][1]));
    col[2] = RNDR_MAX((*(Unk6ec540Lights *)dat_00b10a18).v[0][2],
                      RNDR_MAX((*(Unk6ec540Lights *)dat_00b10a18).v[1][2],
                               (*(Unk6ec540Lights *)dat_00b10a18).v[2][2]));
    col[3] = 1.0f;
  } else {
    col[0] = col[1] = col[2] = col[3] = 1.0f;
  }
  p[3] = (f32)(col[0] * (f64)0.3f + col[1] * (f64)0.59f + col[2] * (f64)0.11f);
  FUN_00692d10(1, p);
  FUN_00692d10(0x48, (p + 0x34));
  if (PCDeviceHardwareVertexProcessingPC != 4 && light != 0) {
    NuVec4Add((nuvec4_s *)vec, (nuvec4_s *)light, (nuvec4_s *)(light + 4));
    NuVec4Add((nuvec4_s *)vec, (nuvec4_s *)vec, (nuvec4_s *)(light + 8));
    NuVecNorm((nuvec_s *)vec, (nuvec_s *)vec);
    FUN_00692d10(0x4b, vec);
    FUN_00692d10(0x4a, col);
  }
}

// FUNCTION: LEGOBATMAN 0x006ec7f0
void NuRndrSetVec006ec7f0(RndrVec5View *p) {
  f32 v[4];
  v[0] = p->w8;
  v[1] = p->wc;
  g_rndr_29dcc5c = p->w0;
  v[2] = p->w10;
  v[3] = p->w4;
  PcDisplaySetTint((NUVEC4 *)v);
}

struct RndrTexView {
  char pad0[0x7c];
  void *resource;
};
struct nunativetex_s *NuTextureGetDimensions(i32 tex_id);

struct RndrTexState006ec890 {
  i32 mode;
  i32 tex;
  i32 tex_ids[3];
  f32 a;
  f32 b;
  f32 c;
  f32 d;
};
// GLOBAL: LEGOBATMAN 0x02996110
extern RndrTexState006ec890 *g_rndr_tex_state_cur;
extern RndrTexState006ec890 *g_rndr_tex_state_last;

extern i32 g_unk009a18c8;
extern Unk006ec850State g_unk009a18cc;

// FUNCTION: LEGOBATMAN 0x006ec850
void Unk_006ec850(const Unk006ec850State *src) { Unk_006e5de0(src); }

// FUNCTION: LEGOBATMAN 0x006ec880
void Unk_006ec880(i32 value) { (*(i32 *)&g_rndr_tex_state_cur) = value; }

// FUNCTION: LEGOBATMAN 0x006ec890
void FUN_006ec890(void) {
  RndrTexState006ec890 *s = g_rndr_tex_state_cur;
  f32 v[4];
  if (s == 0 || s == g_rndr_tex_state_last) {
    return;
  }
  g_rndr_tex_state_last = s;
  if ((s->mode == 2 || s->mode == 4) && g_PCSettings.use_hires == 0) {
    s->mode = 3;
  }
  if (s->mode == 1 || s->mode == 3) {
    i32 stage = 0;
    if (PCDeviceHardwareVertexProcessingPC == 1) {
      stage = 1;
    }
    RndrTexView *t;
    if (s->tex > 0) {
      t = (RndrTexView *)NuTextureGetDimensions(s->tex);
    } else {
      t = (RndrTexView *)NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(stage, t->resource);
    PCDeviceSetSamplerState(stage, 1, 1);
    PCDeviceSetSamplerState(stage, 2, 1);
    v[0] = s->a;
    v[1] = s->b;
    if (s->mode == 3) {
      v[2] = s->c;
      v[3] = s->d;
    } else {
      v[2] = 1.0f;
      v[3] = 1.0f;
    }
    FUN_00692d10(0x5f, v);
  } else if (s->mode == 2 || s->mode == 4) {
    for (i32 i = 0; i < 3; i++) {
      RndrTexView *t;
      if (s->tex_ids[i] > 0) {
        t = (RndrTexView *)NuTextureGetDimensions(s->tex_ids[i]);
      } else {
        t = (RndrTexView *)NuTextureGetDimensions(1);
      }
      PCDeviceSetTexture(i, t->resource);
      PCDeviceSetSamplerState(i, 1, 1);
      PCDeviceSetSamplerState(i, 2, 1);
    }
    v[0] = s->a;
    v[1] = s->b;
    if (s->mode == 4) {
      v[2] = s->c;
      v[3] = s->d;
    } else {
      v[2] = 1.0f;
      v[3] = 1.0f;
    }
    FUN_00692d10(0x5f, v);
  }
}

// FUNCTION: LEGOBATMAN 0x006eca10
void RndrSetTextures006eca10(i32 *tex_ids) {
  f32 v[3];
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  for (i32 i = 0; i < 3; i++) {
    RndrTexView *t;
    if (tex_ids[i] != -1) {
      t = (RndrTexView *)NuTextureGetDimensions(tex_ids[i]);
    } else {
      t = (RndrTexView *)NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(i, t->resource);
    PCDeviceSetSamplerState(i, 1, 1);
    PCDeviceSetSamplerState(i, 2, 1);
  }
  FUN_00692d10(0x5f, v);
}

struct RndrTexParams006eca90 {
  i32 tex_ids[3];
  f32 a;
  f32 b;
};

// FUNCTION: LEGOBATMAN 0x006eca90
void RndrSetTextures006eca90(RndrTexParams006eca90 *p) {
  f32 v[3];
  i32 i;
  for (i = 0; i < 3; i++) {
    RndrTexView *t;
    if (p->tex_ids[i] != -1) {
      t = (RndrTexView *)NuTextureGetDimensions(p->tex_ids[i]);
    } else {
      t = (RndrTexView *)NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(i, t->resource);
    PCDeviceSetSamplerState(i, 1, 1);
    PCDeviceSetSamplerState(i, 2, 1);
  }
  v[0] = p->a;
  v[1] = -p->b;
  v[2] = 0.0f;
  FUN_00692d10(0x5f, v);
}

// FUNCTION: LEGOBATMAN 0x006ecb10
void Unk_006ecb10(void) {}

// FUNCTION: LEGOBATMAN 0x006ecb20
int Unk_ReturnOne_006ecb20(struct SceNumtx *m) { return 1; }

struct RndrSizePacket {
  char pad0[8];
  i32 b8;
  i32 bc;
};
extern i32 g_rndr_size_c;
extern i32 g_rndr_size_8;

// FUNCTION: LEGOBATMAN 0x006ecb30
void Unk_006ecb30(void) {}

// FUNCTION: LEGOBATMAN 0x006ecb40
void NuRndrSetSize(RndrSizePacket *p) {
  FUN_00692d10(0x6b, p);
  g_rndr_size_c = p->bc;
  g_rndr_size_8 = p->b8;
}

extern i32 DwaBlockCount;
extern i32 DwaWeightCapacity;
extern i32 DwaPointerCapacity;
extern i32 DwaBlockCapacity;
extern i32 DwaEnabled;
extern i32 DwaStreamCapacity;
extern char DwaBlockTable[0x400];
// FUNCTION: LEGOBATMAN 0x006ecb70
void NuRndrDwaInit(void) {
  DwaWeightCapacity = 0x4000;
  DwaPointerCapacity = 0x4000;
  DwaBlockCapacity = 0x2000;
  DwaEnabled = 1;
  DwaBlockCount = 0;
  g_dwa_limit = 0xef00;
  g_dwa_count = 0x800;
  memset(DwaBlockTable, 0, sizeof(DwaBlockTable));
  DwaStreamCapacity = 0x2000;
}

struct numtx_s;
void NuMtxSetIdentity(numtx_s *m);
void NuRndrInitGeneric(void);
extern numtx_s g_rndr_mtx_29dcac8;
extern i32 g_rndr_29dcc70;
extern i32 g_rndr_29dcc74;
struct RndrV3 {
  f32 x, y, z;
};
extern RndrV3 g_rndr_29dcc34;
extern f32 g_rndr_29f4628, g_rndr_29f462c;
extern u32 g_rndr_299658c;
struct RndrClearVec {
  f32 x, y, z;
};

struct RENDERER_CLEAR_RECORD {
  RndrClearVec position;
  f32 start_radius;
  f32 end_radius;
  f32 radius;
  u32 colour;
  u32 current_colour;
  i16 active;
  i16 duration;
  i16 extra_bytes;
};

// GLOBAL: LEGOBATMAN 0x00b0bb00
extern RENDERER_CLEAR_RECORD RendererClearRecords[32];

// FUNCTION: LEGOBATMAN 0x006ecbd0
void NuRndrStateInit006ecbd0(void) {
  g_rndr_29dcc70 = 1;
  g_rndr_29dcc74 = 1;
  NuMtxSetIdentity(&g_rndr_mtx_29dcac8);
  RndrV3 v;
  v.x = 0.0f;
  v.y = -0.75f;
  v.z = -0.75f;
  g_rndr_29dcc34 = v;
  g_rndr_29f4628 = 4.0f;
  g_rndr_29f462c = 6.0f;
  g_rndr_299658c = 0x101010;
  for (i32 i = 0; i < 32; i++) {
    RendererClearRecords[i].active = 0;
  }
  NuRndrInitGeneric();
}

// FUNCTION: LEGOBATMAN 0x006ecc70
void Unk_006ecc70(void) {}

// GLOBAL: LEGOBATMAN 0x009a1970
extern i32 g_dwa_limit;
// GLOBAL: LEGOBATMAN 0x009a1974
extern i32 g_dwa_count;
// GLOBAL: LEGOBATMAN 0x00b06080
extern void *g_dwa_pool[2048];

// GLOBAL: LEGOBATMAN 0x00b1bf70
extern char g_dwa_block_pool[7506528];

// GLOBAL: LEGOBATMAN 0x029f3f70
extern i32 g_unk029f3f70;

// FUNCTION: LEGOBATMAN 0x006ecc80
i32 Unk_006ecc80(void) { return g_unk029f3f70; }

// GLOBAL: LEGOBATMAN 0x029965ac
extern u32 g_unk029965ac;
// GLOBAL: LEGOBATMAN 0x029dccb8
extern i32 g_unk029dccb8;

// FUNCTION: LEGOBATMAN 0x006ecc90
void PCFogSetColour(u32 colour) {
  g_unk029965ac = colour & 0xffffff;
  PCDeviceSetRenderState(0x22, colour);
  g_unk029dccb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x006eccc0
void Unk_006eccc0(u32 value) { PCDeviceSetRenderState(0x26, value); }

// FUNCTION: LEGOBATMAN 0x006eccd0
void PCFogSuppressColour(void) {
  if (g_unk029dccb8 == 0) {
    PCDeviceSetRenderState(0x22, 0);
  }
  g_unk029dccb8 = 1;
}

// FUNCTION: LEGOBATMAN 0x006eccf0
void PCFogRestoreColour(void) {
  if (g_unk029dccb8 != 0) {
    PCDeviceSetRenderState(0x22, g_unk029965ac);
    g_unk029dccb8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ecd20
void PCFogSetRange(u32 start, u32 end) {
  PCDeviceSetRenderState(0x24, start);
  PCDeviceSetRenderState(0x25, end);
}

// FUNCTION: LEGOBATMAN 0x006ecd40
void Unk_006ecd40(u32 value) { PCDeviceSetRenderState(0x26, value); }

// GLOBAL: LEGOBATMAN 0x029dccb4
extern i32 PCFogEnabled;

#define D3DRS_FOGENABLE 28
#define D3DRS_FOGTABLEMODE 35

i32 PCFogSetEnabled(i32 enable);

struct Unk006f50d0Item {
  i32 type;
  i32 primitive_count;
  u16 stride;
  char pad0a[0x14 - 0xa];
  i32 first;
  u32 count;
  u32 start_index;
  void *indices;
  void *vertices;
  u32 flags;
  void **morph;
  struct Unk_VtObj *dynamic;
  void *source;
};

struct Unk006f50d0Mtl {
  char pad0[0x40];
  u32 attribs;
  u32 f44;
  char pad48[0x99 - 0x48];
  u8 f99;
  char pad9a[0x26c - 0x9a];
  u32 f26c;
  u32 f270;
};

struct Unk006efba0Mtl {
  char pad0[0x40];
  u32 attribs;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
};

void FUN_006efba0(struct Unk006efba0Mtl *m);

// FUNCTION: LEGOBATMAN 0x006f50d0
void Unk_006f50d0(Unk006f50d0Item *item) {
  Unk006f50d0Mtl *mtl = (Unk006f50d0Mtl *)(*(Unk006f6410Obj **)&g_rndr_29dcbf4);
  if (item == 0 || mtl == 0) {
    return;
  }
  if (!FUN_006930a0() &&
      ((Unk006f50d0Mtl *)(*(Unk006f6410Obj **)&g_rndr_29dcbf4))->f99 != 0xa8 &&
      ((Unk006f50d0Mtl *)(*(Unk006f6410Obj **)&g_rndr_29dcbf4))->f99 != 0xab &&
      !(((Unk006f50d0Mtl *)(*(Unk006f6410Obj **)&g_rndr_29dcbf4))->f270 &
        0x2000)) {
    return;
  }
  if (item->count == 0) {
    return;
  }
  i32 primitives = item->primitive_count;
  if ((mtl->f26c & 0x4000000) || (mtl->f270 & 0x10000) || (mtl->f270 & 4)) {
    FUN_006ec890();
  }
  if (item->type != 6) {
    PCDeviceSetStreamSource(0, g_unk029d106c, 0, 0x18);
  }
  switch (item->type) {
  case 6: {
    u32 flags = item->flags;
    i32 base = item->first;
    if (flags & 0xf000) {
      PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
      PCDeviceSetStreamSource(1, item->morph[g_rndr_size_c], 0, 0xc);
      PCDeviceSetStreamSource(2, item->morph[g_rndr_size_8], 0, 0xc);
      PCDeviceSetIndices(item->indices);
    } else if (flags != 0 && item->source != 0) {
      void *data;
      FUN_005314f0(0, 0, (i32)&data, 0x2000, (Unk_VtObj2 *)item->dynamic);
      NuMemCpy(data, item->source, item->stride * item->count);
      FUN_00531520(item->dynamic);
      PCDeviceSetStreamSource(0, item->dynamic, 0, item->stride);
      PCDeviceSetStreamSource(1, 0, 0, 0);
      PCDeviceSetStreamSource(2, 0, 0, 0);
      PCDeviceSetIndices(item->indices);
      base = 0;
    } else {
      PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
      PCDeviceSetStreamSource(1, 0, 0, 0);
      PCDeviceSetStreamSource(2, 0, 0, 0);
      PCDeviceSetIndices(item->indices);
    }
    if (!g_PCSettings.use_hires &&
        ((mtl->f44 & 3) == 1 || (mtl->f44 & 3) == 3) &&
        (((mtl->attribs >> 14) & 3) == 0 || ((mtl->attribs >> 14) & 3) == 1) &&
        (mtl->attribs & 0x700000) != 0x100000) {
      PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index,
                                   primitives);
      g_unk009a1a7c = 1;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 0);
      PCDeviceSetRenderState(0x17, 4);
      switch ((mtl->attribs >> 20) & 7) {
      case 0:
      case 1:
      case 2:
        PCDeviceSetRenderState(0x19, 7);
        break;
      case 3:
        PCDeviceSetRenderState(0x19, 5);
        break;
      case 4:
        PCDeviceSetRenderState(0x19, 6);
        break;
      case 5:
        PCDeviceSetRenderState(0x19, 2);
        break;
      case 6:
        PCDeviceSetRenderState(0x19, 4);
        break;
      case 7:
        PCDeviceSetRenderState(0x19, 3);
        break;
      }
      PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index,
                                   primitives);
      FUN_006efba0((struct Unk006efba0Mtl *)mtl);
    } else {
      PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index,
                                   primitives);
    }
    break;
  }
  case 12:
    PCDeviceDrawPrimitive(4, item->first, item->count / 3);
    break;
  case 13:
    if (item->count >= 3) {
      PCDeviceDrawPrimitive(5, item->first, item->count - 2);
    }
    break;
  case 14:
    PCDeviceDrawPrimitive(2, item->first, item->count >> 1);
    break;
  case 15:
    PCDeviceDrawPrimitive(3, item->first, item->count - 1);
    break;
  case 17:
    if (item->count >= 3) {
      PCDeviceDrawPrimitive(6, item->first, item->count - 2);
    }
    break;
  case 18: {
    f32 point_size = 32.0f;
    PCDeviceSetRenderState(0x9a, *(u32 *)&point_size);
    PCDeviceDrawPrimitive(1, item->first, item->count);
    point_size = 1.0f;
    PCDeviceSetRenderState(0x9a, *(u32 *)&point_size);
    break;
  }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f54a0
void PCFogSetMode(i32 enable, i32 mode) {
  PCFogSetEnabled(enable);
  if (enable) {
    if (mode == 1) {
      PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 1);
    } else {
      PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 3);
    }
  } else {
    PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006ecd50
i32 PCFogSetEnabled(i32 enable) {
  i32 previous = PCFogEnabled;
  PCFogEnabled = enable != 0;
  PCDeviceSetRenderState(D3DRS_FOGENABLE, PCFogEnabled);
  return previous;
}

// FUNCTION: LEGOBATMAN 0x006ecd80
i32 Unk_006ecd80(void) {
  Unk_006e40d0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ecd90
void Unk_006ecd90(void) {}

// FUNCTION: LEGOBATMAN 0x006ecda0
void Unk_006ecda0(void) {}

// FUNCTION: LEGOBATMAN 0x006ecdb0
void Unk_006ecdb0(void) {}

// FUNCTION: LEGOBATMAN 0x006ecdc0
void *NuRndrAllocDWABlock(i32 count) {
  if (count == 0) {
    return NULL;
  }
  i32 size = count * 4 + 0x204;
  g_dwa_limit -= size;
  if (g_dwa_limit < 0) {
    Unk_006e40d0();
    return NULL;
  }
  void *p = g_dwa_block_pool + g_dwa_limit * 0x208;
  memset(p, 0, size);
  return p;
}

// FUNCTION: LEGOBATMAN 0x006ece10
void **NuRndrCreateBlendShapeDWAPointers(i32 count) {
  g_dwa_count -= count;
  if (g_dwa_limit < 0) {
    Unk_006e40d0();
    return NULL;
  }
  return &g_dwa_pool[g_dwa_count];
}

// FUNCTION: LEGOBATMAN 0x006ece40
void Unk_006ece40(void) {}

void FUN_007228d0(i32 paused);
void FUN_007233b0(i32 paused);
// GLOBAL: LEGOBATMAN 0x029dccf0
extern f32 NuRndrFxHeightOverride;
// GLOBAL: LEGOBATMAN 0x009a19d4
extern f32 NuRndrFxHeight;
// GLOBAL: LEGOBATMAN 0x009a19d8
extern f32 NuRndrFxPreviousHeight;
extern u32 NuRndrFxColour;

// FUNCTION: LEGOBATMAN 0x006ece50
void Unk_006ece50(void) {}

// FUNCTION: LEGOBATMAN 0x006ece60
void Unk_006ece60(void) {}

// FUNCTION: LEGOBATMAN 0x006ece70
void RendererClearAdd(RndrClearVec *position, f32 start_radius, f32 end_radius,
                      i32 duration, u32 colour, i32 extra) {
  for (i32 i = 0; i < 32; i++) {
    if (RendererClearRecords[i].active == 0) {
      position->y += 0.01f;
      RendererClearRecords[i].position = *position;
      RendererClearRecords[i].start_radius = start_radius;
      RendererClearRecords[i].radius = start_radius;
      RendererClearRecords[i].end_radius = end_radius;
      RendererClearRecords[i].active = duration;
      RendererClearRecords[i].duration = duration;
      RendererClearRecords[i].colour = colour;
      RendererClearRecords[i].current_colour = 0;
      RendererClearRecords[i].extra_bytes = extra * 4;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ecf20
void Unk_006ecf20(void) {}

// FUNCTION: LEGOBATMAN 0x006ecf30
void RendererClearUpdate(i32 frames) {
  for (i32 i = 0; i < 32; i++) {
    RENDERER_CLEAR_RECORD *record = &RendererClearRecords[i];
    if (record->active != 0) {
      record->active -= frames;
      if (record->active <= 0) {
        record->active = 0;
      } else {
        f32 t = (f32)record->active / record->duration;
        f32 fade;
        record->radius = (record->start_radius - record->end_radius) * t +
                         record->end_radius;
        if (t > 0.75f) {
          fade = (1.0f - t) * 4.0f;
        } else {
          fade = t * 1.3333334f;
        }
        record->current_colour = ((u32)((record->colour >> 24) * fade) << 24) +
                                 (record->colour & 0xffffff);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ed030
void Unk_006ed030(void) {}

// FUNCTION: LEGOBATMAN 0x006ed040
void NuRndrFxSet(f32 height, u32 colour) {
  u32 swapped = colour >> 24;
  NuRndrFxHeight = height;
  swapped = (swapped << 8) + (colour & 0xff);
  u32 green = (colour >> 8) & 0xff;
  swapped = (swapped << 8) + green;
  i32 packed = (swapped << 8) + ((colour >> 16) & 0xff);
  NuRndrFxColour = packed;
}

// GLOBAL: LEGOBATMAN 0x009a19dc
extern i32 g_unk009a19dc;

// FUNCTION: LEGOBATMAN 0x006ed080
void Unk_006ed080(i32 value) { g_unk009a19dc = value; }

// FUNCTION: LEGOBATMAN 0x006ed090
void NuRndrFxApplyHeight(i32 restore) {
  if (NuRndrFxHeightOverride != 0.0f) {
    NuRndrFxHeight = NuRndrFxHeightOverride;
    NuRndrFxColour = 0xc04080c0;
  }
  if (restore) {
    NuRndrFxHeight = NuRndrFxPreviousHeight;
  } else {
    NuRndrFxPreviousHeight = NuRndrFxHeight;
  }
}

// FUNCTION: LEGOBATMAN 0x006ed0e0
void NuRndrFx(i32 paused, nuvec_s *unused) {
  FUN_007228d0(paused);
  FUN_007233b0(paused);
  if (NuRndrFxHeightOverride != 0.0f) {
    NuRndrFxHeight = NuRndrFxHeightOverride;
    NuRndrFxColour = 0xc04080c0;
  }
  if (paused != 0) {
    NuRndrFxHeight = NuRndrFxPreviousHeight;
  } else {
    NuRndrFxPreviousHeight = NuRndrFxHeight;
  }
  currentScene.clear_flags = 1;
}

// GLOBAL: LEGOBATMAN 0x029dccf4
extern void *g_unk029dccf4;
// GLOBAL: LEGOBATMAN 0x029dccf8
extern i32 g_unk029dccf8;
// GLOBAL: LEGOBATMAN 0x02996598
extern void *g_unk02996598;
// GLOBAL: LEGOBATMAN 0x00b09888
extern void *g_unk00b09888;
// GLOBAL: LEGOBATMAN 0x00b09890
extern u8 g_unk00b09890[512];
// GLOBAL: LEGOBATMAN 0x00b09a90
extern u8 g_unk00b09a90[8192];
// GLOBAL: LEGOBATMAN 0x029d1078
extern u8 g_unk029d1078[512];
// GLOBAL: LEGOBATMAN 0x00b05ff0
extern void *g_unk00b05ff0;
// GLOBAL: LEGOBATMAN 0x00b05ff8
extern void *g_unk00b05ff8;
// GLOBAL: LEGOBATMAN 0x00b05f88
extern i32 g_unk00b05f88;
// GLOBAL: LEGOBATMAN 0x029dcba8
extern void *g_unk029dcba8;

// GLOBAL: LEGOBATMAN 0x029d1064
extern void *g_unk029d1064;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ed150
i32 fun_005fe8b0(void *owner, i32 value) {
  if (g_unk029dccf4 != NULL) {
    Unk_006e40d0();
  }
  g_unk029dccf4 = owner;
  g_unk02996598 = g_unk00b09a90;
  g_unk00b09888 = g_unk00b09a90;
  g_unk00b05ff0 = g_unk029d1078;
  g_unk00b05ff8 = g_unk029d1078;
  g_unk029dccf8 = value;
  g_unk00b05f88 = 0;
  g_unk029dcba8 = g_unk00b09890;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ed1b0
i32 fun_005fe910(void *owner, i32 value, void *items, void *packets) {
  if (g_unk029dccf4 != NULL) {
    Unk_006e40d0();
  }
  g_unk029dccf4 = owner;
  g_unk029dccf8 = value;
  g_unk00b05f88 = 0;
  g_unk02996598 = items;
  g_unk00b09888 = items;
  g_unk00b05ff0 = NULL;
  g_unk00b05ff8 = NULL;
  Unk_006e40d0();
  g_unk029dcba8 = packets;
  g_unk029d1064 = packets;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ed210
void *NuRndrGobj(void *object, numtx_s *matrix) {
  Unk_006e40d0();
  return NULL;
}

void NuRndrStreamInit(i32 a, variptr_u *b);
void NuRndrStateInit006ecbd0(void);

// FUNCTION: LEGOBATMAN 0x006ed220
void Unk_006ed220(void) {}

// FUNCTION: LEGOBATMAN 0x006ed230
void Unk_006ed230(void) {}

// FUNCTION: LEGOBATMAN 0x006ed240
void Unk_006ed240(void) { Unk_006e40e0(); }

// FUNCTION: LEGOBATMAN 0x006ed250
i32 Unk_006ed250(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x006ed260
void FUN_006ed260(i32 a, i32 b) {
  NuRndrStreamInit(a, (VARIPTR *)b);
  NuRndrStateInit006ecbd0();
}

// FUNCTION: LEGOBATMAN 0x006ed280
i32 Unk_006ed280(void) { return 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ed290
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha) {
  NuRndrClear(clear_flags, bottom_colour, alpha);
}

struct RndrVtx2d {
  f32 x, y, z, rhw; // 0x00
  u32 colour;       // 0x10
  f32 uv[2];        // 0x14
};

// GLOBAL: LEGOBATMAN 0x029dcca0
extern i32 g_unk029dcca0;

// FUNCTION: LEGOBATMAN 0x006ed2b0
void Unk_006ed2b0(i32 value) { g_unk029dcca0 = value; }

// GLOBAL: LEGOBATMAN 0x029dcc9c
extern i32 g_unk029dcc9c;

// FUNCTION: LEGOBATMAN 0x006ed2c0
void Unk_006ed2c0(i32 value) { g_unk029dcc9c = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ed2d0
void NuRndrRect2dUV(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0,
                    f32 u1, f32 v1, u32 colour) {
  RndrVtx2d vertices[6];
  f32 right;
  f32 bottom;
  vertices[0].x = x;
  vertices[0].y = y;
  vertices[0].z = z;
  vertices[0].rhw = 1.0f;
  vertices[0].colour = colour;
  vertices[0].uv[0] = u0;
  vertices[0].uv[1] = v0;
  right = x + width;
  vertices[1].x = right;
  vertices[1].y = y;
  vertices[1].z = z;
  vertices[1].rhw = 1.0f;
  vertices[1].colour = colour;
  vertices[1].uv[0] = u1;
  vertices[1].uv[1] = v0;
  vertices[2].x = x;
  bottom = y + height;
  vertices[2].y = bottom;
  vertices[2].z = z;
  vertices[2].rhw = 1.0f;
  vertices[2].colour = colour;
  vertices[2].uv[0] = u0;
  vertices[2].uv[1] = v1;
  vertices[3].x = right;
  vertices[3].y = y;
  vertices[3].z = z;
  vertices[3].rhw = 1.0f;
  vertices[3].colour = colour;
  vertices[3].uv[0] = u1;
  vertices[3].uv[1] = v0;
  vertices[4].x = right;
  vertices[4].y = bottom;
  vertices[4].z = z;
  vertices[4].rhw = 1.0f;
  vertices[4].colour = colour;
  vertices[4].uv[0] = u1;
  vertices[4].uv[1] = v1;
  vertices[5].x = x;
  vertices[5].y = bottom;
  vertices[5].z = z;
  vertices[5].rhw = 1.0f;
  vertices[5].colour = colour;
  vertices[5].uv[0] = u0;
  vertices[5].uv[1] = v1;
  PCDeviceSetVertexDeclaration(((void *)g_d3dCoreGrab.counts[8]));
  PCDeviceDrawPrimitiveUPPc(4, 2, vertices, sizeof(RndrVtx2d));
}

// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;
extern numtx_s NuCameraScalingTemplate;

// FUNCTION: LEGOBATMAN 0x006ed460
i32 Unk_006ed460(void) {
  Unk_006e40d0();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ed470
void Unk_006ed470(void) { Unk_006e40d0(); }

// FUNCTION: LEGOBATMAN 0x006ed480
void Unk_006ed480(void) {}

// FUNCTION: LEGOBATMAN 0x006ed490
void Unk_006ed490(void) { Unk_006e40d0(); }

// FUNCTION: LEGOBATMAN 0x006ed4a0
void Unk_006ed4a0(void) { Unk_006e40d0(); }

struct Unk73ab20Hier;
struct numtx_s;
typedef numtx_s NUMTX;
i32 NuHGobjRndrMtxDwa(struct NUHGOBJ_EVAL *model, NUMTX *world,
                      i32 render_count, i16 *render_indices, NUMTX *joints,
                      struct DWA_WEIGHT_BLOCK **weights_, i32 flags);

// FUNCTION: LEGOBATMAN 0x006ed4b0
i32 Unk_006ed4b0(Unk73ab20Hier *hier, NUMTX *world, i32 render_count,
                 i16 *render_indices, NUMTX *joints) {
  return NuHGobjRndrMtxDwa((struct NUHGOBJ_EVAL *)hier, (numtx_s *)world,
                           render_count, render_indices, (numtx_s *)joints, 0,
                           0);
}

// FUNCTION: LEGOBATMAN 0x006ed4e0
void FUN_006ed4e0(u8 *random) { Unk_006e40e0(); }

// FUNCTION: LEGOBATMAN 0x006ed4f0
void Unk_006ed4f0(void) { Unk_006e40d0(); }

// FUNCTION: LEGOBATMAN 0x006ed500
void Unk_006ed500(void) {}

// FUNCTION: LEGOBATMAN 0x006ed510
void Unk_006ed510(void) {}

// FUNCTION: LEGOBATMAN 0x006ed520
void Unk_006ed520(void) {}

// FUNCTION: LEGOBATMAN 0x006ed530
void Unk_006ed530(void) {}

// FUNCTION: LEGOBATMAN 0x006ed540
void Unk_006ed540(void) {}

// FUNCTION: LEGOBATMAN 0x006ed550
void Unk_006ed550(void) {}

// FUNCTION: LEGOBATMAN 0x006ed560
void Unk_006ed560(void) {}

// FUNCTION: LEGOBATMAN 0x006ed570
void NuLightSpotFadeSet(u32 fade) {}

// FUNCTION: LEGOBATMAN 0x006ed580
void Unk_006ed580(void) {}

// FUNCTION: LEGOBATMAN 0x006ed590
void Unk_006ed590(void) {}

// FUNCTION: LEGOBATMAN 0x006ed5a0
void Unk_006ed5a0(void) {}

// FUNCTION: LEGOBATMAN 0x006ed5b0
i32 Unk_006ed5b0(void) { return 1; }

void FUN_0071b710(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                  u32 colour, void *material, i32 z);
// GLOBAL: LEGOBATMAN 0x029dcd04
extern void *g_unk029dcd04;

// FUNCTION: LEGOBATMAN 0x006ed5c0
void NuRndrRectHook(i32, i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0,
                    f32 u1, f32 v1, i32 colour, i32 z) {
  FUN_0071b710(x, y, width, height, u0, v0, u1, v1, colour, g_unk029dcd04, z);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x006ed610
i32 NuRndrRectSetMaterial(void *stream, void *material) {
  g_unk029dcd04 = material;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ed620
void Unk_006ed620(void) {}

// FUNCTION: LEGOBATMAN 0x006ed630
void Unk_006ed630(void) {}

// FUNCTION: LEGOBATMAN 0x006ed640
i32 Unk_006ed640(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x006ed650
void Unk_006ed650(struct SCREENGRAB_TILE_PARAMS *params, i32 tiles, f32 b,
                  f32 a, f32 c) {}

// FUNCTION: LEGOBATMAN 0x006ed660
void Unk_006ed660(struct SCREENGRAB_TILE_PARAMS *params) {}

// FUNCTION: LEGOBATMAN 0x006ed670
void Unk_ClearOut_006ed670(i32 *out) { *out = 0; }

// FUNCTION: LEGOBATMAN 0x006ed680
void Unk_006ed680(i32 *unused) {}

struct VpDevView {
  i32 x, y, width, height, min_z, max_z;
  f32 unk18, unk1c;
  f32 clip_min_x, clip_min_y, clip_max_x, clip_max_y;
  f32 projection_scale_x, projection_scale_y;
  f32 scissor_scale_x, scissor_scale_y;
};
struct VpRestoreViewport {
  i32 x, y;
  u32 width, height;
  i32 min_z, max_z;
};
struct nuvpcurrent_s;
// GLOBAL: LEGOBATMAN 0x029e3ae0
extern nuvpcurrent_s vpCurrent_29e3ae0;
extern VpDevView vpDevice_29edbb0;
extern i32 vport_inval;

// FUNCTION: LEGOBATMAN 0x006ed690
void NuVpRestore(void) {
  VpRestoreViewport viewport;
  (*(VpDevView *)&vpCurrent_29e3ae0) = vpDevice_29edbb0;
  viewport.x = vpDevice_29edbb0.x;
  viewport.y = vpDevice_29edbb0.y;
  viewport.width = vpDevice_29edbb0.width;
  viewport.height = vpDevice_29edbb0.height;
  viewport.min_z = vpDevice_29edbb0.min_z;
  viewport.max_z = vpDevice_29edbb0.max_z;
  viewport.width >>= 4;
  viewport.height >>= 4;
  NuVpSubmit(&viewport);
  vport_inval = 1;
}

#define VP_MIN(a, b) ((a) < (b) ? (a) : (b))
#define VP_MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x006ed710
void NuVpSetClipRect(f32 min_x, f32 min_y, f32 max_x, f32 max_y) {
  f32 left = (f32)(*(VpDevView *)&vpCurrent_29e3ae0).x;
  f32 top;
  (*(VpDevView *)&vpCurrent_29e3ae0).clip_min_x =
      VP_MIN(VP_MAX(min_x, left),
             left + (*(VpDevView *)&vpCurrent_29e3ae0).width * 0.0625);
  top = (f32)(*(VpDevView *)&vpCurrent_29e3ae0).y;
  (*(VpDevView *)&vpCurrent_29e3ae0).clip_min_y =
      VP_MIN(VP_MAX(min_y, top),
             top + (*(VpDevView *)&vpCurrent_29e3ae0).height * 0.0625);
  (*(VpDevView *)&vpCurrent_29e3ae0).clip_max_x =
      VP_MIN(VP_MAX(max_x, left),
             left + (*(VpDevView *)&vpCurrent_29e3ae0).width * 0.0625);
  (*(VpDevView *)&vpCurrent_29e3ae0).clip_max_y =
      VP_MIN(VP_MAX(max_y, top),
             top + (*(VpDevView *)&vpCurrent_29e3ae0).height * 0.0625);
  vport_inval = 1;
}

// GLOBAL: LEGOBATMAN 0x009a7220
extern numtx_s g_unk009a7220;

// FUNCTION: LEGOBATMAN 0x006ed8d0
void Unk_006ed8d0(void) { NuMtxSetIdentity(&g_unk009a7220); }

// FUNCTION: LEGOBATMAN 0x006ed8e0
void NuVpBuildScalingTemplate(void) {
  f32 width = (f32)PS2_REZ_W;
  f32 height = (f32)PS2_REZ_H;
  f32 min_z = *(f32 *)&(*(VpDevView *)&vpCurrent_29e3ae0).min_z;
  NuCameraScalingTemplate.m00 = width * 0.5;
  NuCameraScalingTemplate.m01 = 0.0f;
  NuCameraScalingTemplate.m02 = 0.0f;
  NuCameraScalingTemplate.m03 = 0.0f;
  NuCameraScalingTemplate.m10 = 0.0f;
  NuCameraScalingTemplate.m11 = (f32)(-height * 0.5);
  NuCameraScalingTemplate.m12 = 0.0f;
  NuCameraScalingTemplate.m13 = 0.0f;
  NuCameraScalingTemplate.m20 = 0.0f;
  NuCameraScalingTemplate.m21 = 0.0f;
  NuCameraScalingTemplate.m22 = (f32)(16777215.0 - (f64)min_z);
  NuCameraScalingTemplate.m23 = 0.0f;
  NuCameraScalingTemplate.m30 = width * 0.5 + 0.0;
  NuCameraScalingTemplate.m31 = (f32)(0.0 + (f64)height * 0.5);
  NuCameraScalingTemplate.m32 = min_z;
  NuCameraScalingTemplate.m33 = 1.0f;
}

// GLOBAL: LEGOBATMAN 0x029d1278
extern f32 g_unk029d1278;
// GLOBAL: LEGOBATMAN 0x00b0bab0
extern f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0baf8
extern f32 g_unk00b0baf8;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
extern f32 g_unk00b1bf6c;
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);

struct nuvpcurrent_s {
  i32 x, y, width, height;
  f32 f[12];
};

void NuVpUpdate(void);

// FUNCTION: LEGOBATMAN 0x006f5500
void NuDebrisViewportInit_006f5500(void) {
  i32 h = PS2_REZ_H;
  i32 w = PS2_REZ_W;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[0] = 0.0f;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[1] = 1.0f;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[2] = 0.5f;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[3] = 0.5f;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).height = h << 4;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).width = w << 4;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[4] = 0.0f;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[5] = 0.0f;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).x = 0;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[6] = 1.0f;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).y = 0;
  (*(nuvpcurrent_s *)&vpDevice_29edbb0).f[7] = 1.0f;
  vpCurrent_29e3ae0 = (*(nuvpcurrent_s *)&vpDevice_29edbb0);
  vport_inval = 1;
  NuVpUpdate();
}

// The same variable under a second name, see FUN_006f5590.
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_unk029dcbec;

// GLOBAL: LEGOBATMAN 0x029dcd7c
extern i32 g_unk029dcd7c;

// GLOBAL: LEGOBATMAN 0x029dcd80
extern Unk6f5590Shaders *g_unk029dcd80;

// FUNCTION: LEGOBATMAN 0x006f5590
void FUN_006f5590(void) {
  f32 white[4];
  i32 i;
  for (i = 0; i != 8; i++) {
    PCDeviceSetTexture(i, 0);
  }
  i32 mode = g_unk029dcc24;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xce, 0);
  PCDeviceSetRenderState(7, 0);
  Unk6f5590Tex *tex =
      (Unk6f5590Tex *)((Unk6f3d80Tex *)g_d3dCoreGrab.surfaces[2]);
  if (tex && g_d3dCoreGrab.f751 == 0) {
    FUN_006f4a80((Unk006f4a80Tex *)((*(Unk006f4a80Tex **)&g_unk029dcc0c)), 0,
                 0);
    PCDeviceSetRenderState(0x34, 0);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x39, 0);
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 0, 0);
    g_unk029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    FUN_006e7020((void **)g_unk029dcd7c);
    PCGraphicsBindStageTexture(
        0, (StageTexView *)(Unk6f5590Tex *)((Unk6f3d80Tex *)
                                                g_d3dCoreGrab.surfaces[2]));
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
    PCDeviceSetRenderState(0x34, 0);
  } else {
    if (!tex) {
      tex = (Unk6f5590Tex *)((UnkRenderTexFilter *)g_d3dCoreGrab.textures[3]);
    }
    FUN_006f4a80((Unk006f4a80Tex *)((*(Unk006f4a80Tex **)&g_unk029dcc0c)),
                 (Unk006f4a80Tex *)tex, 0);
    u32 flags = 0;
    if (g_unk029dcc24 != 4 || (*(u32 **)&g_unk029dcc28) != 0) {
      flags = 1;
    }
    PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
    i32 m = g_unk029dcc24;
    if (m > 0) {
      if (m > 2) {
        if (m == 4) {
          if ((*(u32 **)&g_unk029dcc28) != 0) {
            (*(u32 **)&g_unk029dcc28)[0x34 / 4] = nuapi.frame_count;
          }
        }
      } else {
        (*(CD3DCore *)&g_d3dCoreGrab).FUN_0052b0e0(m == 2);
      }
    }
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x39, 0);
    // Exact, but this spelling is a guess: the bind below reads the variable
    // back right after this store, as if it were another one. With one name the
    // compiler uses the 0 instead.
    g_unk029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    FUN_006e7020((void **)g_unk029dcd80);
    white[0] = 1.0f;
    white[1] = 1.0f;
    white[2] = 1.0f;
    white[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0x85, white, 1);
    if (g_PCSettings.shadows_enabled) {
      PCDeviceSetRenderState(0xa8, 1);
      PCDeviceSetRenderState(0x3a, 0x80);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
      if (g_PCSettings.shadows_enabled) {
        PCDeviceSetRenderState(0xa8, 2);
        PCDeviceSetRenderState(0x3a, 0x40);
        ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
      }
    }
    if (g_PCSettings.bloom_enabled && g_PCSettings.f456) {
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0x13, 2);
      PCDeviceSetRenderState(0x14, 2);
      PCDeviceSetRenderState(0xab, 1);
      PCDeviceSetRenderState(0xa8, 4);
      {
        f32 c[4];
        c[0] = 1.0f;
        c[1] = 1.0f;
        c[2] = 0.6666667f;
        c[3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
      }
      PCDeviceSetRenderState(0x3a, 0x20);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
      {
        f32 c[4];
        c[0] = 1.0f;
        c[1] = 1.0f;
        c[2] = 0.33333334f;
        c[3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
      }
      PCDeviceSetRenderState(0x3a, 0x10);
      ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
      PCDeviceSetRenderState(0x1b, 0);
    }
    if (g_PCSettings.f468 == 2) {
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0xce, 1);
      PCDeviceSetRenderState(0xcf, 2);
      PCDeviceSetRenderState(0xd0, 2);
      PCDeviceSetRenderState(0xd1, 1);
      PCDeviceSetRenderState(0xa8, 8);
      for (i = 0; i != 4; i++) {
        f32 c[4];
        c[0] = 1.0f;
        c[1] = 1.0f;
        c[2] = 1.0f;
        c[3] = (f32)(1 << i) / 15.0;
        PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
        PCDeviceSetRenderState(0x3a, 1 << i);
        ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052b200();
      }
      PCDeviceSetRenderState(0x1b, 0);
    }
    PCDeviceSetRenderState(0x3a, -1);
    PCDeviceSetRenderState(0x34, 0);
    ((CD3DCore *)&g_d3dCoreGrab)->FUN_0052bb00(0, 0, 0);
  }
  FUN_006f49e0(mode);
}

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuVpUpdate)
// FUNCTION: LEGOBATMAN 0x006ed9a0
void NuVpUpdate(void) {
  VpRestoreViewport viewport;
  i32 x;
  i32 y;
  i32 width;
  i32 height;
  i32 right;
  i32 bottom;
  i32 limit_x;
  i32 limit_y;
  i32 clipped_left;
  i32 clipped_top;
  f32 rounded_width;
  f32 rounded_height;
  f32 reciprocal;
  switch (vport_inval) {
  case 0: {
    return;
  }
  }

  viewport = *(VpRestoreViewport *)(VpDevView *)&vpCurrent_29e3ae0;
  clipped_left = 0;
  clipped_top = 0;
  g_unk029d1278 = 1.0f;
  g_unk00b1bf6c = 0.0f;
  g_unk00b0baf8 = 0.0f;
  g_unk00b0bab0 = 1.0f;
  height = (*(VpDevView *)&vpCurrent_29e3ae0).height;
  width = (*(VpDevView *)&vpCurrent_29e3ae0).width;

  x = (*(VpDevView *)&vpCurrent_29e3ae0).x;
  y = (*(VpDevView *)&vpCurrent_29e3ae0).y;
  limit_x = (i32)((u32)PS2_REZ_W << 4);
  limit_y = (i32)((u32)PS2_REZ_H << 4);
  right = (i32)((u32)x + (u32)width);
  bottom = (i32)((u32)y + (u32)height);
  if (right < 0 || x >= limit_x || bottom < 0 || y >= limit_y) {
    x = y = width = height = 0;
  } else {
    if (x < 0) {
      width = right;
      x = 0;
      clipped_left = 1;
    }
    if (right > limit_x) {
      width = (i32)((u32)width + (u32)limit_x - (u32)right);
    }
    if (y < 0) {
      height = bottom;
      y = 0;
      clipped_top = 1;
    }
    if (bottom > limit_y) {
      height = (i32)((u32)height + (u32)limit_y - (u32)bottom);
    }
    if (width <= 0 || height <= 0) {
      x = y = width = height = 0;
    } else {
      rounded_width = (f32)width;
      g_unk029d1278 =
          (f64)(*(VpDevView *)&vpCurrent_29e3ae0).width / rounded_width;
      rounded_height = (f32)height;
      g_unk00b0bab0 =
          (f64)(*(VpDevView *)&vpCurrent_29e3ae0).height / rounded_height;
      g_unk00b1bf6c = (f64)(i32)((u32)(*(VpDevView *)&vpCurrent_29e3ae0).width -
                                 (u32)width) /
                      rounded_width;
      g_unk00b0baf8 =
          -(f32)(i32)((u32)(*(VpDevView *)&vpCurrent_29e3ae0).height -
                      (u32)height) /
          rounded_height;
      if (clipped_left != 0) {
        g_unk00b1bf6c = -g_unk00b1bf6c;
      }
      if (clipped_top != 0) {
        g_unk00b0baf8 = -g_unk00b0baf8;
      }
    }
  }
  viewport.x = (u32)(x >> 4);
  viewport.y = (u32)(y >> 4);
  viewport.width = (u32)(width >> 4);
  viewport.height = (u32)(height >> 4);
  vport_inval = 0;
  NudxFw_D3DBeginCriticalSection();
  NuVpSubmit(&viewport);
  NudxFw_D3DEndCriticalSection();
  NuMtxSetIdentity(&g_unk009a7220);
  NuVpBuildScalingTemplate();
  if ((*(VpDevView *)&vpCurrent_29e3ae0).clip_min_x == 0.0f &&
      (*(VpDevView *)&vpCurrent_29e3ae0).clip_max_x == 1.0f) {
    (*(VpDevView *)&vpCurrent_29e3ae0).projection_scale_x = 1.0f;
    (*(VpDevView *)&vpCurrent_29e3ae0).scissor_scale_x =
        (f64)(*(VpDevView *)&vpCurrent_29e3ae0).width * (1.0 / 65536.0);
  } else {
    reciprocal =
        (f32)(1.0 / ((f64)(*(VpDevView *)&vpCurrent_29e3ae0).clip_max_x -
                     (f64)(*(VpDevView *)&vpCurrent_29e3ae0).clip_min_x));
    (*(VpDevView *)&vpCurrent_29e3ae0).scissor_scale_x = reciprocal;
    (*(VpDevView *)&vpCurrent_29e3ae0).projection_scale_x =
        (*(VpDevView *)&vpCurrent_29e3ae0).scissor_scale_x;
  }
  if ((*(VpDevView *)&vpCurrent_29e3ae0).clip_min_y == 0.0f &&
      (*(VpDevView *)&vpCurrent_29e3ae0).clip_max_y == 1.0f) {
    (*(VpDevView *)&vpCurrent_29e3ae0).projection_scale_y = 1.0f;
    (*(VpDevView *)&vpCurrent_29e3ae0).scissor_scale_y =
        (f64)(*(VpDevView *)&vpCurrent_29e3ae0).height * (1.0 / 65536.0);
  } else {
    reciprocal =
        (f32)(1.0 / ((f64)(*(VpDevView *)&vpCurrent_29e3ae0).clip_max_y -
                     (f64)(*(VpDevView *)&vpCurrent_29e3ae0).clip_min_y));
    (*(VpDevView *)&vpCurrent_29e3ae0).scissor_scale_y = reciprocal;
    (*(VpDevView *)&vpCurrent_29e3ae0).projection_scale_y =
        (*(VpDevView *)&vpCurrent_29e3ae0).scissor_scale_y;
  }
}

struct Unk006efb80Obj;
struct Unk006f1cf0Obj;
struct Unk006f50d0Item;
struct Unk006f6410Obj;
void FUN_006f5e60(Unk006efb80Obj *o);
void Unk_006f50d0(Unk006f50d0Item *item);
void Unk_006ec180(f32 *p);
void NuRndrSetFaceOnState(f32 *p);
void NuDisplayListDrawFaceOn(void *arg);
void NuDisplayListFaceOnTransform(void *arg);
void Unk_006ebd10(Unk006ebd10Prim *p);
void FUN_006ec540(f32 *p);
void NuDisplayListSkinPalette(void *arg);
void Unk_006f1cf0(Unk006f1cf0Obj *obj);
void NuRndrSetVec006ec7f0(RndrVec5View *p);
void Unk_006ec850(const Unk006ec850State *src);
void NuDisplayListDrawDebris(void *arg);
void FUN_006f1bd0(void *arg);
void FUN_006f1c10(void *arg);
void FUN_006effa0(i32 *p);
void Unk_006ecb10(void);
void RndrSetTextures006eca10(i32 *tex_ids);
void RndrSetTextures006eca90(RndrTexParams006eca90 *p);
void Unk_006ec880(i32 value);
void NuRndrSetSize(RndrSizePacket *p);
void FUN_006f6410(Unk006f6410Obj *o);
void NuDisplayListShadowTransform(void *data);
void NuDisplayListShadowTransformTranspose(void *data);
// GLOBAL: LEGOBATMAN 0x009a1e78
void (*PCDisplayItemHandlerPrefix[50])(void *) = {
    (void (*)(void *))FUN_006f5e60,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))Unk_006ec180,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuRndrSetFaceOnState,
    0,
    0,
    (void (*)(void *))NuDisplayListDrawFaceOn,
    (void (*)(void *))NuDisplayListFaceOnTransform,
    0,
    0,
    (void (*)(void *))Unk_006ebd10,
    (void (*)(void *))FUN_006ec540,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListSkinPalette,
    (void (*)(void *))Unk_006f1cf0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))NuRndrSetVec006ec7f0,
    (void (*)(void *))Unk_006ec850,
    (void (*)(void *))NuDisplayListDrawDebris,
    0,
    (void (*)(void *))FUN_006f1bd0,
    (void (*)(void *))FUN_006f1c10,
    (void (*)(void *))FUN_006effa0,
    0,
    (void (*)(void *))Unk_006ecb10,
    (void (*)(void *))RndrSetTextures006eca10,
    (void (*)(void *))RndrSetTextures006eca90,
    (void (*)(void *))Unk_006ec880,
    (void (*)(void *))NuRndrSetSize,
};
// GLOBAL: LEGOBATMAN 0x009a1f40
void (*PCDisplayShadowItemHandlers[50])(void *) = {
    (void (*)(void *))FUN_006f6410,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListShadowTransform,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListShadowTransformTranspose,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListSkinPalette,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))FUN_006f1bd0,
    (void (*)(void *))FUN_006f1c10,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))NuRndrSetSize,
};
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RPV_PREFIX RenderPostViewportPrefix;
// GLOBAL: LEGOBATMAN 0x009a1e40
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOBATMAN 0x009a1e44
extern i32 PS2_VREZ_H;

// FUNCTION: LEGOBATMAN 0x006edc80
void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right,
                    f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom) {
  RenderPostViewportPrefix.source_x = source_x;
  RenderPostViewportPrefix.source_y = source_y;
  RenderPostViewportPrefix.source_right = source_right;
  RenderPostViewportPrefix.source_bottom = source_bottom;
  RenderPostViewportPrefix.dest_x = dest_x;
  RenderPostViewportPrefix.dest_y = dest_y;
  RenderPostViewportPrefix.dest_right = dest_right;
  RenderPostViewportPrefix.dest_bottom = dest_bottom;
  RenderPostViewportPrefix.x_offset = dest_x;
  RenderPostViewportPrefix.y_offset = dest_y;
  f32 width = (f32)PS2_VREZ_W;
  RenderPostViewportPrefix.width_scale = (dest_right - dest_x) / width;
  f32 height = (f32)PS2_VREZ_H;
  RenderPostViewportPrefix.height_scale = (dest_bottom - dest_y) / height;
  RenderPostViewportPrefix.projection_adjust.x_scale =
      width / (source_right - source_x);
  RenderPostViewportPrefix.projection_adjust.y_scale =
      height / (source_bottom - source_y);
  RenderPostViewportPrefix.projection_adjust.x_offset =
      ((width - source_right) - source_x) * 2.0f / width;
  RenderPostViewportPrefix.projection_adjust.y_offset =
      ((height - source_bottom) - source_y) * -2.0f / height;
}

struct debris_particle_chunk_s {
  u8 command;
  u8 pad[3];
  debris_particle_chunk_s *next;
};
struct DEBRISPARTICLE {
  struct {
    f32 x, y, z;
  } position;
  f32 start_time;
  struct {
    f32 x, y, z;
  } momentum;
  f32 inverse_lifetime;
};
struct DEBRIS_PARTICLE_FRAME { // 0x28
  struct {
    f32 x, y, z;
  } position; // 0x00
  struct {
    f32 x, y, z;
  } texture_offset; // 0x0c
  struct {
    f32 x, y, z;
  } extent;   // 0x18
  u32 colour; // 0x24
};
struct debris_part_header_s {       // 0xa4c
  u8 fields_000[16];                // 0x000
  f32 gravity;                      // 0x010
  f32 last_render_time;             // 0x014
  u8 fields_018[16];                // 0x018
  f32 texture_u0;                   // 0x028
  f32 texture_v0;                   // 0x02c
  f32 texture_u1;                   // 0x030
  f32 texture_v1;                   // 0x034
  u8 fields_038[20];                // 0x038
  DEBRIS_PARTICLE_FRAME frames[64]; // 0x04c
};

#include "nuhspecial.h"
struct numtx_s;
void NuSpecialConstAlpha(int enabled, f32 alpha);
i32 NuDisplayListRndrSpecial(nuhspecial_s *handle, numtx_s *matrix, i32 a,
                             i32 b, i32 c);
// FUNCTION: LEGOBATMAN 0x006edd70
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha) {
  i32 result;
  if (handle->scene == NULL) {
    return 0;
  }
  if (alpha <= 0.0f) {
    return 0;
  }
  if (alpha < 1.0f) {
    NuSpecialConstAlpha(1, alpha);
    result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
    NuSpecialConstAlpha(0, 0.0f);
  } else {
    result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
  }
  return result;
}

struct Unk006eddf0 {
  i32 field00;
  u8 pad04[0x80];
  i32 field84;
};

// FUNCTION: LEGOBATMAN 0x006eddf0
i32 __fastcall Unk_006eddf0(Unk006eddf0 *object) {
  return object->field00 == 0 && object->field84 == 0;
}

// GLOBAL: LEGOBATMAN 0x029dcb28
extern u32 g_unk029dcb28[32];
class NuShadowLightManagerUnk;
// GLOBAL: LEGOBATMAN 0x029e6380
extern NuShadowLightManagerUnk nuspecial_shadow_manager;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern int g_unk029ee87c;
struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
void FUN_0073a5e0(struct Unk73a5e0Light *light, char **cursor, i32 arg,
                  void **arr, i32 *out);

// FUNCTION: LEGOBATMAN 0x006ede10
f32 Unk_006ede10(void) { return g_unk009a2344; }

// FUNCTION: LEGOBATMAN 0x006ede20
void Unk_006ede20(void) {
  i32 idx;
  i32 i;
  i32 n;
  u32 *mem;
  u32 extra;

  *(u32 *)NuDisplayListStreamCursor =
      (*(u32 *)NuDisplayListStreamCursor + 0xf) & 0xfffffff0;
  mem = (u32 *)NuDisplayListStreamCursor;
  extra = g_unk029ee87c;
  idx = -1;
  for (i = 0; i != g_unk029df988; i++) {
    if (g_unk029e3dc0[i].unknown_3c) {
      idx = i;
      break;
    }
  }
  if (idx == -1 && g_PCSettings.f468 < 2) {
    idx = 0;
  }
  if (idx != -1) {
    i32 any = nuspecial_shadow_manager.first != 0 ||
              nuspecial_shadow_manager.count != 0;
    if (any) {
      n = 0;
      for (i = 0; i != nuspecial_shadow_manager.count; i++) {
        i32 count = 0;
        FUN_0073a5e0((struct Unk73a5e0Light *)nuspecial_shadow_manager.items[i],
                     (char **)mem, extra, (void **)&g_unk029dcb28[n], &count);
        n += count;
      }
      if ((*(void **)&nuspecial_shadow_manager) &&
          g_PCSettings.shadows_enabled && g_PCSettings.f45c == 2) {
        i32 count = 0;
        FUN_0073a5e0((struct Unk73a5e0Light *)nuspecial_shadow_manager.first,
                     (char **)mem, extra,
                     (void **)&g_unk029e3dc0[idx].unknown_4c, &count);
        if (count == 0) {
          g_unk029e3dc0[idx].unknown_4c = 0;
        }
      } else {
        g_unk029e3dc0[idx].unknown_4c = 0;
      }
      *(void **)&g_unk029e3dc0[idx].unknown_50 = g_unk029dcb28;
      g_unk029e3dc0[idx].unknown_54 = n;
      g_unk029e3dc0[idx].unknown_3c =
          (n > 0 || g_unk029e3dc0[idx].unknown_4c != 0) ? 1 : 0;
    } else {
      g_unk029e3dc0[idx].unknown_3c = 0;
    }
  }
  if (g_PCSettings.f468 == 1 && idx != -1 &&
      (g_unk029dcc12 = 1, g_unk029e3dc0[idx].unknown_54 > 0)) {
    return;
  }
  g_unk029dcc12 = 0;
}

// FUNCTION: LEGOBATMAN 0x006edfd0
int Unk_ReturnZero_006edfd0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006edfe0
void Unk_006edfe0(void) {}

// GLOBAL: LEGOBATMAN 0x029dcd0c
extern NUMTX *g_unk029dcd0c;

#include "../numath/nuvec.h"
// GLOBAL: LEGOBATMAN 0x029dcac8
extern numtx_s g_rndr_mtx_29dcac8;
typedef numtx_s NUMTX;
struct nucamera_s;
extern "C" nucamera_s global_camera;
extern NUMTX numtx_identity;
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t);
void NuVecMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *v);
f32 NuVecDot(NUVEC *a, NUVEC *b);
#include "../numath/nuvec_api.h"
void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const NUMTX *m,
                                   const NUVEC *intensity);

// FUNCTION: LEGOBATMAN 0x006edff0
i32 NuRndrSetSpecularLightPS(const NUVEC *direction, const NUVEC4 *intensity) {
  static NUVEC rndrstream_specular_dir = {0.0f, 0.0f, 1.0f};
  static NUVEC4 rndrstream_specular_intensity = {1.0f, 1.0f, 1.0f, 1.0f};
  static NUVEC camvec = {0.0f, 0.0f, -1.0f};
  NUVEC view_direction;
  NUVEC half_direction;
  NUVEC light_direction;
  NUVEC eye_direction;
  NUVEC axis;
  NUMTX matrix;
  f32 horizontal;
  f32 facing;
  f32 weight;
  f32 remainder;
  if (direction != NULL) {
    rndrstream_specular_dir = *direction;
  }
  if (intensity != NULL) {
    rndrstream_specular_intensity = *intensity;
  }
  NuVecInvMtxRotate(&view_direction, &rndrstream_specular_dir,
                    (NUMTX *)&global_camera);
  NuVecLerp(&half_direction, &view_direction, &camvec, 0.5f);
  NuVecMtxRotate(&half_direction, &half_direction, (NUMTX *)&global_camera);
  NuVecNorm(&half_direction, &half_direction);
  NuVecNorm(&light_direction, &rndrstream_specular_dir);
  eye_direction.x = -((NUMTX *)&global_camera)->m20;
  eye_direction.y = -((NUMTX *)&global_camera)->m21;
  eye_direction.z = -((NUMTX *)&global_camera)->m22;
  facing = NuVecDot(&eye_direction, &light_direction);
  axis = half_direction;
  matrix = numtx_identity;
  horizontal = NuFsqrt(axis.x * axis.x + axis.z * axis.z);
  if (horizontal > 1.1754943508222875e-38f) {
    matrix.m00 = axis.z / horizontal;
    matrix.m10 = (axis.x * axis.y) / horizontal;
    matrix.m20 = -axis.x;
    matrix.m01 = 0.0f;
    matrix.m11 = horizontal;
    matrix.m21 = axis.y;
    matrix.m02 = axis.x / horizontal;
    matrix.m12 = (axis.z * -axis.y) / horizontal;
    matrix.m22 = axis.z;
  } else {
    matrix.m11 = matrix.m22 = 0.0f;
    matrix.m21 = axis.y;
    matrix.m12 = -axis.y;
  }
  matrix.m31 = matrix.m30 = 0.5f;
  if (facing < 0.0f) {
    weight = facing * facing;
    weight *= weight;
    weight *= weight;
    weight *= weight;
    weight *= weight;
    remainder = 1.0f - weight;
    if (matrix.m00 * light_direction.x + matrix.m10 * light_direction.y +
            matrix.m20 * light_direction.z >=
        0.0f) {
      matrix.m00 = matrix.m00 * remainder + light_direction.x * weight;
      matrix.m10 = matrix.m10 * remainder + light_direction.y * weight;
      matrix.m20 = matrix.m20 * remainder + light_direction.z * weight;
    } else {
      matrix.m00 = matrix.m00 * remainder - light_direction.x * weight;
      matrix.m10 = matrix.m10 * remainder - light_direction.y * weight;
      matrix.m20 = matrix.m20 * remainder - light_direction.z * weight;
    }
    if (matrix.m01 * light_direction.x + matrix.m11 * light_direction.y +
            matrix.m21 * light_direction.z >=
        0.0f) {
      matrix.m01 = matrix.m01 * remainder + light_direction.x * weight;
      matrix.m11 = matrix.m11 * remainder + light_direction.y * weight;
      matrix.m21 = matrix.m21 * remainder + light_direction.z * weight;
    } else {
      matrix.m01 = matrix.m01 * remainder - light_direction.x * weight;
      matrix.m11 = matrix.m11 * remainder - light_direction.y * weight;
      matrix.m21 = matrix.m21 * remainder - light_direction.z * weight;
    }
  }
  NuVecNeg(&view_direction, &view_direction);
  NuRndrStateSetSpecularLightEx(&view_direction, &matrix,
                                (NUVEC *)&rndrstream_specular_intensity);
  return 1;
}

extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
struct Unk_VtObj2;
// GLOBAL: LEGOBATMAN 0x02996158
extern Unk_VtObj2 *NuDebrisVertexBuffers[260];

void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
// GLOBAL: LEGOBATMAN 0x029dcd10
static i32 NuDebrisCurrentBufferIndex = 0;
// GLOBAL: LEGOBATMAN 0x029dcd14
static i32 NuDebrisUseSystemMemory = 0;
// GLOBAL: LEGOBATMAN 0x029dcd18
static i32 NuDebrisCurrentVertexCount = 0;
// GLOBAL: LEGOBATMAN 0x029dcd1c
extern i32 NuDebrisVertexBufferSize;
struct DebrisVertex;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;
struct DebrisPartHeader;
// GLOBAL: LEGOBATMAN 0x029dcd2c
extern DebrisPartHeader *NuDebrisLastHeader;

struct DdMaterial {
  u8 pad0[0x40];
  u32 attribs_low : 16;
  u32 lighting : 2;
  u32 vertex_colour : 1;
  u32 attribs_high : 13;
  u8 pad44[0x99 - 0x44];
  u8 kind;
};

struct DebrisFrame { // 0x28
  NUVEC position;    // 0x00
  NUVEC corner2;     // 0x0c
  NUVEC corner1;     // 0x18
  u32 colour;        // 0x24
};

struct DebrisPartHeader {
  u8 pad0[0x10];
  f32 gravity;          // 0x10
  f32 last_render_time; // 0x14
  u8 pad18[0x28 - 0x18];
  f32 u0; // 0x28
  f32 v0; // 0x2c
  f32 u1; // 0x30
  f32 v1; // 0x34
  u8 pad38[0x4c - 0x38];
  DebrisFrame frames[1]; // 0x4c
};

struct ParticleChunk {
  i8 command;
  ParticleChunk *next;
};

void NuMtxCalcDebrisFaceOn(NUMTX *m);
// GLOBAL: LEGOBATMAN 0x00b097c8
extern NUMTX NuRndr_DebrisMtx;

struct Unk7162f0Block {
  u32 d[27]; // starts with the camera matrix
};

void GetUnk7162f0(Unk7162f0Block *out);
struct DebrisPlane {
  f32 x, y, z, w;
};

// GLOBAL: LEGOBATMAN 0x00b111d8
extern DebrisPlane NuRndr_DebrisPlane;

struct DebrisPacket { // 0x14
  u8 use_system_memory;
  u8 pad1[3];
  u32 buffer_index;
  i32 first_vertex;
  i32 vertex_count;
  void *material;
};

// GLOBAL: LEGOBATMAN 0x029dcd28
static DebrisPacket *NuDebrisCurrentPacket = 0;

struct PartPacket_s {
  u8 pad0[0x10];
  struct {
    u8 pad[0x3c];
    PartList_s *display_list;
  } *material;
};

void AddParticleGroupToDisplayList(PartPacket_s *group);
struct DebrisParticle { // 0x20
  NUVEC position;       // 0x00
  f32 start_time;       // 0x0c
  NUVEC momentum;       // 0x10
  f32 inverse_lifetime; // 0x1c
};

struct DebrisChunk {
  u8 pad0[0x20];
  DebrisParticle particles[32];
};

struct DebrisMaterial {
  u8 pad0[0x99];
  u8 kind;
};

void BuildDebrisVerts(DebrisPartHeader *header, DebrisChunk *chunk,
                      DebrisMaterial *material, f32 time, NUMTX *matrix,
                      i32 particle_type, f32 unused_a, f32 unused_b,
                      f32 unused_c, f32 near_clip);

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleGroup)
// FUNCTION: LEGOBATMAN 0x006fb1e0
void FUN_006fb1e0(void *chunks, void *header_p, DdMaterial *material, f32 time,
                  NUMTX *matrix, i32 particle_type, f32 a, f32 b, f32 c,
                  f32 near_clip) {
  DebrisPartHeader *header = (DebrisPartHeader *)header_p;
  ParticleChunk *chunk;
  ParticleChunk *data;
  i32 count;
  i32 done;
  i32 command;
  ParticleChunk *next;
  if (header == NULL) {
    NuDebrisLastHeader = NULL;
    return;
  }
  if (material == NULL ||
      (material->kind == 0x97 && PCDeviceHardwareVertexProcessingPC < 2)) {
    return;
  }
  if (header != NuDebrisLastHeader) {
    NUCAMERA camera;
    VARIPTR *buffer;
    if (material->lighting != 2 || material->vertex_colour == 0) {
      material->lighting = 2;
      material->vertex_colour = 1;
      NuMtlUpdate((numtl_s *)material);
    }
    if (g_unk029dcd0c == NULL) {
      NuMtxCalcDebrisFaceOn(&NuRndr_DebrisMtx);
    } else {
      NuRndr_DebrisMtx = *g_unk029dcd0c;
    }
    GetUnk7162f0((Unk7162f0Block *)&camera);
    NuRndr_DebrisPlane.x = camera.mtx.m20;
    NuRndr_DebrisPlane.y = camera.mtx.m21;
    NuRndr_DebrisPlane.z = camera.mtx.m22;
    NuRndr_DebrisPlane.w =
        -(camera.mtx.m30 * camera.mtx.m20 + camera.mtx.m31 * camera.mtx.m21 +
          camera.mtx.m32 * camera.mtx.m22);
    header->last_render_time = time;
    (*(VARIPTR **)&NuDisplayListStreamCursor)->addr =
        ((*(VARIPTR **)&NuDisplayListStreamCursor)->addr + 15) & ~15;
    buffer = (*(VARIPTR **)&NuDisplayListStreamCursor);
    NuDebrisCurrentPacket = (DebrisPacket *)buffer->void_ptr;
    buffer->addr += sizeof(DebrisPacket);
    NuDebrisCurrentPacket->use_system_memory = NuDebrisUseSystemMemory;
    NuDebrisCurrentPacket->buffer_index = NuDebrisCurrentBufferIndex;
    NuDebrisCurrentPacket->first_vertex = (i32)NuDebrisCurrentVertexCount;
    NuDebrisCurrentPacket->material = material;
    NuDebrisCurrentPacket->vertex_count = 0;
    if (NuDebrisVertexData == NULL) {
      NudxFw_D3DBeginCriticalSection();
      FUN_005314f0(0, NuDebrisVertexBufferSize, (i32)&NuDebrisVertexData,
                   0x2000, NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
      NudxFw_D3DEndCriticalSection();
    }
    AddParticleGroupToDisplayList((PartPacket_s *)NuDebrisCurrentPacket);
    NuDebrisLastHeader = header;
  }
  done = 0;
  count = 0;
  chunk = (ParticleChunk *)chunks;
  data = (ParticleChunk *)chunks;
  while (done == 0) {
    command = (i8)chunk->command;
    next = chunk->next;
    switch (command) {
    case 0x4e:
      if (next != NULL) {
        BuildDebrisVerts(header, (DebrisChunk *)data,
                         (DebrisMaterial *)material, time, matrix,
                         particle_type, a, b, c, near_clip);
        data = next;
        chunk = next;
      }
      break;
    case 0x52:
      BuildDebrisVerts(header, (DebrisChunk *)data, (DebrisMaterial *)material,
                       time, matrix, particle_type, a, b, c, near_clip);
      done = 1;
      break;
    }
    count++;
    if (count > 0x100) {
      break;
    }
  }
}

struct DebrisVertex { // 0x18
  NUVEC position;
  u32 colour;
  f32 u;
  f32 v;
};

void NuRndrParticleSetRepeat(NUVEC *position);
// GLOBAL: LEGOBATMAN 0x029dcd20
extern unsigned int NuDebrisMaxVertexCount;

// GLOBAL: LEGOBATMAN 0x029dcd30
extern i32 NuDebrisFrameVertexCount;

i32 FUN_006ee460(void);

// FUNCTION: LEGOBATMAN 0x006f9d80
void BuildDebrisVerts(DebrisPartHeader *header, DebrisChunk *chunk,
                      DebrisMaterial *material, f32 time, NUMTX *matrix,
                      i32 particle_type, f32 unused_a, f32 unused_b,
                      f32 unused_c, f32 near_clip) {
  u32 emitted = 0;
  f32 u0;
  f32 v0;
  f32 u1;
  f32 v1;
  i32 i;
  if (material->kind == 0x97) {
    u0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    v0 = 0.0f;
  } else {
    u0 = header->u0;
    u1 = header->u1;
    v0 = header->v0;
    v1 = header->v1;
  }
  for (i = 0; i != 32; ++i) {
    DebrisParticle *particle = &chunk->particles[i];
    f32 age = time - particle->start_time;
    u32 frame_index = (u32)(age * particle->inverse_lifetime);
    if (frame_index < 63) {
      f32 fraction = age * particle->inverse_lifetime - (f32)frame_index;
      f32 distance;
      DebrisFrame *first = &header->frames[frame_index];
      NUVEC position;
      NUVEC rotated;
      NUVEC corners[4];
      NUVEC *corner;
      i32 count;
      u32 colour;
      u32 index;
      DebrisVertex *vertex;
      position.x = particle->position.x + particle->momentum.x * age;
      position.y = (f32)(particle->position.y + particle->momentum.y * age +
                         header->gravity * age * age * (f64)0.945f);
      position.z = particle->position.z + particle->momentum.z * age;
      rotated.x = position.x * matrix->m00 + position.y * matrix->m10 +
                  position.z * matrix->m20;
      rotated.y = position.x * matrix->m01 + position.y * matrix->m11 +
                  position.z * matrix->m21;
      rotated.z = position.x * matrix->m02 + position.y * matrix->m12 +
                  position.z * matrix->m22;
      NuRndr_DebrisMtx.m30 = rotated.x + matrix->m30;
      NuRndr_DebrisMtx.m31 = rotated.y + matrix->m31;
      NuRndr_DebrisMtx.m32 = rotated.z + matrix->m32;
      if (particle_type == 6 || particle_type == 7) {
        NuRndrParticleSetRepeat((NUVEC *)&NuRndr_DebrisMtx.m30);
      }
      distance = NuRndr_DebrisPlane.y * NuRndr_DebrisMtx.m31 +
                 NuRndr_DebrisPlane.x * NuRndr_DebrisMtx.m30 +
                 NuRndr_DebrisPlane.z * NuRndr_DebrisMtx.m32 +
                 NuRndr_DebrisPlane.w;
      if (distance < near_clip) {
        continue;
      }
      if (NuDebrisCurrentVertexCount + emitted + 6 > NuDebrisMaxVertexCount) {
        VARIPTR *buffer;
        DebrisPacket *packet;
        NuDebrisCurrentPacket->vertex_count += (i32)emitted;
        NuDebrisFrameVertexCount += emitted;
        emitted = 0;
        if (FUN_006ee460() == 0) {
          return;
        }
        ((VARIPTR *)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor))->addr =
            (((VARIPTR *)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor))
                 ->addr +
             15) &
            ~15;
        buffer = (VARIPTR *)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
        packet = (DebrisPacket *)buffer->void_ptr;
        packet->material = NuDebrisCurrentPacket->material;
        packet->use_system_memory = (u8)NuDebrisUseSystemMemory;
        packet->buffer_index = NuDebrisCurrentBufferIndex;
        packet->first_vertex = (i32)NuDebrisCurrentVertexCount;
        packet->vertex_count = 0;
        buffer->addr += sizeof(*packet);
        NuDebrisCurrentPacket = packet;
        AddParticleGroupToDisplayList((PartPacket_s *)packet);
      }
      corners[0].x = first[1].position.x * fraction +
                     first->position.x * (1.0f - fraction);
      corners[0].y = first[1].position.y * fraction +
                     first->position.y * (1.0f - fraction);
      corners[0].z = first[1].position.z * fraction +
                     first->position.z * (1.0f - fraction);
      corners[1].x =
          first[1].corner1.x * fraction + first->corner1.x * (1.0f - fraction);
      corners[1].y =
          first[1].corner1.y * fraction + first->corner1.y * (1.0f - fraction);
      corners[1].z =
          first[1].corner1.z * fraction + first->corner1.z * (1.0f - fraction);
      corners[2].x =
          first[1].corner2.x * fraction + first->corner2.x * (1.0f - fraction);
      corners[2].y =
          first[1].corner2.y * fraction + first->corner2.y * (1.0f - fraction);
      corners[2].z =
          first[1].corner2.z * fraction + first->corner2.z * (1.0f - fraction);
      corners[3].x = (corners[1].x - corners[2].x) + corners[0].x;
      corners[3].y = (corners[1].y - corners[2].y) + corners[0].y;
      corners[3].z = (corners[1].z - corners[2].z) + corners[0].z;
      corner = corners;
      for (count = 4; count != 0; --count) {
        NuVecMtxTransform(corner, corner, &NuRndr_DebrisMtx);
        ++corner;
      }
      colour = first->colour;
      index = NuDebrisCurrentVertexCount + emitted;
      NuDebrisVertexData[index].position = corners[0];
      NuDebrisVertexData[index].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex->u = u0;
      vertex->v = v1;
      NuDebrisVertexData[index + 1].position = corners[2];
      NuDebrisVertexData[index + 1].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[1].u = u1;
      vertex[1].v = v1;
      NuDebrisVertexData[index + 2].position = corners[1];
      NuDebrisVertexData[index + 2].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[2].u = u1;
      vertex[2].v = v0;
      NuDebrisVertexData[index + 3].position = corners[0];
      NuDebrisVertexData[index + 3].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[3].u = u0;
      vertex[3].v = v1;
      NuDebrisVertexData[index + 4].position = corners[1];
      NuDebrisVertexData[index + 4].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[4].u = u1;
      vertex[4].v = v0;
      NuDebrisVertexData[index + 5].position = corners[3];
      NuDebrisVertexData[index + 5].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[5].u = u0;
      vertex[5].v = v0;
      emitted += 6;
    }
  }
  NuDebrisCurrentPacket->vertex_count += (i32)emitted;
  NuDebrisCurrentVertexCount += emitted;
  NuDebrisFrameVertexCount += emitted;
}

extern unsigned int NuDebrisIdealDynamicVBSize;
// GLOBAL: LEGOBATMAN 0x029dcb08
extern unsigned int NuDebrisSystemBuffers[8];

void FUN_006ee350(void);

// FUNCTION: LEGOBATMAN 0x006f5a10
void NuInitDebrisRenderer(unsigned int *buffer, unsigned int buffer_end) {
  unsigned int size;
  unsigned int *p;
  NuDebrisMaxVertexCount = NuDebrisIdealDynamicVBSize / 24u;
  size = NuDebrisMaxVertexCount * 24u;
  NuDebrisVertexBufferSize = size;
  p = NuDebrisSystemBuffers;
  do {
    *p = *buffer;
    *buffer += size;
    p++;
  } while (p != NuDebrisSystemBuffers + 8);
  FUN_006ee350();
}

struct PartScene_s {
  u8 pad0[0x58];
  u8 *material_used[2];
  u8 pad1[0x74 - 0x60];
  u32 render_flags;
};

// FUNCTION: LEGOBATMAN 0x006f5a60
void AddParticleGroupToDisplayList(PartPacket_s *group) {
  PartList_s *list = group->material->display_list;
  Unk006f16d0Cursor *buffer;
  list->scene->render_flags |= 2;
  list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                            [list->material_id / 8] |=
      (u8)(1 << (list->material_id % 8));
  FUN_006f4d60(list, ((u8 *)&render_state));
  (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p +
              15) &
             ~15);
  buffer = (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
  list->mtl_last->next = buffer->p;
  list->items = buffer->p;
  buffer->p += 0x10;
  buffer->p[0] = 0x8d;
  buffer->p[1] = 1;
  *(u8 **)(buffer->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)buffer->p;
  buffer->p += 0x10;
  PcAppendItem((PcDlStream *)list, 0xa7, group);
}

struct PrimMtl {
  u8 pad0[0x3c];
  PartList_s *display_list; // 0x3c
  u8 pad40[0x74 - 0x40];
  u16 texture_id; // 0x74
  u8 pad76[0x99 - 0x76];
  u8 kind; // 0x99
};

struct PrimPacket { // 0x38
  u32 primitive_type;
  u8 pad4[0x14 - 4];
  u32 buffer_offset; // 0x14
  i32 vertex_count;  // 0x18
  u8 pad1c[0x24 - 0x1c];
  void *vertex_buffer; // 0x24
  u8 pad28[0x38 - 0x28];
};

extern i32 g_unk029dcd54;
struct InitMtl;
// GLOBAL: LEGOBATMAN 0x029edb64
extern InitMtl *g_defaultMtl29edb64;

struct DLCtx71ff40;
struct DLMtl71ff40;
void FUN_0071ff40(DLCtx71ff40 *ctx, DLMtl71ff40 *mtl);
// GLOBAL: LEGOBATMAN 0x029dcd3c
static i32 *g_unk029dcd3c = 0;

// GLOBAL: LEGOBATMAN 0x009a1a2c
static u32 g_unk009a1a2c = 10000;

// FUNCTION: LEGOBATMAN 0x006f5b20
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  PrimPacket *packet;
  if (g_unk029d1040 == 0) {
    g_unk029dcd54 = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_unk029d1040, 0x2000,
                 (Unk_VtObj2 *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    g_unk029dcd34 = (Unk029dcd34 **)&g_unk029d1040;
  }
  if (material == 0) {
    material = (*(PrimMtl **)&g_defaultMtl29edb64);
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_unk029dcc13 = 1;
  } else {
    g_unk029dcc13 = 0;
  }
  (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p +
              15) &
             ~15);
  list = material->display_list;
  primitive_buffer = (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    list = &PCDisplaySceneList.particles;
    FUN_0071ff40((DLCtx71ff40 *)list, (DLMtl71ff40 *)material);
  }
  render_state.global_id++;
  render_state.konst_id++;
  render_state.const_alpha = 0.0f;
  render_state.const_alpha_enabled = 0;
  render_state.const_tint_enabled = 0;
  render_state.konst_packet_cache = 0;
  FUN_006f4d60(list, ((u8 *)&render_state));
  (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p +
              15) &
             ~15);
  cursor = (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
  list->mtl_last->next = cursor->p;
  list->items = cursor->p;
  cursor->p += 0x10;
  cursor->p[0] = 0x8d;
  cursor->p[1] = 1;
  *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
  cursor->p += 0x10;
  packet = (PrimPacket *)primitive_buffer->p;
  primitive_buffer->p = (u8 *)(packet + 1);
  packet->primitive_type = primitive_type;
  g_unk029dcd3c = &packet->vertex_count;
  g_unk029dcd38 = 0;
  g_unk009a1a2c = primitive_type;
  packet->vertex_buffer = g_unk029d106c;
  packet->buffer_offset = g_unk029dcd54;
  list->items[0] = 0x93;
  list->items[1] = 3;
  *(void **)(list->items + 4) = packet;
  list->items += 0x10;
}

// GLOBAL: LEGOBATMAN 0x029de420
extern InitMtl *g_unk029de420;

// GLOBAL: LEGOBATMAN 0x009a1a30
extern DLMtx g_unk009a1a30;

struct DLVari {
  DLMtx *p;
};

void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing);

// FUNCTION: LEGOBATMAN 0x006f5cc0
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, PrimMtl *material,
                  DLMtx *world_matrix) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  void *transform;
  PrimPacket *packet;
  if (g_unk029d1040 == 0) {
    g_unk029dcd54 = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_unk029d1040, 0x2000,
                 (Unk_VtObj2 *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    g_unk029dcd34 = (Unk029dcd34 **)&g_unk029d1040;
  }
  if (material == 0) {
    material = (*(PrimMtl **)&g_unk029de420);
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_unk029dcc13 = 1;
  } else {
    g_unk029dcc13 = 0;
  }
  list = material->display_list;
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    Unk_006e40d0();
    list = (*(PrimMtl **)&g_unk029de420)->display_list;
  }
  FUN_006f4d60(list, ((u8 *)&render_state));
  (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p +
              15) &
             ~15);
  cursor = (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
  list->mtl_last->next = cursor->p;
  list->items = cursor->p;
  cursor->p += 0x20;
  cursor->p[0] = 0x8d;
  cursor->p[1] = 1;
  *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
  cursor->p += 0x10;
  (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)(*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor)->p +
              15) &
             ~15);
  primitive_buffer = (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor);
  if (world_matrix == 0) {
    world_matrix = &g_unk009a1a30;
  }
  transform = DisplayListCreateGeomTransformPS((DLVari *)primitive_buffer,
                                               world_matrix, 0, 0, 0);
  packet = (PrimPacket *)primitive_buffer->p;
  primitive_buffer->p = (u8 *)(packet + 1);
  packet->primitive_type = primitive_type;
  g_unk029dcd3c = &packet->vertex_count;
  packet->vertex_buffer = g_unk029d106c;
  packet->buffer_offset = g_unk029dcd54;
  list->items[0] = 0x8c;
  list->items[1] = 3;
  *(void **)(list->items + 4) = transform;
  list->items += 0x10;
  list->items[0] = 0x82;
  list->items[1] = 3;
  *(void **)(list->items + 4) = packet;
  list->items += 0x10;
}

// FUNCTION: LEGOBATMAN 0x006ee350
void FUN_006ee350(void) {
  NuDebrisUseSystemMemory = 0;
  NuDebrisCurrentBufferIndex = 0;
  NuDebrisCurrentVertexCount = 0;
  NuDebrisLastHeader = 0;
  NudxFw_D3DBeginCriticalSection();
  for (void **p = ((void **)NuDebrisVertexBuffers);
       p != ((void **)NuDebrisVertexBuffers) + 4; p++) {
    PCDeviceCreateVertexBuffer(NuDebrisVertexBufferSize, 0x208, 0, 0, p);
  }
  FUN_005314f0(0, NuDebrisVertexBufferSize, (i32)(i32 *)&NuDebrisVertexData,
               0x2000,
               (Unk_VtObj2 *)((
                   (void **)NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]));
  NudxFw_D3DEndCriticalSection();
}

// FUNCTION: LEGOBATMAN 0x006ee3d0
void NuRndrReleaseTextures(void) {
  for (void **p = ((void **)NuDebrisVertexBuffers);
       p != ((void **)NuDebrisVertexBuffers) + 4; p++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture(p);
    NudxFw_D3DEndCriticalSection();
  }
}

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);

// FUNCTION: LEGOBATMAN 0x006ee400
void Unk_ResetRndrState(void) {
  if (NuDebrisCurrentBufferIndex == 0 && (*(i32 *)&NuDebrisVertexData) != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520(
        (Unk_VtObj *)((void **)NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]);
    NudxFw_D3DEndCriticalSection();
  }
  (*(i32 *)&NuDebrisVertexData) = 0;
  NuDebrisUseSystemMemory = 0;
  NuDebrisCurrentBufferIndex = 0;
  NuDebrisCurrentVertexCount = 0;
  NuDebrisLastHeader = 0;
  NuDebrisFrameVertexCount = 0;
}

// FUNCTION: LEGOBATMAN 0x006ee460
i32 FUN_006ee460(void) {
  i32 flag = NuDebrisCurrentBufferIndex;
  u32 idx;
  if (flag == 0 && (*(i32 *)&NuDebrisVertexData) != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520(
        (Unk_VtObj *)((void **)NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]);
    NudxFw_D3DEndCriticalSection();
    flag = NuDebrisCurrentBufferIndex;
  }
  if (flag != 0) {
    idx = NuDebrisUseSystemMemory + 1;
    if (idx >= 8) {
      Unk_006e40d0();
      return 0;
    }
    idx &= 7;
  } else {
    idx = NuDebrisUseSystemMemory + 1;
    if (idx >= 4) {
      flag = 1;
      idx = 0;
      NuDebrisCurrentBufferIndex = flag;
    } else {
      idx &= 3;
    }
  }
  NuDebrisUseSystemMemory = idx;
  NuDebrisCurrentVertexCount = 0;
  if (flag != 0) {
    (*(i32 *)&NuDebrisVertexData) = NuDebrisSystemBuffers[idx];
    return 1;
  }
  NudxFw_D3DBeginCriticalSection();
  FUN_005314f0(0, NuDebrisVertexBufferSize, (i32)(i32 *)&NuDebrisVertexData,
               0x2000,
               (Unk_VtObj2 *)((
                   (void **)NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]));
  NudxFw_D3DEndCriticalSection();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ee540
void Unk_SetGlobal_006ee540(i32 value) { (*(i32 *)&g_unk029dcd0c) = value; }

struct PC_DL_DEBRIS_DRAW_PACKET {
  u8 buffer_index;
  i32 use_system_buffer;
  u32 first_vertex;
  u32 vertex_count;
};

// FUNCTION: LEGOBATMAN 0x006ee550
void NuDisplayListDrawDebris(void *arg) {
  PC_DL_DEBRIS_DRAW_PACKET *packet = (PC_DL_DEBRIS_DRAW_PACKET *)arg;
  if (packet->vertex_count == 0) {
    return;
  }
  if (packet->use_system_buffer != 0) {
    const void *vertices = (u8 *)NuDebrisSystemBuffers[packet->buffer_index] +
                           packet->first_vertex * 24;
    PCDeviceDrawPrimitiveUPPc(4, packet->vertex_count / 3u, vertices, 24);
  } else {
    PCDeviceSetStreamSource(
        0, (void *)((void **)NuDebrisVertexBuffers)[packet->buffer_index], 0,
        24);
    PCDeviceDrawPrimitive(4, packet->first_vertex, packet->vertex_count / 3u);
  }
}

// FUNCTION: LEGOBATMAN 0x006ee5c0
debris_particle_chunk_s *CreateDmaParticleSet(void *memory, i32 *size) {
  u8 *cursor = (u8 *)memory;
  u8 *start = cursor;
  debris_particle_chunk_s *chunk = (debris_particle_chunk_s *)cursor;
  DEBRISPARTICLE *particle;
  i32 i;
  chunk->command = 0x52;
  chunk->next = NULL;
  cursor += 0x10;
  ((u32 *)cursor)[1] = 0;
  ((u32 *)cursor)[2] = 0;
  ((u32 *)cursor)[3] = 0;
  ((u32 *)cursor)[4] = 0;
  cursor += 0x10;
  for (i = 0; i < 32; ++i) {
    particle = (DEBRISPARTICLE *)cursor;
    particle->position.x = 1.0f;
    particle->position.y = 2.0f;
    particle->position.z = 3.0f;
    particle->momentum.x = 4.0f;
    particle->momentum.y = 5.0f;
    particle->momentum.z = 6.0f;
    particle->start_time = -1.0f;
    particle->inverse_lifetime = 128.0f;
    cursor += sizeof(DEBRISPARTICLE);
  }
  *(u32 *)cursor = 0;
  cursor += sizeof(u32);
  *size = cursor - start;
  return (debris_particle_chunk_s *)start;
}

// FUNCTION: LEGOBATMAN 0x006ee670
debris_particle_chunk_s *CreateDmaParticleSetGlass(void *memory, i32 *size) {
  return CreateDmaParticleSet(memory, size);
}

// FUNCTION: LEGOBATMAN 0x006ee680
// from saga-pc nu2api/nu3d_pc_includes.cpp
debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size) {
  u8 *cursor = (u8 *)(((u32)memory + 0xf) & ~0xf);
  u8 *start = cursor;
  debris_part_header_s *header = (debris_part_header_s *)cursor;
  cursor = (u8 *)&header->frames[64];
  *size = cursor - start;
  return (debris_part_header_s *)start;
}

// FUNCTION: LEGOBATMAN 0x006ee6a0
// from saga-pc nu2api/nu3d_pc_includes.cpp
void LinkDmaParticalSets(debris_particle_chunk_s **chunks, i32 count) {
  debris_particle_chunk_s *chunk = chunks[count - 1];
  i32 i;
  chunk->command = 0x52;
  chunk->next = NULL;
  for (i = count - 2; i >= 0; --i) {
    chunk = chunks[i];
    chunk->command = 0x4e;
    chunk->next = chunks[i + 1];
  }
}

extern NUVEC NuRndrDebBase;
extern NUVEC NuRndrDebRange;

// FUNCTION: LEGOBATMAN 0x006ee6e0
void NuRndrParticleSetRepeat(NUVEC *position) {
  NUVEC repeat;
  repeat.x = (position->x - NuRndrDebBase.x) / NuRndrDebRange.x;
  repeat.y = (position->y - NuRndrDebBase.y) / NuRndrDebRange.y;
  repeat.z = (position->z - NuRndrDebBase.z) / NuRndrDebRange.z;
  repeat.x -= (f32)((i32)(repeat.x + 65536.0) - 65536);
  repeat.y -= (f32)((i32)(repeat.y + 65536.0) - 65536);
  repeat.z -= (f32)((i32)(repeat.z + 65536.0) - 65536);
  position->x = NuRndrDebBase.x + repeat.x * NuRndrDebRange.x;
  position->y = NuRndrDebBase.y + repeat.y * NuRndrDebRange.y;
  position->z = NuRndrDebBase.z + repeat.z * NuRndrDebRange.z;
}

struct PC_PARTICLE_SHAPE_KEY {
  NUVEC position;
  NUVEC texture_offset;
  NUVEC extent;
  u32 unk24;
};
struct PC_PARTICLE_SHAPE {
  char unk00[0x10];
  f32 gravity;
  char unk14[0x38];
  PC_PARTICLE_SHAPE_KEY keys[64];
};
struct PC_PARTICLE_LAUNCH {
  NUVEC position;
  f32 start_time;
  NUVEC velocity;
  f32 key_rate;
};
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleDraw)
// FUNCTION: LEGOBATMAN 0x006ee7d0
void NuRndrParticleDraw(i32 unused0, PC_PARTICLE_SHAPE *shape,
                        PC_PARTICLE_LAUNCH *launches, f32 time, NUMTX *matrix,
                        i32 unused1, f32 plane_limit, i32 type) {
  PC_PARTICLE_LAUNCH *launch = &launches[1];
  PC_PARTICLE_SHAPE_KEY *frames = shape->keys;
  i32 count = 32;
  for (i32 i = 0; i != count; i++, ++launch) {
    f32 age = time - launch->start_time;
    u32 key = (u32)(age * launch->key_rate);
    if (key < 0x3f) {
      f32 blend = age * launch->key_rate - key;
      PC_PARTICLE_SHAPE_KEY *first = &frames[key];
      NUVEC position;
      NUVEC rotated;
      position.x = launch->velocity.x * age + launch->position.x;
      position.y = launch->velocity.y * age + launch->position.y +
                   shape->gravity * age * age * 0.945f;
      position.z = launch->velocity.z * age + launch->position.z;
      rotated.x = matrix->m00 * position.x + matrix->m10 * position.y +
                  matrix->m20 * position.z;
      rotated.y = matrix->m01 * position.x + matrix->m11 * position.y +
                  matrix->m21 * position.z;
      rotated.z = matrix->m02 * position.x + matrix->m12 * position.y +
                  matrix->m22 * position.z;
      NuRndr_DebrisMtx.m30 = matrix->m30 + rotated.x;
      NuRndr_DebrisMtx.m31 = matrix->m31 + rotated.y;
      NuRndr_DebrisMtx.m32 = matrix->m32 + rotated.z;
      if (type == 6 || type == 7) {
        NuRndrParticleSetRepeat((NUVEC *)&NuRndr_DebrisMtx.m30);
      }
      f32 distance = NuRndr_DebrisPlane.y * NuRndr_DebrisMtx.m31 +
                     NuRndr_DebrisPlane.x * NuRndr_DebrisMtx.m30 +
                     NuRndr_DebrisPlane.z * NuRndr_DebrisMtx.m32 +
                     NuRndr_DebrisPlane.w;
      if (distance < plane_limit) {
        continue;
      }
      NUVEC offset;
      NUVEC extent;
      NUVEC texture_offset;
      offset.x =
          first[1].position.x * blend + first->position.x * (1.0f - blend);
      offset.y =
          first[1].position.y * blend + first->position.y * (1.0f - blend);
      offset.z =
          first[1].position.z * blend + first->position.z * (1.0f - blend);
      extent.x = first[1].extent.x * blend + first->extent.x * (1.0f - blend);
      extent.y = first[1].extent.y * blend + first->extent.y * (1.0f - blend);
      extent.z = first[1].extent.z * blend + first->extent.z * (1.0f - blend);
      texture_offset.x = first[1].texture_offset.x * blend +
                         first->texture_offset.x * (1.0f - blend);
      texture_offset.y = first[1].texture_offset.y * blend +
                         first->texture_offset.y * (1.0f - blend);
      texture_offset.z = first[1].texture_offset.z * blend +
                         first->texture_offset.z * (1.0f - blend);
      NuVecMtxTransform(&offset, &offset, &NuRndr_DebrisMtx);
      NuVecMtxTransform(&extent, &extent, &NuRndr_DebrisMtx);
      NuVecMtxTransform(&texture_offset, &texture_offset, &NuRndr_DebrisMtx);
    }
  }
}

struct DEBRIS_KEY {
  f32 time;
  f32 value;
};
struct DEBRIS_COLOUR_KEY {
  f32 time;
  u8 red, green, blue, pad;
};
typedef struct debris_info_s DEBRIS_INFO;
struct debris_info_s {
  u8 fields_000[0xa0];
  f32 gravity;                       // 0x0a0
  u8 fields_0a4[0xb0 - 0xa4];        // 0x0a4
  f32 jib_x_frequency;               // 0x0b0
  f32 jib_x_amplitude;               // 0x0b4
  f32 jib_y_frequency;               // 0x0b8
  f32 jib_y_amplitude;               // 0x0bc
  DEBRIS_COLOUR_KEY colour_keys[8];  // 0x0c0
  DEBRIS_KEY alpha_keys[8];          // 0x100
  u8 fields_140[0x150 - 0x140];      // 0x140
  DEBRIS_KEY height_keys[8];         // 0x150
  DEBRIS_KEY width_keys[8];          // 0x190
  u8 fields_1d0[0x1d8 - 0x1d0];      // 0x1d0
  DEBRIS_KEY rotation_keys[8];       // 0x1d8
  u8 fields_218[0x298 - 0x218];      // 0x218
  f32 texture_u0;                    // 0x298
  f32 texture_v0;                    // 0x29c
  f32 texture_u1;                    // 0x2a0
  f32 texture_v1;                    // 0x2a4
  debris_part_header_s *native_data; // 0x2a8
};
// GLOBAL: LEGOBATMAN 0x00a28cac
extern debris_part_header_s **DmaDebTypes;
// GLOBAL: LEGOBATMAN 0x0095ded8
extern i32 EDPP_MAX_DMADEBTYPES;
// GLOBAL: LEGOBATMAN 0x009eaeec
extern i32 freeDmaDebType;

// from saga-pc nu2api/nu3d_pc_includes.cpp (GenericDebinfoDmaTypeUpdate)
// FUNCTION: LEGOBATMAN 0x006eea60
void FUN_006eea60(DEBRIS_INFO *effect) {
  if (effect->native_data == NULL) {
    if (freeDmaDebType >= EDPP_MAX_DMADEBTYPES) {
      Unk_006e40e0();
      return;
    }
    effect->native_data = DmaDebTypes[freeDmaDebType++];
  }

  debris_part_header_s *header = effect->native_data;
  header->gravity = effect->gravity;
  header->texture_u0 =
      (f32)((u32)effect->texture_u0 & 0x1ff) * (f64)(1.0f / 255.0f);
  header->texture_v0 =
      (f32)((u32)effect->texture_v0 & 0x1ff) * (f64)(1.0f / 255.0f);
  header->texture_u1 =
      (f32)((u32)effect->texture_u1 & 0x1ff) * (f64)(1.0f / 255.0f);
  header->texture_v1 =
      (f32)((u32)effect->texture_v1 & 0x1ff) * (f64)(1.0f / 255.0f);

  f32 width;
  f32 height;
  f32 rotation;
  f32 alpha;
  f32 red;
  f32 green;
  f32 blue;
  f32 time;
  f32 duration;
  f32 elapsed;
  f32 wave_x;
  f32 wave_y;
  f32 position_x;
  f32 position_y;
  f32 texture_x;
  f32 texture_y;
  f32 edge_x;
  f32 edge_y;
  i32 i;
  for (i32 frame_index = 0; frame_index < 64; ++frame_index) {
    rotation = height = width = 0.0f;
    red = green = blue = alpha = 0.0f;
    time = (f32)frame_index / 64.0f;
    for (i = 0; i < 7; ++i) {
      if (effect->height_keys[i].time <= time &&
          time <= effect->height_keys[i + 1].time) {
        duration =
            effect->height_keys[i + 1].time - effect->height_keys[i].time;
        elapsed = time - effect->height_keys[i].time;
        if (elapsed == 0.0f) {
          height = effect->height_keys[i].value;
        } else {
          height =
              effect->height_keys[i].value + (effect->height_keys[i + 1].value -
                                              effect->height_keys[i].value) *
                                                 (elapsed / duration);
        }
        break;
      }
    }
    for (i = 0; i < 7; ++i) {
      if (effect->width_keys[i].time <= time &&
          time <= effect->width_keys[i + 1].time) {
        duration = effect->width_keys[i + 1].time - effect->width_keys[i].time;
        elapsed = time - effect->width_keys[i].time;
        if (elapsed == 0.0f) {
          width = effect->width_keys[i].value;
        } else {
          width =
              effect->width_keys[i].value +
              (effect->width_keys[i + 1].value - effect->width_keys[i].value) *
                  (elapsed / duration);
        }
        break;
      }
    }
    for (i = 0; i < 7; ++i) {
      if (effect->rotation_keys[i].time <= time &&
          time <= effect->rotation_keys[i + 1].time) {
        duration =
            effect->rotation_keys[i + 1].time - effect->rotation_keys[i].time;
        elapsed = time - effect->rotation_keys[i].time;
        if (elapsed == 0.0f) {
          rotation = effect->rotation_keys[i].value;
        } else {
          rotation = effect->rotation_keys[i].value +
                     (effect->rotation_keys[i + 1].value -
                      effect->rotation_keys[i].value) *
                         (elapsed / duration);
        }
        break;
      }
    }
    wave_x = NuSinApprox((i32)(effect->jib_x_frequency * time * 65536.0)) *
             effect->jib_x_amplitude;
    wave_y = NuSinApprox((i32)(effect->jib_y_frequency * time * 65536.0)) *
             effect->jib_y_amplitude;
    DEBRIS_PARTICLE_FRAME *frame = &effect->native_data->frames[frame_index];
    rotation -= 16384.0;
    f32 cosine = NuCosApprox((i32)rotation);
    f64 width_cosine = (width * 0.25) * cosine;
    f32 sine = NuSinApprox((i32)rotation);
    position_x = wave_x - ((height * 0.25) * sine + width_cosine);
    position_y = (width * 0.25) * sine - (height * 0.25) * cosine + wave_y;
    texture_x = width_cosine - (height * 0.25) * sine + wave_x;
    texture_y = wave_y - ((width * 0.25) * sine + (height * 0.25) * cosine);
    edge_x = (height * 0.5) * sine;
    edge_y = (height * 0.5) * cosine;
    frame->position.x = texture_x * (1.0 / 2048.0);
    frame->position.y = texture_y * (1.0 / 2048.0);
    frame->position.z = 0.0f;
    frame->texture_offset.x = position_x * (1.0 / 2048.0);
    frame->texture_offset.y = position_y * (1.0 / 2048.0);
    frame->texture_offset.z = 0.0f;
    frame->extent.x = (position_x + edge_x) * (1.0 / 2048.0);
    frame->extent.y = (position_y + edge_y) * (1.0 / 2048.0);
    frame->extent.z = 0.0f;
    for (i = 0; i < 7; ++i) {
      if (effect->colour_keys[i].time <= time &&
          time <= effect->colour_keys[i + 1].time) {
        duration =
            effect->colour_keys[i + 1].time - effect->colour_keys[i].time;
        elapsed = time - effect->colour_keys[i].time;
        if (elapsed == 0.0f) {
          red = effect->colour_keys[i].red;
          green = effect->colour_keys[i].green;
          blue = effect->colour_keys[i].blue;
        } else {
          red = effect->colour_keys[i].red +
                (effect->colour_keys[i + 1].red - effect->colour_keys[i].red) *
                    (elapsed / duration);
          green =
              effect->colour_keys[i].green + (effect->colour_keys[i + 1].green -
                                              effect->colour_keys[i].green) *
                                                 (elapsed / duration);
          blue =
              effect->colour_keys[i].blue +
              (effect->colour_keys[i + 1].blue - effect->colour_keys[i].blue) *
                  (elapsed / duration);
        }
        break;
      }
    }
    for (i = 0; i < 7; ++i) {
      if (effect->alpha_keys[i].time <= time &&
          time <= effect->alpha_keys[i + 1].time) {
        duration = effect->alpha_keys[i + 1].time - effect->alpha_keys[i].time;
        elapsed = time - effect->alpha_keys[i].time;
        alpha = elapsed == 0.0f ? effect->alpha_keys[i].value
                                : effect->alpha_keys[i].value +
                                      (effect->alpha_keys[i + 1].value -
                                       effect->alpha_keys[i].value) *
                                          (elapsed / duration);
        break;
      }
    }
    alpha += alpha;
    alpha = alpha < 255.0 ? alpha : 255.0f;
    frame->colour =
        ((((u32)alpha << 8 | (u32)red) << 8 | (u32)green) << 8) | (u32)blue;
  }
}

extern void *g_unk029d106c;
extern struct Unk029dcd34 **g_unk029dcd34;

// FUNCTION: LEGOBATMAN 0x006ef190
void Unk_006ef190(void) {
  if (g_unk029d1040 == 0) {
    g_unk029dcd54 = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_unk029d1040, 0x2000,
                 (Unk_VtObj2 *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    (*(i32 **)&g_unk029dcd34) = &g_unk029d1040;
  }
}

// FUNCTION: LEGOBATMAN 0x006ef1e0
void Unk_006ef1e0(void) {
  if (g_unk029d1040 != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    g_unk029d1040 = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x009a195c
extern f32 g_unk009a195c;
// GLOBAL: LEGOBATMAN 0x009a1960
extern i32 g_unk009a1960;
// GLOBAL: LEGOBATMAN 0x009a1964
extern i32 DwaWeightCapacity;
// GLOBAL: LEGOBATMAN 0x009a1968
extern i32 DwaPointerCapacity;
// GLOBAL: LEGOBATMAN 0x009a196c
extern i32 DwaBlockCapacity;
// GLOBAL: LEGOBATMAN 0x009a1970
extern i32 g_dwa_limit;
// GLOBAL: LEGOBATMAN 0x009a1974
extern i32 g_dwa_count;
// GLOBAL: LEGOBATMAN 0x009a1978
extern i32 DwaEnabled;
// GLOBAL: LEGOBATMAN 0x009a19ac
extern i32 DwaStreamCapacity;
// GLOBAL: LEGOBATMAN 0x009a19d4
extern f32 NuRndrFxHeight;
// GLOBAL: LEGOBATMAN 0x009a19d8
extern f32 NuRndrFxPreviousHeight;
// GLOBAL: LEGOBATMAN 0x009a19dc
extern i32 g_unk009a19dc;
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RPV_PREFIX RenderPostViewportPrefix;
// GLOBAL: LEGOBATMAN 0x00b05f88
extern i32 g_unk00b05f88;
// GLOBAL: LEGOBATMAN 0x00b05ff0
extern void *g_unk00b05ff0;
// GLOBAL: LEGOBATMAN 0x00b05ff8
extern void *g_unk00b05ff8;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[4];
// GLOBAL: LEGOBATMAN 0x00b06000
extern u32 clip_outcode_workspace_prefix[8];
// GLOBAL: LEGOBATMAN 0x00b06080
extern void *g_dwa_pool[2048];
// GLOBAL: LEGOBATMAN 0x00b097c0
extern f32 g_unk00b097c0;
// GLOBAL: LEGOBATMAN 0x00b097c8
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x00b09808
extern i32 PCDeviceSamplerInvalidation[16][2];
// GLOBAL: LEGOBATMAN 0x00b09888
extern void *g_unk00b09888;
// GLOBAL: LEGOBATMAN 0x00b09890
extern u8 g_unk00b09890[512];
// GLOBAL: LEGOBATMAN 0x00b09a90
extern u8 g_unk00b09a90[8192];
// GLOBAL: LEGOBATMAN 0x00b0bab0
extern f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[16];
// GLOBAL: LEGOBATMAN 0x00b0baf8
extern f32 g_unk00b0baf8;
// GLOBAL: LEGOBATMAN 0x00b0bb00
extern RENDERER_CLEAR_RECORD RendererClearRecords[32];
// GLOBAL: LEGOBATMAN 0x00b102c8
extern NUGLOBALRNDRSTATE render_state;
// GLOBAL: LEGOBATMAN 0x00b105a8
extern PC_EFFECT_SURFACE *PcSurfaceRegistry[256];
// GLOBAL: LEGOBATMAN 0x00b109c0
extern nuvec4_s g_rndr_b109c0;
// GLOBAL: LEGOBATMAN 0x00b10a10
extern RndrTexState006ec890 *g_rndr_tex_state_last;
// Vertex shader constants: four blocks of three vectors, cleared and set as
// one array.
// GLOBAL: LEGOBATMAN 0x00b10a18
extern i32 dat_00b10a18[4][12];
// GLOBAL: LEGOBATMAN 0x00b111d8
extern DebrisPlane NuRndr_DebrisPlane;
// GLOBAL: LEGOBATMAN 0x00b1ba78
extern i32 NuQFntScanY;
// GLOBAL: LEGOBATMAN 0x00b1ba7c
extern RndrMatView *g_rndr_mat_b1ba7c;
// GLOBAL: LEGOBATMAN 0x00b1bf68
extern VARIPTR g_stream_b1bf68;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
extern f32 g_unk00b1bf6c;
// GLOBAL: LEGOBATMAN 0x00b1bf70
extern char g_dwa_block_pool[7506528];
// GLOBAL: LEGOBATMAN 0x012449d0
extern char g_unk012449d0[24309152];
// GLOBAL: LEGOBATMAN 0x02973770
extern char DwaBlockTable[0x400];
// GLOBAL: LEGOBATMAN 0x02993f74
extern u8 g_unk02993f74;
// GLOBAL: LEGOBATMAN 0x02993f78
extern u32 g_stream_used_2993f78;
// GLOBAL: LEGOBATMAN 0x02993f80
extern u8 NuPortalVisibilityBits[632];
// GLOBAL: LEGOBATMAN 0x02995e00
extern NUMTX clip_test_mtx;
// GLOBAL: LEGOBATMAN 0x02995e4c
extern f32 g_unk02995e4c;
// GLOBAL: LEGOBATMAN 0x029960d0
extern NUMTX RndrStateTransform;
// GLOBAL: LEGOBATMAN 0x02996110
extern RndrTexState006ec890 *g_rndr_tex_state_cur;
// GLOBAL: LEGOBATMAN 0x02996158
extern Unk_VtObj2 *NuDebrisVertexBuffers[260];
// GLOBAL: LEGOBATMAN 0x0299656c
extern u8 g_unk0299656c[32];
// GLOBAL: LEGOBATMAN 0x0299658c
extern u32 g_rndr_299658c;
// GLOBAL: LEGOBATMAN 0x02996590
extern u32 NuRndrFxColour;
// GLOBAL: LEGOBATMAN 0x02996598
extern void *g_unk02996598;
// GLOBAL: LEGOBATMAN 0x0299659c
extern "C" extern NUVEC4 PcGeometryDistanceOrigin;
// GLOBAL: LEGOBATMAN 0x029965ac
extern u32 g_unk029965ac;
// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x029be638
extern NUVEC4 g_unk029be638[32];
// GLOBAL: LEGOBATMAN 0x029d1040
extern i32 g_unk029d1040;
// GLOBAL: LEGOBATMAN 0x029d1048
extern char *g_nuScreenDumpName;
// GLOBAL: LEGOBATMAN 0x029d104c
extern i32 g_nuScreenDumpIndex;
// GLOBAL: LEGOBATMAN 0x029d1050
extern i32 g_nuScreenDumpUnk029d1050;
// GLOBAL: LEGOBATMAN 0x029d1054
extern i32 g_nuScreenDumpUnk029d1054;
// GLOBAL: LEGOBATMAN 0x029d1060
extern u32 g_stream_max_used_29d1060;
// GLOBAL: LEGOBATMAN 0x029d1064
extern void *g_unk029d1064;
// GLOBAL: LEGOBATMAN 0x029d106c
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029d1070
extern i32 NuQFntScanX;
// GLOBAL: LEGOBATMAN 0x029d1078
extern u8 g_unk029d1078[512];
// GLOBAL: LEGOBATMAN 0x029d1278
extern f32 g_unk029d1278;
// GLOBAL: LEGOBATMAN 0x029dcac4
extern int g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029dcac8
extern numtx_s g_rndr_mtx_29dcac8;
// GLOBAL: LEGOBATMAN 0x029dcb08
extern unsigned int NuDebrisSystemBuffers[8];
// GLOBAL: LEGOBATMAN 0x029dcb28
extern u32 g_unk029dcb28[32];
// GLOBAL: LEGOBATMAN 0x029dcba8
extern void *g_unk029dcba8;
// GLOBAL: LEGOBATMAN 0x029dcbb8
extern i32 g_unk029dcbb8;
// GLOBAL: LEGOBATMAN 0x029dcbd4
extern int g_nutex_029dcbd4;
// GLOBAL: LEGOBATMAN 0x029dcbd8
extern i32 g_unk029dcbd8;
// GLOBAL: LEGOBATMAN 0x029dcbdc
extern int g_nutex_029dcbdc;
// GLOBAL: LEGOBATMAN 0x029dcbe4
extern i32 g_nutex_029dcbe4;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006effa0Dev *g_rndr_29dcbf4;
// GLOBAL: LEGOBATMAN 0x029dcc11
extern char g_nuScreenDumpPending;
// GLOBAL: LEGOBATMAN 0x029dcc12
extern u8 g_unk029dcc12;
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029dcc14
extern i32 g_unk029dcc14;
// GLOBAL: LEGOBATMAN 0x029dcc18
extern i32 g_unk029dcc18;
// GLOBAL: LEGOBATMAN 0x029dcc1c
extern u32 g_unk029dcc1c;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029dcc2c
extern i32 g_unk029dcc2c;
// GLOBAL: LEGOBATMAN 0x029dcc34
extern RndrV3 g_rndr_29dcc34;
// GLOBAL: LEGOBATMAN 0x029dcc40
extern void *g_unk029dcc40;
// GLOBAL: LEGOBATMAN 0x029dcc50
extern i32 g_unk029dcc50;
// GLOBAL: LEGOBATMAN 0x029dcc54
extern i32 g_stream_29dcc54;
// GLOBAL: LEGOBATMAN 0x029dcc58
extern i32 g_stream_29dcc58;
// GLOBAL: LEGOBATMAN 0x029dcc5c
extern i32 g_rndr_29dcc5c;
// GLOBAL: LEGOBATMAN 0x029dcc60
extern i32 g_rndr_size_c;
// GLOBAL: LEGOBATMAN 0x029dcc64
extern i32 g_rndr_size_8;
// GLOBAL: LEGOBATMAN 0x029dcc68
extern i32 DwaBlockCount;
// GLOBAL: LEGOBATMAN 0x029dcc70
extern i32 g_rndr_29dcc70;
// GLOBAL: LEGOBATMAN 0x029dcc74
extern i32 g_rndr_29dcc74;
// GLOBAL: LEGOBATMAN 0x029dcc9c
extern i32 g_unk029dcc9c;
// GLOBAL: LEGOBATMAN 0x029dcca0
extern i32 g_unk029dcca0;
// GLOBAL: LEGOBATMAN 0x029dccb4
extern i32 PCFogEnabled;
// GLOBAL: LEGOBATMAN 0x029dccb8
extern i32 g_unk029dccb8;
// GLOBAL: LEGOBATMAN 0x029dccf0
extern f32 NuRndrFxHeightOverride;
// GLOBAL: LEGOBATMAN 0x029dccf4
extern void *g_unk029dccf4;
// GLOBAL: LEGOBATMAN 0x029dccf8
extern i32 g_unk029dccf8;
// GLOBAL: LEGOBATMAN 0x029dcd04
extern void *g_unk029dcd04;
// GLOBAL: LEGOBATMAN 0x029dcd0c
extern NUMTX *g_unk029dcd0c;
// GLOBAL: LEGOBATMAN 0x029dcd1c
extern i32 NuDebrisVertexBufferSize;

// GLOBAL: LEGOBATMAN 0x009a195c
f32 g_unk009a195c = -1.0f;
// GLOBAL: LEGOBATMAN 0x009a1960
i32 g_unk009a1960 = 1;
// GLOBAL: LEGOBATMAN 0x009a1964
i32 DwaWeightCapacity = 16384;
// GLOBAL: LEGOBATMAN 0x009a1968
i32 DwaPointerCapacity = 16384;
// GLOBAL: LEGOBATMAN 0x009a196c
i32 DwaBlockCapacity = 8192;
// GLOBAL: LEGOBATMAN 0x009a1970
i32 g_dwa_limit = 61184;
// GLOBAL: LEGOBATMAN 0x009a1974
i32 g_dwa_count = 2048;
// GLOBAL: LEGOBATMAN 0x009a1978
i32 DwaEnabled = 1;
// GLOBAL: LEGOBATMAN 0x009a19ac
i32 DwaStreamCapacity = 8192;
// GLOBAL: LEGOBATMAN 0x009a19d4
f32 NuRndrFxHeight = -10000.0f;
// GLOBAL: LEGOBATMAN 0x009a19d8
f32 NuRndrFxPreviousHeight = -10000.0f;
// GLOBAL: LEGOBATMAN 0x009a19dc
i32 g_unk009a19dc = 1;
// GLOBAL: LEGOBATMAN 0x009a19e8
RPV_PREFIX RenderPostViewportPrefix = {
    0.0f,
    0.0f,
    6.4e+02f,
    224.0f,
    0.0f,
    0.0f,
    6.4e+02f,
    224.0f,
    1.0f,
    1.0f,
    0.0f,
    0.0f,
    {1.0f, 1.0f, 0.0f, 0.0f},
};
// GLOBAL: LEGOBATMAN 0x00b05f88
i32 g_unk00b05f88 = 0;
// GLOBAL: LEGOBATMAN 0x00b05ff0
void *g_unk00b05ff0 = 0;
// GLOBAL: LEGOBATMAN 0x00b05ff8
void *g_unk00b05ff8 = 0;
// GLOBAL: LEGOBATMAN 0x00b05ffc
char g_unk00b05ffc[4] = {0};
// GLOBAL: LEGOBATMAN 0x00b06000
__declspec(align(16)) u32 clip_outcode_workspace_prefix[8] = {0};
// GLOBAL: LEGOBATMAN 0x00b06080
void *g_dwa_pool[2048] = {0};
// GLOBAL: LEGOBATMAN 0x00b097c0
f32 g_unk00b097c0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00b097c8
NUMTX NuRndr_DebrisMtx = {0};
// GLOBAL: LEGOBATMAN 0x00b09808
i32 PCDeviceSamplerInvalidation[16][2] = {0};
// GLOBAL: LEGOBATMAN 0x00b09888
void *g_unk00b09888 = 0;
// GLOBAL: LEGOBATMAN 0x00b0988c
IDirect3DTexture9 *g_permTexture2d = 0;
// GLOBAL: LEGOBATMAN 0x00b09890
u8 g_unk00b09890[512] = {0};
// GLOBAL: LEGOBATMAN 0x00b09a90
u8 g_unk00b09a90[8192] = {0};
// GLOBAL: LEGOBATMAN 0x00b0ba90
D3DVIEWPORT9 g_nutex_viewport = {0};
// GLOBAL: LEGOBATMAN 0x00b0bab0
f32 g_unk00b0bab0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00b0bab8
i32 g_unk00b0bab8[16] = {0};
// GLOBAL: LEGOBATMAN 0x00b0baf8
f32 g_unk00b0baf8 = 0.0f;
// GLOBAL: LEGOBATMAN 0x00b0bb00
RENDERER_CLEAR_RECORD RendererClearRecords[32] = {0};
// GLOBAL: LEGOBATMAN 0x00b102c8
NUGLOBALRNDRSTATE render_state = {0};
// GLOBAL: LEGOBATMAN 0x00b105a8
PC_EFFECT_SURFACE *PcSurfaceRegistry[256] = {0};
// GLOBAL: LEGOBATMAN 0x00b109c0
__declspec(align(16)) nuvec4_s g_rndr_b109c0 = {0};
// GLOBAL: LEGOBATMAN 0x00b10a10
RndrTexState006ec890 *g_rndr_tex_state_last = 0;
// GLOBAL: LEGOBATMAN 0x00b10a18
i32 dat_00b10a18[4][12] = {0};
// GLOBAL: LEGOBATMAN 0x00b10ad8
nueffecttex_s g_unk00b10ad8[32] = {0}; // effect texture pool
// GLOBAL: LEGOBATMAN 0x00b111d8
DebrisPlane NuRndr_DebrisPlane = {0};
// GLOBAL: LEGOBATMAN 0x00b1ba78
i32 NuQFntScanY = 0;
// GLOBAL: LEGOBATMAN 0x00b1ba7c
RndrMatView *g_rndr_mat_b1ba7c = 0;
// GLOBAL: LEGOBATMAN 0x00b1bf68
VARIPTR g_stream_b1bf68 = {0};
// GLOBAL: LEGOBATMAN 0x00b1bf6c
f32 g_unk00b1bf6c = 0.0f;
// GLOBAL: LEGOBATMAN 0x00b1bf70
char g_dwa_block_pool[7506528] = {0};
// GLOBAL: LEGOBATMAN 0x012449d0
__declspec(align(16)) char g_unk012449d0[24309152] = {0};
// GLOBAL: LEGOBATMAN 0x02973770
char DwaBlockTable[0x400] = {0};
// GLOBAL: LEGOBATMAN 0x02993f74
u8 g_unk02993f74 = 0;
// GLOBAL: LEGOBATMAN 0x02993f78
u32 g_stream_used_2993f78 = 0;
// GLOBAL: LEGOBATMAN 0x02993f80
u8 NuPortalVisibilityBits[632] = {0};
// GLOBAL: LEGOBATMAN 0x02995e00
__declspec(align(16)) NUMTX clip_test_mtx = {0};
// GLOBAL: LEGOBATMAN 0x02995e4c
f32 g_unk02995e4c = 0.0f;
// GLOBAL: LEGOBATMAN 0x029960d0
__declspec(align(16)) NUMTX RndrStateTransform = {0};
// GLOBAL: LEGOBATMAN 0x02996110
RndrTexState006ec890 *g_rndr_tex_state_cur = 0;
NuTexMat16 g_unk02996118 = {0};
// GLOBAL: LEGOBATMAN 0x02996158
Unk_VtObj2 *NuDebrisVertexBuffers[260] = {0};
// GLOBAL: LEGOBATMAN 0x02996568
IDirect3DTexture9 *g_permGradTexture = 0;
// GLOBAL: LEGOBATMAN 0x0299656c
u8 g_unk0299656c[32] = {0};
// GLOBAL: LEGOBATMAN 0x0299658c
u32 g_rndr_299658c = 0;
// GLOBAL: LEGOBATMAN 0x02996590
u32 NuRndrFxColour = 0;
// GLOBAL: LEGOBATMAN 0x02996598
void *g_unk02996598 = 0;
// GLOBAL: LEGOBATMAN 0x0299659c
extern "C" NUVEC4 PcGeometryDistanceOrigin = {0};
// GLOBAL: LEGOBATMAN 0x029965ac
u32 g_unk029965ac = 0;
// GLOBAL: LEGOBATMAN 0x029965b0
__declspec(align(16)) NUMTX g_unk029965b0 = {0};
NuTexMat16 g_unk029965f8 = {0};
// GLOBAL: LEGOBATMAN 0x029be638
NUVEC4 g_unk029be638[32] = {0};
// GLOBAL: LEGOBATMAN 0x029d1040
i32 g_unk029d1040 = 0;
// GLOBAL: LEGOBATMAN 0x029d1048
char *g_nuScreenDumpName = 0;
// GLOBAL: LEGOBATMAN 0x029d104c
i32 g_nuScreenDumpIndex = 0;
// GLOBAL: LEGOBATMAN 0x029d1050
i32 g_nuScreenDumpUnk029d1050 = 0;
// GLOBAL: LEGOBATMAN 0x029d1054
i32 g_nuScreenDumpUnk029d1054 = 0;
// GLOBAL: LEGOBATMAN 0x029d1060
u32 g_stream_max_used_29d1060 = 0;
// GLOBAL: LEGOBATMAN 0x029d1064
void *g_unk029d1064 = 0;
// GLOBAL: LEGOBATMAN 0x029d106c
void *g_unk029d106c = 0;
// GLOBAL: LEGOBATMAN 0x029d1070
i32 NuQFntScanX = 0;
// GLOBAL: LEGOBATMAN 0x029d1078
u8 g_unk029d1078[512] = {0};
// GLOBAL: LEGOBATMAN 0x029d1278
f32 g_unk029d1278 = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dcac4
int g_unk029dcac4 = 0;
// GLOBAL: LEGOBATMAN 0x029dcac8
numtx_s g_rndr_mtx_29dcac8 = {0};
// GLOBAL: LEGOBATMAN 0x029dcb08
unsigned int NuDebrisSystemBuffers[8] = {0};
// GLOBAL: LEGOBATMAN 0x029dcb28
u32 g_unk029dcb28[32] = {0};
// GLOBAL: LEGOBATMAN 0x029dcba8
void *g_unk029dcba8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbb8
i32 g_unk029dcbb8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbbc
IDirect3DBaseTexture9 *g_LegoEnvTexture = 0;
// GLOBAL: LEGOBATMAN 0x029dcbc0
IDirect3DBaseTexture9 *g_PhongEnvTexture = 0;
// GLOBAL: LEGOBATMAN 0x029dcbcc
f32 g_unk029dcbcc = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dcbd0
f32 g_unk029dcbd0 = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dcbd4
int g_nutex_029dcbd4 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbd8
i32 g_unk029dcbd8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbdc
int g_nutex_029dcbdc = 0;
// GLOBAL: LEGOBATMAN 0x029dcbe0
WaterMaterial *g_nutex_029dcbe0 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbe4
i32 g_nutex_029dcbe4 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbe8
IUnknown *g_nutex_029dcbe8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbec
void *g_nutex_029dcbec = 0;
// GLOBAL: LEGOBATMAN 0x029dcbf0
void *g_nutex_029dcbf0 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbf4
Unk006effa0Dev *g_rndr_29dcbf4 = 0;
// GLOBAL: LEGOBATMAN 0x029dcbf8
nushaderprogram_s *blurSM1Program = 0;
// GLOBAL: LEGOBATMAN 0x029dcbfc
i32 g_unk029dcbfc = 0;
// GLOBAL: LEGOBATMAN 0x029dcc00
i32 g_unk029dcc00 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc04
i32 g_unk029dcc04 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc08
nueffecttex_s *g_unk029dcc08 = 0; // the back buffer's effect texture
// GLOBAL: LEGOBATMAN 0x029dcc0c
PCEffectTexView *g_unk029dcc0c = 0;
// GLOBAL: LEGOBATMAN 0x029dcc10
u8 g_pc_surface_registry_init = 0;
// GLOBAL: LEGOBATMAN 0x029dcc11
char g_nuScreenDumpPending = 0;
// GLOBAL: LEGOBATMAN 0x029dcc12
u8 g_unk029dcc12 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc13
u8 g_unk029dcc13 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc14
i32 g_unk029dcc14 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc18
i32 g_unk029dcc18 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc1c
u32 g_unk029dcc1c = 0;
// GLOBAL: LEGOBATMAN 0x029dcc24
i32 g_unk029dcc24 = 0;
GRAPHICS_RENDER_TEXTURE *g_unk029dcc28 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc2c
i32 g_unk029dcc2c = 0;
MovieVB *g_unk029dcc30_vb = 0;
// GLOBAL: LEGOBATMAN 0x029dcc34
RndrV3 g_rndr_29dcc34 = {0};
// GLOBAL: LEGOBATMAN 0x029dcc40
void *g_unk029dcc40 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc44
UnkIBuf *g_unk029dcc44 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc48
UnkIBuf *g_unk029dcc48 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc50
i32 g_unk029dcc50 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc54
i32 g_stream_29dcc54 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc58
i32 g_stream_29dcc58 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc5c
i32 g_rndr_29dcc5c = 0;
// GLOBAL: LEGOBATMAN 0x029dcc60
i32 g_rndr_size_c = 0;
// GLOBAL: LEGOBATMAN 0x029dcc64
i32 g_rndr_size_8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc68
i32 DwaBlockCount = 0;
// GLOBAL: LEGOBATMAN 0x029dcc70
i32 g_rndr_29dcc70 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc74
i32 g_rndr_29dcc74 = 0;
// GLOBAL: LEGOBATMAN 0x029dcc9c
i32 g_unk029dcc9c = 0;
// GLOBAL: LEGOBATMAN 0x029dcca0
i32 g_unk029dcca0 = 0;
// GLOBAL: LEGOBATMAN 0x029dccb4
i32 PCFogEnabled = 0;
// GLOBAL: LEGOBATMAN 0x029dccb8
i32 g_unk029dccb8 = 0;
// GLOBAL: LEGOBATMAN 0x029dccf0
f32 NuRndrFxHeightOverride = 0.0f;
// GLOBAL: LEGOBATMAN 0x029dccf4
void *g_unk029dccf4 = 0;
// GLOBAL: LEGOBATMAN 0x029dccf8
i32 g_unk029dccf8 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd04
void *g_unk029dcd04 = 0;
// GLOBAL: LEGOBATMAN 0x029dcd08
void (*g_unk029dcd08)(void) = 0;
// GLOBAL: LEGOBATMAN 0x029dcd0c
NUMTX *g_unk029dcd0c = 0; // NuRndr_DebrisRotMtxPtr
// GLOBAL: LEGOBATMAN 0x029dcd1c
i32 NuDebrisVertexBufferSize = 0;
