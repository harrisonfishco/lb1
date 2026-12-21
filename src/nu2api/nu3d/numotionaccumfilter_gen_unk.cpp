// nu2api/nu3d: NuMotionAccumFilterGen (RTTI vtable 0x897cac; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nuprocesscolourfilter_gen.cpp anchor at 0x701e80; unproven.

#include "../nucore/common.h"
#include <string.h>

struct nueffecttex_s;

nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                   i32 format, i32 usage);
void Unk006e47f0(nueffecttex_s *tex); // releases the effect texture

struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuMotionAccumFilterGen : NuPostFilterGen {
  NuMotionAccumFilterGen();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  nueffecttex_s *accumulation_texture; // 0x0c
  i32 f10;                             // 0x10
  f32 blend;                           // 0x14
  f32 f18;                             // 0x18
  i32 frames;                          // 0x1c
  i32 mode;                            // 0x20
  i32 current_frame;                   // 0x24
  bool b28;                            // 0x28
  bool b29;                            // 0x29
  f32 FUN_007017a0(i32 *out);
  f32 *FUN_00701810();
};

// FUNCTION: LEGOBATMAN 0x00701300
NuMotionAccumFilterGen::NuMotionAccumFilterGen() {
  f10 = 0;
  blend = 1.0f;
  f18 = 0.0f;
  frames = 1;
  mode = 0;
  current_frame = 0;
  b28 = false;
  b29 = false;
}

// SYNTHETIC: LEGOBATMAN 0x00701330 NuMotionAccumFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00701350
void NuMotionAccumFilterGen::initResources() {}

// FUNCTION: LEGOBATMAN 0x00701360
void Unk_00701360(void) {}

// FUNCTION: LEGOBATMAN 0x00701370
void NuMotionAccumFilterGen::initTextureResources(i32 width, i32 height) {
  accumulation_texture = NuEffectTexCreate2D(width, height, 1, 0x21, 2);
}

// FUNCTION: LEGOBATMAN 0x007013a0
void NuMotionAccumFilterGen::destroyTextureResources() {
  Unk006e47f0(accumulation_texture);
}

extern f32 g_unk00adf690;

// FUNCTION: LEGOBATMAN 0x007017a0
f32 NuMotionAccumFilterGen::FUN_007017a0(i32 *out) {
  i32 n = f10;
  if (n == 0 || g_unk00adf690 == 0.0f) {
    *out = 1;
    return 0.0f;
  }
  if (blend > 1.0f) {
    blend = 1.0f;
  }
  if (blend < 0.0f) {
    blend = 0.0f;
  }
  f32 r = g_unk00adf690 / n;
  *out = current_frame == 0;
  return r;
}

void Unk_006ea580(i32 *width, i32 *height);
// GLOBAL: LEGOBATMAN 0x009a7680
extern f32 g_unk009a7680;
// GLOBAL: LEGOBATMAN 0x02a109e0
extern f32 g_unk02a109e0[16];

// STUB: LEGOBATMAN 0x00701810
f32 *NuMotionAccumFilterGen::FUN_00701810() {
  i32 n = frames;
  if (n <= 1)
    return 0;
  f32 dx = 0.0f;
  f32 dy = 0.0f;
  i32 cf = current_frame;
  i32 idx = cf % n;
  if (n == 1) {
  } else if (n == 2) {
    switch (cf % (n * 2)) {
    case 0:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 1:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 2:
      dx = dy = -g_unk009a7680;
      break;
    case 3:
      dx = dy = g_unk009a7680;
      break;
    }
  } else if (n == 3) {
    switch (cf % (n * 2)) {
    case 0:
      dx = dy = -g_unk009a7680;
      break;
    case 1:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 2:
      dx = 0.0f;
      dy = g_unk009a7680;
      break;
    case 3:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 4:
      dx = dy = g_unk009a7680;
      break;
    case 5:
      dx = 0.0f;
      dy = -g_unk009a7680;
      break;
    }
  } else if (n == 4) {
    switch (idx) {
    case 0:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 1:
      dx = dy = g_unk009a7680;
      break;
    case 2:
      dx = dy = -g_unk009a7680;
      break;
    case 3:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    }
  } else if (n == 8) {
    switch (idx) {
    case 0:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 1:
      dx = dy = g_unk009a7680;
      break;
    case 2:
      dx = dy = -g_unk009a7680;
      break;
    case 3:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 4:
      dx = g_unk009a7680 * -2.0;
      dy = 0.0f;
      break;
    case 5:
      dx = 0.0f;
      dy = g_unk009a7680 + g_unk009a7680;
      break;
    case 6:
      dx = g_unk009a7680 + g_unk009a7680;
      dy = 0.0f;
      break;
    case 7:
      dx = 0.0f;
      dy = g_unk009a7680 * -2.0;
      break;
    }
  } else if (n == 16) {
    switch (idx) {
    case 0:
      dx = -g_unk009a7680;
      dy = 0.0f;
      break;
    case 1:
      dx = -g_unk009a7680;
      dy = g_unk009a7680;
      break;
    case 2:
      dx = 0.0f;
      dy = g_unk009a7680;
      break;
    case 3:
      dx = dy = g_unk009a7680;
      break;
    case 4:
      dx = g_unk009a7680;
      dy = 0.0f;
      break;
    case 5:
      dx = g_unk009a7680;
      dy = -g_unk009a7680;
      break;
    case 6:
      dx = 0.0f;
      dy = -g_unk009a7680;
      break;
    case 7:
      dx = dy = -g_unk009a7680;
      break;
    case 8:
      dx = g_unk009a7680 * -2.0;
      dy = 0.0f;
      break;
    case 9:
      dx = g_unk009a7680 * -2.0;
      dy = g_unk009a7680 + g_unk009a7680;
      break;
    case 10:
      dx = 0.0f;
      dy = g_unk009a7680 + g_unk009a7680;
      break;
    case 11:
      dx = dy = g_unk009a7680 + g_unk009a7680;
      break;
    case 12:
      dx = g_unk009a7680 + g_unk009a7680;
      dy = 0.0f;
      break;
    case 13:
      dx = g_unk009a7680 + g_unk009a7680;
      dy = g_unk009a7680 * -2.0;
      break;
    case 14:
      dx = 0.0f;
      dy = g_unk009a7680 * -2.0;
      break;
    case 15:
      dx = dy = g_unk009a7680 * -2.0;
      break;
    }
  }
  u32 w = 0;
  u32 h = 0;
  Unk_006ea580((i32 *)&w, (i32 *)&h);
  memset(g_unk02a109e0, 0, 0x40);
  g_unk02a109e0[0] = 1.0f;
  g_unk02a109e0[5] = 1.0f;
  g_unk02a109e0[10] = 1.0f;
  g_unk02a109e0[15] = 1.0f;
  g_unk02a109e0[12] = dx / w;
  g_unk02a109e0[13] = dy / h;
  return g_unk02a109e0;
}
