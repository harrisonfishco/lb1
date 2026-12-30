// nu2api/nu3d/nuscratch_android_unk.cpp: placed by tools/new.py; file name
// unproven.

#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"
#include "nu3d_types.h"
#include <stddef.h>

struct BGPROC_HANDLER {
  BGPROC_HANDLER *next;  // 0x0
  u32 unk4;              // 0x4
  void (*handler)(void); // 0x8
};
// One half of a 16-byte PS2 DMA tag: the transfer words, then the two VIF
// codes.
struct DmaTagHalfPc {
  u32 word0;
  u32 word1;
};
struct DmaTagPc {
  DmaTagHalfPc transfer;
  DmaTagHalfPc vif_codes;
};
extern u8 PS2_SCRATCH_BASE[0x4000];

static u8 *ps2_scratch_free = PS2_SCRATCH_BASE;
DmaTagPc g_dmaTag0094d5a0 = {{0x60000000}};
i32 g_unk009d1798 = 0;
u8 PS2_SCRATCH_BASE[0x4000] = {0};
u32 *g_dmaPacket009d57b0 = 0;
NUMTX g_unk009d57b8 = {0};
i32 PcHandlersRunning = 0;
BGPROC_HANDLER *PcFrameHandlers = 0;
i32 g_unk009d580c = 0;
i32 PcVBlankHandlersEnabled = 0;
BGPROC_HANDLER *PcVBlankHandlers = 0;
int nu_current_thread_id = 0;
i32 g_unk009d5834 = 0;
volatile i32 nuapi_forced_frame_time = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void Unk_005286b0(void) {}

void Unk_005286c0(void) {}

void Unk_005286d0(void) {}

void Unk_005286e0(void) {}

i32 Unk_005286f0(void) { return 0; }

void Unk_00528700(void) {}

void Unk_00528710(void) {}

void Unk_00528720(void) {}

void Unk_00528730(void) {}

void Unk_00528740(void) {}

void Unk_00528750(void) {}

i32 BgProcRunHandlers(void) {
  BGPROC_HANDLER *handler;

  PcHandlersRunning = 1;
  for (handler = PcFrameHandlers; handler != NULL; handler = handler->next) {
    handler->handler();
  }
  PcHandlersRunning = 0;
  return 1;
}

void Unk_005287a0(void) {}

void Unk_005287b0(void) {}

void Unk_005287c0(void) {}

void Unk_005287d0(void) {}

i32 PcRunVBlankHandlers(void) {
  BGPROC_HANDLER *handler;

  PcHandlersRunning = 1;
  ++nuapi_forced_frame_time;
  if (PcVBlankHandlersEnabled) {
    for (handler = PcVBlankHandlers; handler != NULL; handler = handler->next) {
      handler->handler();
    }
  }
  PcHandlersRunning = 0;
  return 1;
}

void Unk_00528840(void) {}

void Unk_00528850(void) {}

void Unk_00528860(void) {
  if (PcVBlankHandlersEnabled) {
    PcRunVBlankHandlers();
  }
}

void Unk_00528870(void) {
  if (g_unk009d580c) {
    BgProcRunHandlers();
  }
}

void Unk_00528880(void) {}

void Unk_00528890(void) {}

void NuScratchReset(void) { ps2_scratch_free = PS2_SCRATCH_BASE; }

extern "C" void *NuScratchAlloc32(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 3) & ~3);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

void *NuScratchAlloc64(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 7) & ~7);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

void *NuScratchAlloc128(i32 size) {
  u8 *previous = ps2_scratch_free;
  u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 15) & ~15);
  ps2_scratch_free = allocation + ((size + 3) & ~3);
  *(u8 **)ps2_scratch_free = previous;
  ps2_scratch_free += sizeof(previous);
  return allocation;
}

extern "C" void NuScratchRelease(void) {
  ps2_scratch_free = *(u8 **)((u32)ps2_scratch_free - sizeof(ps2_scratch_free));
}

// TCS layout, from saga-pc gameapi/edtools/edui.h

i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);

void Unk_00528950(void) {}

void Unk_00528960(void) {}

void Unk_00528970(void) {}

void Unk_00528980(void) {}

i32 Unk_00528990(void) { return -1; }

i32 Unk_005289a0(void) { return 1; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
i32 NuDebugPadRead(FRAME_PAD *pad) { return GamePadReadBackend(pad, -1); }

void Unk_005289c0(void) {}

void Unk_005289d0(void) {}

void Unk_005289e0(void) {}

void Unk_005289f0(void) {}

i32 Unk_00528a00(void) { return 0; }

void Unk_00528a10(void) {}

void Unk_00528a20(void) {}

void Unk_00528a30(void) {}

// name is a pairing hint (saga-pc-guess): verify
u32 *FUN_00528a40(u32 *end) {
  *(u16 *)g_dmaPacket009d57b0 =
      (u16)((u32)((u8 *)end - (u8 *)g_dmaPacket009d57b0) / 16 - 1);
  g_dmaPacket009d57b0 = 0;
  return end;
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
u32 *FUN_00528a70(u32 *packet, u32 vif_code0, u32 vif_code1) {
  DmaTagPc *tag = (DmaTagPc *)packet;
  DmaTagHalfPc vif_codes = {vif_code0, vif_code1};
  g_dmaPacket009d57b0 = packet;
  tag->transfer = g_dmaTag0094d5a0.transfer;
  tag->vif_codes = vif_codes;
  g_dmaTag0094d5a0.vif_codes = vif_codes;
  return packet + 4;
}

void Unk_00528ab0(void) {}

i32 Unk_00528ac0(void) { return g_unk009d1798; }

void Unk_00528ad0(void) {}

i32 Unk_00528ae0(void) { return 0; }

void Unk_00528af0(void) { g_unk009d5834 = 1; }

void Unk_00528b00(NUVEC *out, NUVEC *in) {
  out->x = in->z * g_unk009d57b8.m20 +
           (in->x * g_unk009d57b8.m00 + in->y * g_unk009d57b8.m10) +
           g_unk009d57b8.m30;
  out->y = in->z * g_unk009d57b8.m21 +
           (in->x * g_unk009d57b8.m01 + in->y * g_unk009d57b8.m11) +
           g_unk009d57b8.m31;
  out->z = in->z * g_unk009d57b8.m22 +
           (in->x * g_unk009d57b8.m02 + in->y * g_unk009d57b8.m12) +
           g_unk009d57b8.m32;
}

i32 Unk_00528b80(void) { return 0; }

i32 Unk_00528b90(void) { return 0; }

void Unk_00528ba0(void) {}

void Unk_00528bb0(void) {}

// from saga-pc nu2api/nuwin32/Stubs.cpp
i32 NuPs2ApplyDeadZone(i32 v, i32 deadrng) {
  i32 dx;

  v -= 128;
  if (v > deadrng) {
    dx = (v - deadrng) * 127 / (127 - deadrng);
  } else if (v < -deadrng) {
    dx = (v + deadrng) * 127 / (127 - deadrng);
  } else {
    dx = 0;
  }
  return dx;
}

i32 Unk_00528c00(void) { return 1; }

i32 Unk_00528c10(void) { return 1; }

void Unk_00528c20(void) {}

void Unk_00528c30(void) {}

i32 Unk_00528c40(void) { return 0; }

i32 Unk_00528c50(void) { return 0; }

i32 Unk_00528c60(void) { return 0; }

i32 Unk_00528c70(void) { return 0; }

i32 Unk_00528c80(void) { return 0; }

void Unk_00528c90(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
extern "C" i32 fun_006decf0(i32 *value) {
  *value = 0;
  return 0;
}
